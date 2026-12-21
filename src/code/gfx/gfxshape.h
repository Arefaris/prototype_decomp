// The shapes of the Scaleform GFx library inside the engine DLL: the edges and styles of a vector drawing, and the
// character definitions that hold one (class names from the RTTI; method and member names are guesses).
#ifndef GFX_GFXSHAPE_H
#define GFX_GFXSHAPE_H

#include "code/gfx/gfxresource.h"

// The fill and line styles of a shape, as a tesselator reads them
struct GFxShapeStyles
{
	int mUnknown00;           // 0x00
	const void* mFillStyles;  // 0x04
	const void* mLineStyles;  // 0x08
	unsigned char unknown0C[0x48 - 0x0C];
	unsigned int mFillCount;  // 0x48
	unsigned int mLineCount;  // 0x4C
};

// An array of the library (only what the shapes read is declared)
struct GFxStyleArray
{
	const void* GetData() const
	{
		return mSize > 0 ? mData : 0;
	}

	const void* mData;  // 0x00
	unsigned int mSize; // 0x04
	unsigned int mCapacity;
};

// What a shape makes on demand (12 bytes; only its zeroing is known)
class GFxShapeCache : public GNewOverrideBase
{
public:
	GFxShapeCache()
	{
		mUnknown00 = 0;
		mUnknown04 = 0;
		mUnknown08 = 0;
	}

	int mUnknown00;
	int mUnknown04;
	int mUnknown08;
};

// The base of the shapes (vftable 0x10E8F24C, twenty slots)
class GFxShapeBase : public GNewOverrideBase
{
public:
	virtual ~GFxShapeBase();
	// slot 1
	virtual GRectF GetBound() const;
	// slot 2
	virtual void SetBound(const GRectF& bound);
	virtual bool DefPointTestLocal(const void* point, bool testShape, const void* character) const = 0;
	virtual bool Unknown10(const void* matrix, float error, const void* renderer, const void* info) = 0;
	virtual void Unknown14(void* info) = 0;
	virtual void Unknown18(void* consumer, float curveError) = 0;
	virtual void Unknown1C(void* consumer) = 0;
	virtual bool IsEqualGeometry(const GFxShapeBase& other) const = 0;
	// slot 9
	virtual GFxShapeCache* GetCache();
	// slots 10 and 11
	virtual const void* GetFillStyles(unsigned int* count) const;
	virtual const void* GetLineStyles(unsigned int* count) const;
	// slot 12
	virtual void GetStyles(GFxShapeStyles* styles) const;
	// slot 13
	virtual void GetStyleArrays(const void** fills, unsigned int* fillCount, const void** lines,
		unsigned int* lineCount) const;
	// slots 14 and 15
	virtual void SetMaxStrokeExtent(float extent);
	virtual float GetMaxStrokeExtent() const;
	virtual void* GetPathData() = 0;
	virtual int IsWritable() const = 0;
	virtual void Unknown48(unsigned int* first, unsigned int* second) = 0;
	virtual void* CreatePathIterator() = 0;

	// 0x1099A730
	void Display(void* context, void* character);

	GRectF mBound;                  // 0x04
	unsigned char unknown14[0x30 - 0x14];
};

// A shape whose edges can still be changed, without styles
class GFxShapeNoStyles : public GFxShapeBase
{
public:
	virtual bool DefPointTestLocal(const void* point, bool testShape, const void* character) const;
	virtual bool Unknown10(const void* matrix, float error, const void* renderer, const void* info);
	virtual void Unknown14(void* info);
	virtual void Unknown18(void* consumer, float curveError);
	virtual void Unknown1C(void* consumer);
	virtual bool IsEqualGeometry(const GFxShapeBase& other) const;
	virtual void* GetPathData();
	virtual int IsWritable() const;
	virtual void Unknown48(unsigned int* first, unsigned int* second);
	virtual void* CreatePathIterator();

	// 0x10997FE0 / 0x109981F0 / 0x10998250
	bool TestWithStrokes(const void* matrix, float error, const void* renderer, const void* info, float strokeExtent);
	void ReadEdges(void* consumer, float curveError);
	void TessellateShape(float screenScale, void* renderer, float curveError);

	unsigned char unknown30[0x3C - 0x30]; // 0x30
	int mPathData;                  // 0x3C
	unsigned int mPathSize;         // 0x40
	unsigned int mPathCount;        // 0x44
	unsigned char unknown48[0x4C - 0x48];
};

class GFxShapeWithStyles : public GFxShapeNoStyles
{
public:
	virtual GRectF GetBound() const;
	virtual void SetBound(const GRectF& bound);
	virtual bool Unknown10(const void* matrix, float error, const void* renderer, const void* info);
	virtual GFxShapeCache* GetCache();
	virtual const void* GetFillStyles(unsigned int* count) const;
	virtual const void* GetLineStyles(unsigned int* count) const;
	virtual void GetStyles(GFxShapeStyles* styles) const;
	virtual void GetStyleArrays(const void** fills, unsigned int* fillCount, const void** lines,
		unsigned int* lineCount) const;
	virtual void SetMaxStrokeExtent(float extent);
	virtual float GetMaxStrokeExtent() const;

	GFxShapeCache* mCache;          // 0x4C
	unsigned char unknown50[0x5C - 0x50];
	GFxStyleArray mFills;           // 0x5C
	GFxStyleArray mLines;           // 0x68
	float mMaxStrokeExtent;         // 0x74
	GRectF mRectBound;              // 0x78
};

// A shape that keeps its edges packed and does not change them, without styles
class GFxConstShapeNoStyles : public GFxShapeBase
{
public:
	virtual bool DefPointTestLocal(const void* point, bool testShape, const void* character) const;
	virtual bool Unknown10(const void* matrix, float error, const void* renderer, const void* info);
	virtual void Unknown14(void* info);
	virtual void Unknown18(void* consumer, float curveError);
	virtual void Unknown1C(void* consumer);
	virtual bool IsEqualGeometry(const GFxShapeBase& other) const;
	virtual void* GetPathData();
	virtual int IsWritable() const;
	virtual void Unknown48(unsigned int* first, unsigned int* second);
	virtual void* CreatePathIterator();

	// 0x10997DA0 / 0x10997F80 / 0x10998550
	bool TestWithStrokes(const void* matrix, float error, const void* renderer, const void* info, float strokeExtent);
	void ReadEdges(void* consumer, float curveError);
	void TessellateShape(float screenScale, void* renderer, float curveError);
	// 0x10995520 / 0x10996040
	bool CompareEdges(const GFxShapeBase& other) const;
	void ReadEdgesPacked(void* consumer);

	unsigned char* mPackedData;     // 0x30
};

class GFxConstShapeWithStyles : public GFxConstShapeNoStyles
{
public:
	virtual GRectF GetBound() const;
	virtual void SetBound(const GRectF& bound);
	virtual bool Unknown10(const void* matrix, float error, const void* renderer, const void* info);
	virtual GFxShapeCache* GetCache();
	virtual const void* GetFillStyles(unsigned int* count) const;
	virtual const void* GetLineStyles(unsigned int* count) const;
	virtual void GetStyles(GFxShapeStyles* styles) const;
	virtual void GetStyleArrays(const void** fills, unsigned int* fillCount, const void** lines,
		unsigned int* lineCount) const;
	virtual void SetMaxStrokeExtent(float extent);
	virtual float GetMaxStrokeExtent() const;

	GFxShapeCache* mCache;          // 0x34
	const void* mFills;             // 0x38
	const void* mLines;             // 0x3C
	unsigned int mFillCount;        // 0x40
	unsigned int mLineCount;        // 0x44
	float mMaxStrokeExtent;         // 0x48
	GRectF mRectBound;              // 0x4C
};

// The character a shape tag defines (vftable 0x10E8EE2C)
class GFxShapeCharacterDef : public GFxShapeBaseCharacterDef
{
public:
	virtual void Display(void* context, void* character);
	virtual bool DefPointTestLocal(const void* point, bool testShape, const void* character) const;
	virtual GRectF GetBoundsLocal() const;
	virtual GRectF GetRectBoundsLocal() const;
	virtual void SetBound(const GRectF& bound);
	virtual void Unknown28(float screenScale, void* renderer);
	virtual void Unknown2C(void* info);
	virtual void Unknown30(void* consumer, float curveError);
	virtual void Unknown34(void* consumer);
	virtual bool IsEqualShape(GFxShapeBaseCharacterDef& other);
	virtual const GFxShapeBase* GetShape() const;
	virtual GFxShapeBase* GetShape();
	// slots 17 - 20
	virtual void* CreatePathIterator();
	virtual void* GetPathData();
	virtual int IsWritable() const;
	virtual void Unknown50(unsigned int* first, unsigned int* second);

	GFxShapeWithStyles mShape; // 0x10
};

// The same with a shape that is not changed (vftable 0x10E8E724)
class GFxConstShapeCharacterDef : public GFxShapeBaseCharacterDef
{
public:
	virtual void Display(void* context, void* character);
	virtual bool DefPointTestLocal(const void* point, bool testShape, const void* character) const;
	virtual GRectF GetBoundsLocal() const;
	virtual GRectF GetRectBoundsLocal() const;
	virtual void SetBound(const GRectF& bound);
	virtual void Unknown28(float screenScale, void* renderer);
	virtual void Unknown2C(void* info);
	virtual void Unknown30(void* consumer, float curveError);
	virtual void Unknown34(void* consumer);
	virtual bool IsEqualShape(GFxShapeBaseCharacterDef& other);
	virtual const GFxShapeBase* GetShape() const;
	virtual GFxShapeBase* GetShape();
	virtual void* CreatePathIterator();
	virtual void* GetPathData();
	virtual int IsWritable() const;
	virtual void Unknown50(unsigned int* first, unsigned int* second);

	GFxConstShapeWithStyles mShape; // 0x10
};

#endif
