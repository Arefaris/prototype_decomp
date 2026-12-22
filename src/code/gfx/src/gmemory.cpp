// The Scaleform GFx allocators inside the engine DLL (the unit starting at 0x10959470; file name guessed).
#include "code/gfx/gmemory.h"

// FUNCTION: ENGINE 0x10959470
int GAllocator::Unknown10()
{
	return 0;
}

// FUNCTION: ENGINE 0x10959500
GDebugAllocator::GDebugAllocator()
{
}

// FUNCTION: ENGINE 0x10959510
void GMemory::SetGlobalAllocator(GAllocator* allocator)
{
	sGlobalAllocator = allocator;
	if (allocator == 0)
	{
		sGlobalAllocator = &gStandardAllocator;
	}
}

// FUNCTION: ENGINE 0x10959530
GAllocator* GMemory::GetGlobalAllocator()
{
	return sGlobalAllocator;
}

// FUNCTION: ENGINE 0x10959540
void GMemory::SetDebugAllocator(GDebugAllocator* allocator)
{
	sDebugAllocator = allocator;
	if (allocator == 0)
	{
		sDebugAllocator = &gDefaultDebugAllocator;
	}
}

// FUNCTION: ENGINE 0x10959560
GDebugAllocator* GMemory::GetDebugAllocator()
{
	return sDebugAllocator;
}

// FUNCTION: ENGINE 0x10959570
void GMemory::SetBlockAllocator(GAllocator* allocator)
{
	sBlockAllocator = allocator;
	if (allocator == 0)
	{
		sBlockAllocator = &gStandardBlockAllocator;
	}
}

// FUNCTION: ENGINE 0x10959590
GAllocator* GMemory::GetBlockAllocator()
{
	return sBlockAllocator;
}

// FUNCTION: ENGINE 0x109595A0
void* GMemory::Alloc(unsigned int size)
{
	return sGlobalAllocator->Alloc(size);
}

// FUNCTION: ENGINE 0x109595B0
void* GMemory::Realloc(void* block, unsigned int size)
{
	return sGlobalAllocator->Realloc(block, size);
}

// FUNCTION: ENGINE 0x109595C0
void GMemory::Free(void* block)
{
	sGlobalAllocator->Free(block);
}

// FUNCTION: ENGINE 0x109595D0
void* GMemory::AllocAligned(unsigned int size, unsigned int alignment, unsigned int extra)
{
	return sGlobalAllocator->AllocAligned(size, alignment, extra);
}

// FUNCTION: ENGINE 0x109595E0
void GMemory::FreeAligned(void* block)
{
	sGlobalAllocator->FreeAligned(block);
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10959480
// FUNCTION: ENGINE 0x109600F0


// FUNCTION: ENGINE 0x109594D0
void Unknown109594D0()
{
}


// FUNCTION: ENGINE 0x10964BC0
void GAllocator::FreeAligned(void* block)
{
	if (block)
	{
		Free((char*)block - ((unsigned short*)block)[-1]);
	}
}

// FUNCTION: ENGINE 0x10965830
void GDebugAllocator::Unknown1C()
{}


// FUNCTION: ENGINE 0x10963210
void Unknown10963210()
{
}


// FUNCTION: ENGINE 0x10963B70
float Unknown10963B70()
{
	return 0.0f;
}


// FUNCTION: ENGINE 0x10963B80
float Unknown10963B80()
{
	return 0.0f;
}


// FUNCTION: ENGINE 0x10963D90
void Unknown10963D90()
{
}


// FUNCTION: ENGINE 0x10963E00
void Unknown10963E00()
{
}


// FUNCTION: ENGINE 0x109649C0
void Unknown109649C0()
{
}


// FUNCTION: ENGINE 0x109649D0
void Unknown109649D0()
{
}


// FUNCTION: ENGINE 0x109649F0
void Unknown109649F0()
{
}


// FUNCTION: ENGINE 0x109656A0
void Unknown109656A0()
{
}


// FUNCTION: ENGINE 0x10966CE0
void Unknown10966CE0()
{
}


// FUNCTION: ENGINE 0x10967F30
void Unknown10967F30()
{
}


// FUNCTION: ENGINE 0x10968AD0
int Unknown10968AD0()
{
	return 0;
}

// FUNCTION: ENGINE 0x10965230
void* GStandardAllocator::Alloc(unsigned int size)
{
	return Unknown10964DF0(size, 0, 0);
}

// FUNCTION: ENGINE 0x10965250
void GStandardAllocator::Free(void* block)
{
	Unknown10965020(block, 0);
}

// FUNCTION: ENGINE 0x10965260
void* GStandardAllocator::AllocAligned(unsigned int size, unsigned int alignment, unsigned int extra)
{
	if (alignment == 0)
	{
		alignment = 4;
	}
	return Unknown10964DF0(size, alignment, extra);
}

// FUNCTION: ENGINE 0x10965280
void GStandardAllocator::FreeAligned(void* block)
{
	Unknown10965020(block, 1);
}

// FUNCTION: ENGINE 0x109655D0
int GStandardBlockAllocator::Unknown10()
{
	return (int)((char*)this + 8);
}

// FUNCTION: ENGINE 0x10965640
int GStandardAllocator::Unknown10()
{
	return (int)((char*)this + 0x510);
}
