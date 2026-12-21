// The particle update kernels (unit around 0x107836D0 - 0x10791D00; the file name is a guess, the functions are
// named after what the first of them show, the others by the bit that selects them). Names are guesses.
#include <algorithm>
#include <cmath>

#include "code/math/mathconstants.h"
#include "code/math/mathutils.h"
#include "code/pure3d/effects/particles.h"

namespace pure3d
{
	// The kernels of the unit keep the math helpers out of line (the unit is too big for the inlining budget)
	#pragma inline_depth(0)

	// FUNCTION: ENGINE 0x107837F0
	// EQUIVALENT: the same instructions; the engine keeps the loop constants in other SSE registers
	void UpdateFrameBlend(float dt, unsigned int count, int unknown2, ParticleFrameBlend* blends,
		const float* newFrames, void* unknown5, float* ages, const float* lifeTime)
	{
		float life = *lifeTime;
		if (count > 0)
		{
			bool noLife = math::IsEqual(life, 0.0f, math::EPSILON_SMALL);
			float* to = &blends->to;
			unsigned int i = 0;
			do
			{
				float age = ages[i] - dt;
				ages[i] = age;
				if (age <= 0.0f)
				{
					float next = *to;
					float from = to[-1];
					ages[i] = life;
					if (from != next)
					{
						to[-1] = next;
					}
					else
					{
						to[-1] = newFrames[i];
					}
					*to = newFrames[i];
				}
				to[1] = noLife ? 0.0f : 1.0f - ages[i] / life;
				i++;
				to += 3;
			}
			while (--count != 0);
		}
	}

	// DRAFT: ENGINE 0x107836D0
	// NONMATCHING: Ghidra 12.1.4 reading (the compiler's unrolled SSE form is the original's)
#ifdef NONMATCHING
	// UpdateSpinConstant_PointSprite: spin1D += initSpin1D * dt over all particles (unrolled by four in the engine)
	void UpdateKernel00(float dt, unsigned int count, int unknown2, void* a, void* b)
	{
		const float* add = (const float*)a;
		float* dest = (float*)b;
		for (unsigned int i = 0; i < count; ++i)
		{
			dest[i] += add[i] * dt;
		}
	}
#endif

	// DRAFT: ENGINE 0x107838D0
	// NONMATCHING: Ghidra 12.1.4 reading (the compiler's four-wide SSE interleaving is the original's)
#ifdef NONMATCHING
	// UpdateSpinOverlife_PointSprite: spin1D += initSpin1D * curve(age / lifeSpan) * min(dt, age)
	void UpdateKernel01(float dt, unsigned int count, int unknown2, void* a, void* b, void* c, void* d, void* e)
	{
		const float* age = (const float*)a;
		const float* lifeSpan = (const float*)b;
		const float* initSpin = (const float*)c;
		float* spin = (float*)d;
		const float* curve = (const float*)e;
		const int steps = unknown2;
		for (unsigned int i = 0; i < count; ++i)
		{
			const float x = age[i] / lifeSpan[i] * float(steps);
			const int index = std::min(int(x), steps - 1);
			const float fraction = x - float(int(x));
			const float value = (index + 1 < steps ? curve[index + 1] - curve[index] : 0.0f) * fraction + curve[index];
			spin[i] += value * initSpin[i] * std::min(dt, age[i]);
		}
	}
#endif

	// DRAFT: ENGINE 0x10783BC0
	// NONMATCHING: Ghidra 12.1.4 reading (the compiler's four-wide SSE form is the original's)
#ifdef NONMATCHING
	// UpdateSpinConstant3D: spin3D += constantSpin3D * dt (three components per particle)
	void UpdateKernel02(float dt, unsigned int count, int unknown2, void* a, void* b)
	{
		const float* add = (const float*)a;
		float* dest = (float*)b;
		for (unsigned int i = 0; i < count * 3; ++i)
		{
			dest[i] += add[i] * dt;
		}
	}
#endif

	// DRAFT: ENGINE 0x10783D90
	// NONMATCHING: Ghidra 12.1.4 reading (the compiler's four-wide SSE interleaving is the original's)
#ifdef NONMATCHING
	// UpdateSpinOverlife3D: spin3D += constantSpin3D * curve(age / lifeSpan) * min(dt, age)
	void UpdateKernel03(float dt, unsigned int count, int unknown2, void* a, void* b, void* c, void* d, void* e)
	{
		const float* age = (const float*)a;
		const float* lifeSpan = (const float*)b;
		const float* constantSpin = (const float*)c;
		float* spin = (float*)d;
		const float* curve = (const float*)e;
		const int steps = unknown2;
		for (unsigned int i = 0; i < count; ++i)
		{
			const float x = age[i] / lifeSpan[i] * float(steps);
			const int index = std::min(int(x), steps - 1);
			const float fraction = x - float(int(x));
			const float h = std::min(dt, age[i]);
			for (int k = 0; k < 3; ++k)
			{
				const float value = (curve[index * 3 + 3 + k] - curve[index * 3 + k]) * fraction + curve[index * 3 + k];
				spin[i * 3 + k] += constantSpin[i * 3 + k] * value * h;
			}
		}
	}
#endif

	// DRAFT: ENGINE 0x10783F20
	// NONMATCHING: Ghidra 12.1.4 reading of UpdateSpinMotionAligned3D (the loop is scalar; the engine's form uses
	// Matrix::RotationFromTo and its Euler extraction)
#ifdef NONMATCHING
	// spin3DMask (vec3 a): where an axis is non-zero, replace spin3D (vec3 b) with the Euler angles of the rotation
	// taking +Y onto velocity (vec3 c)
	void UpdateKernel04(float dt, unsigned int count, int unknown2, void* a, void* b, void* c)
	{
		const float* mask = (const float*)a;
		float* spin = (float*)b;
		const float* velocity = (const float*)c;
		for (unsigned int i = 0; i < count; ++i)
		{
			const float x = velocity[i * 3 + 0], y = velocity[i * 3 + 1], z = velocity[i * 3 + 2];
			float ax = z, ay = 0.0f, az = -x;
			float s = sqrtf(ax * ax + az * az);
			if (fabsf(s) < 1e-5f)
			{
				ax = 0.0f;
				az = -1.0f;
			}
			else
			{
				ax /= s;
				az /= s;
			}
			float cosine = 0.0f;
			if (fabsf(s) < 1.0f)
			{
				cosine = sqrtf(1.0f - s * s);
			}
			if (y < 0.0f)
			{
				cosine = -cosine;
			}
			const float aa = 1.0f - cosine;
			const float m00 = aa * ax * ax + cosine;
			const float m02 = aa * ax * az - ay * s;
			const float m10 = aa * ay * ax - az * s;
			const float m11 = aa * ay * ay + cosine;
			const float m12 = aa * ay * az + ax * s;
			const float m20 = aa * az * ax + ay * s;
			const float m22 = aa * az * az + cosine;
			float euler[3];
			if (m10 > 0.998f)
			{
				euler[0] = 0.0f;
				euler[1] = atan2f(m02, m22);
				euler[2] = 1.57079637f;
			}
			else if (m10 < -0.998f)
			{
				euler[0] = 0.0f;
				euler[1] = atan2f(m02, m22);
				euler[2] = -1.57079637f;
			}
			else
			{
				euler[1] = atan2f(-m20, m00);
				if (z < 0.0f)
				{
					euler[1] += 3.14159274f;
				}
				euler[0] = atan2f(-m12, m11);
				euler[2] = asinf(std::min(1.0f, std::max(-1.0f, m10)));
			}
			for (int k = 0; k < 3; ++k)
			{
				if (mask[i * 3 + k] != 0.0f)
				{
					spin[i * 3 + k] = euler[k];
				}
			}
		}
	}
#endif

	// DRAFT: ENGINE 0x10785D90
	// NONMATCHING: Ghidra 12.1.4 reading of UpdateTransformAccumulatedDrag (scalar loop for the engine's four-wide
	// SSE form)
#ifdef NONMATCHING
	// a: life (age), b: lifeSpan, c: weight, d: position, e: lastPosition, f: velocity, g: accumGravity,
	// h: speed, i: gravity, j: accumDrag, k: initDrag, l: speed curve, m: weight curve, n: animDrag curve
	void UpdateKernel12(float dt, unsigned int count, int unknown2, void* a, void* b, void* c, void* d, void* e,
		void* f, void* g, void* h, void* i, void* j, void* k, void* l, void* m, void* n)
	{
		const float* age = (const float*)a;
		const float* lifeSpan = (const float*)b;
		const float* weight = (const float*)c;
		float* position = (float*)d;
		float* lastPosition = (float*)e;
		const float* velocity = (const float*)f;
		float* accumGravity = (float*)g;
		const float* speed = (const float*)h;
		const float gravity = *(const float*)i;
		float* accumDrag = (float*)j;
		const float* initDrag = (const float*)k;
		const float* speedCurve = (const float*)l;
		const float* weightCurve = (const float*)m;
		const float* animDragCurve = (const float*)n;
		const int steps = unknown2;
		for (unsigned int p = 0; p < count; ++p)
		{
			const float x = age[p] / lifeSpan[p] * float(steps);
			const int index = std::min(int(x), steps - 1);
			const float fraction = x - float(int(x));
			const float speedValue = (speedCurve[index + 1] - speedCurve[index]) * fraction + speedCurve[index];
			const float weightValue = (weightCurve[index + 1] - weightCurve[index]) * fraction + weightCurve[index];
			const float animDrag = (animDragCurve[index + 1] - animDragCurve[index]) * fraction + animDragCurve[index];
			const float h = std::min(dt, age[p]);
			accumDrag[p] += animDrag * initDrag[p] * h;
			const float factor = std::min(1.0f, std::max(0.0f, 1.0f - accumDrag[p]));
			accumGravity[p * 3 + 1] += weightValue * weight[p] * gravity * h;
			for (int axis = 0; axis < 3; ++axis)
			{
				lastPosition[p * 3 + axis] = position[p * 3 + axis];
				position[p * 3 + axis] += (velocity[p * 3 + axis] * speedValue * speed[p]
					+ (axis == 1 ? accumGravity[p * 3 + 1] : 0.0f)) * factor;
			}
		}
	}
#endif

	// DRAFT: ENGINE 0x10790D40
	// NONMATCHING: Ghidra 12.1.4 reading of InheritVelocity (the engine unrolls four particles with SSE)
#ifdef NONMATCHING
	// a: life (age), b: lifeSpan, c: inheritedVelocity, d: position, e: inheritedVelocityScale,
	// f: inheritedVelocityScale curve
	void UpdateKernel26(float dt, unsigned int count, int unknown2, void* a, void* b, void* c, void* d, void* e,
		void* f)
	{
		const float* age = (const float*)a;
		const float* lifeSpan = (const float*)b;
		const float* inheritedVelocity = (const float*)c;
		float* position = (float*)d;
		const float* inheritedVelocityScale = (const float*)e;
		const float* curve = (const float*)f;
		const int steps = unknown2;
		for (unsigned int p = 0; p < count; ++p)
		{
			const float x = age[p] / lifeSpan[p] * float(steps);
			const int index = std::min(int(x), steps - 1);
			const float fraction = x - float(int(x));
			const float scale = (curve[index + 1] - curve[index]) * fraction + curve[index];
			const float step = scale * inheritedVelocityScale[p] * std::min(dt, age[p]);
			for (int axis = 0; axis < 3; ++axis)
			{
				position[p * 3 + axis] += inheritedVelocity[p * 3 + axis] * step;
			}
		}
	}
#endif

	// FUNCTION: ENGINE 0x1078B550
	void UpdateNothing(float dt, unsigned int count, int unknown2, void* a, void* b, void* c, void* d)
	{
	}

// FUNCTION: ENGINE 0x1078B520
void UpdateKernel25(float a0, unsigned int a1, int a2, void* a3, void* a4)
{
	unsigned int* dst = reinterpret_cast<unsigned int*>(a4);
	const unsigned int* src = reinterpret_cast<const unsigned int*>(a3);

	for (unsigned int i = 0; i < a1; ++i)
	{
		dst[i] = src[i];
		reinterpret_cast<unsigned char*>(&dst[i])[3] = 0;
	}
}

// FUNCTION: ENGINE 0x10792120
void* GetPngIoPointer(void* data)
{
	return *reinterpret_cast<void**>(reinterpret_cast<char*>(data) + 0x54);
}

	// FUNCTION: ENGINE 0x10782C10
	void Unknown10782C10()
	{
	}

	// FUNCTION: ENGINE 0x107823F0
	const char* Unknown107823F0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x107921E0
	const char* Unknown107921E0()
	{
		return "\n libpng version 1.2.8 - December 3, 2004\n   Copyright (c) 1998-2004 Glenn Randers-Pehrson\n   Copyright (c) 1996-1997 Andreas Dilger\n   Copyright (c) 1995-1996 Guy Eric Schalnat, Group 42, Inc.\n";
	}

	// FUNCTION: ENGINE 0x107921F0
	const char* Unknown107921F0()
	{
		return "1.2.8";
	}

	// FUNCTION: ENGINE 0x10792200
	const char* Unknown10792200()
	{
		return "1.2.8";
	}

	// FUNCTION: ENGINE 0x10792210
	const char* Unknown10792210()
	{
		return " libpng version 1.2.8 - December 3, 2004 (header)\n";
	}


	// FUNCTION: ENGINE 0x10782C20
	void Unknown10782C20()
	{
	}

	// FUNCTION: ENGINE 0x10782C30
	void Unknown10782C30()
	{
	}

	// FUNCTION: ENGINE 0x10782EE0
	void Unknown10782EE0()
	{
	}

	// FUNCTION: ENGINE 0x10782EF0
	void Unknown10782EF0()
	{
	}

	// FUNCTION: ENGINE 0x10782F00
	void Unknown10782F00()
	{
	}
}
