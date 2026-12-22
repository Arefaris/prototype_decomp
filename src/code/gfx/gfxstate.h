// The states a movie is configured with in the Scaleform GFx library inside the engine DLL (class names from the RTTI;
// method names are guesses). Only what the reconstructed functions need is declared.
#ifndef GFX_GFXSTATE_H
#define GFX_GFXSTATE_H

#include "code/gfx/grefcount.h"

class GFxState : public GRefCountBase<GFxState>
{
public:
	int mStateType; // 0x10
};

// Translates the text of the movie's text fields (vftable 0x10E8D9A8, four slots)
class GFxTranslator : public GFxState
{
public:
	virtual unsigned int GetCaps() const;
	virtual bool Unknown08(int argument0, int argument1);
};

#endif
