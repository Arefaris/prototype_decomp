// The characters on the stage of the Scaleform GFx library inside the engine DLL (class names from the RTTI; method and
// member names are guesses, most slots go by their offset in the vftable).
#ifndef GFX_GFXCHARACTER_H
#define GFX_GFXCHARACTER_H

#include "code/gfx/gmatrix.h"
#include "code/gfx/gfxmovie.h"

class GFxASCharacter;
class GFxCharacter;

// The movie being played (only what the characters read is declared)
class GFxMovieRoot
{
public:
	struct LogPtr
	{
		void* Get() const
		{
			return mLog;
		}

		void* mLog;
	};

	// 0x109D09C0
	void* Unknown9D09C0();
	// 0x109F00B0
	void Unknown9F00B0(GFxCharacter* character);
	// 0x109E7230
	GFxASCharacter* Unknown9E7230(int level);

	unsigned char unknown000[0xE4];
	bool mUnknownE4;            // 0xE4
	unsigned char unknownE5[0xE8 - 0xE5];
	bool mUnknownE8;            // 0xE8
	unsigned char unknownE9[0x9CA - 0xE9];
	bool mUnknown9CA;           // 0x9CA
	unsigned char unknown9CB[0x9D4 - 0x9CB];
	LogPtr mLog;                // 0x9D4
};

// The class a library object with a log derives from (RTTI: GFxLogBase<class GFxCharacter>, ...)
template<class T>
class GFxLogBase
{
public:
	virtual ~GFxLogBase()
	{
	}
	virtual bool IsVerboseAction() const;
};

// An event that a character is told of
struct GFxEventId
{
	GFxEventId(unsigned int id)
	{
		mId = id;
		mWcharCode = 0;
		mKeyCode = 0;
		mAsciiCode = 0;
		mRollOverCount = 0xFF;
		mSpecialKeys = 0;
		mKeyboardIndex = 0;
	}

	unsigned int mId;              // 0x00
	unsigned int mWcharCode;       // 0x04
	unsigned short mKeyCode;       // 0x08
	unsigned char mAsciiCode;      // 0x0A
	unsigned char mRollOverCount;  // 0x0B
	unsigned char mSpecialKeys;    // 0x0C
	unsigned char mKeyboardIndex;  // 0x0D
};

// What a character that was imported keeps of where it came from
class GFxImportData
{
public:
	unsigned char unknown00[8];
	int mUnknown08; // 0x08
};

// What the objects of the script keep of a character
class GFxASCharacterData
{
public:
	unsigned char unknown00[0x10];
	int mUnknown10; // 0x10
};

// The base of everything that is placed on the stage (vftables 0x10E94D2C and 0x10E94D1C, forty one slots)
class GFxCharacter : public GRefCountBase<GFxCharacter>, public GFxLogBase<GFxCharacter>
{
public:
	virtual bool IsVerboseAction() const;

	// slot 1
	virtual void Unknown04();
	// slot 2
	virtual void* Unknown08();
	virtual bool Unknown0C();
	virtual int Unknown10();
	virtual bool Unknown14();
	virtual void Unknown18(int argument);
	virtual void Unknown1C(int argument);
	virtual void Unknown20(int argument);
	virtual void Unknown24(int argument);
	// slots 10 and 11
	virtual GRectF GetBounds(const GMatrix2D& matrix) const;
	virtual GRectF GetRectBounds(const GMatrix2D& matrix) const;
	virtual bool PointTestLocal(const void* point, unsigned char mask) const;
	virtual int Unknown34(int argument0, int argument1, int argument2);
	virtual int Unknown38();
	virtual void Unknown3C();
	// slot 16
	virtual GFxMovieRoot* GetMovieRoot() const;
	virtual GFxCharacterDef* GetCharacterDef() const = 0;
	// slots 18 - 21: what the parent answers
	virtual void* Unknown48() const;
	virtual void* Unknown4C() const;
	virtual GFxASCharacter* Unknown50(int level) const;
	virtual GFxCharacter* Unknown54() const;
	// slot 22
	virtual GFxASCharacter* Unknown58() const;
	virtual GFxASCharacter* Unknown5C() const;
	virtual void Display(void* context);
	virtual void Unknown64();
	virtual void Unknown68(bool value, int argument1);
	// slot 27
	virtual bool OnEvent(const GFxEventId& event);
	virtual void Unknown70();
	virtual void Unknown74();
	virtual bool Unknown78(const GFxEventId& event, int argument);
	virtual bool Unknown7C(int argument);
	virtual bool Unknown80(int argument);
	virtual bool Unknown84(const GFxEventId& event);
	virtual bool Unknown88(const GFxEventId& event, int argument);
	virtual void* Unknown8C() const;
	virtual bool Unknown90() const;
	virtual int GetObjectType() const;
	virtual bool Unknown98() const;
	virtual void Unknown9C(int argument);
	virtual unsigned char UnknownA0() const;

	unsigned char unknown14[0x24 - 0x14];
	GFxCharacter* mParent; // 0x24
	unsigned char unknown28[0x6A - 0x28];
	unsigned char mUnknown6A; // 0x6A
	unsigned char unknown6B;
};

// A character that shows its definition and has no script of its own (vftable 0x10E94DF4)
class GFxGenericCharacter : public GFxCharacter
{
public:
	virtual GRectF GetBounds(const GMatrix2D& matrix) const;
	virtual GRectF GetRectBounds(const GMatrix2D& matrix) const;
	virtual bool PointTestLocal(const void* point, unsigned char mask) const;
	virtual GFxCharacterDef* GetCharacterDef() const;
	virtual void Display(void* context);

	GFxCharacterDef* mDef; // 0x6C
};

// The text of a static text tag (vftable 0x10E9303C)
class GFxStaticTextCharacter : public GFxGenericCharacter
{
public:
	virtual void Unknown20(int argument);
	virtual void Unknown68(bool value, int argument1);

	unsigned char unknown70[0x13C - 0x70];
	unsigned char mFlags; // 0x13C
};

#endif
