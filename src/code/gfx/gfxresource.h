// The resources and character definitions of the Scaleform GFx library inside the engine DLL (class names from the RTTI;
// method and member names are guesses).
#ifndef GFX_GFXRESOURCE_H
#define GFX_GFXRESOURCE_H

#include "code/gfx/gfxresourcekey.h"
#include "code/gfx/grect.h"

// What a resource library keeps (vftable 0x10E8DF68, three slots)
class GFxResource : public GNewOverrideBase
{
public:
	virtual ~GFxResource()
	{
	}
	// slot 1: an empty key
	virtual GFxResourceKey GetKey();
	// slot 2
	virtual unsigned int GetResourceTypeCode() const;

	unsigned char unknown04[0x0C - 0x04];
};

// The definition of a character of a movie (vftable 0x10E8E4E8, nine slots)
class GFxCharacterDef : public GFxResource
{
public:
	// slot 3
	virtual void Display(void* context, void* character);
	// slot 4
	virtual bool DefPointTestLocal(const void* point, bool testShape, const void* character) const;
	// slots 5 and 6
	virtual GRectF GetBoundsLocal() const;
	virtual GRectF GetRectBoundsLocal() const;
	// slot 7
	virtual unsigned int GetVersion() const;
	// slot 8
	virtual void* CreateCharacterInstance(void* parent, unsigned int id, void* binding);

	unsigned int mCharacterId; // 0x0C
};

// The base of the shape definitions (vftable 0x10E8E514, seventeen slots)
class GFxShapeBaseCharacterDef : public GFxCharacterDef
{
public:
	virtual unsigned int GetResourceTypeCode() const;
	virtual void Display(void* context, void* character) = 0;
	virtual GRectF GetBoundsLocal() const = 0;
	virtual GRectF GetRectBoundsLocal() const = 0;
	// slot 9
	virtual void SetBound(const GRectF& bound) = 0;
	virtual void Unknown28(float screenScale, void* renderer) = 0;
	virtual void Unknown2C(void* info) = 0;
	virtual void Unknown30(void* consumer, float curveError) = 0;
	virtual void Unknown34(void* consumer) = 0;
	virtual bool IsEqualShape(GFxShapeBaseCharacterDef& other) = 0;
	// slots 15 and 16
	virtual const class GFxShapeBase* GetShape() const = 0;
	virtual class GFxShapeBase* GetShape() = 0;
};

#endif
