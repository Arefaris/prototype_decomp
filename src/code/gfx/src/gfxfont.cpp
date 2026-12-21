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
	return unknown44;
}

// FUNCTION: ENGINE 0x109AD310
void* GFxFontDataCompactedGfx::Slot14()
{
	return unknown5C;
}

// FUNCTION: ENGINE 0x109AAAC0
bool GFxFontDataCompactedGfx::Slot15()
{
	return unknown44 != 0;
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
	return unknown64;
}

// FUNCTION: ENGINE 0x109A90D0
bool GFxFontDataCompactedSwf::Slot15()
{
	return unknown7C != 0;
}
