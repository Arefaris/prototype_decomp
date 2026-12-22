// The characters of the Scaleform GFx library inside the engine DLL that the script can reach (class names from the
// RTTI; method and member names are guesses, most slots go by their offset in the vftable).
#ifndef GFX_GFXASCHARACTER_H
#define GFX_GFXASCHARACTER_H

#include "code/gfx/gfxcharacter.h"

class GASValue;
class GASEnvironment;
class GASFunctionRef;
class GASObject;
struct GASStringContext;

// The part of a character that the script sees as an object (vftable 0x10E950CC, twenty one slots)
class GASObjectInterface
{
public:
	// 0x10A35010: gives the __proto__ back
	virtual ~GASObjectInterface();
	virtual const char* GetTextValue(GASEnvironment* environment) const;
	virtual int GetObjectType() const;
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3) = 0;
	virtual bool Object10(GASEnvironment* environment, void* name, void* value) = 0;
	virtual bool Object14(void* argument0, void* argument1, void* argument2) = 0;
	virtual bool Object18(void* argument0, void* argument1) = 0;
	virtual bool Object1C(void* argument0, void* argument1, void* argument2) = 0;
	virtual bool Object20(void* argument0, void* argument1, void* argument2) = 0;
	virtual bool Object24(void* argument0, void* argument1, void* argument2) = 0;
	virtual bool Object28(void* argument0, void* argument1, void* argument2, void* argument3) = 0;
	virtual bool Object2C(GASStringContext* context, void* name, void* value) = 0;
	virtual GASFunctionRef Object30();
	virtual void Object34(void* argument0, void* argument1) = 0;
	virtual GASFunctionRef Object38(GASEnvironment* environment);
	// slots 15 - 17
	virtual bool Object3C();
	virtual bool Object40();
	virtual void Object44(int argument0, int argument1, int argument2);
	virtual bool Object48(void* argument0, void* argument1, void* argument2);
	virtual bool Object4C(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual bool Object50(void* argument0, void* argument1);

	// 0x10A343E0: the sprite this is, or nothing
	GFxASCharacter* ToSprite();
	// 0x10A34440: the same, typed as the sprite
	class GFxSprite* ToGFxSprite();

	GASObject* mProto; // 0x04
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
	virtual int GetObjectType() const;
	virtual bool Unknown98() const;
	virtual void Unknown9C(unsigned char argument);
	virtual unsigned char UnknownA0() const;

	// slot 41
	virtual void UnknownA4(bool visible);
	virtual void* UnknownA8() const;
	virtual void UnknownAC() = 0;
	virtual bool UnknownB0() const;
	virtual bool UnknownB4() const;
	virtual bool UnknownB8() const;
	virtual void UnknownBC(int argument0, int argument1, int argument2);
	virtual void UnknownC0(int argument0, int argument1, int argument2);
	virtual void UnknownC4();
	virtual bool UnknownC8(int argument0, int argument1);
	virtual GRectF UnknownCC() const;
	virtual void UnknownD0(GFxASCharacter& source);
	virtual int UnknownD4() const;
	virtual int UnknownD8() const;
	virtual bool UnknownDC(const GFxEventId& event);
	virtual int UnknownE0(int argument0, int argument1);
	virtual void SetCallback(void (__cdecl* function)(void* data), void* data);
	virtual void CallCallback();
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
	virtual void Unknown118();
	virtual void Unknown11C();
	virtual int Unknown120() const;

	virtual void Unknown04();
	virtual void Unknown18(int argument);
	virtual void Unknown24(int argument);
	virtual void Unknown74();
	virtual bool Object0C(GASStringContext* context, void* argument1, void* argument2, void* argument3);
	virtual bool Object10(GASEnvironment* environment, void* name, void* value);
	virtual bool Object14(void* argument0, void* argument1, void* argument2);
	virtual bool Object18(void* argument0, void* argument1);
	virtual bool Object1C(void* argument0, void* argument1, void* argument2);
	virtual bool Object20(void* argument0, void* argument1, void* argument2);
	virtual bool Object24(void* argument0, void* argument1, void* argument2);
	virtual bool Object28(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual bool Object2C(GASStringContext* context, void* name, void* value);
	virtual void Object34(void* argument0, void* argument1);
	virtual bool Object48(void* argument0, void* argument1, void* argument2);
	virtual bool Object4C(void* argument0, void* argument1, void* argument2, void* argument3);
	virtual bool Object50(void* argument0, void* argument1);

	// 0x10A0B560
	void Unknown10A0B560();
	// 0x10A0B920
	void Unknown10A0B920(class GString* path) const;
	// 0x10A0E880
	GFxImportData* Unknown10A0E880();
	// 0x10A0FD80: the number of the built in member that a name names, or -1
	int FindBuiltinMember(void* name);

	int mUnknown74;                 // 0x74
	GFxASCharacterData* mData;      // 0x78
	int mUnknown7C;                 // 0x7C
	unsigned char unknown80[0x8C - 0x80];
	unsigned short mASFlags;        // 0x8C
	unsigned char mUnknown8E;       // 0x8E
	unsigned char mUnknown8F;       // 0x8F
	Callback mCallback;             // 0x90
};

#endif
