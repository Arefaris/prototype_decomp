// content::LoadInventory: the lock every inventory shares and the flag accessors (unit 0x10601BB0 - 0x10603820; the
// name table's functions are not reconstructed yet).
#include "code/content/loadinventory.h"

namespace content
{
	// FUNCTION: ENGINE 0x10601BB0
	void InitInventoryLock()
	{
		core::CriticalSectionInit(gInventoryLock);
	}

	// FUNCTION: ENGINE 0x10601BC0
	void DeleteInventoryLock()
	{
		core::CriticalSectionDelete(gInventoryLock);
	}

	// FUNCTION: ENGINE 0x10601C30
	bool LoadInventory::GetUnknown8()
	{
		return unknown8;
	}

	// FUNCTION: ENGINE 0x10602DF0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void LoadInventory::Clear()
	{
		core::CriticalSectionEnter(gInventoryLock);
		table->Clear();
		unsigned char* sentinel = unknown10 + 8;
		*reinterpret_cast<int*>(unknown10 + 4) = 0;
		if (sentinel != *reinterpret_cast<unsigned char**>(sentinel + 8))
		{
			*reinterpret_cast<unsigned char**>(sentinel + 8) = sentinel;
		}
		core::CriticalSectionLeave(gInventoryLock);
	}
#endif

	// FUNCTION: ENGINE 0x106031D0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void LoadInventory::SetUnknown8(bool value)
	{
		core::CriticalSectionEnter(gInventoryLock);
		Table* t = table;
		unknown8 = value;
		t->unknownC = value;
		if (value && static_cast<unsigned int>(t->unknown8) > static_cast<unsigned int>(t->unknown10))
		{
			t->Unknown10602E60();
		}
		core::CriticalSectionLeave(gInventoryLock);
	}
#endif

	// FUNCTION: ENGINE 0x10601C40
	void LoadInventory::Unknown10601C40(unsigned char a0)
	{
		*(unsigned char*)((char*)this + 0x9) = a0;
	}
}
