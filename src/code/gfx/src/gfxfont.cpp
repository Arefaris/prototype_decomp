// GFxFontData and the compacted font data of the Scaleform GFx library inside the engine DLL (the trivial
// slots of the three font-data classes; the glyph lookups go through helpers the engine keeps in the font
// data subobjects and are not reconstructed yet).
#include "code/gfx/gfxfont.h"

// FUNCTION: ENGINE 0x109B0690
void* GFxFontData::Slot1()
{
	return unknown24;
}

// FUNCTION: ENGINE 0x109B06B0
void GFxFontData::Slot2(GRefCountBaseImpl* data)
{
	if (data)
	{
		data->AddRef();
	}
	if (unknown24)
	{
		unknown24->Release();
	}
	unknown24 = data;
}

// FUNCTION: ENGINE 0x109B0640
bool GFxFontData::Slot4(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109B0650
bool GFxFontData::Slot5(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109B0660
int GFxFontData::Slot7(int argument0, int argument1)
{
	return 0;
}

// FUNCTION: ENGINE 0x109B06A0
int GFxFontData::Slot13()
{
	return unknown2C;
}

// FUNCTION: ENGINE 0x109B0670
void* GFxFontData::Slot14()
{
	return unknown20;
}

// FUNCTION: ENGINE 0x109AD220
void* GFxFontDataCompactedGfx::Slot1()
{
	return unknown20;
}

// FUNCTION: ENGINE 0x109AD230
void GFxFontDataCompactedGfx::Slot2(GRefCountBaseImpl* data)
{
	if (data)
	{
		data->AddRef();
	}
	if (unknown20)
	{
		unknown20->Release();
	}
	unknown20 = data;
}

// FUNCTION: ENGINE 0x109AD1F0
bool GFxFontDataCompactedGfx::Slot4(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109AD200
bool GFxFontDataCompactedGfx::Slot5(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109AD210
int GFxFontDataCompactedGfx::Slot7(int argument0, int argument1)
{
	return 0;
}

// FUNCTION: ENGINE 0x109AAAB0
int GFxFontDataCompactedGfx::Slot13()
{
	return mFont.mNumGlyphs;
}

// FUNCTION: ENGINE 0x109AD310
void* GFxFontDataCompactedGfx::Slot14()
{
	return mFont.mName;
}

// FUNCTION: ENGINE 0x109AAAC0
bool GFxFontDataCompactedGfx::Slot15()
{
	return mFont.mNumGlyphs != 0;
}

// FUNCTION: ENGINE 0x109AD0A0
void* GFxFontDataCompactedSwf::Slot1()
{
	return unknown20;
}

// FUNCTION: ENGINE 0x109AD0B0
void GFxFontDataCompactedSwf::Slot2(GRefCountBaseImpl* data)
{
	if (data)
	{
		data->AddRef();
	}
	if (unknown20)
	{
		unknown20->Release();
	}
	unknown20 = data;
}

// FUNCTION: ENGINE 0x109AD070
bool GFxFontDataCompactedSwf::Slot4(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109AD080
bool GFxFontDataCompactedSwf::Slot5(int argument0, int argument1)
{
	return false;
}

// FUNCTION: ENGINE 0x109AD090
int GFxFontDataCompactedSwf::Slot7(int argument0, int argument1)
{
	return 0;
}

// FUNCTION: ENGINE 0x109A90C0
int GFxFontDataCompactedSwf::Slot13()
{
	return unknown7C;
}

// FUNCTION: ENGINE 0x109AD170
void* GFxFontDataCompactedSwf::Slot14()
{
	return mFont.mName;
}

// FUNCTION: ENGINE 0x109A90D0
bool GFxFontDataCompactedSwf::Slot15()
{
	return unknown7C != 0;
}

// FUNCTION: ENGINE 0x109AA870
float GFxFontData::Slot8(int index)
{
	if (index != -1)
	{
		if (!mGlyphCount)
		{
			static bool warned;
			if (!warned)
			{
				warned = true;
			}
		}
		else
		{
			if ((unsigned int)index < mGlyphCount)
			{
				return mGlyphs[index].mAdvance;
			}
			return 0.0f;
		}
	}
	return 512.0f;
}

// FUNCTION: ENGINE 0x109AA8B0
float GFxFontData::Slot10(int index)
{
	if (index == -1)
	{
		return 512.0f;
	}
	if ((unsigned int)index < mGlyphCount)
	{
		float width = mGlyphs[index].mWidth * 0.05f;
		if (width != 0.0f)
		{
			return width;
		}
	}
	return Slot8(index);
}

// FUNCTION: ENGINE 0x109AA910
float GFxFontData::Slot11(int index)
{
	if (index != -1 && mGlyphCount)
	{
		if ((unsigned int)index < mGlyphCount)
		{
			return mGlyphs[index].mHeight * 0.05f;
		}
		return 0.0f;
	}
	return 1024.0f;
}

// FUNCTION: ENGINE 0x109AD0E0
int GFxFontDataCompactedSwf::Slot3(int index)
{
	return mFont.GetGlyphIndex(index);
}

// FUNCTION: ENGINE 0x109AD0F0
float GFxFontDataCompactedSwf::Slot8(int index)
{
	if (index != -1 && (unsigned int)index < mFont.mNumGlyphs)
	{
		return mFont.GetAdvance(index) * 1024.0f / mFont.mNominalSize;
	}
	return 512.0f;
}

// FUNCTION: ENGINE 0x109AD130
float GFxFontDataCompactedSwf::Slot9(int argument0, int argument1)
{
	return mFont.GetKerningAdjustment(argument0, argument1) * 1024.0f / mFont.mNominalSize;
}

// FUNCTION: ENGINE 0x109AE5D0
float GFxFontDataCompactedSwf::Slot10(int index)
{
	if (index != -1 && (unsigned int)index < mFont.mNumGlyphs)
	{
		unsigned int size = mFont.mNominalSize;
		return mFont.GetGlyphWidth(index) * 1024.0f / size;
	}
	return 512.0f;
}

// FUNCTION: ENGINE 0x109AE620
float GFxFontDataCompactedSwf::Slot11(int index)
{
	if (index != -1 && (unsigned int)index < mFont.mNumGlyphs)
	{
		unsigned int size = mFont.mNominalSize;
		return mFont.GetGlyphHeight(index) * 1024.0f / size;
	}
	return 1024.0f;
}

// FUNCTION: ENGINE 0x109AD260
int GFxFontDataCompactedGfx::Slot3(int index)
{
	return mFont.GetGlyphIndex(index);
}

// FUNCTION: ENGINE 0x109AD270
float GFxFontDataCompactedGfx::Slot8(int index)
{
	if (index == -1)
	{
		return 512.0f;
	}
	unsigned int offset = mFont.mGlyphTable + index * 8 + 2;
	unsigned int low = mFont.mData->mBytes[offset];
	unsigned int advance = (short)(mFont.mData->mBytes[offset + 1] << 8) | low;
	return advance * 1024.0f / mFont.mNominalSize;
}

// FUNCTION: ENGINE 0x109AD2D0
float GFxFontDataCompactedGfx::Slot9(int argument0, int argument1)
{
	return mFont.GetKerningAdjustment(argument0, argument1) * 1024.0f / mFont.mNominalSize;
}

// FUNCTION: ENGINE 0x109AE700
float GFxFontDataCompactedGfx::Slot10(int index)
{
	if (index == -1)
	{
		return 512.0f;
	}
	unsigned int size = mFont.mNominalSize;
	return mFont.GetGlyphWidth(index) * 1024.0f / size;
}

// FUNCTION: ENGINE 0x109AE740
float GFxFontDataCompactedGfx::Slot11(int index)
{
	if (index == -1)
	{
		return 1024.0f;
	}
	unsigned int size = mFont.mNominalSize;
	return mFont.GetGlyphHeight(index) * 1024.0f / size;
}

// FUNCTION: ENGINE 0x109AA760
void GFxFont::Slot2(GRefCountBaseImpl* data)
{
}

// FUNCTION: ENGINE 0x109AA770
int GFxFont::Slot13()
{
	return 0;
}

// FUNCTION: ENGINE 0x109AA780
bool GFxFont::Slot15()
{
	return true;
}
