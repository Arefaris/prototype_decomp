// The fonts of the Scaleform GFx library inside the engine DLL (RTTI: GFxFont and its three font-data
// implementations; the slot signatures are reconstructed from the implementations' disassembly, names are
// guesses). Slot 2 keeps a counted object, slots 4, 5 and 7 answer a constant, 13 and 14 give a count and a
// pointer, and 15 whether the font's data is there.
#ifndef GFX_GFXFONT_H
#define GFX_GFXFONT_H

#include "code/gfx/grefcount.h"

class GFxFont : public GRefCountBase<GFxFont>
{
public:
	virtual ~GFxFont()
	{
	}
	virtual void* Slot1() = 0;
	virtual void Slot2(GRefCountBaseImpl* data)
	{
	}
	virtual int Slot3(int index) = 0;
	virtual bool Slot4(int argument0, int argument1) = 0;
	virtual bool Slot5(int argument0, int argument1) = 0;
	virtual void* Slot6(unsigned int index, int argument) = 0;
	virtual int Slot7(int argument0, int argument1) = 0;
	virtual float Slot8(int index) = 0;
	virtual float Slot9(int argument0, int argument1) = 0;
	virtual float Slot10(int index) = 0;
	virtual float Slot11(int index) = 0;
	virtual void* Slot12(int index, void* output) = 0;
	virtual int Slot13()
	{
		return 0;
	}
	virtual void* Slot14() = 0;
	virtual bool Slot15()
	{
		return true;
	}
	virtual void* Slot16(void* stream) = 0;
};

// The object the font data at +0x34 refers to (only its first word, read by slot 15, is known)
struct GFxFontDataUnknown34
{
	int unknown0;
};

template<class T> class GPodVector;
template<class T, int N> class GPodBVector;

// The block a compacted font reads its bytes from
struct GFxCompactedFontData
{
	unsigned char unknown00[8];
	const unsigned char* mBytes; // 0x08, when the bytes are in one block
};

// A font in the compacted form, over a container of bytes (RTTI: GFxCompactedFont<...>)
template<class T>
class GFxCompactedFont : public GRefCountBase<GFxCompactedFont<T> >
{
public:
	int GetGlyphIndex(unsigned short code) const;
	float GetAdvance(unsigned int glyph) const;
	float GetGlyphWidth(unsigned int glyph) const;
	float GetGlyphHeight(unsigned int glyph) const;
	float GetKerningAdjustment(unsigned int code, unsigned int next) const;

	GFxCompactedFontData* mData;    // 0x10
	unsigned int mNumGlyphs;        // 0x14
	unsigned int mGlyphTable;       // 0x18
	unsigned char unknown1C[0x2C - 0x1C];
	void* mName;                    // 0x2C
	unsigned char unknown30[0x34 - 0x30];
	unsigned int mNominalSize;      // 0x34
};

// The advance and the size of one glyph of the game format's table (12 bytes)
struct GFxGlyphInfo
{
	float mAdvance;          // 0x00
	int unknown04;
	unsigned short mWidth;   // 0x08
	unsigned short mHeight;  // 0x0A
};

// The font data in the game format (RTTI: GFxFontData; member names are guesses)
class GFxFontData : public GFxFont
{
public:
	virtual void* Slot1();
	virtual void Slot2(GRefCountBaseImpl* data);
	virtual int Slot3(int index);
	virtual bool Slot4(int argument0, int argument1);
	virtual bool Slot5(int argument0, int argument1);
	virtual void* Slot6(unsigned int index, int argument);
	virtual int Slot7(int argument0, int argument1);
	virtual float Slot8(int index);
	virtual float Slot9(int argument0, int argument1);
	virtual float Slot10(int index);
	virtual float Slot11(int index);
	virtual void* Slot12(int index, void* output);
	virtual int Slot13();
	virtual void* Slot14();
	virtual bool Slot15();
	virtual void* Slot16(void* stream);

	unsigned char unknown10[0x20 - 0x10];
	void* unknown20;              // 0x20, slot 14
	GRefCountBaseImpl* unknown24; // 0x24, slots 1 and 2
	void* unknown28;              // 0x28, slot 6's array
	int unknown2C;                // 0x2C, slots 6 and 13
	unsigned char unknown30[0x34 - 0x30];
	GFxFontDataUnknown34* unknown34; // 0x34, slot 15
	GFxGlyphInfo* mGlyphs;           // 0x38
	unsigned int mGlyphCount;        // 0x3C
};

// The font data compacted in the game's format (RTTI: GFxFontDataCompactedGfx; member names are guesses)
class GFxFontDataCompactedGfx : public GFxFont
{
public:
	virtual void* Slot1();
	virtual void Slot2(GRefCountBaseImpl* data);
	virtual int Slot3(int index);
	virtual bool Slot4(int argument0, int argument1);
	virtual bool Slot5(int argument0, int argument1);
	virtual void* Slot6(unsigned int index, int argument);
	virtual int Slot7(int argument0, int argument1);
	virtual float Slot8(int index);
	virtual float Slot9(int argument0, int argument1);
	virtual float Slot10(int index);
	virtual float Slot11(int index);
	virtual void* Slot12(int index, void* output);
	virtual int Slot13();
	virtual void* Slot14();
	virtual bool Slot15();
	virtual void* Slot16(void* stream);

	unsigned char unknown10[0x20 - 0x10];
	GRefCountBaseImpl* unknown20; // 0x20, slots 1 and 2
	unsigned char unknown24[0x30 - 0x24];
	GFxCompactedFont<GPodVector<unsigned char> > mFont; // 0x30
};

// The font data compacted in the SWF format (RTTI: GFxFontDataCompactedSwf; member names are guesses)
class GFxFontDataCompactedSwf : public GFxFont
{
public:
	virtual void* Slot1();
	virtual void Slot2(GRefCountBaseImpl* data);
	virtual int Slot3(int index);
	virtual bool Slot4(int argument0, int argument1);
	virtual bool Slot5(int argument0, int argument1);
	virtual void* Slot6(unsigned int index, int argument);
	virtual int Slot7(int argument0, int argument1);
	virtual float Slot8(int index);
	virtual float Slot9(int argument0, int argument1);
	virtual float Slot10(int index);
	virtual float Slot11(int index);
	virtual void* Slot12(int index, void* output);
	virtual int Slot13();
	virtual void* Slot14();
	virtual bool Slot15();
	virtual void* Slot16(void* stream);

	unsigned char unknown10[0x20 - 0x10];
	GRefCountBaseImpl* unknown20; // 0x20, slots 1 and 2
	unsigned char unknown24[0x38 - 0x24];
	GFxCompactedFont<GPodBVector<unsigned char, 12> > mFont; // 0x38
	unsigned char unknown70[0x7C - 0x70];
	int unknown7C;                // 0x7C, slots 13 and 15
};

#endif
