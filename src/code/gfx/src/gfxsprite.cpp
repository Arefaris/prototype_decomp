// The sprite and the button of the Scaleform GFx library inside the engine DLL (see gfxsprite.h).
#include "code/gfx/gfxsprite.h"

// FUNCTION: ENGINE 0x109F8960
GFxMovieRoot* GFxSprite::GetMovieRoot() const
{
	return mRoot;
}

// FUNCTION: ENGINE 0x109F8970
GFxASCharacter* GFxSprite::Unknown50(int level) const
{
	return mRoot->Unknown9E7230(level);
}

// FUNCTION: ENGINE 0x109F8980
GFxCharacter* GFxSprite::Unknown54() const
{
	GFxCharacter* parent = mParent;
	if (parent && !((mSpriteFlags & 0x10) && (mSpriteFlags & 0x20)))
	{
		if (mSpriteFlags & 4)
		{
			return mRoot->Unknown9E7230(0);
		}
		return parent->Unknown54();
	}
	return (GFxCharacter*)this;
}

// FUNCTION: ENGINE 0x109F8A90
void GFxSprite::Unknown124(int argument)
{
}

// FUNCTION: ENGINE 0x109F8C20
int GFxSprite::UnknownEC() const
{
	return -1;
}

// FUNCTION: ENGINE 0x109F8DF0
void GFxSprite::Unknown130()
{
	OnEvent(GFxEventId(0x80007));
}

// FUNCTION: ENGINE 0x109F8E30
void GFxSprite::Unknown134()
{
}

// FUNCTION: ENGINE 0x109F8E40
void GFxSprite::Unknown138()
{
	OnEvent(GFxEventId(0x80002));
}

// FUNCTION: ENGINE 0x109F8EB0
bool GFxSprite::Object18(void* argument0, void* argument1)
{
	return GFxASCharacter::Object18(argument0, argument1) ? true : false;
}

// FUNCTION: ENGINE 0x109F8ED0
void GFxSprite::Unknown13C(int argument)
{
	if (argument == 0)
	{
		mASFlags |= 0x180;
	}
	else if (argument > 0)
	{
		GFxASCharacter* level = Unknown50(0);
		if (level)
		{
			Unknown9F8500(level->UnknownB0());
		}
	}
}

// FUNCTION: ENGINE 0x109FA030
void* GFxSprite::Unknown48() const
{
	return (void*)mUnknown08;
}

// FUNCTION: ENGINE 0x109FA040
void* GFxSprite::Unknown4C() const
{
	if (mUnknown1AC)
	{
		return mUnknown1AC->mUnknown1C;
	}
	return mParent->Unknown4C();
}

// FUNCTION: ENGINE 0x10A01E70
int GFxSprite::Unknown38()
{
	return mUnknownA0;
}

// FUNCTION: ENGINE 0x10A01E80
GFxASCharacter* GFxSprite::Unknown5C() const
{
	return (GFxASCharacter*)mUnknownC4;
}

// FUNCTION: ENGINE 0x10A01E90
GFxASCharacter* GFxSprite::Unknown58() const
{
	return (GFxASCharacter*)mUnknownC4;
}

// FUNCTION: ENGINE 0x10A01EA0
int GFxSprite::Unknown100() const
{
	return mUnknownB4;
}

// FUNCTION: ENGINE 0x10A01EB0
void GFxSprite::Unknown10C(int argument)
{
	mUnknownB0 = argument;
}

// FUNCTION: ENGINE 0x10A01EC0
int GFxSprite::Unknown128() const
{
	return (mSpriteFlags >> 1) & 1;
}

// FUNCTION: ENGINE 0x10A01ED0
int GFxSprite::GetObjectType() const
{
	return 2;
}

// FUNCTION: ENGINE 0x10A01F10
GFxCharacterDef* GFxSprite::GetCharacterDef() const
{
	return mDef;
}

// FUNCTION: ENGINE 0x10A01F20
bool GFxSprite::Unknown104(const char* label, unsigned int* frame, bool translateNumbers)
{
	return mDef->GetLabeledFrame(label, frame, translateNumbers);
}

// FUNCTION: ENGINE 0x10A01F30
bool GFxSprite::Object10(GASEnvironment* environment, void* name, void* value)
{
	return Unknown9FA6D0(environment, 0, name, value);
}

// FUNCTION: ENGINE 0x10A01F50
bool GFxSprite::Object2C(GASStringContext* context, void* name, void* value)
{
	return Unknown9FA6D0(0, context, name, value);
}

// FUNCTION: ENGINE 0x10A06500
GFxCharacterDef* GFxButtonCharacter::GetCharacterDef() const
{
	return mDef;
}

// FUNCTION: ENGINE 0x10A06510
int GFxButtonCharacter::GetObjectType() const
{
	return 3;
}

// FUNCTION: ENGINE 0x10A06520
int GFxButtonCharacter::Unknown38()
{
	return mUnknown9C;
}

// FUNCTION: ENGINE 0x10A065F0
int GFxButtonCharacter::UnknownEC() const
{
	return 0xEFFFAFCF;
}

// FUNCTION: ENGINE 0x10A06C10
int GFxButtonCharacter::UnknownD8() const
{
	return mUnknownB8;
}

// FUNCTION: ENGINE 0x10A06C20
int GFxButtonCharacter::UnknownD4() const
{
	return mUnknownB8;
}
