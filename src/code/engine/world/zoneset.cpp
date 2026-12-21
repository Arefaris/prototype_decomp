// The zones the world is streamed in (see zoneset.h).
#include "code/engine/world/zoneset.h"
#include "code/core/heap.h"

namespace engine
{
	ZoneSet* gZoneSet;  // 0x11317800
	const void* gDefaultZoneTable;  // 0x113177EC

	// FUNCTION: ENGINE 0x10894830
	ZoneSet* GetZoneSet()
	{
		return gZoneSet;
	}

	// FUNCTION: ENGINE 0x10894850
	void ZoneSet::SetDefaults(const void* table)
	{
		gDefaultZoneTable = table;
	}

	// FUNCTION: ENGINE 0x10894860
	void ZoneSet::AddZone(const char* newName, const char* newFile, unsigned int newCount, const ZoneEntry* newEntries)
	{
		name = newName;
		file = newFile;
		entryCount = newCount;
		entries = newEntries;
		total = 0;
		const ZoneEntry* entry = newEntries;
		for (unsigned int index = 0; index < entryCount; index++)
		{
			total += entry->count;
			if (entry->size > largest)
			{
				largest = entry->size;
			}
			entry++;
		}
	}

	// FUNCTION: ENGINE 0x108948D0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void ZoneSet::Unknown108948D0(bool focused)
	{
		*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x80) = focused;
	}
#endif

	// FUNCTION: ENGINE 0x108951B0
	void ZoneSet::Unknown108951B0()
	{
		if (*reinterpret_cast<unsigned char*>(&unknown14) != 0)
		{
			core::HeapScope scope(0x86);
			Unknown10894F90();
			Unknown10894E60();
		}
	}

	// FUNCTION: ENGINE 0x108951F0
	void ZoneSet::Unknown108951F0(void* zone)
	{
		void** link = &zones;
		while (*link != zone)
		{
			link = reinterpret_cast<void**>(static_cast<char*>(*link) + 0x10);
		}
		*link = *reinterpret_cast<void**>(static_cast<char*>(zone) + 0x10);
		Unknown10894E30(zone, 0, 0, 0.0f);
	}
}
