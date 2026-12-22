// The characters of the stage of the Scaleform GFx library inside the engine DLL (see gfxcharacter.h).
#include "code/gfx/gfxascharacter.h"

// FUNCTION: ENGINE 0x109B89D0
void GFxCharacter::Unknown20(int argument)
{
}

// FUNCTION: ENGINE 0x109B89E0
bool GFxCharacter::PointTestLocal(const void* point, unsigned char mask) const
{
	return false;
}

// FUNCTION: ENGINE 0x109B89F0
int GFxCharacter::Unknown34(int argument0, int argument1, int argument2)
{
	return 0;
}

// FUNCTION: ENGINE 0x109B8A00
int GFxCharacter::Unknown38()
{
	return 0;
}

// FUNCTION: ENGINE 0x109B8A10
void GFxCharacter::Unknown3C()
{
}

// FUNCTION: ENGINE 0x109B8A20
GFxMovieRoot* GFxCharacter::GetMovieRoot() const
{
	return mParent ? mParent->GetMovieRoot() : 0;
}

// FUNCTION: ENGINE 0x109B8A40
void* GFxCharacter::Unknown48() const
{
	return mParent->Unknown48();
}

// FUNCTION: ENGINE 0x109B8A50
void* GFxCharacter::Unknown4C() const
{
	return mParent->Unknown4C();
}

// FUNCTION: ENGINE 0x109B8A60
GFxASCharacter* GFxCharacter::Unknown50(int level) const
{
	return mParent->Unknown50(level);
}

// FUNCTION: ENGINE 0x109B8A70
GFxCharacter* GFxCharacter::Unknown54() const
{
	return mParent->Unknown54();
}

// FUNCTION: ENGINE 0x109B8A80
void GFxCharacter::Display(void* context)
{
}

// FUNCTION: ENGINE 0x109B8A90
void GFxCharacter::Unknown64()
{
}

// FUNCTION: ENGINE 0x109B8AA0
void GFxCharacter::Unknown68(bool value, int argument1)
{
}

// FUNCTION: ENGINE 0x109B8AB0
bool GFxCharacter::OnEvent(const GFxEventId& event)
{
	return false;
}

// FUNCTION: ENGINE 0x109B8AC0
void GFxCharacter::Unknown70()
{
	OnEvent(GFxEventId(1));
}

// FUNCTION: ENGINE 0x109B8B00
bool GFxCharacter::Unknown78(const GFxEventId& event, int argument)
{
	return OnEvent(event);
}

// FUNCTION: ENGINE 0x109B8B10
bool GFxCharacter::Unknown7C(int argument)
{
	return false;
}

// FUNCTION: ENGINE 0x109B8B20
bool GFxCharacter::Unknown80(int argument)
{
	return false;
}

// FUNCTION: ENGINE 0x109B8B30
bool GFxCharacter::Unknown84(const GFxEventId& event)
{
	return OnEvent(event);
}

// FUNCTION: ENGINE 0x109B8B40
bool GFxCharacter::Unknown88(const GFxEventId& event, int argument)
{
	return Unknown78(event, argument);
}

// FUNCTION: ENGINE 0x109B8B50
int GFxCharacter::GetObjectType() const
{
	return 1;
}

// FUNCTION: ENGINE 0x109BD4D0
GRectF GFxCharacter::GetBounds(const GMatrix2D& matrix) const
{
	return GRectF(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: ENGINE 0x109BD4F0
GRectF GFxCharacter::GetRectBounds(const GMatrix2D& matrix) const
{
	return GRectF(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: ENGINE 0x109E3FF0
void GFxCharacter::Unknown04()
{
}

// FUNCTION: ENGINE 0x109E4000
bool GFxCharacter::Unknown0C()
{
	return true;
}

// FUNCTION: ENGINE 0x109E4010
int GFxCharacter::Unknown10()
{
	return 0;
}

// FUNCTION: ENGINE 0x109E4020
bool GFxCharacter::Unknown14()
{
	return true;
}

// FUNCTION: ENGINE 0x109E4030
void GFxCharacter::Unknown18(int argument)
{
}

// FUNCTION: ENGINE 0x109E4040
void GFxCharacter::Unknown1C(int argument)
{
}

// FUNCTION: ENGINE 0x109E4050
void GFxCharacter::Unknown24(int argument)
{
}

// FUNCTION: ENGINE 0x109E4060
bool GFxCharacter::Unknown98() const
{
	return false;
}

// FUNCTION: ENGINE 0x109E4070
void GFxCharacter::Unknown9C(unsigned char argument)
{
}

// FUNCTION: ENGINE 0x109E4080
unsigned char GFxCharacter::UnknownA0() const
{
	return false;
}

// FUNCTION: ENGINE 0x109E4090
GFxCharacterDef* GFxGenericCharacter::GetCharacterDef() const
{
	return mDef;
}

// FUNCTION: ENGINE 0x109E4110
void GFxStaticTextCharacter::Unknown68(bool value, int argument1)
{
	if (value)
	{
		mFlags |= 2;
	}
	else
	{
		mFlags &= ~2;
	}
}

// FUNCTION: ENGINE 0x10A0B570
void* GFxCharacter::Unknown08()
{
	return &Unknown58()->mData->mUnknown10;
}

// FUNCTION: ENGINE 0x10A0B720
GFxASCharacter* GFxCharacter::Unknown58() const
{
	return Unknown5C();
}

// FUNCTION: ENGINE 0x10A0B730
bool GFxCharacter::Unknown90() const
{
	return GetMovieRoot()->mUnknownE4;
}

// FUNCTION: ENGINE 0x10A0B740
bool GFxCharacter::IsVerboseAction() const
{
	return !GetMovieRoot()->mUnknownE8;
}

// FUNCTION: ENGINE 0x10A0B790
void GFxCharacter::Unknown74()
{
	if (mUnknown6A & 2)
	{
		GetMovieRoot()->Unknown9F00B0(this);
	}
	OnEvent(GFxEventId(4));
}

// FUNCTION: ENGINE 0x10A0BC20
bool GFxGenericCharacter::PointTestLocal(const void* point, unsigned char mask) const
{
	return mDef->DefPointTestLocal(point, mask & 1, this);
}

// FUNCTION: ENGINE 0x10A0C5F0
void GFxGenericCharacter::Display(void* context)
{
	mDef->Display(context, this);
}

// FUNCTION: ENGINE 0x10A0CB90
void* GFxCharacter::Unknown8C() const
{
	return GetMovieRoot()->Unknown9D09C0();
}
