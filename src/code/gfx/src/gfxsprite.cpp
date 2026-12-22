// The sprite and the button of the Scaleform GFx library inside the engine DLL (see gfxsprite.h).
#include "code/gfx/gfxsprite.h"

// FUNCTION: ENGINE 0x109F8900
void GFxSprite::Unknown9F8900()
{
	mRoot->mUnknown9CA = true;
}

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

// FUNCTION: ENGINE 0x109F8D70
bool GFxSprite::UnknownDC(const GFxEventId& event)
{
	if (!(bool)((mASFlags >> 4) & 1))
	{
		return false;
	}
	if (mUnknown1A8 >= 0)
	{
		return false;
	}
	if (!OnEvent(event))
	{
		GFxASCharacter* parent = (GFxASCharacter*)mParent;
		if (parent)
		{
			return parent->UnknownDC(event);
		}
	}
	return false;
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

// FUNCTION: ENGINE 0x109F9040
void GFxSprite::UnknownA4(bool visible)
{
	if (visible)
	{
		mASFlags |= 1;
	}
	else
	{
		mASFlags &= ~1;
		if (mRoot->mUnknown9CB)
		{
			mASFlags |= 8;
			Unknown9F8900();
			return;
		}
	}
	mASFlags &= ~8;
	Unknown9F8900();
}

// FUNCTION: ENGINE 0x109FA030
void* GFxSprite::Unknown48() const
{
	return (void*)mUnknown74;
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

// FUNCTION: ENGINE 0x109FA8C0
bool GFxSprite::Unknown114(const GFxEventId& event)
{
	GPtr<GFxSprite> self(this);
	if (GFxASCharacter::Unknown114(event))
	{
		if (event.mId == 4)
		{
			mSpriteFlags |= 4;
		}
		self.ReleaseObject();
		return true;
	}
	self.ReleaseObject();
	return false;
}

// FUNCTION: ENGINE 0x109FAA30
void GFxSprite::Unknown3C()
{
	bool visible = Unknown38() != 0;
	if ((mUnknown6A & 1) || !visible)
	{
		for (int i = 0; i < mChildCount; i++)
		{
			GFxCharacter* child = mChildren[i].mCharacter;
			child->SetUnknown6A((mUnknown6A & 1) || visible);
			child->Unknown3C();
		}
	}
}

// FUNCTION: ENGINE 0x109FAF50
void GFxSprite::Unknown9C(unsigned char argument)
{
	mUnknown8E = argument;
	for (int i = 0, count = mChildCount; i < count; i++)
	{
		mChildren[i].mCharacter->Unknown9C(argument);
	}
}

// FUNCTION: ENGINE 0x109FAFD0
int GFxSprite::Unknown9FAFD0() const
{
	GFxMovieRoot* root = mRoot;
	unsigned int count = root->mUnknownA90;
	if (mUnknown1BC)
	{
		for (unsigned int i = 0; i < count; i++)
		{
			if (root->mUnknownA8C[i] == this)
			{
				return i;
			}
		}
	}
	return -1;
}

// FUNCTION: ENGINE 0x109FC780
bool GFxSprite::Unknown9FC780() const
{
	if (mUnknown1A8 < 0 && (bool)((mASFlags >> 4) & 1))
	{
		GASMovieClipObject* object = mASObject.GetPtr() ? mASObject.GetPtr() : (GASMovieClipObject*)mProto;
		if (object)
		{
			return object->Unknown9FB1E0();
		}
	}
	return false;
}

// FUNCTION: ENGINE 0x109FC9B0
void GFxSprite::UnknownC4()
{
	if (Unknown9FC780() && !GetMovieRoot()->mUnknownAE6.IsOne())
	{
		UnknownDC(GFxEventId(0x2000));
	}
}

// FUNCTION: ENGINE 0x109FCA10
bool GFxSprite::UnknownC8(int argument0, int argument1)
{
	if (Unknown9FC780() && GetMovieRoot()->mUnknownAB4 && !GetMovieRoot()->mUnknownAE6.IsOne())
	{
		UnknownDC(GFxEventId(0x4000));
	}
	return true;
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

// FUNCTION: ENGINE 0x10A020C0
int GFxSprite::UnknownD4() const
{
	if (!mASObject.GetPtr())
	{
		const_cast<GFxSprite*>(this)->mASObject.SetCounted(new GASMovieClipObject(UnknownA8(), const_cast<GFxSprite*>(this)));
	}
	return (int)mASObject.GetPtr();
}

// FUNCTION: ENGINE 0x10A02940
void GFxSprite::Unknown10A02940(bool value)
{
	GASMovieClipObject* object = (GASMovieClipObject*)GFxSprite::UnknownD4();
	if (object)
	{
		object->mUnknown38 = value;
	}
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

// FUNCTION: ENGINE 0x10A06530
void GFxButtonCharacter::UnknownC4()
{
	GFxMovieRoot* root = GetMovieRoot();
	if (root && !root->mUnknownAE6.IsOne())
	{
		UnknownDC(GFxEventId(0x2000));
	}
}

// FUNCTION: ENGINE 0x10A06590
bool GFxButtonCharacter::UnknownC8(int argument0, int argument1)
{
	GFxMovieRoot* root = GetMovieRoot();
	if (root->mUnknownAB4 && !root->mUnknownAE6.IsOne())
	{
		UnknownDC(GFxEventId(0x4000));
	}
	return true;
}

// FUNCTION: ENGINE 0x10A065F0
int GFxButtonCharacter::UnknownEC() const
{
	return 0xEFFFAFCF;
}

// FUNCTION: ENGINE 0x10A06700
void GFxButtonCharacter::Unknown3C()
{
	bool visible = Unknown38() != 0;
	if ((mUnknown6A & 1) || !visible)
	{
		for (unsigned int i = 0; i < mRecordCount; i++)
		{
			GFxCharacter* child = mRecords[i];
			if (child)
			{
				child->SetUnknown6A((mUnknown6A & 1) || visible);
				child->Unknown3C();
			}
		}
	}
}

// FUNCTION: ENGINE 0x10A06760
void GFxButtonCharacter::Unknown64()
{
	mUnknownAC = 0;
	mUnknownB0 = 0;
	mUnknownB4 = 0;
	mUnknown8F = 0;
	for (unsigned int i = 0, count = mRecordCount; i < count; i++)
	{
		mRecords[i]->Unknown64();
	}
	GetMovieRoot()->mUnknown9CA = true;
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

// FUNCTION: ENGINE 0x10A06C30
bool GFxButtonCharacter::Object10(GASEnvironment* environment, void* name, void* value)
{
	GASString* member = (GASString*)name;
	if ((bool)((member->mNode->mHash >> 29) & 1))
	{
		if (UnknownF4(FindBuiltinMember(name), (GASValue*)value, false))
		{
			return true;
		}
	}
	GASObject* object = (GASObject*)mUnknownB8;
	if (object)
	{
		return object->Object10(environment, name, value);
	}
	if (environment && member->mNode == environment->mContext.mGlobal->mUnknownE8.mNode)
	{
		((GASValue*)value)->SetAsObject(environment->mContext.mGlobal->mUnknown290);
		return true;
	}
	return false;
}

// FUNCTION: ENGINE 0x10A06E50
void GFxButtonCharacter::Unknown9C(unsigned char argument)
{
	mUnknown8E = argument;
	for (unsigned int i = 0, count = mRecordCount; i < count; i++)
	{
		GFxCharacter* child = mRecords[i];
		if (child)
		{
			child->Unknown9C(argument);
		}
	}
}

// FUNCTION: ENGINE 0x10A07040
GRectF GFxButtonCharacter::Unknown124(const GMatrix2D& matrix, int record) const
{
	GRectF bounds(0.0f, 0.0f, 0.0f, 0.0f);
	float values[6];
	GMatrix2D& transform = *(GMatrix2D*)values;
	transform.SetIdentity();
	if (mRecords[record])
	{
		for (int i = 0; i < 6; i++)
		{
			values[i] = ((const float*)matrix.M)[i];
		}
		transform.Prepend(mRecords[record]->GetMatrix());
		bounds = mRecords[record]->GetBounds(transform);
	}
	return bounds;
}

