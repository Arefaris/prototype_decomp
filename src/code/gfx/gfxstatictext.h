// The text of a static text tag of the Scaleform GFx library inside the engine DLL (class names from the RTTI; method
// and member names are guesses).
#ifndef GFX_GFXSTATICTEXT_H
#define GFX_GFXSTATICTEXT_H

#include "code/gfx/gfxcharacter.h"

// The number of a character as it is handed to what creates one
struct GFxCharacterId
{
	GFxCharacterId(unsigned int id)
	{
		mId = id;
	}

	unsigned int mId;
};

// What a static text tag defines (vftable 0x10E9317C, nine slots)
class GFxStaticTextCharacterDef : public GFxCharacterDef
{
public:
	virtual unsigned int GetResourceTypeCode() const;
	virtual bool DefPointTestLocal(const void* point, bool testShape, const void* character) const;
	virtual GRectF GetBoundsLocal() const;
	virtual void* CreateCharacterInstance(void* parent, unsigned int id, void* binding);

	GRectF mTextRect;         // 0x10
	GMatrix2D mMatrix;        // 0x20
};

#endif
