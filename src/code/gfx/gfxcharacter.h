// The characters on the stage of the Scaleform GFx library inside the engine DLL (class names from the RTTI; method and
// member names are guesses, most slots go by their offset in the vftable).
#ifndef GFX_GFXCHARACTER_H
#define GFX_GFXCHARACTER_H

#include "code/gfx/gcolor.h"
#include "code/gfx/gmatrix.h"
#include "code/gfx/gfxmovie.h"

class GFxASCharacter;
class GFxCharacter;

// The state bag the movie keeps its states in
class GFxSharedStateImpl : public GRefCountBase<GFxSharedStateImpl>, public GFxSharedState
{
};

class GFxSprite;

// A point of floats
struct GPointF
{
	GPointF()
	{
	}
	GPointF(const GPointF& other)
	{
		x = other.x;
		y = other.y;
	}

	float x;
	float y;
};

// The part of the player's view of a movie that comes from its bases (GFxMovie, GFxMovieView: their slots are
// declared on the one class that implements them)
class GFxMovie : public GRefCountBase<GFxMovie>
{
};

class GFxMovieView : public GFxMovie
{
};

// The movie being played (vftables 0x10E936E4 and 0x10E936C8, forty nine slots; only what is reconstructed reads is
// declared)
class GFxMovieRoot : public GFxMovieView, public GFxSharedState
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

	// Where the movie is drawn
	struct Viewport
	{
		int mValues[13];
	};

	// What is known of one mouse
	struct MouseState
	{
		unsigned int mButtons;       // 0x00
		unsigned int unknown04;
		GPointF mPosition;           // 0x08
		unsigned char unknown10[0x30 - 0x10];
	};

	virtual GFxSharedState* GetStateBagImpl() const;
	// slot 1
	virtual GFxMovieDef* GetMovieDef() const;
	virtual int GetCurrentFrame() const;
	virtual int HasLooped() const;
	virtual void GotoFrame(int frame);
	virtual bool GotoLabeledFrame(const char* label, int offset);
	virtual void SetPlayState(int state);
	virtual int GetPlayState() const;
	virtual void SetVisible(bool visible);
	virtual int GetVisible() const;
	// slot 10
	virtual bool IsAvailable(const char* path) const;
	virtual bool Unknown2C(void* argument0, const char* argument1, int argument2);
	virtual bool Unknown30(void* argument0, const void* argument1, int argument2);
	virtual bool Unknown34(void* argument0, const char* argument1, void* argument2, int argument3);
	virtual bool Unknown38(void* argument0, const char* argument1, void* argument2, int argument3);
	virtual void* Unknown3C(const char* argument0);
	virtual bool Unknown40(const char* argument0, const void* argument1, unsigned int argument2);
	virtual bool Unknown44();
	virtual bool Unknown48();
	virtual bool Unknown4C();
	// slot 20
	virtual void SetViewport(const Viewport& viewport);
	virtual void GetViewport(Viewport* viewport) const;
	virtual void SetViewScaleMode(int mode);
	virtual int GetViewScaleMode() const;
	virtual void SetViewAlignment(int alignment);
	virtual int GetViewAlignment() const;
	virtual GRectF GetVisibleFrameRect() const;
	virtual GRectF GetSafeRect() const;
	virtual void SetSafeRect(const GRectF& rect);
	virtual float Advance(float deltaTime, unsigned int catchUpCount);
	// slot 30
	virtual void Display();
	virtual void SetPause(bool pause);
	virtual void SetBackgroundColor(GColor color);
	virtual void SetBackgroundAlpha(float alpha);
	virtual float GetBackgroundAlpha() const;
	virtual unsigned int HandleEvent(const void* event);
	virtual void GetMouseState(unsigned int mouse, float* x, float* y, unsigned int* buttons);
	virtual void NotifyMouseState(float x, float y, unsigned int buttons, unsigned int mouse);
	virtual bool HitTest(float x, float y, int condition, unsigned int mouse);
	virtual void SetExternalInterfaceRetVal(const void* value);
	// slot 40
	virtual void* GetUserData() const;
	virtual void SetUserData(void* data);
	virtual bool AttachDisplayCallback(const char* path, void* callback, void* data);
	virtual bool IsMovieFocused() const;
	virtual bool GetDirtyFlag(bool reset);
	virtual void SetMouseCursorCount(unsigned int count);
	virtual unsigned int GetMouseCursorCount() const;
	virtual void SetVerboseAction(bool verbose);
	virtual void SetContinueAnimation(bool continueAnimation);

	// 0x109D09C0
	void* Unknown9D09C0();
	// 0x109C5820
	bool Unknown9C5820(GFxASCharacter* character);
	// 0x109F00B0
	void Unknown9F00B0(GFxCharacter* character);
	// 0x109E7230
	GFxASCharacter* Unknown9E7230(int level);
	// 0x109E7780
	void Unknown9E7780(const void* value, void* result);

	unsigned char unknown014[0x24 - 0x14];
	GFxSprite* mLevel0;          // 0x24
	GFxMovieDef* mMovieDef;      // 0x28
	unsigned char unknown02C[0x38 - 0x2C];
	Viewport mViewport;          // 0x38
	unsigned char unknown06C[0x70 - 0x6C];
	float mScaleX;               // 0x70
	float mScaleY;               // 0x74
	float mOffsetX;              // 0x78
	float mOffsetY;              // 0x7C
	int mViewScaleMode;          // 0x80
	int mViewAlignment;          // 0x84
	GRectF mVisibleRect;         // 0x88
	GRectF mSafeRect;            // 0x98
	unsigned char unknownA8[0xC0 - 0xA8];
	GFxSharedStateImpl* mStateBag; // 0xC0
	unsigned char unknownC4[0xE4 - 0xC4];
	bool mUnknownE4;             // 0xE4
	unsigned char unknownE5[0xE8 - 0xE5];
	bool mUnknownE8;             // 0xE8
	unsigned char unknownE9[0xEC - 0xE9];
	float mUnknownEC;            // 0xEC
	unsigned char unknownF0[0x8F4 - 0xF0];
	GColor mBackgroundColor;     // 0x8F4
	unsigned char unknown8F8[0x910 - 0x8F8];
	MouseState mMouse[3];        // 0x910
	unsigned char unknown9A0[0x9B8 - 0x9A0];
	unsigned int mMouseCursorCount; // 0x9B8
	void* mUserData;             // 0x9BC
	unsigned char unknown9C0[0x9CA - 0x9C0];
	bool mUnknown9CA;            // 0x9CA
	bool mUnknown9CB;            // 0x9CB
	unsigned char unknown9CC[0x9D4 - 0x9CC];
	LogPtr mLog;                 // 0x9D4
	unsigned char unknown9D8[0x9DC - 0x9D8];
	unsigned char mExternalRetVal[0xA8C - 0x9DC]; // 0x9DC
	GFxCharacter** mUnknownA8C;  // 0xA8C
	unsigned int mUnknownA90;    // 0xA90
	unsigned char unknownA94[0xAB4 - 0xA94];
	bool mUnknownAB4;            // 0xAB4
	unsigned char unknownAB5[0xAC4 - 0xAB5];
	GWeakProxy* mUnknownAC4;     // 0xAC4
	GFxASCharacter* mUnknownAC8; // 0xAC8
	unsigned char unknownACC[0xAE6 - 0xACC];
	struct
	{
		bool IsOne() const
		{
			return mValue == 1;
		}

		unsigned char mValue;
	} mUnknownAE6;               // 0xAE6
	unsigned char unknownAE7[2];
	bool mUnknownAE9;            // 0xAE9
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

	// 0x1096A8D0 (the instantiation of GFxLog's)
	void LogError(const char* format, ...);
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
	virtual void Unknown9C(unsigned char argument);
	virtual unsigned char UnknownA0() const;

	void SetUnknown6A(bool value)
	{
		if (value)
		{
			mUnknown6A |= 1;
		}
		else
		{
			mUnknown6A &= ~1;
		}
	}

	unsigned char unknown14[0x24 - 0x14];
	GFxCharacter* mParent; // 0x24
	unsigned char unknown28[0x40 - 0x28];
	float mUnknown40; // 0x40
	float mUnknown44; // 0x44
	unsigned char unknown48[0x6A - 0x48];  // 0x48: the matrix it is placed with
	const class GMatrix2D& GetMatrix() const
	{
		return *(const class GMatrix2D*)unknown48;
	}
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
	// 0x109E3A10
	GFxStaticTextCharacter(class GFxStaticTextCharacterDef* def, void* binding, void* parent, struct GFxCharacterId id);

	virtual void Unknown20(int argument);
	// slots 10, 11, 13 and 24
	virtual GRectF GetBounds(const GMatrix2D& matrix) const;
	virtual GRectF GetRectBounds(const GMatrix2D& matrix) const;
	virtual int Unknown34(int argument0, int argument1, int argument2);
	virtual void Display(void* context);
	virtual void Unknown68(bool value, int argument1);

	unsigned char unknown70[0x13C - 0x70];
	unsigned char mFlags; // 0x13C
	unsigned char unknown13D[0x164 - 0x13D];
};

#endif
