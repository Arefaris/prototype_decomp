// pure3d::ParticleGenerator and the generators built on it (unit around 0x10740000 - 0x10748800; the file name is a
// guess). Names are guesses.
#include <math.h>

#include "code/core/heap.h"
#include "code/core/refptr.h"
#include "code/pure3d/effects/particlecontroller.h"
#include "code/math/quaternion.h"
#include "code/math/worldbounds.h"
#include "code/pure3d/primitive.h"

namespace engine
{
	namespace driving
	{
		extern const float gOne;
	}
}

namespace choreo
{
	extern const float gMinusOne;
}

namespace engine
{
	namespace driving
	{
		extern const float gZero;
	}
}

namespace engine
{
	namespace render
	{
		// 0x1127F290: the name "horizGridSpacing"
		extern core::Name<core::CaseInsensitiveKey32> gHorizGridSpacing;
	}
}

namespace pure3d
{
	// 0x1127F27C: the name "vertGridSpacing"
	extern core::Name<core::CaseInsensitiveKey32> gVertGridSpacing;
}

namespace pure3d
{
	// FUNCTION: ENGINE 0x10740460
	void ParticleGenerator::SetTransform(const math::Matrix& newTransform)
	{
		unknown50 = transform;
		transform = newTransform;
		unknown10 = newTransform;
	}

	// FUNCTION: ENGINE 0x107404B0
	void ParticleGenerator::Unknown107404B0(float value)
	{
		unknown280 = value;
	}

	// FUNCTION: ENGINE 0x10740450
	void ParticleGenerator::Unknown8()
	{
		attributes.ResetValues();
	}

	// FUNCTION: ENGINE 0x10740490
	void ParticleGenerator::SetUnknown254(float value)
	{
		unknown254 = value;
	}

	// FUNCTION: ENGINE 0x10740520
	void ParticleGenerator::SetUnknown260(float value)
	{
		unknown260 = value;
	}

	// FUNCTION: ENGINE 0x10740540
	void ParticleGenerator::SetUnknown264(float value)
	{
		unknown264 = value;
	}

	// FUNCTION: ENGINE 0x10740410
	void ParticleGenerator::Unknown10740410(float value)
	{
		if (!unknown291 && value > 0.00001f)
		{
			unknown294 = (float)ceil((double)value);
			unknown291 = true;
		}
	}

	// FUNCTION: ENGINE 0x10740730
	void ParticleGenerator::Unknown10740730()
	{
		unknown292 = true;
	}

	// FUNCTION: ENGINE 0x10740180
	void ParticlePointGenerator::SetUnknown420(float value)
	{
		unknown420 = value;
	}

	// FUNCTION: ENGINE 0x107401A0
	void ParticlePointGenerator::SetUnknown424(float value)
	{
		unknown424 = value;
	}

	// FUNCTION: ENGINE 0x107401C0
	void ParticlePointGenerator::SetUnknown428(float value)
	{
		unknown428 = value;
	}

	// FUNCTION: ENGINE 0x107401E0
	void ParticlePlaneGenerator::SetUnknown428(float value)
	{
		unknown428 = value;
	}

	// FUNCTION: ENGINE 0x10740200
	void ParticlePlaneGenerator::SetUnknown42C(float value)
	{
		unknown42C = value;
	}

	// FUNCTION: ENGINE 0x10740220
	void ParticlePlaneGenerator::SetUnknown430(float value)
	{
		unknown430 = value;
	}

	// FUNCTION: ENGINE 0x10740240
	void ParticlePlaneGenerator::SetUnknown434(float value)
	{
		unknown434 = value;
	}

	// FUNCTION: ENGINE 0x10740260
	void ParticlePlaneGenerator::SetUnknown438(float value)
	{
		unknown438 = value;
	}

	// FUNCTION: ENGINE 0x10740280
	void ParticlePlaneGenerator::SetUnknown43C(float value)
	{
		unknown43C = value;
	}

	// FUNCTION: ENGINE 0x107402A0
	void ParticlePlaneGenerator::SetUnknown440(float value)
	{
		unknown440 = value;
	}

	// FUNCTION: ENGINE 0x107402C0
	void ParticleSphereGenerator::SetUnknown41C(float value)
	{
		unknown41C = value;
	}

	// FUNCTION: ENGINE 0x107402E0
	void ParticleSphereGenerator::SetUnknown420(float value)
	{
		unknown420 = value;
	}

	// FUNCTION: ENGINE 0x10740300
	void ParticleGridGenerator::SetUnknown438(float value)
	{
		unknown438 = value;
	}

	// FUNCTION: ENGINE 0x10740320
	void ParticleGridGenerator::SetUnknown43C(float value)
	{
		unknown43C = value;
	}

	// FUNCTION: ENGINE 0x10740340
	void ParticleGridGenerator::SetUnknown440(float value)
	{
		unknown440 = value;
	}

	// FUNCTION: ENGINE 0x10740360
	void ParticleGridGenerator::SetUnknown444(float value)
	{
		unknown444 = value;
	}

	// FUNCTION: ENGINE 0x10740380
	void ParticleGridGenerator::SetUnknown448(float value)
	{
		unknown448 = value;
	}

	// FUNCTION: ENGINE 0x107403A0
	void ParticleGridGenerator::SetUnknown430(float value)
	{
		unknown430 = value;
	}

	// FUNCTION: ENGINE 0x107403C0
	void ParticleGridGenerator::SetUnknown434(float value)
	{
		unknown434 = value;
	}

	// FUNCTION: ENGINE 0x107403E0
	void ParticleMeshGenerator::SetUnknown410(const math::Vector& value)
	{
		unknown410 = value.x;
		unknown414 = value.y;
		unknown418 = value.z;
	}

	// FUNCTION: ENGINE 0x10740940
	int ParticleMeshGenerator::GetUnknown424()
	{
		return unknown424;
	}

	// FUNCTION: ENGINE 0x10740950
	void ParticleMeshGenerator::SetUnknown424(int value)
	{
		unknown424 = value;
	}

	// FUNCTION: ENGINE 0x10740500
	void* ParticleGenerator::operator new(unsigned int size)
	{
		return AllocateParticle(size);
	}

	// FUNCTION: ENGINE 0x10740510
	void ParticleGenerator::operator delete(void* pointer)
	{
		FreeParticle(pointer);
	}

	// FUNCTION: ENGINE 0x107462C0
	ParticleIndexList::ParticleIndexList()
	{
		ParticleIndexStorage room;
		storage = room;
		begin = 0;
		end = 0;
		capacity = 0;
	}

	// FUNCTION: ENGINE 0x107462F0
	ParticleIndexList::~ParticleIndexList()
	{
		end = begin;
		if (begin != 0 && begin != storage.words)
		{
			core::FreeAligned(begin);
		}
	}

	// FUNCTION: ENGINE 0x10742610
	bool ParticleIndexList::Reserve(int count)
	{
		if (count != 0)
		{
			int size = count * 4;
			unsigned int* room;
			if (size <= 0x110)
			{
				room = storage.words;
			}
			else
			{
				room = (unsigned int*)core::HeapAllocAligned(core::GetCurrentHeap(), size, 0x10);
			}
			begin = room;
			if (room != 0)
			{
				capacity = room + count;
				end = room;
				return true;
			}
		}
		else
		{
			begin = 0;
		}
		end = 0;
		capacity = 0;
		return false;
	}

	// FUNCTION: ENGINE 0x107476F0
	// NONMATCHING: the engine does not store the vftable before the three frees (47 bytes against 65 in ours, 43 %)
#ifdef NONMATCHING
	ParticleMeshGenerator::MeshData::~MeshData()
	{
		if (unknown20 != 0)
		{
			delete[] unknown20;
		}
		if (unknown14 != 0)
		{
			delete[] unknown14;
		}
		if (unknown8 != 0)
		{
			delete[] unknown8;
		}
	}
#endif

	// FUNCTION: ENGINE 0x107477F0
	// NONMATCHING: the engine pushes the arguments of the reference assignment between the stores of the new data (83 %)
#ifdef NONMATCHING
	ParticleMeshGenerator::MeshData* ParticleMeshGenerator::GetMeshData()
	{
		if (meshData == 0)
		{
			core::RefAssign(meshData, new MeshData());
		}
		return meshData;
	}
#endif

	// FUNCTION: ENGINE 0x10742720
	void ParticleGenerator::Unknown10742720()
	{
		indices.Clear();
		for (int i = particleCount - 1; i >= 0; i--)
		{
			unsigned int index = i;
			indices.PushBack(index);
		}
		unknown10.Identity();
		transform.Identity();
		unknown50.Identity();
		unknown292 = false;
	}

	// FUNCTION: ENGINE 0x10740E50
	// NONMATCHING: the engine's frame is 0xD0 bytes and shares its vector slots, ours is 0xDC (25.2 %)
#ifdef NONMATCHING
	void ParticleGenerator::GetUnknown10740E50(math::Matrix* out)
	{
		math::Vector vector;
		out->Identity();
		if (unknown292)
		{
			if (unknown24C > engine::driving::gZero)
			{
				math::Quaternion from;
				from.FromMatrix(unknown50);
				math::Quaternion to;
				to.FromMatrix(transform);
				from.x = math::WORLD_MIN - from.x;
				from.y = math::WORLD_MIN - from.y;
				from.z = math::WORLD_MIN - from.z;
				math::Quaternion difference;
				math::Multiply(difference, to, from);
				math::Quaternion identity;
				identity.x = 0.0f;
				identity.y = 0.0f;
				identity.z = 0.0f;
				identity.w = engine::driving::gOne;
				math::Quaternion blended;
				blended.Slerp(identity, difference, unknown24C);
				blended.ToMatrix(*out);
				math::Matrix pivot;
				pivot.Identity();
				vector.x = transform.m[3][0];
				vector.y = transform.m[3][1];
				vector.z = transform.m[3][2];
				pivot.SetTranslation(vector);
				math::Matrix pivotCopy;
				pivotCopy = pivot;
				pivot.Invert();
				out->Multiply(pivot, *out);
				out->Multiply(*out, pivotCopy);
			}
			if (unknown250 > engine::driving::gZero)
			{
				vector.x = transform.m[3][0] - unknown50.m[3][0];
				vector.y = transform.m[3][1] - unknown50.m[3][1];
				vector.z = transform.m[3][2] - unknown50.m[3][2];
				math::Matrix move;
				move.Identity();
				move.m[3][0] = vector.x * unknown250;
				move.m[3][1] = vector.y * unknown250;
				move.m[3][2] = vector.z * unknown250;
				out->Multiply(*out, move);
			}
		}
	}
#endif

	// FUNCTION: ENGINE 0x10741080
	bool ParticleGenerator::Unknown10741080()
	{
		return indices.end != indices.capacity;
	}

	// FUNCTION: ENGINE 0x10741250
	void ParticleGenerator::SetParameter5(const core::Name<core::CaseInsensitiveKey32>& key, int type,
		const void* value)
	{
		if (key == gParticleKey1127F214)
		{
			unknown254 = *static_cast<const float*>(value);
		}
		else if (key == gParticleKey1127F208)
		{
			unknown268 = *static_cast<const float*>(value);
		}
		else if (key == gParticleKey1127F0B8)
		{
			ParticleWord4 range;
			attributes.GetRange3Part(0, 2, &range);
			*reinterpret_cast<float*>(&range.words[0]) = *static_cast<const float*>(value);
			attributes.SetPart<0x1074AE70>(0, 2, &range);
		}
		else if (key == gParticleKey1127F284)
		{
			ParticleWord4 range;
			attributes.GetRange3Part(0, 2, &range);
			*reinterpret_cast<float*>(&range.words[1]) = *static_cast<const float*>(value);
			attributes.SetPart<0x1074AE70>(0, 2, &range);
		}
		else if (key == gParticleKey1127F1CC)
		{
			ParticleWord4 range;
			attributes.GetRange3Part(0, 2, &range);
			*reinterpret_cast<float*>(&range.words[2]) = *static_cast<const float*>(value);
			attributes.SetPart<0x1074AE70>(0, 2, &range);
		}
		else if (key == gParticleKey1127F144)
		{
			ParticleWord4 range;
			attributes.GetRange3Part(0, 2, &range);
			*reinterpret_cast<float*>(&range.words[3]) = *static_cast<const float*>(value);
			attributes.SetPart<0x1074AE70>(0, 2, &range);
		}
		else if (key == gParticleKey1127F320)
		{
			ParticleSphereGenerator* sphere = dynamic_cast<ParticleSphereGenerator*>(this);
			if (sphere != 0)
			{
				sphere->unknown41C = *static_cast<const float*>(value);
			}
		}
		else if (key == gParticleKey1127F29C)
		{
			if (ParticleSphereGenerator* sphere = dynamic_cast<ParticleSphereGenerator*>(this))
			{
				sphere->unknown420 = *static_cast<const float*>(value);
			}
			else if (ParticlePointGenerator* point = dynamic_cast<ParticlePointGenerator*>(this))
			{
				point->unknown428 = *static_cast<const float*>(value);
			}
			else if (ParticlePlaneGenerator* plane = dynamic_cast<ParticlePlaneGenerator*>(this))
			{
				plane->unknown438 = *static_cast<const float*>(value);
			}
			else if (ParticleGridGenerator* grid = dynamic_cast<ParticleGridGenerator*>(this))
			{
				grid->unknown448 = *static_cast<const float*>(value);
			}
		}
		else if (key == gParticleKey1127F2D8)
		{
			if (ParticlePointGenerator* point = dynamic_cast<ParticlePointGenerator*>(this))
			{
				point->unknown420 = *static_cast<const float*>(value);
			}
			else if (ParticlePlaneGenerator* plane = dynamic_cast<ParticlePlaneGenerator*>(this))
			{
				plane->unknown430 = *static_cast<const float*>(value);
			}
			else if (ParticleGridGenerator* grid = dynamic_cast<ParticleGridGenerator*>(this))
			{
				grid->unknown440 = *static_cast<const float*>(value);
			}
		}
		else if (key == gParticleKey1127F210)
		{
			if (ParticlePointGenerator* point = dynamic_cast<ParticlePointGenerator*>(this))
			{
				point->unknown424 = *static_cast<const float*>(value);
			}
			else if (ParticlePlaneGenerator* plane = dynamic_cast<ParticlePlaneGenerator*>(this))
			{
				plane->unknown434 = *static_cast<const float*>(value);
			}
			else if (ParticleGridGenerator* grid = dynamic_cast<ParticleGridGenerator*>(this))
			{
				grid->unknown444 = *static_cast<const float*>(value);
			}
		}
		else if (key == gParticleKey1127F338)
		{
			if (ParticlePlaneGenerator* plane = dynamic_cast<ParticlePlaneGenerator*>(this))
			{
				plane->unknown428 = *static_cast<const float*>(value);
			}
			else if (ParticleGridGenerator* grid = dynamic_cast<ParticleGridGenerator*>(this))
			{
				grid->unknown438 = *static_cast<const float*>(value);
			}
		}
		else if (key == gParticleKey1127F158)
		{
			if (ParticlePlaneGenerator* plane = dynamic_cast<ParticlePlaneGenerator*>(this))
			{
				plane->unknown42C = *static_cast<const float*>(value);
			}
			else if (ParticleGridGenerator* grid = dynamic_cast<ParticleGridGenerator*>(this))
			{
				grid->unknown43C = *static_cast<const float*>(value);
			}
		}
		else
		{
			switch (type)
			{
			case 2:
			{
				unsigned int index = GetParticleManager()->FindParameter(key);
				attributes.SetPart<0x1074AD80>(index, 2, value);
				break;
			}
			}
		}
	}

	// FUNCTION: ENGINE 0x10741730
	void ParticleGenerator::SetParameter(const core::Name<core::CaseInsensitiveKey32>& key, int type, const void* value)
	{
		if (key == gParticleKey1127F204)
		{
			ParticleMeshGenerator* mesh = dynamic_cast<ParticleMeshGenerator*>(this);
			if (mesh != 0)
			{
				const float* components = static_cast<const float*>(value);
				mesh->unknown410 = components[0];
				mesh->unknown414 = components[1];
				mesh->unknown418 = components[2];
			}
		}
		else if (type == 0)
		{
			unsigned int index = GetParticleManager()->FindParameter(key);
			attributes.SetPart<0x1074AC00>(index, 2, value);
		}
	}

	// FUNCTION: ENGINE 0x10741850
	void ParticleGenerator::SetParameter2(const core::Name<core::CaseInsensitiveKey32>& key, int type,
		const void* value)
	{
		if (key == gParticleKey1127F208)
		{
			unknown270 = *static_cast<const float*>(value);
		}
		else if (key == gParticleKey1127F218)
		{
			attributes.SetPart<0x1074AD80>(0xE, 3, value);
		}
		else if (key == gParticleKey1127F144)
		{
			attributes.SetPart<0x1074AD80>(0xF, 3, value);
		}
		else
		{
			switch (type)
			{
			case 2:
			{
				unsigned int index = GetParticleManager()->FindParameter(key);
				attributes.SetPart<0x1074AD80>(index, 3, value);
				break;
			}
			}
		}
	}

	// FUNCTION: ENGINE 0x10741990
	void ParticleGenerator::SetParameter4(const core::Name<core::CaseInsensitiveKey32>& key, int type,
		const void* value)
	{
		if (key == gParticleKey1127F214)
		{
			unknown258 = *static_cast<const float*>(value);
		}
		else if (key == gParticleKey1127F2C8)
		{
			unknown25C = *static_cast<const float*>(value);
		}
		else if (key == gParticleKey1127F208)
		{
			unknown26C = *static_cast<const float*>(value);
		}
		else if (key == gParticleKey1127F0B8 || key == gParticleKey1127F284 || key == gParticleKey1127F1CC
			|| key == gParticleKey1127F144)
		{
			ParticleWord4 range;
			attributes.GetRange3Part(0, 4, &range);
			if (key == gParticleKey1127F0B8)
			{
				*reinterpret_cast<float*>(&range.words[0]) = *static_cast<const float*>(value);
			}
			else if (key == gParticleKey1127F284)
			{
				*reinterpret_cast<float*>(&range.words[1]) = *static_cast<const float*>(value);
			}
			else if (key == gParticleKey1127F1CC)
			{
				*reinterpret_cast<float*>(&range.words[2]) = *static_cast<const float*>(value);
			}
			else if (key == gParticleKey1127F144)
			{
				*reinterpret_cast<float*>(&range.words[3]) = *static_cast<const float*>(value);
			}
			attributes.SetPart<0x1074AE70>(0, 4, &range);
		}
		else if (key == engine::render::gHorizGridSpacing)
		{
			ParticleGridGenerator* grid = dynamic_cast<ParticleGridGenerator*>(this);
			if (grid != 0)
			{
				grid->unknown430 = *static_cast<const float*>(value);
			}
		}
		else if (key == gVertGridSpacing)
		{
			ParticleGridGenerator* grid = dynamic_cast<ParticleGridGenerator*>(this);
			if (grid != 0)
			{
				grid->unknown434 = *static_cast<const float*>(value);
			}
		}
		else if (key == gParticleKey1127F338)
		{
			ParticlePlaneGenerator* plane = dynamic_cast<ParticlePlaneGenerator*>(this);
			if (plane != 0)
			{
				plane->unknown43C = *static_cast<const float*>(value);
			}
		}
		else if (key == gParticleKey1127F158)
		{
			ParticlePlaneGenerator* plane = dynamic_cast<ParticlePlaneGenerator*>(this);
			if (plane != 0)
			{
				plane->unknown440 = *static_cast<const float*>(value);
			}
		}
		else
		{
			switch (type)
			{
			case 2:
			{
				unsigned int index = GetParticleManager()->FindParameter(key);
				attributes.SetPart<0x1074AD80>(index, 4, value);
				break;
			}
			}
		}
	}

	// FUNCTION: ENGINE 0x10741CE0
	void ParticleGenerator::SetParameter3(const core::Name<core::CaseInsensitiveKey32>& key, int type,
		const void* value)
	{
		if (key == gParticleKey1127F208)
		{
			unknown274 = *static_cast<const float*>(value);
		}
		else if (key == gParticleKey1127F218)
		{
		}
		else if (key == gParticleKey1127F144)
		{
			attributes.SetPart<0x1074AD80>(0xF, 4, value);
		}
		else
		{
			switch (type)
			{
			case 2:
			{
				unsigned int index = GetParticleManager()->FindParameter(key);
				attributes.SetPart<0x1074AD80>(index, 5, value);
				break;
			}
			}
		}
	}

	// FUNCTION: ENGINE 0x107407A0
	bool ParticlePointGenerator::Unknown3()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10740820
	bool ParticlePlaneGenerator::Unknown3()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10740870
	bool ParticleSphereGenerator::Unknown3()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10740920
	bool ParticleGridGenerator::Unknown3()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10740930
	bool ParticleMeshGenerator::Unknown3()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10746B40
	// NONMATCHING: the engine stores the vftable after the load of the constant one (87.2 %)
#ifdef NONMATCHING
	ParticlePointGenerator::ParticlePointGenerator(unsigned int dataArgument, int maxParticles) :
		ParticleGenerator(dataArgument, maxParticles)
	{
		hosp = 90.0f;
		vesp = 90.0f;
		rdva = 0.0f;
		float one = engine::driving::gOne;
		animation = 0;
		unknown420 = one;
		unknown424 = one;
		unknown428 = one;
	}
#endif

	// FUNCTION: ENGINE 0x10746BB0
	ParticlePointGenerator::ParticlePointGenerator(const ParticlePointGenerator& other) : ParticleGenerator(other)
	{
		animation = 0;
		hosp = other.hosp;
		vesp = other.vesp;
		rdva = other.rdva;
		unknown420 = other.unknown420;
		unknown424 = other.unknown424;
		unknown428 = other.unknown428;
		core::RefAssign(animation, other.animation);
	}

	// FUNCTION: ENGINE 0x10746C40
	ParticlePointGenerator::ParticlePointGenerator(const ParticlePointGenerator& other, int maxParticles) :
		ParticleGenerator(other, maxParticles)
	{
		animation = 0;
		hosp = other.hosp;
		vesp = other.vesp;
		rdva = other.rdva;
		unknown420 = other.unknown420;
		unknown424 = other.unknown424;
		unknown428 = other.unknown428;
		core::RefAssign(animation, other.animation);
	}

	// FUNCTION: ENGINE 0x10746CD0
	ParticlePointGenerator::~ParticlePointGenerator()
	{
		core::SafeRelease(animation);
	}

	// FUNCTION: ENGINE 0x10746CF0
	ParticleGenerator* ParticlePointGenerator::Unknown5()
	{
		return new ParticlePointGenerator(*this);
	}

	// FUNCTION: ENGINE 0x10746D20
	ParticleGenerator* ParticlePointGenerator::Unknown4(int maxParticles)
	{
		return new ParticlePointGenerator(*this, maxParticles);
	}

	// FUNCTION: ENGINE 0x10746D50
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (68.8 %)
#ifdef NONMATCHING
	ParticlePlaneGenerator::ParticlePlaneGenerator(unsigned int dataArgument, int maxParticles) :
		ParticleGenerator(dataArgument, maxParticles)
	{
		wdt = 5.0f;
		hgt = 5.0f;
		hosp = 90.0f;
		vesp = 45.0f;
		rdva = 0.0f;
		float one = engine::driving::gOne;
		animation = 0;
		unknown428 = one;
		unknown42C = one;
		unknown430 = one;
		unknown434 = one;
		unknown438 = one;
		unknown43C = choreo::gMinusOne;
		unknown440 = choreo::gMinusOne;
	}
#endif

	// FUNCTION: ENGINE 0x10746E10
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (76.9 %)
#ifdef NONMATCHING
	ParticlePlaneGenerator::ParticlePlaneGenerator(const ParticlePlaneGenerator& other) : ParticleGenerator(other)
	{
		float one = engine::driving::gOne;
		animation = 0;
		wdt = other.wdt;
		hgt = other.hgt;
		hosp = other.hosp;
		vesp = other.vesp;
		rdva = other.rdva;
		unknown428 = one;
		unknown42C = one;
		unknown430 = one;
		unknown434 = one;
		unknown438 = one;
		unknown43C = choreo::gMinusOne;
		unknown440 = choreo::gMinusOne;
		core::RefAssign(animation, other.animation);
	}
#endif

	// FUNCTION: ENGINE 0x10746ED0
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (56.1 %)
#ifdef NONMATCHING
	ParticlePlaneGenerator::ParticlePlaneGenerator(const ParticlePlaneGenerator& other, int maxParticles) :
		ParticleGenerator(other, maxParticles)
	{
		float one = engine::driving::gOne;
		float minusOne = choreo::gMinusOne;
		animation = 0;
		wdt = other.wdt;
		hgt = other.hgt;
		hosp = other.hosp;
		vesp = other.vesp;
		rdva = other.rdva;
		unknown428 = one;
		unknown42C = one;
		unknown430 = one;
		unknown434 = one;
		unknown438 = one;
		unknown43C = minusOne;
		unknown440 = minusOne;
		core::RefAssign(animation, other.animation);
	}
#endif

	// FUNCTION: ENGINE 0x10746FA0
	ParticlePlaneGenerator::~ParticlePlaneGenerator()
	{
		core::SafeRelease(animation);
	}

	// FUNCTION: ENGINE 0x10746FC0
	ParticleGenerator* ParticlePlaneGenerator::Unknown5()
	{
		return new ParticlePlaneGenerator(*this);
	}

	// FUNCTION: ENGINE 0x10746FF0
	ParticleGenerator* ParticlePlaneGenerator::Unknown4(int maxParticles)
	{
		return new ParticlePlaneGenerator(*this, maxParticles);
	}

	// FUNCTION: ENGINE 0x10747020
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (89.4 %)
#ifdef NONMATCHING
	ParticleSphereGenerator::ParticleSphereGenerator(unsigned int dataArgument, int maxParticles) :
		ParticleGenerator(dataArgument, maxParticles)
	{
		float one = engine::driving::gOne;
		animation = 0;
		rad = one;
		rdva = 0.0f;
		unknown41C = one;
		unknown420 = one;
	}
#endif

	// FUNCTION: ENGINE 0x10747080
	ParticleSphereGenerator::ParticleSphereGenerator(const ParticleSphereGenerator& other) : ParticleGenerator(other)
	{
		animation = 0;
		rad = other.rad;
		rdva = other.rdva;
		unknown41C = other.unknown41C;
		unknown420 = other.unknown420;
		core::RefAssign(animation, other.animation);
	}

	// FUNCTION: ENGINE 0x107470F0
	ParticleSphereGenerator::ParticleSphereGenerator(const ParticleSphereGenerator& other, int maxParticles) :
		ParticleGenerator(other, maxParticles)
	{
		animation = 0;
		rad = other.rad;
		rdva = other.rdva;
		unknown41C = other.unknown41C;
		unknown420 = other.unknown420;
		core::RefAssign(animation, other.animation);
	}

	// FUNCTION: ENGINE 0x10747160
	ParticleSphereGenerator::~ParticleSphereGenerator()
	{
		core::SafeRelease(animation);
	}

	// FUNCTION: ENGINE 0x10747180
	ParticleGenerator* ParticleSphereGenerator::Unknown5()
	{
		return new ParticleSphereGenerator(*this);
	}

	// FUNCTION: ENGINE 0x107471B0
	ParticleGenerator* ParticleSphereGenerator::Unknown4(int maxParticles)
	{
		return new ParticleSphereGenerator(*this, maxParticles);
	}

	// FUNCTION: ENGINE 0x107471E0
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (68.5 %)
#ifdef NONMATCHING
	ParticleGridGenerator::ParticleGridGenerator(unsigned int dataArgument, int maxParticles) :
		ParticleGenerator(dataArgument, maxParticles)
	{
		float one = engine::driving::gOne;
		float minusOne = choreo::gMinusOne;
		wdt = 5.0f;
		hgt = 5.0f;
		hosp = 90.0f;
		vesp = 45.0f;
		rdva = 0.0f;
		animation = 0;
		hspc = one;
		vspc = one;
		unknown430 = minusOne;
		unknown434 = minusOne;
		unknown438 = one;
		unknown43C = one;
		unknown440 = one;
		unknown444 = one;
		unknown448 = one;
	}
#endif

	// FUNCTION: ENGINE 0x107472B0
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (50.7 %)
#ifdef NONMATCHING
	ParticleGridGenerator::ParticleGridGenerator(const ParticleGridGenerator& other) : ParticleGenerator(other)
	{
		float one = engine::driving::gOne;
		float minusOne = choreo::gMinusOne;
		animation = 0;
		wdt = other.wdt;
		hgt = other.hgt;
		hosp = other.hosp;
		vesp = other.vesp;
		rdva = other.rdva;
		hspc = other.hspc;
		vspc = other.vspc;
		unknown430 = minusOne;
		unknown434 = minusOne;
		unknown438 = one;
		unknown43C = one;
		unknown440 = one;
		unknown444 = one;
		unknown448 = one;
		core::RefAssign(animation, other.animation);
	}
#endif

	// FUNCTION: ENGINE 0x10747390
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (51.8 %)
#ifdef NONMATCHING
	ParticleGridGenerator::ParticleGridGenerator(const ParticleGridGenerator& other, int maxParticles) :
		ParticleGenerator(other, maxParticles)
	{
		float one = engine::driving::gOne;
		float minusOne = choreo::gMinusOne;
		animation = 0;
		wdt = other.wdt;
		hgt = other.hgt;
		hosp = other.hosp;
		vesp = other.vesp;
		rdva = other.rdva;
		hspc = other.hspc;
		vspc = other.vspc;
		unknown430 = minusOne;
		unknown434 = minusOne;
		unknown438 = one;
		unknown43C = one;
		unknown440 = one;
		unknown444 = one;
		unknown448 = one;
		core::RefAssign(animation, other.animation);
	}
#endif

	// FUNCTION: ENGINE 0x10747470
	ParticleGridGenerator::~ParticleGridGenerator()
	{
		core::SafeRelease(animation);
	}

	// FUNCTION: ENGINE 0x10747490
	ParticleGenerator* ParticleGridGenerator::Unknown5()
	{
		return new ParticleGridGenerator(*this);
	}

	// FUNCTION: ENGINE 0x107474C0
	ParticleGenerator* ParticleGridGenerator::Unknown4(int maxParticles)
	{
		return new ParticleGridGenerator(*this, maxParticles);
	}

	// FUNCTION: ENGINE 0x107474F0
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (81.0 %)
#ifdef NONMATCHING
	ParticleMeshGenerator::ParticleMeshGenerator(unsigned int dataArgument, int maxParticles) :
		ParticleGenerator(dataArgument, maxParticles)
	{
		float one = engine::driving::gOne;
		meshData = 0;
		unknown420 = 0;
		unknown424 = 0;
		unknown410 = one;
		unknown414 = one;
		unknown418 = one;
	}
#endif

	// FUNCTION: ENGINE 0x10747550
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (27.3 %)
#ifdef NONMATCHING
	ParticleMeshGenerator::ParticleMeshGenerator(const ParticleMeshGenerator& other) : ParticleGenerator(other)
	{
		float one = engine::driving::gOne;
		meshData = 0;
		unknown420 = 0;
		unknown424 = other.unknown424;
		core::RefAssign(meshData, other.meshData);
		unknown410 = one;
		unknown414 = one;
		unknown418 = one;
	}
#endif

	// FUNCTION: ENGINE 0x107475C0
	// NONMATCHING: the engine loads the constants before it stores the vftable and interleaves the member stores differently (30.2 %)
#ifdef NONMATCHING
	ParticleMeshGenerator::ParticleMeshGenerator(const ParticleMeshGenerator& other, int maxParticles) :
		ParticleGenerator(other, maxParticles)
	{
		float one = engine::driving::gOne;
		meshData = 0;
		unknown420 = 0;
		unknown424 = other.unknown424;
		core::RefAssign(meshData, other.meshData);
		unknown410 = one;
		unknown414 = one;
		unknown418 = one;
	}
#endif

	// FUNCTION: ENGINE 0x10747640
	ParticleMeshGenerator::~ParticleMeshGenerator()
	{
		core::SafeRelease(meshData);
	}

	// FUNCTION: ENGINE 0x10747660
	ParticleGenerator* ParticleMeshGenerator::Unknown5()
	{
		return new ParticleMeshGenerator(*this);
	}

	// FUNCTION: ENGINE 0x10747690
	ParticleGenerator* ParticleMeshGenerator::Unknown4(int maxParticles)
	{
		return new ParticleMeshGenerator(*this, maxParticles);
	}

	// FUNCTION: ENGINE 0x1079CE70
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void ParticleGridGenerator::Update(ParticleUpdateData* data)
	{
	}
#endif

	// FUNCTION: ENGINE 0x107A0580
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void ParticleSphereGenerator::Update(ParticleUpdateData* data)
	{
		if (animation != 0)
		{
			animation->rad->GetValue(data->time, &rad);
			animation->rdva->GetValue(data->time, &rdva);
		}
		ParticleGenerator::Update(data);
	}
#endif

	// FUNCTION: ENGINE 0x107A0460
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void ParticlePointGenerator::Update(ParticleUpdateData* data)
	{
		if (animation != 0)
		{
			animation->hosp->GetValue(data->time, &hosp);
			animation->vesp->GetValue(data->time, &vesp);
			animation->rdva->GetValue(data->time, &rdva);
		}
		ParticleGenerator::Update(data);
	}
#endif

	// FUNCTION: ENGINE 0x107A04D0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void ParticlePlaneGenerator::Update(ParticleUpdateData* data)
	{
		if (animation != 0)
		{
			animation->wdt->GetValue(data->time, &wdt);
			animation->hgt->GetValue(data->time, &hgt);
			animation->hosp->GetValue(data->time, &hosp);
			animation->vesp->GetValue(data->time, &vesp);
			animation->rdva->GetValue(data->time, &rdva);
		}
		ParticleGenerator::Update(data);
	}
#endif

	// FUNCTION: ENGINE 0x10747B70
	int Unknown10747B70()
	{
		return 6;
	}

	// FUNCTION: ENGINE 0x10747B80
	int Unknown10747B80()
	{
		return 2;
	}

	// FUNCTION: ENGINE 0x10747B90
	int Unknown10747B90()
	{
		return 3;
	}

	// FUNCTION: ENGINE 0x10747BA0
	int Unknown10747BA0()
	{
		return 2;
	}

	// FUNCTION: ENGINE 0x10747BB0
	int Unknown10747BB0()
	{
		return 1;
	}

	// FUNCTION: ENGINE 0x10747750 @ public: virtual void * __thiscall pure3d::ParticlePointGenerator::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10747770 @ public: virtual void * __thiscall pure3d::ParticlePlaneGenerator::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10747790 @ public: virtual void * __thiscall pure3d::ParticleSphereGenerator::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x107477B0 @ public: virtual void * __thiscall pure3d::ParticleGridGenerator::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x107477D0 @ public: virtual void * __thiscall pure3d::ParticleMeshGenerator::`scalar deleting destructor'(unsigned int)
}
