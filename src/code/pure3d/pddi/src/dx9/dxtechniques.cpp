// pure3d::dxTechniques and pure3d::pddiBaseShaderTemplate: the accessors in the shader unit around 0x10618550.
#include "code/pure3d/pddi/dx9/dxcontext.h"
#include "code/pure3d/shaderconstants.h"

namespace pure3d
{
	// FUNCTION: ENGINE 0x10618550
	void* dxTechniques::Get(int technique)
	{
		return entries[technique];
	}

	// FUNCTION: ENGINE 0x10618580
	void pddiBaseShaderTemplate::InitConstants(pddiBaseContext::Constants* constants)
	{
		defaults->CopyTo(constants);
	}

	// FUNCTION: ENGINE 0x1061A2F0
	void pddiBaseShaderTemplate::AddPass(const char* name, const char* vertexProgram, const char* pixelProgram,
		const PrimStreamParameters* state, int unknown)
	{
	}

	// FUNCTION: ENGINE 0x106283E0
	dxProgram* dxTechniques::Unknown106283E0()
	{
		int idx = Find(&gShaderZFill);
		void* ptr = entries[idx];
		return *reinterpret_cast<dxProgram**>(reinterpret_cast<char*>(ptr) + 0x10);
	}

	// FUNCTION: ENGINE 0x10628400
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	dxProgram* dxTechniques::Unknown10628400()
	{
		int idx = Find(&gShaderZFill);
		void* ptr = entries[idx];
		return *reinterpret_cast<dxProgram**>(reinterpret_cast<char*>(ptr) + 0x14);
	}
#endif
}
