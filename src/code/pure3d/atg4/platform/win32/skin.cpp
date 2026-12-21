// pure3d::SkinState and the skinning code (code/pure3d/atg4/platform/win32/skin.cpp, path from the asserts). Names
// are guesses.
#include <mmintrin.h>
#include <xmmintrin.h>

#include "code/core/criticalsection.h"
#include "code/core/debug.h"
#include "code/core/interlocked.h"
#include "code/core/refptr.h"
#include "code/core/thread.h"
#include "code/pure3d/context.h"
#include "code/pure3d/loaders/drawableloaders.h"
#include "code/pure3d/pddi.h"
#include "code/pure3d/pddi/dx9/dxcontext.h"
#include "code/pure3d/pddi/dx9/dxindexbuffer.h"
#include "code/pure3d/pddi/dx9/dxvertexbuffer.h"
#include "code/pure3d/pddi/vertexdeclaration.h"
#include "code/pure3d/primitive.h"
#include "code/pure3d/primstream.h"
#include "code/pure3d/shader.h"

// This unit's copies of the reference helpers for the controllers and the key frames of a state
// FUNCTION: ENGINE 0x1071F480
template void core::RefAssign<pure3d::VertexAnimKeyFrameList>(pure3d::VertexAnimKeyFrameList*& pointer,
	pure3d::VertexAnimKeyFrameList* object);

// FUNCTION: ENGINE 0x1071F4B0
template void core::RefAssign<pure3d::FrameController>(pure3d::FrameController*& pointer,
	pure3d::FrameController* object);

// FUNCTION: ENGINE 0x1071F4E0
template void core::SafeRelease<pure3d::ExpressionAnimationController>(
	pure3d::ExpressionAnimationController*& object);

// FUNCTION: ENGINE 0x1071F500
template void core::SafeRelease<pure3d::VertexAnimKeyFrameList>(pure3d::VertexAnimKeyFrameList*& object);

namespace pure3d
{
	// The file the unit's asserts carry (skin.cpp)
	#define SKIN_FILE "..\\..\\..\\code\\pure3d\\atg4\\platform\\win32\\skin.cpp"

	// Two empty helpers of the unit (their callers are in other units, so their real names and classes are unknown)
	// FUNCTION: ENGINE 0x1071B080
	void Unknown1071B080()
	{
	}

	// FUNCTION: ENGINE 0x1071B1F0
	void Unknown1071B1F0()
	{
	}

	// The id the skinning task function is registered under (name guess)
	// GLOBAL: ENGINE 0x11281808
	int gSkinTaskId = 0;

	// 0x1071EAF0: the body of the skinning task
	void SkinTask(void* data, core::AsyncTaskCallback* callback);

	// FUNCTION: ENGINE 0x1071EAF0
	void SkinTask(void* data, core::AsyncTaskCallback* callback)
	{
		SkinState* state = ((SkinState::AsyncTaskAdaptor*)callback)->mState;
		Skin* skin = (Skin*)state->GetPrimitive();
		SkinJobData* job = (SkinJobData*)data;
		if (job->hasNormals && job->hasTangents)
		{
			if (state->expression != 0)
			{
				if (skin->unknown298)
				{
					state->Unknown1071CA40((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
					callback->SetResult(1);
					return;
				}
				state->Unknown1071C530((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			if (job->wide)
			{
				if (skin->unknown298)
				{
					state->Unknown1071DD60((math::Vector4*)job->destination, (const SkinVertex2*)job->source, job->count);
					callback->SetResult(1);
					return;
				}
				state->Unknown1071D960((math::Vector4*)job->destination, (const SkinVertex2*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			if (skin->unknown298)
			{
				state->Unknown1071B9A0((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			state->Unknown1071B610((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
			callback->SetResult(1);
			return;
		}
		else if (job->hasNormals)
		{
			if (state->expression != 0)
			{
				if (skin->unknown298)
				{
					state->Unknown1071D1B0((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
					callback->SetResult(1);
					return;
				}
				state->Unknown1071CDC0((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			if (job->wide)
			{
				if (skin->unknown298)
				{
					state->Unknown1071E390((math::Vector4*)job->destination, (const SkinVertex2*)job->source, job->count);
					callback->SetResult(1);
					return;
				}
				state->Unknown1071DFF0((math::Vector4*)job->destination, (const SkinVertex2*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			if (skin->unknown298)
			{
				state->Unknown1071BEE0((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			state->Unknown1071BBD0((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
			callback->SetResult(1);
			return;
		}
		else
		{
			if (state->expression != 0)
			{
				if (skin->unknown298)
				{
					state->Unknown1071D770((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
					callback->SetResult(1);
					return;
				}
				state->Unknown1071D440((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			if (job->wide)
			{
				if (skin->unknown298)
				{
					state->Unknown1071E8F0((math::Vector4*)job->destination, (const SkinVertex2*)job->source, job->count);
					callback->SetResult(1);
					return;
				}
				state->Unknown1071E5D0((math::Vector4*)job->destination, (const SkinVertex2*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			if (skin->unknown298)
			{
				state->Unknown1071C390((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
				callback->SetResult(1);
				return;
			}
			state->Unknown1071C0C0((math::Vector4*)job->destination, (const SkinVertex*)job->source, job->count);
			callback->SetResult(1);
			return;
		}
	}

	// FUNCTION: ENGINE 0x1071ED40
	void Skin::GetIndexDescription(IndexBufferDescription* description)
	{
		indexBuffer->GetDescription(description);
	}

	// FUNCTION: ENGINE 0x1071F7D0
	void Unknown1071F7D0()
	{
		core::RegisterAsyncTaskFunction("AsyncSkinning", SkinTask, &gSkinTaskId);
	}

	// FUNCTION: ENGINE 0x1071EFC0
	void Skin::Unknown1071EFC0()
	{
	}

	// Stores a node in a list head the caller owns (no interlocked exchange); the node's first word is its next
	// FUNCTION: ENGINE 0x1071B000
	void StoreListHead(void** head, void* node)
	{
		*head = node;
	}

	// The queue of skin states whose skinning job is running (a state's entry at +0x33C is the node) and the number
	// of jobs that have not finished
	// GLOBAL: ENGINE 0x11281814
	void* gPendingSkins = 0;
	// GLOBAL: ENGINE 0x11281828
	int gSkinJobCount = 0;

	// Whether the skinning jobs run on a worker thread, and how many have been queued. The flag is file-local (only
	// the job dispatcher reads it): the dispatcher's test of it is scheduled ahead of the stream stores, which this
	// compiler does only for a static whose address is never taken.
	// GLOBAL: ENGINE 0x11137804
	static bool gSkinAsync = true;
	// GLOBAL: ENGINE 0x1128180C
	int gSkinQueuedCount = 0;
	// How many have finished (name guess)
	// GLOBAL: ENGINE 0x11281810
	int gSkinFinishedCount = 0;

	// Pushes a node on a list head, retrying while another thread changes it; the node's first word is its next
	// FUNCTION: ENGINE 0x1071B010
	void PushListHead(void** head, void** node)
	{
		void* old = *head;
		for (;;)
		{
			*node = old;
			void* expected = old;
			old = (void*)_InterlockedCompareExchange((long volatile*)head, (long)node, (long)old);
			if (old == expected)
			{
				break;
			}
		}
	}

	// Pops a node off a list head, retrying while another thread changes it; null when the list is empty
	// FUNCTION: ENGINE 0x1071B040
	__inline void* PopListHead(void** head)
	{
		void* node = *head;
		void* expected;
		do
		{
			if (node == 0)
			{
				return 0;
			}
			void* next = *(void**)node;
			expected = node;
			node = (void*)_InterlockedCompareExchange((long volatile*)head, (long)next, (long)node);
		} while (node != expected);
		return node;
	}

	// FUNCTION: ENGINE 0x1071B090
	SkinState::AsyncTaskAdaptor::AsyncTaskAdaptor()
	{
	}

	// a * weights.x + b * weights.y + c * weights.z + d, four lanes at a time. The engine inlines these into the
	// skinning paths and also keeps standalone copies (0x1071B270 / 0x1071B2C0): the forced-inline bodies are for the
	// paths, the plain functions are the standalone copies.
	__forceinline __m128 BlendRows4Inline(const __m128& a, const __m128& b, const __m128& c, const __m128& d,
		const __m128& weights)
	{
		__m128 x = _mm_shuffle_ps(weights, weights, _MM_SHUFFLE(0, 0, 0, 0));
		__m128 y = _mm_shuffle_ps(weights, weights, _MM_SHUFFLE(1, 1, 1, 1));
		__m128 z = _mm_shuffle_ps(weights, weights, _MM_SHUFFLE(2, 2, 2, 2));
		__m128 blended = _mm_mul_ps(x, a);
		blended = _mm_add_ps(blended, _mm_mul_ps(y, b));
		blended = _mm_add_ps(blended, _mm_mul_ps(z, c));
		return _mm_add_ps(blended, d);
	}

	// a * weights.x + b * weights.y + c * weights.z, four lanes at a time
	__forceinline __m128 BlendRows3Inline(const __m128& a, const __m128& b, const __m128& c, const __m128& weights)
	{
		__m128 x = _mm_shuffle_ps(weights, weights, _MM_SHUFFLE(0, 0, 0, 0));
		__m128 y = _mm_shuffle_ps(weights, weights, _MM_SHUFFLE(1, 1, 1, 1));
		__m128 z = _mm_shuffle_ps(weights, weights, _MM_SHUFFLE(2, 2, 2, 2));
		__m128 blended = _mm_mul_ps(x, a);
		blended = _mm_add_ps(blended, _mm_mul_ps(y, b));
		return _mm_add_ps(blended, _mm_mul_ps(z, c));
	}

	// FUNCTION: ENGINE 0x1071B270
	__m128 BlendRows4(const __m128& a, const __m128& b, const __m128& c, const __m128& d, const __m128& weights)
	{
		return BlendRows4Inline(a, b, c, d, weights);
	}

	// FUNCTION: ENGINE 0x1071B2C0
	__m128 BlendRows3(const __m128& a, const __m128& b, const __m128& c, const __m128& weights)
	{
		return BlendRows3Inline(a, b, c, weights);
	}

	// The four bones' matrices blended by the vertex's weights into four rows, bone after bone. The shape follows the
	// engine's nine four-bone paths (measured by the instructions they share with the engine's loops, 1509 of 2088
	// over the nine, from 1284 with the plain bone-by-bone form): the first bone's three rotation rows are loaded
	// before anything is multiplied and its translation row only after the second bone's rotation rows, so that
	// the translation accumulator starts as `b13 * w1 + b03 * w0` (the engine's loop computes the first bone's
	// translation product between the second bone and the third); the first bone's products are written in the
	// order 2, 0, 1 (the engine multiplies the third row first and spills it); the weights are read from the vertex
	// again for each bone (one load comes out, but the splats stay at their bones instead of all being hoisted);
	// the rows are named values (the loads sit at their products) and the second bone's first row is read after
	// the first bone's products. What is still not the engine's: which rows are multiplied in place and which
	// through a copy of the splat (its first and last bone multiply into the row's register, the middle two copy
	// the splat into a buffer register), the first bone's register numbers and the last bone's loads.
	template <class Vertex>
	__forceinline void BlendBoneRowsInline(const Vertex* vertex, const math::Matrix* matrices, const math::Vector4* weights,
		math::Vector4* row0, math::Vector4* row1, math::Vector4* row2, math::Vector4* row3)
	{
		const __m128* p0 = (const __m128*)&matrices[vertex->bones[0]];
		const __m128* p1 = (const __m128*)&matrices[vertex->bones[1]];
		const __m128* p2 = (const __m128*)&matrices[vertex->bones[2]];
		const __m128* p3 = (const __m128*)&matrices[vertex->bones[3]];
		__m128 b00 = *p0++;
		__m128 b01 = *p0++;
		__m128 b02 = *p0++;
		__m128 s0 = _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(0, 0, 0, 0));
		_mm_store_ps(&row2->x, _mm_mul_ps(b02, s0));
		_mm_store_ps(&row0->x, _mm_mul_ps(b00, s0));
		_mm_store_ps(&row1->x, _mm_mul_ps(b01, s0));
		__m128 b10 = *p1++;
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(b10, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(1, 1, 1, 1))), _mm_load_ps(&row0->x)));
		__m128 b11 = *p1++;
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(b11, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(1, 1, 1, 1))), _mm_load_ps(&row1->x)));
		__m128 b12 = *p1++;
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(b12, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(1, 1, 1, 1))), _mm_load_ps(&row2->x)));
		__m128 b13 = *p1++;
		__m128 b03 = *p0++;
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(b13, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(1, 1, 1, 1))), _mm_mul_ps(b03, s0)));
		__m128 b20 = *p2++;
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(b20, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(2, 2, 2, 2))), _mm_load_ps(&row0->x)));
		__m128 b21 = *p2++;
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(b21, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(2, 2, 2, 2))), _mm_load_ps(&row1->x)));
		__m128 b22 = *p2++;
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(b22, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(2, 2, 2, 2))), _mm_load_ps(&row2->x)));
		__m128 b23 = *p2++;
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(b23, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(2, 2, 2, 2))), _mm_load_ps(&row3->x)));
		__m128 b30 = *p3++;
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(b30, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(3, 3, 3, 3))), _mm_load_ps(&row0->x)));
		__m128 b31 = *p3++;
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(b31, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(3, 3, 3, 3))), _mm_load_ps(&row1->x)));
		__m128 b32 = *p3++;
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(b32, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(3, 3, 3, 3))), _mm_load_ps(&row2->x)));
		__m128 b33 = *p3++;
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(b33, _mm_shuffle_ps(_mm_load_ps(&vertex->weights.x), _mm_load_ps(&vertex->weights.x), _MM_SHUFFLE(3, 3, 3, 3))), _mm_load_ps(&row3->x)));
	}

	// The zeros the offset paths read when the expression has no offsets of a kind
	// GLOBAL: ENGINE 0x11281818
	float gNoVertexOffsets[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

	// The skinning paths share one shape. What the engine's bytes ask for: the box accumulators are two __m128
	// locals filled lane by lane through float casts (they get the same stack slot discipline as the blended rows),
	// the matrix rows the blends use are references to the bone's memory (`const __m128& m0 = *p++`, so the loads
	// stay where they are used and the pointer walks the four rows), the output pointer is a local copy of `out`, and
	// the loop is `for (unsigned int i = count; i > 0; i--)` when its counter lives in a register (the one-bone
	// paths) and `for (unsigned int i = 0; i < (unsigned int)count; i++)` when it lives in memory (the four-bone
	// paths and the paths that read the expression's offsets: the compiler counts down from the guard and creates the
	// counter after the loop-invariant stride scalings). The paths that read the offsets also use a __restrict
	// output pointer: the offsets they read each pass do not change and the engine's loop hoists them. A vector that
	// is added to and blended again (the tangent of 0x1071CA40) is one variable and its fourth lane is read right
	// after the load, which puts the vector and its result into one stack slot.
	// FUNCTION: ENGINE 0x1071B9A0
	void SkinState::Unknown1071B9A0(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x2E6, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = count; i > 0; i--)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 v2 = _mm_load_ps(&vertices->tangent.x);
			const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
			const __m128& m0 = *p++;
			const __m128& m1 = *p++;
			const __m128& m2 = *p++;
			const __m128& m3 = *p++;
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, v1);
			__m128 r2 = BlendRows3Inline(m0, m1, m2, v2);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			((float*)&r2)[3] = ((float*)&v2)[3];
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			_mm_storeu_ps(&dst->x, r2);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071B610
	// EQUIVALENT: 29.3 %; the four-bone blend (BlendBoneRowsInline) differs in registers and spills only: the engine keeps the blended rows in frame slots it reuses and multiplies its first and last bone in place, this compiler keeps more rows in registers and copies the splats; the loads, products and sums are the engine's in its association order, as are the loop's counter and guard, the stores and the box. difftest SAME on 10 captured states (10 of 14 engine blocks: the assert's report and two bytes of jump padding stay unreached)
	void SkinState::Unknown1071B610(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x298, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 v2 = _mm_load_ps(&vertices->tangent.x);
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, v1);
			__m128 r2 = BlendRows3Inline(m0, m1, m2, v2);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			((float*)&r2)[3] = ((float*)&v2)[3];
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			_mm_storeu_ps(&dst->x, r2);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071BBD0
	// EQUIVALENT: 35.3 %; the four-bone blend (BlendBoneRowsInline) differs in registers and spills only: the engine keeps the blended rows in frame slots it reuses and multiplies its first and last bone in place, this compiler keeps more rows in registers and copies the splats; the loads, products and sums are the engine's in its association order, as are the loop's counter and guard, the stores and the box. difftest SAME on 13 states borrowed from 0x1071B610 and 0x1071C530 (the same arguments read as this path's vertex format; the engine's run completes on all; 10 of 14 engine blocks, the assert's report and the jump padding unreached)
	void SkinState::Unknown1071BBD0(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x338, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, v1);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071BEE0
	void SkinState::Unknown1071BEE0(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x37B, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = count; i > 0; i--)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
			const __m128& m0 = *p++;
			const __m128& m1 = *p++;
			const __m128& m2 = *p++;
			const __m128& m3 = *p++;
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, v1);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071C0C0
	// EQUIVALENT: 40.5 %; the four-bone blend (BlendBoneRowsInline) differs in registers and spills only: the engine keeps the blended rows in frame slots it reuses and multiplies its first and last bone in place, this compiler keeps more rows in registers and copies the splats; the loads, products and sums are the engine's in its association order, as are the loop's counter and guard, the stores and the box. difftest SAME on 13 states borrowed from 0x1071B610 and 0x1071C530 (10 of 14 engine blocks, the assert's report and the jump padding unreached)
	void SkinState::Unknown1071C0C0(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x3C7, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			((float*)&r0)[3] = 1.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071C390
	void SkinState::Unknown1071C390(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x3FD, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = count; i > 0; i--)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
			const __m128& m0 = *p++;
			const __m128& m1 = *p++;
			const __m128& m2 = *p++;
			const __m128& m3 = *p++;
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			((float*)&r0)[3] = 1.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071C530
	// EQUIVALENT: 29.4 %; the four-bone blend (BlendBoneRowsInline) differs in registers and spills only: the engine keeps the blended rows in frame slots it reuses and multiplies its first and last bone in place, this compiler keeps more rows in registers and copies the splats; the loads, products and sums are the engine's in its association order, as are the loop's counter and guard, the stores and the box. The tangent is added to in place and its fourth lane read right after the load, as in 0x1071CA40. difftest SAME on 3 captured states (13 of 19 engine blocks on them, 16 with the variants: the assert's report and the jump padding stay unreached)
	void SkinState::Unknown1071C530(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x43D, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		const float* positions = (const float*)expression->positionOffsets;
		const float* normals = (const float*)expression->normalOffsets;
		const float* tangents = (const float*)expression->tangentOffsets;
		int positionStride = 3;
		int normalStride = 3;
		int tangentStride = 3;
		if (positions == 0)
		{
			positions = gNoVertexOffsets;
			positionStride = 0;
		}
		if (normals == 0)
		{
			normals = gNoVertexOffsets;
			normalStride = 0;
		}
		if (tangents == 0)
		{
			tangents = gNoVertexOffsets;
			tangentStride = 0;
		}
		math::Vector4 positionOffset;
		positionOffset.w = 0.0f;
		math::Vector4 normalOffset;
		normalOffset.w = 0.0f;
		math::Vector4 tangentOffset;
		tangentOffset.w = 0.0f;
		math::Vector4* __restrict dst = out;
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 v2 = _mm_load_ps(&vertices->tangent.x);
			float tangentW = ((float*)&v2)[3];
			positionOffset.x = positions[0];
			positionOffset.y = positions[1];
			positionOffset.z = positions[2];
			positions += positionStride;
			normalOffset.x = normals[0];
			normalOffset.y = normals[1];
			normalOffset.z = normals[2];
			normals += normalStride;
			tangentOffset.x = tangents[0];
			tangentOffset.y = tangents[1];
			tangentOffset.z = tangents[2];
			tangents += tangentStride;
			__m128 p0 = _mm_add_ps(v0, _mm_load_ps(&positionOffset.x));
			__m128 p1 = _mm_add_ps(v1, _mm_load_ps(&normalOffset.x));
			v2 = _mm_add_ps(v2, _mm_load_ps(&tangentOffset.x));
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, p0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, p1);
			__m128 r2 = BlendRows3Inline(m0, m1, m2, v2);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			((float*)&r2)[3] = tangentW;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			_mm_storeu_ps(&dst->x, r2);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071CA40
	void SkinState::Unknown1071CA40(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x4AF, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		const float* positions = (const float*)expression->positionOffsets;
		const float* normals = (const float*)expression->normalOffsets;
		const float* tangents = (const float*)expression->tangentOffsets;
		int positionStride = 3;
		int normalStride = 3;
		int tangentStride = 3;
		if (positions == 0)
		{
			positions = gNoVertexOffsets;
			positionStride = 0;
		}
		if (normals == 0)
		{
			normals = gNoVertexOffsets;
			normalStride = 0;
		}
		if (tangents == 0)
		{
			tangents = gNoVertexOffsets;
			tangentStride = 0;
		}
		__m128 positionOffset;
		((float*)&positionOffset)[3] = 0.0f;
		__m128 normalOffset;
		((float*)&normalOffset)[3] = 0.0f;
		__m128 tangentOffset;
		((float*)&tangentOffset)[3] = 0.0f;
		math::Vector4* __restrict dst = out;
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 v2 = _mm_load_ps(&vertices->tangent.x);
			float tangentW = ((float*)&v2)[3];
			((float*)&positionOffset)[0] = positions[0];
			((float*)&positionOffset)[1] = positions[1];
			((float*)&positionOffset)[2] = positions[2];
			positions += positionStride;
			((float*)&normalOffset)[0] = normals[0];
			((float*)&normalOffset)[1] = normals[1];
			((float*)&normalOffset)[2] = normals[2];
			normals += normalStride;
			((float*)&tangentOffset)[0] = tangents[0];
			((float*)&tangentOffset)[1] = tangents[1];
			((float*)&tangentOffset)[2] = tangents[2];
			tangents += tangentStride;
			__m128 p0 = _mm_add_ps(v0, positionOffset);
			__m128 p1 = _mm_add_ps(v1, normalOffset);
			v2 = _mm_add_ps(v2, tangentOffset);
			const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
			const __m128& m0 = *p++;
			const __m128& m1 = *p++;
			const __m128& m2 = *p++;
			const __m128& m3 = *p++;
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, p0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, p1);
			__m128 r2 = BlendRows3Inline(m0, m1, m2, v2);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			((float*)&r2)[3] = tangentW;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			_mm_storeu_ps(&dst->x, r2);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071CDC0
	// EQUIVALENT: 33.2 %; the four-bone blend (BlendBoneRowsInline) differs in registers and spills only: the engine keeps the blended rows in frame slots it reuses and multiplies its first and last bone in place, this compiler keeps more rows in registers and copies the splats; the loads, products and sums are the engine's in its association order, as are the loop's counter and guard, the stores and the box. difftest SAME on 3 states borrowed from 0x1071C530 (the same arguments read as this path's vertex format; the engine's run completes on them; 11 of 15 engine blocks, the assert's report and the jump padding unreached); the 10 states of 0x1071B610 have no expression and are inconclusive on this path
	void SkinState::Unknown1071CDC0(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x529, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		const float* positions = (const float*)expression->positionOffsets;
		const float* normals = (const float*)expression->normalOffsets;
		int positionStride = 3;
		int normalStride = 3;
		if (positions == 0)
		{
			positions = gNoVertexOffsets;
			positionStride = 0;
		}
		if (normals == 0)
		{
			normals = gNoVertexOffsets;
			normalStride = 0;
		}
		math::Vector4 positionOffset;
		positionOffset.w = 0.0f;
		math::Vector4 normalOffset;
		normalOffset.w = 0.0f;
		math::Vector4* __restrict dst = out;
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			positionOffset.x = positions[0];
			positionOffset.y = positions[1];
			positionOffset.z = positions[2];
			positions += positionStride;
			normalOffset.x = normals[0];
			normalOffset.y = normals[1];
			normalOffset.z = normals[2];
			normals += normalStride;
			__m128 p0 = _mm_add_ps(v0, _mm_load_ps(&positionOffset.x));
			__m128 p1 = _mm_add_ps(v1, _mm_load_ps(&normalOffset.x));
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, p0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, p1);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071D1B0
	void SkinState::Unknown1071D1B0(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x585, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		const float* positions = (const float*)expression->positionOffsets;
		const float* normals = (const float*)expression->normalOffsets;
		int positionStride = 3;
		int normalStride = 3;
		if (positions == 0)
		{
			positions = gNoVertexOffsets;
			positionStride = 0;
		}
		if (normals == 0)
		{
			normals = gNoVertexOffsets;
			normalStride = 0;
		}
		math::Vector4 positionOffset;
		positionOffset.w = 0.0f;
		math::Vector4 normalOffset;
		normalOffset.w = 0.0f;
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* __restrict dst = out;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			positionOffset.x = positions[0];
			positionOffset.y = positions[1];
			positionOffset.z = positions[2];
			positions += positionStride;
			normalOffset.x = normals[0];
			normalOffset.y = normals[1];
			normalOffset.z = normals[2];
			normals += normalStride;
			__m128 p0 = _mm_add_ps(v0, _mm_load_ps(&positionOffset.x));
			__m128 p1 = _mm_add_ps(v1, _mm_load_ps(&normalOffset.x));
			const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
			const __m128& m0 = *p++;
			const __m128& m1 = *p++;
			const __m128& m2 = *p++;
			const __m128& m3 = *p++;
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, p0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, p1);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071D440
	// EQUIVALENT: 37.5 %; the four-bone blend (BlendBoneRowsInline) differs in registers and spills only: the engine keeps the blended rows in frame slots it reuses and multiplies its first and last bone in place, this compiler keeps more rows in registers and copies the splats; the loads, products and sums are the engine's in its association order, as are the loop's counter and guard, the stores and the box. The position offset is one for all the vertices, read ahead of the loop; the pre-loop part is the engine's. difftest SAME on 3 states borrowed from 0x1071C530 (11 of 14 engine blocks, the assert's report and the jump padding unreached); the 10 states of 0x1071B610 have no expression and are inconclusive on this path
	void SkinState::Unknown1071D440(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x5E9, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		const float* positions = (const float*)expression->positionOffsets;
		if (positions == 0)
		{
			positions = gNoVertexOffsets;
		}
		math::Vector4 positionOffset;
		positionOffset.w = 0.0f;
		math::Vector4* __restrict dst = out;
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			positionOffset.x = positions[0];
			positionOffset.y = positions[1];
			positionOffset.z = positions[2];
			__m128 p0 = _mm_add_ps(v0, _mm_load_ps(&positionOffset.x));
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, p0);
			((float*)&r0)[3] = 1.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071D770
	void SkinState::Unknown1071D770(math::Vector4* out, const SkinVertex* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x630, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		const float* positions = (const float*)expression->positionOffsets;
		if (positions == 0)
		{
			positions = gNoVertexOffsets;
		}
		math::Vector4* __restrict dst = out;
		math::Vector4 positionOffset;
		positionOffset.w = 0.0f;
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		if ((unsigned int)count > 0)
		{
			unsigned int i = count;
			do
			{
				__m128 v0 = _mm_load_ps(&vertices->position.x);
				positionOffset.x = positions[0];
				positionOffset.y = positions[1];
				positionOffset.z = positions[2];
				__m128 p0 = _mm_add_ps(v0, _mm_load_ps(&positionOffset.x));
				const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
				const __m128& m0 = *p++;
				const __m128& m1 = *p++;
				const __m128& m2 = *p++;
				const __m128& m3 = *p++;
				__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, p0);
				((float*)&r0)[3] = 1.0f;
				_mm_storeu_ps(&dst->x, r0);
				dst++;
				maxBounds = _mm_max_ps(maxBounds, r0);
				minBounds = _mm_min_ps(minBounds, r0);
				vertices++;
			} while (--i);
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071D960
	// NONMATCHING: the four-bone blend (see the EQUIVALENT paths above) with the second position: 202 of 257 instructions, 31.3 % of the bytes (the loads of the last bone as named values made the difference here, 110 before); no state of this path has been captured, and the states of the narrow paths cannot be borrowed: read as the wide record, their bone indices come from other fields and the engine's own run leaves the saved pages
#ifdef NONMATCHING
	void SkinState::Unknown1071D960(math::Vector4* out, const SkinVertex2* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x680, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 v2 = _mm_load_ps(&vertices->tangent.x);
			__m128 p3 = _mm_add_ps(_mm_load_ps(&vertices->offset.x), v0);
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, v1);
			__m128 r2 = BlendRows3Inline(m0, m1, m2, v2);
			__m128 r3 = BlendRows4Inline(m0, m1, m2, m3, p3);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			((float*)&r2)[3] = ((float*)&v2)[3];
			((float*)&r3)[3] = 0.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			_mm_storeu_ps(&dst->x, r2);
			dst++;
			_mm_storeu_ps(&dst->x, _mm_sub_ps(r3, r0));
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}
#endif

	// FUNCTION: ENGINE 0x1071DD60
	void SkinState::Unknown1071DD60(math::Vector4* out, const SkinVertex2* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x6D2, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = count; i > 0; i--)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 v2 = _mm_load_ps(&vertices->tangent.x);
			__m128 p3 = _mm_add_ps(_mm_load_ps(&vertices->offset.x), v0);
			const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
			const __m128& m0 = *p++;
			const __m128& m1 = *p++;
			const __m128& m2 = *p++;
			const __m128& m3 = *p++;
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, v1);
			__m128 r2 = BlendRows3Inline(m0, m1, m2, v2);
			__m128 r3 = BlendRows4Inline(m0, m1, m2, m3, p3);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			((float*)&r2)[3] = ((float*)&v2)[3];
			((float*)&r3)[3] = 0.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			_mm_storeu_ps(&dst->x, r2);
			dst++;
			_mm_storeu_ps(&dst->x, _mm_sub_ps(r3, r0));
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071DFF0
	// NONMATCHING: the four-bone blend (see the EQUIVALENT paths above) with the second position: 188 of 237 instructions, 29.5 % of the bytes; no state of this path has been captured, and the states of the narrow paths cannot be borrowed: read as the wide record, their bone indices come from other fields and the engine's own run leaves the saved pages
#ifdef NONMATCHING
	void SkinState::Unknown1071DFF0(math::Vector4* out, const SkinVertex2* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x72C, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 p3 = _mm_add_ps(_mm_load_ps(&vertices->offset.x), v0);
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, v1);
			__m128 r3 = BlendRows4Inline(m0, m1, m2, m3, p3);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			((float*)&r3)[3] = 0.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			_mm_storeu_ps(&dst->x, _mm_sub_ps(r3, r0));
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}
#endif

	// FUNCTION: ENGINE 0x1071E390
	void SkinState::Unknown1071E390(math::Vector4* out, const SkinVertex2* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x772, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = count; i > 0; i--)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 v1 = _mm_load_ps(&vertices->normal.x);
			__m128 p3 = _mm_add_ps(_mm_load_ps(&vertices->offset.x), v0);
			const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
			const __m128& m0 = *p++;
			const __m128& m1 = *p++;
			const __m128& m2 = *p++;
			const __m128& m3 = *p++;
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r1 = BlendRows3Inline(m0, m1, m2, v1);
			__m128 r3 = BlendRows4Inline(m0, m1, m2, m3, p3);
			((float*)&r0)[3] = 1.0f;
			((float*)&r1)[3] = 1.0f;
			((float*)&r3)[3] = 0.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, r1);
			dst++;
			_mm_storeu_ps(&dst->x, _mm_sub_ps(r3, r0));
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// FUNCTION: ENGINE 0x1071E5D0
	// NONMATCHING: the four-bone blend (see the EQUIVALENT paths above) with the second position: 165 of 208 instructions, 34.5 % of the bytes; no state of this path has been captured, and the states of the narrow paths cannot be borrowed: read as the wide record, their bone indices come from other fields and the engine's own run leaves the saved pages
#ifdef NONMATCHING
	void SkinState::Unknown1071E5D0(math::Vector4* out, const SkinVertex2* vertices, int count)
	{
		if (pddi->Unknown24(0x400001)->Unknown7())
		{
			return;
		}
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x7C1, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = 0; i < (unsigned int)count; i++)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 p3 = _mm_add_ps(_mm_load_ps(&vertices->offset.x), v0);
			__m128 m0, m1, m2, m3;
			BlendBoneRowsInline(vertices, matrices, &vertices->weights, (math::Vector4*)&m0, (math::Vector4*)&m1, (math::Vector4*)&m2, (math::Vector4*)&m3);
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r3 = BlendRows4Inline(m0, m1, m2, m3, p3);
			((float*)&r0)[3] = 1.0f;
			((float*)&r3)[3] = 0.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, _mm_sub_ps(r3, r0));
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}
#endif

	// FUNCTION: ENGINE 0x1071E8F0
	void SkinState::Unknown1071E8F0(math::Vector4* out, const SkinVertex2* vertices, int count)
	{
		const math::Matrix* matrices = pose->mData.mSkinMatrices;
		OLD_ASSERT_AT(SKIN_FILE, 0x801, (((unsigned)matrices & 0x0F) == 0), "(((unsigned)matrices) & 0x0F) == 0",
			"Bad Skin bone matrices ptr");
		__m128 maxBounds;
		((float*)&maxBounds)[0] = -1e12f;
		((float*)&maxBounds)[1] = -1e12f;
		((float*)&maxBounds)[2] = -1e12f;
		((float*)&maxBounds)[3] = -1e12f;
		__m128 minBounds;
		((float*)&minBounds)[0] = 1e12f;
		((float*)&minBounds)[1] = 1e12f;
		((float*)&minBounds)[2] = 1e12f;
		((float*)&minBounds)[3] = 1e12f;
		math::Vector4* dst = out;
		for (unsigned int i = count; i > 0; i--)
		{
			__m128 v0 = _mm_load_ps(&vertices->position.x);
			__m128 p3 = _mm_add_ps(_mm_load_ps(&vertices->offset.x), v0);
			const __m128* p = (const __m128*)&matrices[vertices->bones[0]];
			const __m128& m0 = *p++;
			const __m128& m1 = *p++;
			const __m128& m2 = *p++;
			const __m128& m3 = *p++;
			__m128 r0 = BlendRows4Inline(m0, m1, m2, m3, v0);
			__m128 r3 = BlendRows4Inline(m0, m1, m2, m3, p3);
			((float*)&r0)[3] = 1.0f;
			((float*)&r3)[3] = 0.0f;
			_mm_storeu_ps(&dst->x, r0);
			dst++;
			_mm_storeu_ps(&dst->x, _mm_sub_ps(r3, r0));
			dst++;
			maxBounds = _mm_max_ps(maxBounds, r0);
			minBounds = _mm_min_ps(minBounds, r0);
			vertices++;
		}
		_mm_empty();
		bounds.min.x = ((float*)&minBounds)[0];
		bounds.min.y = ((float*)&minBounds)[1];
		bounds.min.z = ((float*)&minBounds)[2];
		bounds.max.x = ((float*)&maxBounds)[0];
		bounds.max.y = ((float*)&maxBounds)[1];
		bounds.max.z = ((float*)&maxBounds)[2];
	}

	// Blends the four rows of four bone matrices, weighted by the four lanes of the weights (out = m0 * w.x +
	// m1 * w.y + m2 * w.z + m3 * w.w), for the vertex record whose bone indices sit at +0x40. Nothing calls it (the
	// four-bone paths carry the same code inline), so the name is a guess and the row pointers are the four rows of
	// the destination matrix. Each phase widens one lane of the weights and multiplies the four rows of one bone by it,
	// the first phase storing and the other three accumulating; the weights are read again in every phase (a store
	// through a row pointer may change them), and that part of the source is right. What does not come out is the
	// first phase and the bone pointers' increments.
	// FUNCTION: ENGINE 0x1071B310
	// NONMATCHING: 60.0 % (380 bytes against the engine's 382): the first bone's first three rows go through one variable (the engine keeps those rows in one register and multiplies into a copy of the splat), its fourth and the other bones' rows are read inside the products (those come out instruction for instruction except the third bone's pointer steps); the first bone's two registers are swapped and the third bone's weights load sits one instruction later. Shared row variables for the later bones, named old rows, the products' operand orders and a product variable change nothing or make it worse
#ifdef NONMATCHING
	void BlendBoneRows(const SkinVertex* vertex, const math::Matrix* matrices, const math::Vector4* weights,
		math::Vector4* row0, math::Vector4* row1, math::Vector4* row2, math::Vector4* row3)
	{
		const __m128* p0 = (const __m128*)&matrices[vertex->bones[0]];
		const __m128* p1 = (const __m128*)&matrices[vertex->bones[1]];
		const __m128* p2 = (const __m128*)&matrices[vertex->bones[2]];
		const __m128* p3 = (const __m128*)&matrices[vertex->bones[3]];
		__m128 a = *p0++;
		__m128 ws = _mm_load_ps(&weights->x);
		ws = _mm_shuffle_ps(ws, ws, _MM_SHUFFLE(0, 0, 0, 0));
		_mm_store_ps(&row0->x, _mm_mul_ps(ws, a));
		a = *p0++;
		_mm_store_ps(&row1->x, _mm_mul_ps(ws, a));
		a = *p0++;
		_mm_store_ps(&row2->x, _mm_mul_ps(ws, a));
		_mm_store_ps(&row3->x, _mm_mul_ps(ws, *p0++));
		__m128 xs = _mm_load_ps(&weights->x);
		xs = _mm_shuffle_ps(xs, xs, _MM_SHUFFLE(1, 1, 1, 1));
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(xs, *p1++), _mm_load_ps(&row0->x)));
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(xs, *p1++), _mm_load_ps(&row1->x)));
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(xs, *p1++), _mm_load_ps(&row2->x)));
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(xs, *p1++), _mm_load_ps(&row3->x)));
		__m128 ys = _mm_load_ps(&weights->x);
		ys = _mm_shuffle_ps(ys, ys, _MM_SHUFFLE(2, 2, 2, 2));
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(ys, *p2++), _mm_load_ps(&row0->x)));
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(ys, *p2++), _mm_load_ps(&row1->x)));
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(ys, *p2++), _mm_load_ps(&row2->x)));
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(ys, *p2++), _mm_load_ps(&row3->x)));
		__m128 zs = _mm_load_ps(&weights->x);
		zs = _mm_shuffle_ps(zs, zs, _MM_SHUFFLE(3, 3, 3, 3));
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(zs, *p3++), _mm_load_ps(&row0->x)));
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(zs, *p3++), _mm_load_ps(&row1->x)));
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(zs, *p3++), _mm_load_ps(&row2->x)));
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(zs, *p3++), _mm_load_ps(&row3->x)));
	}
#endif

	// The same for the wider vertex record (its bone indices sit at +0x50)
	// FUNCTION: ENGINE 0x1071B490
	// NONMATCHING: the same shape as 0x1071B310
#ifdef NONMATCHING
	void BlendBoneRowsWide(const SkinVertex2* vertex, const math::Matrix* matrices, const math::Vector4* weights,
		math::Vector4* row0, math::Vector4* row1, math::Vector4* row2, math::Vector4* row3)
	{
		const __m128* p0 = (const __m128*)&matrices[vertex->bones[0]];
		const __m128* p1 = (const __m128*)&matrices[vertex->bones[1]];
		const __m128* p2 = (const __m128*)&matrices[vertex->bones[2]];
		const __m128* p3 = (const __m128*)&matrices[vertex->bones[3]];
		__m128 a = *p0++;
		__m128 ws = _mm_load_ps(&weights->x);
		ws = _mm_shuffle_ps(ws, ws, _MM_SHUFFLE(0, 0, 0, 0));
		_mm_store_ps(&row0->x, _mm_mul_ps(ws, a));
		a = *p0++;
		_mm_store_ps(&row1->x, _mm_mul_ps(ws, a));
		a = *p0++;
		_mm_store_ps(&row2->x, _mm_mul_ps(ws, a));
		_mm_store_ps(&row3->x, _mm_mul_ps(ws, *p0++));
		__m128 xs = _mm_load_ps(&weights->x);
		xs = _mm_shuffle_ps(xs, xs, _MM_SHUFFLE(1, 1, 1, 1));
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(xs, *p1++), _mm_load_ps(&row0->x)));
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(xs, *p1++), _mm_load_ps(&row1->x)));
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(xs, *p1++), _mm_load_ps(&row2->x)));
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(xs, *p1++), _mm_load_ps(&row3->x)));
		__m128 ys = _mm_load_ps(&weights->x);
		ys = _mm_shuffle_ps(ys, ys, _MM_SHUFFLE(2, 2, 2, 2));
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(ys, *p2++), _mm_load_ps(&row0->x)));
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(ys, *p2++), _mm_load_ps(&row1->x)));
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(ys, *p2++), _mm_load_ps(&row2->x)));
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(ys, *p2++), _mm_load_ps(&row3->x)));
		__m128 zs = _mm_load_ps(&weights->x);
		zs = _mm_shuffle_ps(zs, zs, _MM_SHUFFLE(3, 3, 3, 3));
		_mm_store_ps(&row0->x, _mm_add_ps(_mm_mul_ps(zs, *p3++), _mm_load_ps(&row0->x)));
		_mm_store_ps(&row1->x, _mm_add_ps(_mm_mul_ps(zs, *p3++), _mm_load_ps(&row1->x)));
		_mm_store_ps(&row2->x, _mm_add_ps(_mm_mul_ps(zs, *p3++), _mm_load_ps(&row2->x)));
		_mm_store_ps(&row3->x, _mm_add_ps(_mm_mul_ps(zs, *p3++), _mm_load_ps(&row3->x)));
	}
#endif

	// FUNCTION: ENGINE 0x1071B070
	bool SkinState::GetUnknown298()
	{
		return unknown298;
	}

	// FUNCTION: ENGINE 0x1071B0B0
	void SkinState::Unknown5()
	{
		if (controller1 != 0)
		{
			controller1->Reset();
		}
		if (controller2 != 0)
		{
			controller2->Reset();
		}
	}

	// FUNCTION: ENGINE 0x1071B0F0
	bool SkinState::Unknown6()
	{
		if (controller1 != 0 && !controller1->Unknown20())
		{
			return false;
		}
		if (controller2 != 0 && !controller2->Unknown20())
		{
			return false;
		}
		return true;
	}

	// The component-wise copies below are what the engine's fld/fstp pairs are: an implicit Vector::operator= would
	// copy the three floats with integer moves instead
	// FUNCTION: ENGINE 0x1071B130
	void SkinState::GetBoundingBox(math::AABB* box)
	{
		math::Vector* outMax = &box->max;
		math::Vector* outMin = &box->min;
		outMax->x = bounds.max.x;
		outMax->y = bounds.max.y;
		outMax->z = bounds.max.z;
		outMin->x = bounds.min.x;
		outMin->y = bounds.min.y;
		outMin->z = bounds.min.z;
	}

	// FUNCTION: ENGINE 0x1071B170
	void SkinState::SetBoundingBox(const math::AABB& box)
	{
		bounds.max.x = box.max.x;
		bounds.max.y = box.max.y;
		bounds.max.z = box.max.z;
		bounds.min.x = box.min.x;
		bounds.min.y = box.min.y;
		bounds.min.z = box.min.z;
	}

	// FUNCTION: ENGINE 0x1071B1B0
	void* SkinState::GetUnknown70()
	{
		return pose;
	}

	// FUNCTION: ENGINE 0x1071B1C0
	Pose* SkinState::GetPose()
	{
		return mPoses[mPoseIndex];
	}

	// FUNCTION: ENGINE 0x1071B1D0
	Pose* SkinState::GetBlendPose()
	{
		return mPoses[mBlendIndex + 1];
	}

	// FUNCTION: ENGINE 0x1071B1E0
	Pose* SkinState::GetPose(int index)
	{
		return mPoses[index + 1];
	}

	// FUNCTION: ENGINE 0x1071B200
	VertexOffsetList* SkinState::GetExpression()
	{
		return expression;
	}

	// FUNCTION: ENGINE 0x1071B210
	VertexAnimKeyFrameList* SkinState::GetExpressionState()
	{
		return expressionState;
	}

	// FUNCTION: ENGINE 0x1071B220
	FrameController* SkinState::GetController1()
	{
		return controller1;
	}

	// FUNCTION: ENGINE 0x1071B230
	FrameController* SkinState::GetController2()
	{
		return controller2;
	}

	// FUNCTION: ENGINE 0x1071B240
	void SkinState::Unknown8(void* source)
	{
		if (source == 0)
		{
			source = unknownC;
		}
		if (controller1 != 0)
		{
			controller1->SetBindingSource(source);
		}
	}

	// FUNCTION: ENGINE 0x1071EAE0
	void SkinState::SubmitTask()
	{
		job.Submit(0);
	}

	// FUNCTION: ENGINE 0x1071EF00
	void Skin::GetBoundingBox(math::AABB* box)
	{
		math::Vector* outMax = &box->max;
		math::Vector* outMin = &box->min;
		outMax->x = bounds.max.x;
		outMax->y = bounds.max.y;
		outMax->z = bounds.max.z;
		outMin->x = bounds.min.x;
		outMin->y = bounds.min.y;
		outMin->z = bounds.min.z;
	}

	// FUNCTION: ENGINE 0x1071EF40
	void Skin::SetBoundingBox(const math::AABB& box)
	{
		bounds.max.x = box.max.x;
		bounds.max.y = box.max.y;
		bounds.max.z = box.max.z;
		bounds.min.x = box.min.x;
		bounds.min.y = box.min.y;
		bounds.min.z = box.min.z;
	}

	// FUNCTION: ENGINE 0x1071EF80
	void Skin::SetCentre(const math::Vector4& value)
	{
		centre.x = value.x;
		centre.y = value.y;
		centre.z = value.z;
		centre.w = value.w;
	}

	// FUNCTION: ENGINE 0x1071EFB0
	unsigned int Skin::GetUnknown1C()
	{
		return unknown1C;
	}

	// FUNCTION: ENGINE 0x1071EE50
	bool Skin::FillBatch(void* batch, PrimitiveState* state, bool* unknown)
	{
		PrimBatch* data = (PrimBatch*)batch;
		data->unknown70 = unknown1C;
		data->unknown74 = 0;
		data->unknown78 = 0;
		data->unknown7C = 0;
		data->unknown28 = 0;
		data->unknown80 = 0;
		stream->PrepareBatch(data);
		SkinState* skinState = (SkinState*)state;
		PrimGroupList* group = ((PrimGroupList*)skinState->GetPose())->AddGroup(data, 0);
		if (skinState->GetBlendPose() != 0)
		{
			data->unknown84 = true;
			group = ((PrimGroupList*)skinState->GetBlendPose())->AddGroup(data, group);
		}
		else
		{
			data->unknown84 = false;
		}
		if (buffer != 0)
		{
			((PrimGroupList*)buffer)->AddGroup(data, group);
		}
		*unknown = true;
		return true;
	}

	// The skinning path and the plain one each build their own descriptor (the engine's compiler merges the common
	// tail: the constructor call and the draw)
	// FUNCTION: ENGINE 0x1071ED50
	void Skin::Draw(const core::Name<core::CaseInsensitiveKey32>* shader, PrimitiveState* state,
		const math::Matrix* world, const PrimStreamParameters* parameters, PartBinding* binding)
	{
		SkinState* skinState = (SkinState*)state;
		skinState->Unknown9();
		PrimGroupList* groups[3] = {0, 0, 0};
		int count = 1;
		void* source = binding;
		if (source == 0)
		{
			source = skinState->GetBindingSource();
		}
		Pose* pose = skinState->GetPose();
		groups[0] = (PrimGroupList*)pose;
		if (skinState->GetBlendPose() != 0)
		{
			((PoseSkinView*)pose)->unknown138 = -1;
			groups[1] = (PrimGroupList*)buffer;
			groups[2] = (PrimGroupList*)skinState->GetBlendPose();
			PrimDrawDesc desc(((PrimBufferOwner*)source)->format, world, 3, (void**)groups, stream, unknown1C, 0, 0, 0);
			pddi->DrawPrimitive(shader, &desc, parameters);
		}
		else
		{
			if (buffer != 0)
			{
				groups[1] = (PrimGroupList*)buffer;
				count = 2;
			}
			PrimDrawDesc desc(((PrimBufferOwner*)source)->format, world, count, (void**)groups, stream, unknown1C, 0, 0, 0);
			pddi->DrawPrimitive(shader, &desc, parameters);
		}
	}

	// 0x1127F180, 0x1127F1B8, 0x1127F1DC, 0x1127F16C, 0x1127F0B4, 0x1127F340: the names of the vertex streams of a skin
	// (name guesses); the first three and the next two take 12, 12 and 16 and 12 and 4 bytes of a vertex, the last
	// marks the wide vertex and takes 16
	extern core::Name<core::CaseInsensitiveKey32> gName1127F180;
	extern core::Name<core::CaseInsensitiveKey32> gName1127F1B8;
	extern core::Name<core::CaseInsensitiveKey32> gName1127F1DC;
	extern core::Name<core::CaseInsensitiveKey32> gName1127F16C;
	extern core::Name<core::CaseInsensitiveKey32> gName1127F0B4;
	extern core::Name<core::CaseInsensitiveKey32> gName1127F340;

	// FUNCTION: ENGINE 0x1071FF00
	// NONMATCHING: 89.8 %; the engine fetches the allocator's vtable slot before it works out the size of the block and
	// multiplies the second factor first, the compiler's register choices differ from there on
#ifdef NONMATCHING
	Skin::Skin(const ShaderParameters* shaderParameters, const ShaderParameters* vertexDescription,
		const ShaderParameters* stateStreams, const IndexBufferDescription* indices, int kind) : Primitive(4),
		unknown1C(kind)
	{
		centre.x = 0.0f;
		centre.y = 0.0f;
		centre.z = 0.0f;
		unknown294 = -1;
		unknown298 = false;
		parameters = *shaderParameters;
		bool wide = false;
		unsigned int size;
		if (parameters.unknown110)
		{
			size = parameters.unknown114;
			unknown13C = parameters.parameters[0].unknown9;
			wide = ((unsigned int)parameters.unknownC >> 29 & 1) != 0;
		}
		else
		{
			unknown13C = 0;
			for (int i = 0; i < parameters.unknown4; i++)
			{
				parameters.parameters[i].value = unknown13C;
				if (parameters.parameters[i].name == gName1127F180)
				{
					unknown13C += 0xC;
				}
				else if (parameters.parameters[i].name == gName1127F1B8)
				{
					unknown13C += 0xC;
				}
				else if (parameters.parameters[i].name == gName1127F1DC)
				{
					unknown13C += 0x10;
				}
				else if (parameters.parameters[i].name == gName1127F16C)
				{
					unknown13C += 0xC;
				}
				else if (parameters.parameters[i].name == gName1127F0B4)
				{
					unknown13C += 4;
				}
				else if (parameters.parameters[i].name == gName1127F340)
				{
					wide = true;
					unknown13C += 0x10;
				}
			}
			for (int i = 0; i < parameters.unknown4; i++)
			{
				parameters.parameters[i].unknown9 = unknown13C;
			}
			size = unknown13C * parameters.unknown0;
		}
		core::IMemoryAllocator* allocator = core::GetHeapAllocator(core::GetCurrentHeap());
		unsigned int bytes;
		if (wide)
		{
			bytes = parameters.unknown0 * 0x60;
		}
		else
		{
			bytes = parameters.unknown0 * 0x50;
		}
		unknown140 = allocator->AllocAligned(bytes, 0x10);
		unknown138 = core::HeapAllocAligned(1, size, 0x10);
		buffer = 0;
		if (vertexDescription->unknown4 != 0)
		{
			dxVertexBuffer* vertexBuffer = gPddiDx->NewVertexBuffer((const VertexBufferDescription*)vertexDescription);
			buffer = (PrimBuffer*)vertexBuffer;
			vertexBuffer->AddRef();
		}
		if (stateStreams != 0)
		{
			stateParameters = *stateStreams;
			int offset = 0;
			for (unsigned int i = 0; i < (unsigned int)stateParameters.unknown4; i++)
			{
				stateParameters.parameters[i].value = offset;
				offset += stateParameters.GetElementSize(i);
			}
			for (unsigned int i = 0; i < (unsigned int)stateParameters.unknown4; i++)
			{
				stateParameters.parameters[i].unknown9 = offset;
			}
			unknown268 = stateParameters.unknown0 * offset;
			unknown264 = new unsigned char[unknown268];
		}
		else
		{
			unknown264 = 0;
		}
		indexBuffer = 0;
		if ((unsigned int)indices->count > 0)
		{
			dxIndexBuffer* newIndexBuffer = gPddiDx->NewIndexBuffer(indices);
			indexBuffer = newIndexBuffer;
			newIndexBuffer->AddRef();
		}
		for (int i = 0; i < parameters.unknown4; i++)
		{
			if (gName1127F1B8 == parameters.parameters[i].name)
			{
				flagWord.SetBit(6, true);
			}
			else if (gName1127F1DC == parameters.parameters[i].name)
			{
				flagWord.SetBit(7, true);
			}
		}
	}

#endif

	// FUNCTION: ENGINE 0x1071F940
	Skin::~Skin()
	{
		core::FreeAligned(unknown140);
		operator delete(unknown264);
		unknown264 = 0;
		if (buffer != 0)
		{
			core::SafeRelease((dxVertexBuffer*&)buffer);
		}
		if (indexBuffer != 0)
		{
			Unknown107076C0(&indexBuffer);
		}
	}

	// FUNCTION: ENGINE 0x1071EFE0
	void Skin::UnlockBuffer()
	{
		if (buffer != 0)
		{
			buffer->Unlock();
		}
	}

	// FUNCTION: ENGINE 0x1071EFD0
	void Skin::LockIndices(dxIndexBufferState* lock)
	{
		indexBuffer->Lock(lock);
	}

	// FUNCTION: ENGINE 0x1071EFF0
	void Skin::UnlockIndices()
	{
		indexBuffer->Unlock();
	}

	// FUNCTION: ENGINE 0x1071F000
	void Skin::FillBufferDesc(ShaderParameters* parameters)
	{
		if (buffer != 0)
		{
			buffer->Unknown10625FA0(parameters);
		}
	}

	// Packs x and y, taken from [-1, 1], and z, taken from [0, 1], into ten bits each and the fourth lane of the
	// second argument into the top two; the rounding is to the nearest bit (name and parameters are guesses, the
	// callers are in other units)
	// FUNCTION: ENGINE 0x1071F060
	unsigned int PackNormal10(const float* x, const float* y, const float* z)
	{
		unsigned int ix = (unsigned int)((*x + 1.0f) * 512.0f + 0.5f);
		unsigned int iy = (unsigned int)((*y + 1.0f) * 512.0f + 0.5f);
		unsigned int iz = (unsigned int)(*z * 1024.0f + 0.5f);
		unsigned int iw = (unsigned int)y[3];
		if (ix > 0x3FF)
		{
			ix = 0x3FF;
		}
		if (iy > 0x3FF)
		{
			iy = 0x3FF;
		}
		if (iz > 0x3FF)
		{
			iz = 0x3FF;
		}
		return (((((iw << 10) + (iz & 0x3FF)) << 10) + (iy & 0x3FF)) << 10) + (ix & 0x3FF);
	}

	// The same for the second component of each of the three (the fourth is the same lane of the second)
	// FUNCTION: ENGINE 0x1071F180
	unsigned int PackNormal10Y(const float* x, const float* y, const float* z)
	{
		unsigned int ix = (unsigned int)((x[1] + 1.0f) * 512.0f + 0.5f);
		unsigned int iy = (unsigned int)((y[1] + 1.0f) * 512.0f + 0.5f);
		unsigned int iz = (unsigned int)(z[1] * 1024.0f + 0.5f);
		unsigned int iw = (unsigned int)y[3];
		if (ix > 0x3FF)
		{
			ix = 0x3FF;
		}
		if (iy > 0x3FF)
		{
			iy = 0x3FF;
		}
		if (iz > 0x3FF)
		{
			iz = 0x3FF;
		}
		return (((((iw << 10) + (iz & 0x3FF)) << 10) + (iy & 0x3FF)) << 10) + (ix & 0x3FF);
	}

	// And for the third
	// FUNCTION: ENGINE 0x1071F2A0
	unsigned int PackNormal10Z(const float* x, const float* y, const float* z)
	{
		unsigned int ix = (unsigned int)((x[2] + 1.0f) * 512.0f + 0.5f);
		unsigned int iy = (unsigned int)((y[2] + 1.0f) * 512.0f + 0.5f);
		unsigned int iz = (unsigned int)(z[2] * 1024.0f + 0.5f);
		unsigned int iw = (unsigned int)y[3];
		if (ix > 0x3FF)
		{
			ix = 0x3FF;
		}
		if (iy > 0x3FF)
		{
			iy = 0x3FF;
		}
		if (iz > 0x3FF)
		{
			iz = 0x3FF;
		}
		return (((((iw << 10) + (iz & 0x3FF)) << 10) + (iy & 0x3FF)) << 10) + (ix & 0x3FF);
	}

	// FUNCTION: ENGINE 0x107202B0
	void Skin::GetParameters(ShaderParameters* parameters)
	{
		*parameters = this->parameters;
	}

	// FUNCTION: ENGINE 0x1071F020
	void Skin::GetDrawData(void** data, int* size)
	{
		if (unknown138 != 0)
		{
			*data = unknown138;
			*size = unknown13C;
		}
		else
		{
			*data = unknown140;
			*size = 0x50;
		}
	}

	// The centre is a Vector4 but the caller's pointer (the vtable takes a Vector) is followed by a fourth float in
	// the engine too: it copies all four components
	// FUNCTION: ENGINE 0x1071F9D0 (slot 6 of the vtable)
	void Skin::GetCentre(math::Vector* centre)
	{
		centre[0].x = this->centre.x;
		centre[0].y = this->centre.y;
		centre[0].z = this->centre.z;
		centre[1].x = this->centre.w;
	}

	// Submits every queued skinning job (once, the queue is a lock-free stack)
	// FUNCTION: ENGINE 0x1071F780
	void SubmitPendingSkins()
	{
		SkinJobEntry* entry = (SkinJobEntry*)PopListHead(&gPendingSkins);
		while (entry != 0)
		{
			entry->state->SubmitTask();
			entry = (SkinJobEntry*)PopListHead(&gPendingSkins);
		}
	}

	// Waits for the running skinning jobs to finish
	// FUNCTION: ENGINE 0x1071F7F0
	void WaitForSkinJobs()
	{
		while ((int)_InterlockedAnd((long volatile*)&gSkinJobCount, -1) > 0)
		{
			core::ThreadSleep(0);
		}
	}

	// FUNCTION: ENGINE 0x1071F860
	void SkinState::SetController1(FrameController* value)
	{
		core::RefAssign(controller1, (ShaderAnimationController*)value);
	}

	// FUNCTION: ENGINE 0x1071F840
	void SkinState::SetExpressionState(VertexAnimKeyFrameList* list)
	{
		core::RefAssign(expressionState, list);
	}

	// FUNCTION: ENGINE 0x1071F880
	void SkinState::SetController2(FrameController* value)
	{
		core::RefAssign(controller2, value);
	}

	// FUNCTION: ENGINE 0x1071F9B0 (slot 9 of the vtable)
	int Skin::GetUnknown9()
	{
		return unknown294;
	}

	// FUNCTION: ENGINE 0x1071F9C0 (slot 10 of the vtable)
	void Skin::SetUnknown10(int value)
	{
		unknown294 = value;
	}

	// Points a stream of the destination at its first vertex (the start, the current position and the end). The
	// engine's stores go through the stream's address: the loads of the next stream stay behind them.
	__forceinline void BeginStream(SkinStream* stream, int base, int count)
	{
		int start = stream->offset + base;
		stream->end = stream->stride * count + start;
		stream->start = start;
		stream->current = start;
	}

	// FUNCTION: ENGINE 0x10720CF0
	// EQUIVALENT: the engine's instructions in its registers and frame, 99.1 %; the load of the format word in the
	// queueing branch comes after the store of hasTangents (the engine: before it; a local for the format or the
	// flag, a restrict pointer for the record and the other spellings of the bit change the registers instead). The
	// first two streams are set up through their address (BeginStream), which keeps the loads of the next stream
	// behind the stores as in the engine; the third through a local pointer, which puts its end store ahead of the
	// flags' loads. Measured on small units: this compiler never schedules the load of an address-taken local above a
	// store through a pointer it loaded from memory, whatever the callee that took the address (in the unit or not,
	// noalias, by reference) or the record's declaration (restrict member or local, volatile); a local for the format
	// between the two flag stores puts the load first but rotates the registers (73 %), and a barrier after any
	// statement or any order of the queueing stores leaves 99.1 %.
	void SkinState::Unknown10720CF0()
	{
		if (unknown2AE)
		{
			return;
		}
		Unknown9();
		mPoseIndex++;
		if (mPoseIndex > 0)
		{
			mPoseIndex = 0;
		}
		Skin* skin = (Skin*)GetPrimitive();
		ShaderParameters bufferParameters;
		((PrimBuffer*)mPoses[mPoseIndex])->Unknown10625FA0(&bufferParameters);
		dxVertexDeclaration destLock;
		destLock.unknown110 = 0;
		((PrimBuffer*)mPoses[mPoseIndex])->Lock(&destLock, 0);
		if (destLock.unknown108 == 0)
		{
			((PrimBuffer*)mPoses[mPoseIndex])->Unlock();
			return;
		}
		_InterlockedIncrement((long volatile*)&gSkinJobCount);
		int count = destLock.unknown0;
		OLD_ASSERT_AT(SKIN_FILE, 0x87B, ((destLock.elements[0].unknown9 & 0x0F) == 0),
			"(((unsigned)destLock.componentDesc[0].stride) & 0x0F) == 0", "Bad Skin dest stride");
		void* sourceData;
		int sourceCount;
		skin->GetDrawData(&sourceData, &sourceCount);
		OLD_ASSERT_AT(SKIN_FILE, 0x880, (((unsigned)sourceData & 0x0F) == 0), "(((unsigned)sourceData) & 0x0F) == 0",
			"Bad Skin src ptr");
		ShaderParameters skinParameters;
		skin->GetParameters(&skinParameters);
		BeginStream(&streams[0], destLock.unknown108, destLock.unknown0);
		BeginStream(&streams[1], destLock.unknown108, destLock.unknown0);
		SkinStream* s2 = &streams[2];
		int start2 = s2->offset + destLock.unknown108;
		s2->start = start2;
		s2->current = start2;
		s2->end = s2->stride * destLock.unknown0 + start2;
		bool hasNormals = streams[1].enabled;
		bool hasTangents = streams[2].enabled;
		if (gSkinAsync)
		{
			jobPending = true;
			unknown10 = 2;
			pose->Lock();
			core::EventReset(&unknown14, 1);
			jobData->source = sourceData;
			jobData->destination = destLock.unknown108;
			jobData->count = count;
			if (expression != 0)
			{
				jobData->positionOffsets = (const float*)expression->positionOffsets;
				jobData->normalOffsets = (const float*)expression->normalOffsets;
				jobData->tangentOffsets = (const float*)expression->tangentOffsets;
			}
			jobData->hasNormals = streams[1].enabled;
			jobData->hasTangents = streams[2].enabled;
			jobData->wide = ((unsigned int)skinParameters.unknownC >> 29) & 1;
			PushListHead(&gPendingSkins, (void**)&entry);
			gSkinQueuedCount++;
			return;
		}
		math::Vector4* out = (math::Vector4*)destLock.unknown108;
		const SkinVertex* vertices = (const SkinVertex*)sourceData;
		const SkinVertex2* wideVertices = (const SkinVertex2*)sourceData;
		if (hasNormals)
		{
			if (hasTangents)
			{
				if (expression != 0)
				{
					if (skin->unknown298)
					{
						Unknown1071CA40(out, vertices, destLock.unknown0);
					}
					else
					{
						Unknown1071C530(out, vertices, destLock.unknown0);
					}
				}
				else if (skinParameters.unknownC & 0x20000000)
				{
					if (skin->unknown298)
					{
						Unknown1071DD60(out, wideVertices, destLock.unknown0);
					}
					else
					{
						Unknown1071D960(out, wideVertices, destLock.unknown0);
					}
				}
				else if (skin->unknown298)
				{
					Unknown1071B9A0(out, vertices, destLock.unknown0);
				}
				else
				{
					Unknown1071B610(out, vertices, destLock.unknown0);
				}
			}
			else
			{
				if (expression != 0)
				{
					if (skin->unknown298)
					{
						Unknown1071D1B0(out, vertices, destLock.unknown0);
					}
					else
					{
						Unknown1071CDC0(out, vertices, destLock.unknown0);
					}
				}
				else if (skinParameters.unknownC & 0x20000000)
				{
					if (skin->unknown298)
					{
						Unknown1071E390(out, wideVertices, destLock.unknown0);
					}
					else
					{
						Unknown1071DFF0(out, wideVertices, destLock.unknown0);
					}
				}
				else if (skin->unknown298)
				{
					Unknown1071BEE0(out, vertices, destLock.unknown0);
				}
				else
				{
					Unknown1071BBD0(out, vertices, destLock.unknown0);
				}
			}
		}
		else
		{
			if (expression != 0)
			{
				if (skin->unknown298)
				{
					Unknown1071D770(out, vertices, destLock.unknown0);
				}
				else
				{
					Unknown1071D440(out, vertices, destLock.unknown0);
				}
			}
			else if (skinParameters.unknownC & 0x20000000)
			{
				if (skin->unknown298)
				{
					Unknown1071E8F0(out, wideVertices, destLock.unknown0);
				}
				else
				{
					Unknown1071E5D0(out, wideVertices, destLock.unknown0);
				}
			}
			else if (skin->unknown298)
			{
				Unknown1071C390(out, vertices, destLock.unknown0);
			}
			else
			{
				Unknown1071C0C0(out, vertices, destLock.unknown0);
			}
		}
		((PrimBuffer*)mPoses[mPoseIndex])->Unlock();
		_InterlockedDecrement((long volatile*)&gSkinJobCount);
	}

	// FUNCTION: ENGINE 0x10721160
	void SkinState::Update(float dt)
	{
		int frame = pddi->GetFrameCount(0);
		if (frame != (int)_InterlockedExchange((long volatile*)&mFrame, frame))
		{
			mBlendIndex = 0;
			if (controller1 != 0)
			{
				controller1->Advance(dt, true);
			}
			if (controller2 != 0)
			{
				controller2->Advance(dt, true);
			}
			Unknown10720CF0();
		}
	}

	// FUNCTION: ENGINE 0x107211D0
	bool SkinState::GetUnknown2AC()
	{
		return unknown2AC;
	}


	// FUNCTION: ENGINE 0x1071F8A0
	void SkinState::FinishTask(int result)
	{
		pose->Unlock();
		gSkinFinishedCount++;
		unknown10 = 0;
		if (jobPending)
		{
			((PrimBuffer*)mPoses[mPoseIndex])->Unlock();
			_InterlockedDecrement((long volatile*)&gSkinJobCount);
			jobPending = false;
		}
		core::EventSignal(&unknown14, 1);
	}

	// FUNCTION: ENGINE 0x1071FCC0
	void SkinState::AsyncTaskAdaptor::OnResult(int result)
	{
		mState->FinishTask(result);
	}

	// The pose is released through the core region's own helper
	void ReleaseCoreRef(core::IRefCount*& pointer);

	// FUNCTION: ENGINE 0x1071FE10
	SkinState::~SkinState()
	{
		SkinState::Unknown9();
		ReleaseCoreRef((core::IRefCount*&)pose);
		core::SafeRelease((dxVertexBuffer*&)mPoses[0]);
		core::SafeRelease((dxVertexBuffer*&)mPoses[1]);
		core::SafeRelease(expression);
		core::SafeRelease(controller1);
		core::SafeRelease((ExpressionAnimationController*&)controller2);
		core::SafeRelease(expressionState);
		core::FreeAligned(jobData);
		jobData = 0;
	}

	// FUNCTION: ENGINE 0x1071F900
	void SkinState::Unknown9()
	{
		PrimitiveState::Unknown9();
		if (jobPending)
		{
			((PrimBuffer*)mPoses[mPoseIndex])->Unlock();
			_InterlockedDecrement((long volatile*)&gSkinJobCount);
			jobPending = false;
		}
	}

	// FUNCTION: ENGINE 0x1071FA00
	void Skin::LockBuffer(dxVertexDeclaration* lock)
	{
		if (buffer != 0)
		{
			buffer->Lock(lock, 0);
		}
		else
		{
			dxVertexDeclaration empty;
			*lock = empty;
		}
	}

	// FUNCTION: ENGINE 0x1071FA50
	void Skin::DescribeUnknown264(dxVertexDeclaration* lock)
	{
		lock->unknown108 = (int)unknown264;
		lock->unknown0 = stateParameters.unknown0;
		lock->unknown4 = stateParameters.unknown4;
		for (int i = 0; i < stateParameters.unknown4; i++)
		{
			lock->elements[i] = stateParameters.parameters[i];
		}
	}

	// FUNCTION: ENGINE 0x1071FAF0
	void Skin::DescribeSource(dxVertexDeclaration* lock)
	{
		unsigned int i = 0;
		if (unknown138 != 0)
		{
			lock->unknown0 = parameters.unknown0;
			lock->unknown4 = parameters.unknown4;
			lock->unknown108 = (int)unknown138;
			lock->unknown110 = 0;
			for (; i < (unsigned int)parameters.unknown4; i++)
			{
				lock->elements[i] = parameters.parameters[i];
			}
		}
		else
		{
			lock->unknown108 = 0;
			lock->unknown0 = 0;
			lock->unknown4 = 0;
		}
	}

	// The shader's flags are mirrored into the primitive's, two of them inverted
#pragma auto_inline(off)
	// FUNCTION: ENGINE 0x10720220
	void Skin::SetFlagsFromShader()
	{
		if (unknown18 != 0)
		{
			flagWord.SetBit(3, ((Shader*)unknown18)->flags.Test(2));
			flagWord.SetBit(1, ((Shader*)unknown18)->flags.Test(0));
			flagWord.SetBit(2, ((Shader*)unknown18)->flags.Test(1));
			flagWord.SetBit(4, !((Shader*)unknown18)->flags.Test(2));
			flagWord.SetBit(5, !((Shader*)unknown18)->flags.Test(2));
		}
	}
#pragma auto_inline(on)

	// FUNCTION: ENGINE 0x10721140
	void Skin::Unknown4(Shader* shader)
	{
		Primitive::Unknown4(shader);
		SetFlagsFromShader();
	}

	// FUNCTION: ENGINE 0x10720C60
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	PrimitiveState* SkinState::Unknown3()
	{
		SkinState* state = new SkinState(*this);
		return state;
	}
#endif

	// FUNCTION: ENGINE 0x10721210
	void Unknown10721210()
	{
	}

	// FUNCTION: ENGINE 0x10721290
	void Unknown10721290()
	{
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10720200

// Copies the unit emits of inline functions, template members and compiler-generated functions
// FUNCTION: ENGINE 0x107209E0
