// content::MetaObjectTemplate (declared in code/engine/gameobject/gameobjectspawner.h; unit 0x10606A10 - 0x10606BB0):
// the template of a game object, an object of its factory's class that is copied into every new game object.
#include "code/content/metafactory.h"
#include "code/content/metatype.h"
#include "code/core/heap.h"
#include "code/engine/gameobject/gameobjectspawner.h"

namespace content
{
	// 0x10445BE0 (slot 6)
	void MetaObjectTemplate::SetName(const ObjectName& newName)
	{
		name = newName;
	}

	// 0x104452D0 / 0x104452E0 (slots 7 and 8; the engine's copies lie in the unit of the properties class, whose
	// functions of the same code they are)
	void* MetaObjectTemplate::Slot7()
	{
		return object;
	}

	void MetaObjectTemplate::Slot8(void* newObject)
	{
		object = newObject;
	}

	// FUNCTION: ENGINE 0x10606A40
	void MetaObjectTemplate::Slot10(MetaObjectFactoryBase* newFactory)
	{
		factory = newFactory;
	}

	// FUNCTION: ENGINE 0x10606A50
	MetaObjectFactoryBase* MetaObjectTemplate::GetFactory()
	{
		return factory;
	}

	// FUNCTION: ENGINE 0x10606A60
	engine::GameObject* MetaObjectTemplate::Create(int heap, LoadInventory* inventory, const ObjectName& newName, bool flag)
	{
		core::IRefCount* created;
		MetaLoadObject* meta;
		{
			core::HeapScope scope(heap);
			core::GetHeapAllocator(heap);
			created = factory->Create();
			meta = dynamic_cast<MetaLoadObject*>(created);
			if (meta != 0)
			{
				meta->SetName(newName);
			}
			((MetaTypeView*)factory->type)->Copy(created, object, 1);
			if (meta != 0)
			{
				meta->Slot5();
			}
		}
		if (flag)
		{
			core::HeapScope again(heap);
			LoadObject* loaded = dynamic_cast<LoadObject*>(created);
			if (loaded != 0)
			{
				loaded->Slot3((int)inventory);
			}
		}
		return (engine::GameObject*)created;
	}

	// FUNCTION: ENGINE 0x10606B30
	MetaObjectTemplate::~MetaObjectTemplate()
	{
		if (object != 0)
		{
			((MetaTypeView*)factory->type)->Destroy(object);
		}
	}

	// FUNCTION: ENGINE 0x10606B60
	// EQUIVALENT: scheduling, the engine loads the address of the name behind the first vftable store
	MetaObjectTemplate::MetaObjectTemplate() :
		factory(0),
		object(0)
	{
	}

	// FUNCTION: ENGINE 0x10606A10
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	MemberList* MetaObjectTemplate::GetMembers()
	{
		static MemberList sMembers;
		return &sMembers;
	}
#endif

	// FUNCTION: ENGINE 0x106069D0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	ClassInfo* MetaObjectTemplate::GetClassInfo()
	{
		static ClassInfo sInfo;
		sInfo.name = "content::MetaObjectTemplate";
		sInfo.version = 1;
		sInfo.code = "";
		return &sInfo;
	}
#endif

	struct Unknown10606BB0
	{
		Unknown10606BB0();

		unsigned int unknown0;  // 0
		unsigned int unknown4;  // 4
		unsigned int unknown8;  // 8
		unsigned int unknownC;  // 0xC
		unsigned int unknown10;  // 0x10
		unsigned int unknown14;  // 0x14
		unsigned int unknown18;  // 0x18
		unsigned int unknown1C;  // 0x1C
		unsigned int unknown20;  // 0x20
		unsigned int unknown24;  // 0x24
		unsigned char unknown28;  // 0x28
		unsigned int unknown2C;  // 0x2C
		unsigned int unknown30;  // 0x30
		unsigned int unknown34;  // 0x34
		unsigned int unknown38;  // 0x38
	};

	// FUNCTION: ENGINE 0x10606BB0
	Unknown10606BB0::Unknown10606BB0()
	{
		unknown0 = 0x10;
		unknown4 = 0x80;
		unknown8 = 0x20;
		unknownC = 0x10000;
		unknown10 = 0;
		unknown14 = 0;
		unknown18 = 0;
		unknown1C = 0;
		unknown20 = 0x80;
		unknown24 = 0x80;
		unknown28 = 0;
		unknown2C = 0;
		unknown30 = 0;
		unknown34 = 0;
		unknown38 = 0;
	}
	// FUNCTION: ENGINE 0x106456C0
	void Unknown106456C0()
	{
	}

}

// Kept copies (compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10606B90
// FUNCTION: ENGINE 0x104452D0
// FUNCTION: ENGINE 0x104452E0
// FUNCTION: ENGINE 0x10445BE0
// FUNCTION: ENGINE 0x106456D0
