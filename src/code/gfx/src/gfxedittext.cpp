// The text field of the Scaleform GFx library inside the engine DLL (see gfxtextdocview.h).
#include "code/gfx/gfxtextdocview.h"

// FUNCTION: ENGINE 0x109BAED0
void GFxEditTextCharacter::TextDocumentListener::Unknown14(int argument)
{
	GFxMovieRoot* root = GetCharacter()->GetMovieRoot();
	if (root)
	{
		root->mUnknown9CA = true;
	}
}

// FUNCTION: ENGINE 0x109BC4B0
int GFxEditTextCharacter::Unknown144() const
{
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	return kit ? kit->mUnknown54 : -1;
}

// FUNCTION: ENGINE 0x109BC4D0
unsigned int GFxEditTextCharacter::Unknown148() const
{
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	return kit ? kit->mTextColor : 0xFF000000;
}

// FUNCTION: ENGINE 0x109BDC30
GString GFxEditTextCharacter::TextDocumentListener::Unknown24()
{
	GString path;
	GetCharacter()->Unknown10A0B920(&path);
	return path;
}

// FUNCTION: ENGINE 0x109C1790
void GFxEditTextCharacter::Unknown13C(int argument0, int argument1, int argument2, int argument3)
{
	if (mDocView->mEditorKit)
	{
		mDocView->Unknown10A2A140(argument0, argument1, argument2, argument3);
		if (mDocView->mEditorKit)
		{
			unsigned int length = mDocView->mText->Unknown10A3E5D0();
			if ((unsigned int)mDocView->mEditorKit->GetCursorPos() > length)
			{
				mDocView->mEditorKit->Unknown10A332A0(length, 0);
			}
		}
		Unknown9C15E0();
	}
}

// FUNCTION: ENGINE 0x109C1ED0
void GFxEditTextCharacter::TextDocumentListener::Unknown20(int argument)
{
	GetCharacter()->Unknown9C15E0();
}

// FUNCTION: ENGINE 0x109C4980
GFxCharacterDef* GFxEditTextCharacter::GetCharacterDef() const
{
	return mDef;
}

// FUNCTION: ENGINE 0x109C4990
const char* GFxEditTextCharacter::GetTextValue(GASEnvironment* environment) const
{
	return "";
}

// FUNCTION: ENGINE 0x109C49A0
int GFxEditTextCharacter::GetObjectType() const
{
	return 4;
}

// FUNCTION: ENGINE 0x109C49B0
int GFxEditTextCharacter::UnknownEC() const
{
	return 0x627DAFCF;
}

// FUNCTION: ENGINE 0x109C49C0
bool GFxEditTextCharacter::UnknownB0() const
{
	return false;
}

// FUNCTION: ENGINE 0x109C49D0
bool GFxEditTextCharacter::UnknownB4() const
{
	return true;
}

// FUNCTION: ENGINE 0x109C49E0
bool GFxEditTextCharacter::UnknownC8(int argument0, int argument1)
{
	return true;
}

// FUNCTION: ENGINE 0x109C49F0
void GFxEditTextCharacter::Unknown74()
{
	GFxMovieRoot* root = GetMovieRoot();
	if (root)
	{
		root->mUnknown9CA = true;
	}
	GFxASCharacter::Unknown74();
}

// FUNCTION: ENGINE 0x109C4D30
int GFxEditTextCharacter::UnknownD8() const
{
	return mUnknownE4;
}

// FUNCTION: ENGINE 0x109C4D40
int GFxEditTextCharacter::UnknownD4() const
{
	return mUnknownE4;
}

// FUNCTION: ENGINE 0x109C5080
int GFxEditTextCharacter::Unknown120() const
{
	return (mTextFlags >> 5) & 1;
}

// FUNCTION: ENGINE 0x109C5090
bool GFxEditTextCharacter::PointTestLocal(const void* point, unsigned char mask) const
{
	if ((bool)((mASFlags >> 11) & 1))
	{
		return false;
	}
	if ((mask & 2) && !const_cast<GFxEditTextCharacter*>(this)->Unknown0C())
	{
		return false;
	}
	const GRectF& rect = mDocView->Unknown10A30270();
	return rect.Contains(*(const GPointF*)point);
}

// FUNCTION: ENGINE 0x109C5140
void GFxEditTextCharacter::Unknown124(int beginIndex, int endIndex)
{
	if (!mDocView->mEditorKit)
	{
		CreateEditorKit();
	}
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	if (kit)
	{
		if (beginIndex != -1 && endIndex != -1)
		{
			kit->SetSelection(beginIndex, endIndex);
		}
		else
		{
			kit->mDocView->SetRange(0, 0);
		}
		GFxMovieRoot* root = GetMovieRoot();
		if (root)
		{
			root->mUnknown9CA = true;
		}
	}
}

// FUNCTION: ENGINE 0x109C51B0
int GFxEditTextCharacter::Unknown128() const
{
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	bool readOnly = kit ? (kit->mFlags & 1) : ((mDef->mFlags >> 3) & 1);
	if (!readOnly && kit)
	{
		return kit->GetCursorPos();
	}
	return -1;
}

// FUNCTION: ENGINE 0x109C51F0
int GFxEditTextCharacter::Unknown12C() const
{
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	bool readOnly = kit ? (kit->mFlags & 1) : ((mDef->mFlags >> 3) & 1);
	if (!readOnly && kit)
	{
		return kit->mDocView->GetBeginIndex();
	}
	return 0;
}

// FUNCTION: ENGINE 0x109C5230
int GFxEditTextCharacter::Unknown130() const
{
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	bool readOnly = kit ? (kit->mFlags & 1) : ((mDef->mFlags >> 3) & 1);
	if (!readOnly && kit)
	{
		return kit->mDocView->GetEndIndex();
	}
	return 0;
}

// FUNCTION: ENGINE 0x109C5380
bool GFxEditTextCharacter::Unknown80(int argument)
{
	return false;
}

// FUNCTION: ENGINE 0x109C5390
void GFxEditTextCharacter::Unknown134(bool value)
{
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	if (kit)
	{
		if (value)
		{
			kit->mFlags |= 0x80;
		}
		else
		{
			kit->mFlags &= ~0x80;
		}
	}
}

// FUNCTION: ENGINE 0x109C53C0
void GFxEditTextCharacter::Unknown138(bool value)
{
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	if (kit)
	{
		if (value)
		{
			kit->mFlags |= 0x100;
		}
		else
		{
			kit->ClearMouseSelection();
		}
		GFxMovieRoot* root = GetMovieRoot();
		if (root)
		{
			root->mUnknown9CA = true;
		}
	}
}

// FUNCTION: ENGINE 0x109C6220
void GFxEditTextCharacter::UnknownC0(int argument0, int argument1, int argument2)
{
	GFxTextEditorKit* kit = mDocView->mEditorKit;
	bool readOnly = kit ? (kit->mFlags & 1) : ((mDef->mFlags >> 3) & 1);
	if (!readOnly)
	{
		if (argument0 == 1 && kit)
		{
			kit->Unknown10A32310(argument0, argument0);
			GFxMovieRoot* root = GetMovieRoot();
			if (root)
			{
				root->mUnknown9CA = true;
			}
		}
		GFxASCharacter::UnknownC0(argument0, argument1, argument2);
	}
}

// FUNCTION: ENGINE 0x109C7F60
void GFxEditTextCharacter::Unknown68(bool value, int argument1)
{
	unsigned char mask = UnknownA0();
	if (mask & 3)
	{
		if (mDocView)
		{
			mDocView->mDirtyBits |= 2;
			mListener.Unknown9C4CD0();
			Unknown9C2700(mUnknownC8 + 0xC, (unsigned char)(mTextFlags >> 12) & 1);
		}
	}
	mask &= ~3;
	Unknown9C(mask);
	if (value)
	{
		Unknown9C2BF0();
		mTextFlags |= 0x40;
	}
	else
	{
		mTextFlags &= ~0x40;
	}
	if (mDocView->mEditorKit)
	{
		GFxMovieRoot* root = GetMovieRoot();
		GFxTextEditorKit* kit = mDocView->mEditorKit;
		if (root->Unknown9C5820(this) || (bool)((kit->mFlags >> 5) & 1))
		{
			kit->Unknown10A33A60(root->mUnknownEC);
			if ((bool)(~kit->mFlags & 1))
			{
				root->mUnknown9CA = true;
			}
		}
	}
}
