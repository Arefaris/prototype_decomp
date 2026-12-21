// The characters of the Scaleform GFx library inside the engine DLL that the script can reach (class names from the
// RTTI; method and member names are guesses, most slots go by their offset in the vftable).
#ifndef GFX_GFXASCHARACTER_H
#define GFX_GFXASCHARACTER_H

#include "code/gfx/gfxcharacter.h"

// The part of a character that the script sees as an object (vftable 0x10E950CC, twenty one slots)
class GASObjectInterface
{
public:
	virtual ~GASObjectInterface()
	{
	}
	virtual int Object04(int argument);
	virtual int GetObjectType() const;
	virtual bool Object0C(int argument0, int argument1, int argument2);
	virtual bool Object10(int argument0, int argument1, int argument2);
	virtual void Object14();
	virtual void Object18();
	virtual void Object1C();
	virtual void Object20();
	virtual void Object24();
	virtual void Object28();
	virtual void Object2C();
	virtual void Object30();
	virtual void Object34();
	virtual void Object38();
	// slots 15 - 17
	virtual bool Object3C();
	virtual bool Object40();
	virtual void Object44(int argument0, int argument1, int argument2);
	virtual void Object48();
	virtual void Object4C();
	virtual void Object50();

	int mUnknown04; // 0x04
	int mUnknown08;
};

// The character with a script object (vftable 0x10E94FA4, seventy three slots)
class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
public:
	struct Callback
	{
		void (__cdecl* mFunction)(void* data);
		void* mData;
	};

	virtual void* Unknown08();
	virtual bool Unknown0C();
	virtual int Unknown10();
	virtual bool Unknown14();
	virtual void Unknown1C(int argument);
	virtual GFxASCharacter* Unknown58() const;
	virtual int Unknown94() const;
	virtual bool Unknown98() const;
	virtual void Unknown9C(int argument);
	virtual unsigned char UnknownA0() const;

	// slot 41
	virtual void UnknownA4(bool visible);
	virtual void* UnknownA8() const;
	virtual void UnknownAC() = 0;
	virtual bool UnknownB0() const;
	virtual bool UnknownB4() const;
	virtual bool UnknownB8() const;
	virtual void UnknownBC(int argument0, int argument1, int argument2);
	virtual void UnknownC0();
	virtual void UnknownC4();
	virtual bool UnknownC8(int argument0, int argument1);
	virtual GRectF UnknownCC() const;
	virtual void UnknownD0();
	virtual int UnknownD4() const;
	virtual int UnknownD8() const;
	virtual bool UnknownDC(const GFxEventId& event);
	virtual int UnknownE0(int argument0, int argument1);
	virtual void SetCallback(void (__cdecl* function)(void* data), void* data);
	virtual void CallCallback();
	virtual int UnknownEC() const;
	virtual void UnknownF0();
	virtual void UnknownF4();
	virtual bool UnknownF8(int argument0, int argument1);
	virtual bool UnknownFC(int argument0, int argument1);
	virtual int Unknown100() const;
	virtual bool Unknown104(int argument0, int argument1, int argument2);
	virtual void Unknown108(int argument);
	virtual void Unknown10C(int argument);
	virtual bool Unknown110(int argument);
	virtual void Unknown114();
	virtual void Unknown118();
	virtual void Unknown11C();
	virtual int Unknown120() const;

	// 0x10A0B560
	void Unknown10A0B560();
	// 0x10A0E880
	GFxImportData* Unknown10A0E880();

	GFxASCharacterData* mData;      // 0x78
	int mUnknown7C;                 // 0x7C
	unsigned char unknown80[0x8C - 0x80];
	unsigned short mASFlags;        // 0x8C
	unsigned char mUnknown8E;       // 0x8E
	unsigned char unknown8F;
	Callback mCallback;             // 0x90
};

#endif
