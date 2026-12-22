// The sprite and the button of a movie of the Scaleform GFx library inside the engine DLL (class names from the RTTI;
// method and member names are guesses, most slots go by their offset in the vftable).
#ifndef GFX_GFXSPRITE_H
#define GFX_GFXSPRITE_H

#include "code/gfx/gasobject.h"

// A sprite on the stage (vftables 0x10E93F34 and 0x10E93ECC, eighty and twenty one slots)
class GFxSprite : public GFxASCharacter
{
public:
	virtual GRectF GetBounds(const GMatrix2D& matrix) const;
	virtual GRectF GetRectBounds(const GMatrix2D& matrix) const;
	virtual bool PointTestLocal(const void* point, unsigned char mask) const;
	virtual int Unknown34(int argument0, int argument1, int argument2);
	virtual int Unknown38();
	virtual void Unknown3C();
	virtual GFxMovieRoot* GetMovieRoot() const;
	virtual GFxCharacterDef* GetCharacterDef() const;
	virtual void* Unknown48() const;
	virtual void* Unknown4C() const;
	virtual GFxASCharacter* Unknown50(int level) const;
	virtual GFxCharacter* Unknown54() const;
	virtual GFxASCharacter* Unknown58() const;
	virtual GFxASCharacter* Unknown5C() const;
	virtual void Display(void* context);
	virtual void Unknown64();
	virtual void Unknown68(bool value, int argument1);
	virtual bool OnEvent(const GFxEventId& event);
	virtual void Unknown70();
	virtual void Unknown74();
	virtual bool Unknown78(const GFxEventId& event, int argument);
	virtual bool Unknown84(const GFxEventId& event);
	virtual bool Unknown88(const GFxEventId& event, int argument);
	virtual int GetObjectType() const;
	virtual void Unknown9C(unsigned char argument);
	virtual void UnknownA4(bool visible);
	virtual void UnknownAC();
	virtual bool UnknownB4() const;
	virtual void UnknownBC(int argument0, int argument1, int argument2);
	virtual void UnknownC4();
	virtual bool UnknownC8(int argument0, int argument1);
	virtual void UnknownD0(GFxASCharacter& source);
	virtual int UnknownD4() const;
	virtual int UnknownD8() const;
	virtual bool UnknownDC(const GFxEventId& event);
	virtual int UnknownE0(int argument0, int argument1);
	virtual int UnknownEC() const;
	virtual void UnknownF0();
	virtual bool UnknownF4(int member, GASValue* value, bool argument);
	virtual bool UnknownF8(int argument0, int argument1);
	virtual bool UnknownFC(int argument0, int argument1);
	virtual int Unknown100() const;
	virtual bool Unknown104(const char* label, unsigned int* frame, bool translateNumbers);
	virtual void Unknown108(int argument);
	virtual void Unknown10C(int argument);
	virtual bool Unknown110(int argument);
	virtual bool Unknown114(const GFxEventId& event);
	virtual int Unknown120() const;

	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
	virtual bool Object18(void* argument0, void* argument1);
	virtual bool Object20(void* argument0, void* argument1, void* argument2);
	virtual bool Object28(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual bool Object2C(GASStringContext* context, void* name, void* value);

	// slots 73 - 79
	virtual void Unknown124(int argument);
	virtual int Unknown128() const;
	virtual void Unknown12C(int argument);
	virtual void Unknown130();
	virtual void Unknown134();
	virtual void Unknown138();
	virtual void Unknown13C(int argument);

	// 0x109F8900: the movie has to be drawn again
	void Unknown9F8900();
	// 0x109FAFD0: where the movie's list of sprites keeps this one, or -1
	int Unknown9FAFD0() const;
	// 0x109FC780
	bool Unknown9FC780() const;
	// 0x10A02940
	void Unknown10A02940(bool value);
	// 0x109F8500
	void Unknown9F8500(bool value);
	// 0x109FA6D0
	bool Unknown9FA6D0(GASEnvironment* environment, GASStringContext* context, void* name, void* value);

	GFxSpriteDef* mDef;             // 0x98
	GFxMovieRoot* mRoot;            // 0x9C
	int mUnknownA0;                 // 0xA0
	// what stands on the sprite's own stage
	struct Child
	{
		void* mUnknown00;
		GFxCharacter* mCharacter;
	}* mChildren;                   // 0xA4
	int mChildCount;                // 0xA8
	unsigned char unknownAC[0xB0 - 0xAC];
	int mUnknownB0;                 // 0xB0
	int mUnknownB4;                 // 0xB4
	unsigned char unknownB8[0xC4 - 0xB8];
	unsigned char mUnknownC4[0x1A8 - 0xC4];
	int mUnknown1A8;                // 0x1A8
	struct
	{
		unsigned char unknown00[0x1C];
		void* mUnknown1C;
	}* mUnknown1AC;                 // 0x1AC
	GPtr<GASMovieClipObject> mASObject; // 0x1B0
	unsigned char unknown1B4[0x1BC - 0x1B4];
	int mUnknown1BC;                // 0x1BC
	unsigned char unknown1C0[0x1C8 - 0x1C0];
	unsigned char mSpriteFlags;     // 0x1C8
};

// A button on the stage (vftables 0x10E945DC and 0x10E94574)
class GFxButtonCharacter : public GFxASCharacter
{
public:
	virtual GRectF GetBounds(const GMatrix2D& matrix) const;
	virtual GRectF GetRectBounds(const GMatrix2D& matrix) const;
	virtual bool PointTestLocal(const void* point, unsigned char mask) const;
	virtual int Unknown34(int argument0, int argument1, int argument2);
	virtual int Unknown38();
	virtual void Unknown3C();
	virtual GFxCharacterDef* GetCharacterDef() const;
	virtual void Display(void* context);
	virtual void Unknown64();
	virtual void Unknown68(bool value, int argument1);
	virtual bool Unknown78(const GFxEventId& event, int argument);
	virtual int GetObjectType() const;
	virtual void Unknown9C(unsigned char argument);
	virtual void UnknownAC();
	virtual void UnknownC4();
	virtual bool UnknownC8(int argument0, int argument1);
	virtual GRectF UnknownCC() const;
	virtual int UnknownD4() const;
	virtual int UnknownD8() const;
	virtual bool UnknownDC(const GFxEventId& event);
	virtual int UnknownEC() const;
	virtual void UnknownF0();
	virtual bool UnknownF4(int member, GASValue* value, bool argument);
	virtual int Unknown120() const;

	virtual bool Object10(GASEnvironment* environment, void* name, void* value);

	// slots 73 and 74
	virtual GRectF Unknown124(const GMatrix2D& matrix, int record) const;
	virtual void Unknown128(int argument0, int argument1);

	GFxCharacterDef* mDef;          // 0x98
	int mUnknown9C;                 // 0x9C
	GFxCharacter** mRecords;        // 0xA0
	unsigned int mRecordCount;      // 0xA4
	unsigned char unknownA8[0xAC - 0xA8];
	int mUnknownAC;                 // 0xAC
	int mUnknownB0;                 // 0xB0
	int mUnknownB4;                 // 0xB4
	int mUnknownB8;                 // 0xB8
};

#endif
