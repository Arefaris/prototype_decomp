// The shapes of the Scaleform GFx library inside the engine DLL (see gfxshape.h).
#include "code/gfx/gfxshape.h"

// FUNCTION: ENGINE 0x1097FD50
GRectF GFxConstShapeCharacterDef::GetRectBoundsLocal() const
{
	return mShape.GetBound();
}

// FUNCTION: ENGINE 0x1097FD70
void GFxConstShapeCharacterDef::SetBound(const GRectF& bound)
{
	mShape.SetBound(bound);
}

// FUNCTION: ENGINE 0x1097FD80
void* GFxConstShapeCharacterDef::GetPathData()
{
	return mShape.GetPathData();
}

// FUNCTION: ENGINE 0x1097FD90
int GFxConstShapeCharacterDef::IsWritable() const
{
	return mShape.IsWritable();
}

// FUNCTION: ENGINE 0x1097FDA0
void GFxConstShapeCharacterDef::Unknown50(unsigned int* first, unsigned int* second)
{
	mShape.Unknown48(first, second);
}

// FUNCTION: ENGINE 0x1097FDB0
const GFxShapeBase* GFxConstShapeCharacterDef::GetShape() const
{
	return &mShape;
}

// FUNCTION: ENGINE 0x1097FDC0
GFxShapeBase* GFxConstShapeCharacterDef::GetShape()
{
	return &mShape;
}

// FUNCTION: ENGINE 0x1097FE40
GRectF GFxConstShapeCharacterDef::GetBoundsLocal() const
{
	return mShape.mBound;
}

// FUNCTION: ENGINE 0x10986700
GRectF GFxShapeCharacterDef::GetRectBoundsLocal() const
{
	return mShape.GetBound();
}

// FUNCTION: ENGINE 0x10986720
void GFxShapeCharacterDef::SetBound(const GRectF& bound)
{
	mShape.SetBound(bound);
}

// FUNCTION: ENGINE 0x10986730
void* GFxShapeCharacterDef::GetPathData()
{
	return mShape.GetPathData();
}

// FUNCTION: ENGINE 0x10986740
int GFxShapeCharacterDef::IsWritable() const
{
	return mShape.IsWritable();
}

// FUNCTION: ENGINE 0x10986750
void GFxShapeCharacterDef::Unknown50(unsigned int* first, unsigned int* second)
{
	mShape.Unknown48(first, second);
}

// FUNCTION: ENGINE 0x10986760
const GFxShapeBase* GFxShapeCharacterDef::GetShape() const
{
	return &mShape;
}

// FUNCTION: ENGINE 0x10986770
GFxShapeBase* GFxShapeCharacterDef::GetShape()
{
	return &mShape;
}

// FUNCTION: ENGINE 0x109867D0
GRectF GFxShapeCharacterDef::GetBoundsLocal() const
{
	return mShape.mBound;
}

// FUNCTION: ENGINE 0x10990D10
int GFxConstShapeNoStyles::IsWritable() const
{
	return 0;
}

// FUNCTION: ENGINE 0x10991100
const void* GFxShapeBase::GetFillStyles(unsigned int* count) const
{
	*count = 0;
	return 0;
}

// FUNCTION: ENGINE 0x10991110
const void* GFxShapeBase::GetLineStyles(unsigned int* count) const
{
	*count = 0;
	return 0;
}

// FUNCTION: ENGINE 0x10991120
void GFxShapeBase::GetStyleArrays(const void** fills, unsigned int* fillCount, const void** lines,
	unsigned int* lineCount) const
{
	*fills = 0;
	*fillCount = 0;
	*lines = 0;
	*lineCount = 0;
}

// FUNCTION: ENGINE 0x10991150
void GFxShapeBase::GetStyles(GFxShapeStyles* styles) const
{
	styles->mFillStyles = 0;
	styles->mLineStyles = 0;
	styles->mFillCount = 0;
	styles->mLineCount = 0;
}

// FUNCTION: ENGINE 0x109929B0
void GFxShapeNoStyles::Unknown48(unsigned int* first, unsigned int* second)
{
	if (first)
	{
		*first = mPathCount;
	}
	if (second)
	{
		*second = mPathSize;
	}
}

// FUNCTION: ENGINE 0x10992DB0
void* GFxShapeCharacterDef::CreatePathIterator()
{
	return mShape.CreatePathIterator();
}

// FUNCTION: ENGINE 0x10992DC0
void* GFxConstShapeCharacterDef::CreatePathIterator()
{
	return mShape.CreatePathIterator();
}

// FUNCTION: ENGINE 0x109961B0
void GFxShapeBase::SetBound(const GRectF& bound)
{
}

// FUNCTION: ENGINE 0x109961C0
GFxShapeCache* GFxShapeBase::GetCache()
{
	return 0;
}

// FUNCTION: ENGINE 0x109961D0
void GFxShapeBase::SetMaxStrokeExtent(float extent)
{
}

// FUNCTION: ENGINE 0x109961E0
float GFxShapeBase::GetMaxStrokeExtent() const
{
	return 100.0f;
}

// FUNCTION: ENGINE 0x109961F0
GRectF GFxShapeBase::GetBound() const
{
	return mBound;
}

// FUNCTION: ENGINE 0x10996570
void GFxShapeCharacterDef::Unknown2C(void* info)
{
	mShape.GFxShapeWithStyles::Unknown14(info);
}

// FUNCTION: ENGINE 0x10996580
void GFxShapeCharacterDef::Unknown34(void* consumer)
{
	mShape.GFxShapeWithStyles::Unknown1C(consumer);
}

// FUNCTION: ENGINE 0x10996590
bool GFxShapeCharacterDef::IsEqualShape(GFxShapeBaseCharacterDef& other)
{
	return mShape.GFxShapeWithStyles::IsEqualGeometry(*other.GetShape());
}

// FUNCTION: ENGINE 0x109965B0
void GFxConstShapeCharacterDef::Unknown34(void* consumer)
{
	mShape.ReadEdgesPacked(consumer);
}

// FUNCTION: ENGINE 0x109965C0
bool GFxConstShapeCharacterDef::IsEqualShape(GFxShapeBaseCharacterDef& other)
{
	return mShape.CompareEdges(*other.GetShape());
}

// FUNCTION: ENGINE 0x10997BE0
void GFxConstShapeCharacterDef::Unknown2C(void* info)
{
	mShape.GFxConstShapeWithStyles::Unknown14(info);
}

// FUNCTION: ENGINE 0x1099A090
bool GFxConstShapeNoStyles::Unknown10(const void* matrix, float error, const void* renderer, const void* info)
{
	return TestWithStrokes(matrix, error, renderer, info, 100.0f);
}

// FUNCTION: ENGINE 0x1099A0C0
void GFxConstShapeNoStyles::Unknown18(void* consumer, float curveError)
{
	ReadEdges(consumer, curveError);
}

// FUNCTION: ENGINE 0x1099A110
bool GFxShapeNoStyles::Unknown10(const void* matrix, float error, const void* renderer, const void* info)
{
	return TestWithStrokes(matrix, error, renderer, info, 100.0f);
}

// FUNCTION: ENGINE 0x1099A140
void GFxShapeNoStyles::Unknown18(void* consumer, float curveError)
{
	ReadEdges(consumer, curveError);
}

// FUNCTION: ENGINE 0x1099A160
bool GFxConstShapeWithStyles::Unknown10(const void* matrix, float error, const void* renderer, const void* info)
{
	return TestWithStrokes(matrix, error, renderer, info, mMaxStrokeExtent);
}

// FUNCTION: ENGINE 0x1099A190
bool GFxShapeWithStyles::Unknown10(const void* matrix, float error, const void* renderer, const void* info)
{
	return TestWithStrokes(matrix, error, renderer, info, mMaxStrokeExtent);
}

// FUNCTION: ENGINE 0x1099A1C0
void GFxShapeCharacterDef::Unknown30(void* consumer, float curveError)
{
	mShape.ReadEdges(consumer, curveError);
}

// FUNCTION: ENGINE 0x1099A1E0
void GFxShapeCharacterDef::Unknown28(float screenScale, void* renderer)
{
	mShape.TessellateShape(screenScale, renderer, 100.0f);
}

// FUNCTION: ENGINE 0x1099A210
void GFxConstShapeCharacterDef::Unknown30(void* consumer, float curveError)
{
	mShape.ReadEdges(consumer, curveError);
}

// FUNCTION: ENGINE 0x1099A230
void GFxConstShapeCharacterDef::Unknown28(float screenScale, void* renderer)
{
	mShape.TessellateShape(screenScale, renderer, 100.0f);
}

// FUNCTION: ENGINE 0x1099A910
void* GFxShapeNoStyles::GetPathData()
{
	return &mPathData;
}

// FUNCTION: ENGINE 0x1099A920
int GFxShapeNoStyles::IsWritable() const
{
	return 1;
}

// FUNCTION: ENGINE 0x1099A970
GFxShapeCache* GFxConstShapeWithStyles::GetCache()
{
	if (!mCache)
	{
		mCache = new GFxShapeCache;
	}
	return mCache;
}

// FUNCTION: ENGINE 0x1099AB40
void GFxShapeWithStyles::SetMaxStrokeExtent(float extent)
{
	mMaxStrokeExtent = extent;
}

// FUNCTION: ENGINE 0x1099AB50
float GFxShapeWithStyles::GetMaxStrokeExtent() const
{
	return mMaxStrokeExtent;
}

// FUNCTION: ENGINE 0x1099AB80
const void* GFxShapeWithStyles::GetFillStyles(unsigned int* count) const
{
	*count = mFills.mSize;
	return mFills.GetData();
}

// FUNCTION: ENGINE 0x1099ABA0
const void* GFxShapeWithStyles::GetLineStyles(unsigned int* count) const
{
	*count = mLines.mSize;
	return mLines.GetData();
}

// FUNCTION: ENGINE 0x1099ABC0
void GFxShapeWithStyles::GetStyleArrays(const void** fills, unsigned int* fillCount, const void** lines,
	unsigned int* lineCount) const
{
	*fillCount = mFills.mSize;
	*lineCount = mLines.mSize;
	*fills = mFills.GetData();
	*lines = mLines.GetData();
}

// FUNCTION: ENGINE 0x1099AC10
void GFxShapeWithStyles::GetStyles(GFxShapeStyles* styles) const
{
	styles->mFillCount = mFills.mSize;
	styles->mLineCount = mLines.mSize;
	styles->mFillStyles = styles->mFillCount > 0 ? mFills.mData : 0;
	styles->mLineStyles = styles->mLineCount > 0 ? mLines.mData : 0;
}

// FUNCTION: ENGINE 0x1099AC50
GRectF GFxShapeWithStyles::GetBound() const
{
	return mRectBound;
}

// FUNCTION: ENGINE 0x1099AC80
void GFxShapeWithStyles::SetBound(const GRectF& bound)
{
	mRectBound = bound;
}

// FUNCTION: ENGINE 0x1099ACB0
GFxShapeCache* GFxShapeWithStyles::GetCache()
{
	if (!mCache)
	{
		mCache = new GFxShapeCache;
	}
	return mCache;
}

// FUNCTION: ENGINE 0x1099AE70
void GFxShapeCharacterDef::Display(void* context, void* character)
{
	mShape.Display(context, character);
}

// FUNCTION: ENGINE 0x1099AE80
bool GFxShapeCharacterDef::DefPointTestLocal(const void* point, bool testShape, const void* character) const
{
	return mShape.GFxShapeWithStyles::DefPointTestLocal(point, testShape, character);
}

// FUNCTION: ENGINE 0x1099AE90
void GFxConstShapeCharacterDef::Display(void* context, void* character)
{
	mShape.Display(context, character);
}

// FUNCTION: ENGINE 0x1099AEA0
bool GFxConstShapeCharacterDef::DefPointTestLocal(const void* point, bool testShape, const void* character) const
{
	return mShape.GFxConstShapeWithStyles::DefPointTestLocal(point, testShape, character);
}

// FUNCTION: ENGINE 0x1099AED0
void* GFxConstShapeNoStyles::GetPathData()
{
	return mPackedData;
}

// FUNCTION: ENGINE 0x1099AFF0
const void* GFxConstShapeWithStyles::GetFillStyles(unsigned int* count) const
{
	*count = mFillCount;
	return mFills;
}

// FUNCTION: ENGINE 0x1099B000
const void* GFxConstShapeWithStyles::GetLineStyles(unsigned int* count) const
{
	*count = mLineCount;
	return mLines;
}

// FUNCTION: ENGINE 0x1099B010
void GFxConstShapeWithStyles::GetStyleArrays(const void** fills, unsigned int* fillCount, const void** lines,
	unsigned int* lineCount) const
{
	*fills = mFills;
	*fillCount = mFillCount;
	*lines = mLines;
	*lineCount = mLineCount;
}

// FUNCTION: ENGINE 0x1099B040
void GFxConstShapeWithStyles::GetStyles(GFxShapeStyles* styles) const
{
	styles->mFillStyles = mFills;
	styles->mLineStyles = mLines;
	styles->mFillCount = mFillCount;
	styles->mLineCount = mLineCount;
}

// FUNCTION: ENGINE 0x1099B060
void GFxConstShapeWithStyles::SetMaxStrokeExtent(float extent)
{
	mMaxStrokeExtent = extent;
}

// FUNCTION: ENGINE 0x1099B070
float GFxConstShapeWithStyles::GetMaxStrokeExtent() const
{
	return mMaxStrokeExtent;
}

// FUNCTION: ENGINE 0x1099B080
GRectF GFxConstShapeWithStyles::GetBound() const
{
	return mRectBound;
}

// FUNCTION: ENGINE 0x1099B0A0
void GFxConstShapeWithStyles::SetBound(const GRectF& bound)
{
	mRectBound = bound;
}
