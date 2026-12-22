// The text of a static text tag of the Scaleform GFx library inside the engine DLL (see gfxstatictext.h).
#include "code/gfx/gfxstatictext.h"

// FUNCTION: ENGINE 0x109E34B0
bool GFxStaticTextCharacterDef::DefPointTestLocal(const void* point, bool testShape, const void* character) const
{
	const GPointF& p = *(const GPointF*)point;
	return p.x <= mTextRect.Right && p.x >= mTextRect.Left && p.y <= mTextRect.Bottom && p.y >= mTextRect.Top;
}

// FUNCTION: ENGINE 0x109E41A0
GRectF GFxStaticTextCharacter::GetBounds(const GMatrix2D& matrix) const
{
	return matrix.EncloseTransform(mDef->GetBoundsLocal());
}

// FUNCTION: ENGINE 0x109E41D0
GRectF GFxStaticTextCharacter::GetRectBounds(const GMatrix2D& matrix) const
{
	return matrix.EncloseTransform(mDef->GetRectBoundsLocal());
}

// FUNCTION: ENGINE 0x109E4360
void* GFxStaticTextCharacterDef::CreateCharacterInstance(void* parent, unsigned int id, void* binding)
{
	return new GFxStaticTextCharacter(this, binding, parent, id);
}

// FUNCTION: ENGINE 0x109E4A60
unsigned int GFxStaticTextCharacterDef::GetResourceTypeCode() const
{
	return 0x8200;
}

// FUNCTION: ENGINE 0x109E4A70
GRectF GFxStaticTextCharacterDef::GetBoundsLocal() const
{
	return mTextRect;
}
