// The cell player's enumeration of states, reflected as an om meta enumeration (a template instance of the om library).
#include "code/math/vector.h"
#include "code/mgraph/patch.h"
#include "code/music/cell.h"
#include "code/music/cellplayer.h"
#include "code/music/cue.h"
#include <math.h>

#include "code/om/dynamicarray.h"
#include "code/om/dynamicobjectentity.h"
#include "code/om/dynamicproperty.h"
#include "code/om/metaclass.h"
#include "code/om/metaenum.h"
#include "code/om/reflection.h"
#include "code/om/string.h"

namespace engine
{
	// 0x105E4620 (name guessed): the address of the string "?Name?" (0x112768D4)
	om::String* GetName();
}

namespace mgraph
{
	// FUNCTION: ENGINE 0x105E30A0
	Patch* FindPatchByName(const om::ClassName& name)
	{
		om::Entity* entity = om::FindEntityByName(name);
		while (entity != 0 && entity->name.key == name.key)
		{
			Patch* patch = dynamic_cast<Patch*>(entity);
			if (patch != 0)
			{
				return patch;
			}
			entity = om::GetNextEntity(entity);
		}
		return 0;
	}
}

namespace music
{
	// FUNCTION: ENGINE 0x105E2A10
	bool CellPlayer::Slot1(Cell*, int, int)
	{
		return false;
	}

	// FUNCTION: ENGINE 0x105E2A20
	void CellPlayer::Slot2()
	{
	}

	// FUNCTION: ENGINE 0x105E2A30
	void CellPlayer::Slot3()
	{
	}

	// FUNCTION: ENGINE 0x105E2A40
	void CellPlayer::Slot4()
	{
	}

	// FUNCTION: ENGINE 0x105E2A50
	bool CellPlayer::Slot5()
	{
		return false;
	}

	// FUNCTION: ENGINE 0x105E2A60
	void CellPlayer::Slot6(int)
	{
	}

	// FUNCTION: ENGINE 0x105E2A70
	void CellPlayer::Slot7(CellPlayerParameters)
	{
	}

	// FUNCTION: ENGINE 0x105E2A80
	void CellPlayer::Slot8(CellPlayerParameters)
	{
	}

	// FUNCTION: ENGINE 0x105E2A90
	int CellPlayer::Slot9()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x105F9A10
	void CellPlayer::SetState(int newState)
	{
		state = newState;
	}

	// FUNCTION: ENGINE 0x105F9A00
	void CellPlayer::Slot11(int)
	{
	}

	// FUNCTION: ENGINE 0x105F9A60
	Cell* CellPlayer::Slot12()
	{
		int part = unknownC;
		int layer = unknown8;
		Cue* current = *cue;
		return current->GetCell(layer, part);
	}

	// FUNCTION: ENGINE 0x105E3120
	MGraphCellPlayer::MGraphCellPlayer() :
		graph(0),
		unknown1C(0.0f),
		unknown20(false),
		unknown21(false),
		unknown22(false),
		unknown24(0),
		unknown28(0),
		unknown2C(0)
	{
		first.valid = false;
		first.parameters.unknown0 = 0;
		first.parameters.unknown4 = 0;
		first.parameters.unknown8 = 0;
		first.parameters.unknownC = 0;
		first.parameters.unknown10 = false;
		first.parameters.unknown14 = 0;
		first.parameters.unknown18 = 0;
		first.parameters.unknown1C = 0;
		first.parameters.unknown20 = 0;
		first.parameters.unknown24 = false;
		second.valid = false;
		second.parameters.unknown0 = 0;
		second.parameters.unknown4 = 0;
		second.parameters.unknown8 = 0;
		second.parameters.unknownC = 0;
		second.parameters.unknown10 = false;
		second.parameters.unknown14 = 0;
		second.parameters.unknown18 = 0;
		second.parameters.unknown1C = 0;
		second.parameters.unknown20 = 0;
		second.parameters.unknown24 = false;
	}

	// FUNCTION: ENGINE 0x105E2F00
	Cell* MGraphCellPlayer::Slot12()
	{
		return CellPlayer::Slot12();
	}

	// FUNCTION: ENGINE 0x105E2B70
	void MGraphCellPlayer::Slot2()
	{
		if (state == 2)
		{
			SetState(3);
			unknown22 = false;
		}
		if (state == 1)
		{
			unknown22 = true;
		}
	}

	// FUNCTION: ENGINE 0x105E2BA0
	void MGraphCellPlayer::Slot3()
	{
		int current = state;
		if (current != 6 && current != 7 && current != 0)
		{
			if (current == 3)
			{
				SetState(0);
			}
			else
			{
				SetState(6);
			}
		}
	}

	// FUNCTION: ENGINE 0x105E3210
	void MGraphCellPlayer::Slot4()
	{
		Reset();
	}

	// FUNCTION: ENGINE 0x105E31C0
	bool MGraphCellPlayer::Slot5()
	{
		return unknown21;
	}

	// FUNCTION: ENGINE 0x105E2BD0
	void MGraphCellPlayer::Slot7(CellPlayerParameters parameters)
	{
		first.valid = true;
		first.parameters = parameters;
	}

	// FUNCTION: ENGINE 0x105E2BF0
	void MGraphCellPlayer::Slot8(CellPlayerParameters parameters)
	{
		second.valid = true;
		second.parameters = parameters;
	}

	// FUNCTION: ENGINE 0x105F9A20
	int CellPlayer::Unknown105F9A20()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x105F9A30
	int CellPlayer::Unknown105F9A30()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x105F9A40
	int CellPlayer::Unknown105F9A40()
	{
		return *(int*)((char*)this + 0x10);
	}

	// FUNCTION: ENGINE 0x105F9A50
	int CellPlayer::Unknown105F9A50()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x105F9A90
	math::Vector Unknown105F9A90(const math::Vector& a, const math::Vector& b)
	{
		return math::Vector(a.x - b.x, a.y - b.y, a.z - b.z);
	}

	// FUNCTION: ENGINE 0x105F9AD0
	math::Vector Unknown105F9AD0(const math::Vector& a, const math::Vector& b)
	{
		return math::Vector(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
	}

	// FUNCTION: ENGINE 0x105F9B40
	float Unknown105F9B40(const math::Vector& a, const math::Vector& b)
	{
		return a.Dot(b);
	}

	// FUNCTION: ENGINE 0x105F9B60
	math::Vector Unknown105F9B60(const math::Vector& v, float s)
	{
		math::Vector result;
		result.z = 0.0f;
		result.y = v.y * s;
		result.x = v.z * s;
		return result;
	}

	// FUNCTION: ENGINE 0x105F9BC0
	void Unknown105F9BC0()
	{
	}

	// FUNCTION: ENGINE 0x105F9D20
	float Unknown105F9D20(const math::Vector& v)
	{
		return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
	}
}

namespace om
{

	// FUNCTION: ENGINE 0x105D2D50
	template MetaEnum<music::CellPlayer::State>::MetaEnum(const ClassName&);
	// FUNCTION: ENGINE 0x105D3EC0
	template void MetaEnum<music::CellPlayer::State>::Create(const ClassName&);
	// FUNCTION: ENGINE 0x105D3F20
	template void MetaEnum<music::CellPlayer::State>::ReleaseType();
	// FUNCTION: ENGINE 0x105D2D90
	template const type_info* MetaEnum<music::CellPlayer::State>::GetType();
	// FUNCTION: ENGINE 0x105D2DA0
	template MetaEnum<music::CellPlayer::State>::~MetaEnum();
	// FUNCTION: ENGINE 0x105D2DB0
	template bool MetaEnum<music::CellPlayer::State>::WriteBinary(BinaryStream*, const void*);
	// FUNCTION: ENGINE 0x105D2DD0
	template void MetaEnum<music::CellPlayer::State>::operator delete(void*);
	// FUNCTION: ENGINE 0x105D2F00
	template const char* MetaEnum<music::CellPlayer::State>::AllocationTag();
	// FUNCTION: ENGINE 0x105D3440
	template bool MetaEnum<music::CellPlayer::State>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x105D3460
	template int MetaEnum<music::CellPlayer::State>::Slot5();
	// FUNCTION: ENGINE 0x105D3470
	template void MetaEnum<music::CellPlayer::State>::Slot6(void*);
	// FUNCTION: ENGINE 0x105D34B0
	template void* MetaEnum<music::CellPlayer::State>::operator new(size_t);
	// FUNCTION: ENGINE 0x105D3F50
	template void MetaEnum<music::CellPlayer::State>::WriteText(TextValue*, const void*);
	// FUNCTION: ENGINE 0x105D4690
	template bool MetaEnum<music::CellPlayer::State>::ReadText(const TextValue*, void*);

	// FUNCTION: ENGINE 0x105D2DF0
	void Unknown105D2DF0()
	{
	}

	// FUNCTION: ENGINE 0x105D2E00
	int Unknown105D2E00()
	{
		return 0;
	}
}

namespace om
{
	// FUNCTION: ENGINE 0x105E3870
	template<> int MetaClass<music::MGraphCellPlayer>::Slot5()
	{
		return reinterpret_cast<int>(new music::MGraphCellPlayer);
	}

	// FUNCTION: ENGINE 0x105E2C90
	template<> void MetaClass<music::MGraphCellPlayer>::Slot6(void* object)
	{
		delete static_cast<music::MGraphCellPlayer*>(object);
	}

	// FUNCTION: ENGINE 0x105E3660
	template void MetaClass<music::MGraphCellPlayer>::Create(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105E2C30
	template MetaClass<music::MGraphCellPlayer>::MetaClass(const ClassName&, MetaClassBase*);
	// FUNCTION: ENGINE 0x105E2C80
	template const type_info* MetaClass<music::MGraphCellPlayer>::GetType();
	// FUNCTION: ENGINE 0x105E2D20
	template const char* MetaClass<music::MGraphCellPlayer>::AllocationTag();
	// FUNCTION: ENGINE 0x105E2FE0
	template void* MetaClass<music::MGraphCellPlayer>::operator new(size_t);
}

namespace om
{
	// FUNCTION: ENGINE 0x105E2CF0
	template String DynamicProperty<String>::GetValue() const;

	// FUNCTION: ENGINE 0x105E2D30
	template DynamicProperty<bool>* DynamicObject::FindTypedProperty<bool>(ClassName);
	// FUNCTION: ENGINE 0x105E2DB0
	template DynamicProperty<String>* DynamicObject::FindTypedProperty<String>(ClassName);
	// FUNCTION: ENGINE 0x105E2E30
	template DynamicProperty<DynamicArray<String, unsigned short> >* DynamicObject::FindTypedProperty<DynamicArray<String, unsigned short> >(ClassName);

	// FUNCTION: ENGINE 0x105E3040
	template DynamicProperty<bool>* DynamicObjectEntity::FindTypedProperty<bool>(ClassName);
	// FUNCTION: ENGINE 0x105E3060
	template DynamicProperty<String>* DynamicObjectEntity::FindTypedProperty<String>(ClassName);
	// FUNCTION: ENGINE 0x105E3080
	template DynamicProperty<DynamicArray<String, unsigned short> >* DynamicObjectEntity::FindTypedProperty<DynamicArray<String, unsigned short> >(ClassName);
}

namespace music
{
	// FUNCTION: ENGINE 0x105E3790
	void RegisterMGraphCellPlayerMeta()
	{
		om::String text("MusicMGraphCellPlayer", false);
		om::MetaClass<MGraphCellPlayer>::Create(om::MakeClassName(text), 0);
	}
}

namespace music
{
	// FUNCTION: ENGINE 0x105E2F50
	float MGraphCellPlayer::GetSampleScale()
	{
		return 48000.0f / graph->source->format->sampleRate;
	}

	// FUNCTION: ENGINE 0x105E35C0
	int MGraphCellPlayer::Slot9()
	{
		if (state == 2 || state == 5 || state == 3 || state == 4 || state == 7)
		{
			return static_cast<int>(floor(GetSampleScale() * unknown28 - unknown24));
		}
		return -1;
	}

	// FUNCTION: ENGINE 0x105E3840
	MGraphCellPlayer::~MGraphCellPlayer()
	{
		Reset();
		audio::RemotePlayer* patch = graph;
		if (patch != 0)
		{
			patch->audio::RemotePlayer::~RemotePlayer();
			audio::RemotePlayer::operator delete(patch);
		}
	}

	// FUNCTION: ENGINE 0x105E31D0
	void MGraphCellPlayer::Reset()
	{
		audio::RemotePlayer* patch = graph;
		if (patch != 0)
		{
			patch->audio::RemotePlayer::~RemotePlayer();
			audio::RemotePlayer::operator delete(patch);
			graph = 0;
		}
		unknown21 = false;
		unknown20 = false;
		unknown22 = false;
		unknown24 = 0;
		unknown2C = 0;
		SetState(0);
	}

	// FUNCTION: ENGINE 0x105E35A0
	void MGraphCellPlayer::Slot11(int frames)
	{
		int played = Advance(frames);
		unknown2C += frames;
		unknown24 += played;
	}

	// FUNCTION: ENGINE 0x105E3630
	void MGraphCellPlayer::SetState(int newState)
	{
		if (newState != state)
		{
			unknown2C = 0;
			Slot12();
			engine::GetName();
		}
		CellPlayer::SetState(newState);
	}

	// FUNCTION: ENGINE 0x105E3E10
	bool MGraphCellPlayer::Setup(Cell* cell, int layer, int part)
	{
		unknown8 = layer;
		unknownC = part;
		MGraphCell* graphCell = dynamic_cast<MGraphCell*>(cell);
		if (graphCell == 0)
		{
			Reset();
			return false;
		}
		mgraph::Patch* patch = mgraph::FindPatchByName(graphCell->patchName);
		if (patch == 0)
		{
			Reset();
			return false;
		}
		return SetUpFromPatch(patch);
	}

	// FUNCTION: ENGINE 0x105E3E70
	bool MGraphCellPlayer::Slot1(Cell* cell, int layer, int part)
	{
		if (state == 2 && unknownC == part && unknown8 == layer)
		{
			return true;
		}
		bool ok = Setup(cell, layer, part);
		if (ok)
		{
			SetState(1);
		}
		return ok;
	}

	// FUNCTION: ENGINE 0x105E29E0 @ public: virtual __thiscall music::CellPlayer::~CellPlayer(void)
}

// Kept copies of the scalar deleting destructors the compiler makes for the classes of this unit (their
// annotations stand without a definition)
// FUNCTION: ENGINE 0x105D3480
// FUNCTION: ENGINE 0x105E3000
// FUNCTION: ENGINE 0x105E3100
// FUNCTION: ENGINE 0x105E38C0

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x105E2EE0
// FUNCTION: ENGINE 0x105E31A0
