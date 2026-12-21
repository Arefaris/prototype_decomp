// The base resource and character definition of the Scaleform GFx library inside the engine DLL (see gfxresource.h).
#include "code/gfx/gfxresource.h"

// FUNCTION: ENGINE 0x10975FF0
GFxResourceKey GFxResource::GetKey()
{
	GFxResourceKey key;
	key.mKeyInterface = 0;
	key.mKeyData = 0;
	return key;
}

// FUNCTION: ENGINE 0x10976FA0
unsigned int GFxResource::GetResourceTypeCode() const
{
	return 0;
}

// FUNCTION: ENGINE 0x1097F7A0
bool GFxCharacterDef::DefPointTestLocal(const void* point, bool testShape, const void* character) const
{
	return false;
}

// FUNCTION: ENGINE 0x1097F7B0
unsigned int GFxCharacterDef::GetVersion() const
{
	return 0;
}

// FUNCTION: ENGINE 0x1097F840
GRectF GFxCharacterDef::GetBoundsLocal() const
{
	return GRectF(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: ENGINE 0x1097F860
GRectF GFxCharacterDef::GetRectBoundsLocal() const
{
	return GRectF(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: ENGINE 0x1097F8E0
unsigned int GFxShapeBaseCharacterDef::GetResourceTypeCode() const
{
	return 0x8500;
}

// FUNCTION: ENGINE 0x109F5A50
void GFxCharacterDef::Display(void* context, void* character)
{
}
