// The movie definitions of the Scaleform GFx library inside the engine DLL (see gfxmovie.h).
#include "code/gfx/gfxmovie.h"
#include <math.h>

// FUNCTION: ENGINE 0x109851E0
unsigned int GFxMovieDataDef::GetResourceTypeCode() const
{
	return 0x8000;
}

// FUNCTION: ENGINE 0x109851F0
unsigned int GFxMovieDataDef::GetVersion() const
{
	return mData->mVersion;
}

// FUNCTION: ENGINE 0x10985200
unsigned int GFxMovieDataDef::Unknown34() const
{
	return mData->mUnknown74;
}

// FUNCTION: ENGINE 0x10985210
unsigned int GFxMovieDataDef::Unknown38() const
{
	return mData->mUnknown44;
}

// FUNCTION: ENGINE 0x10985220
unsigned int GFxMovieDataDef::GetFrameCount() const
{
	return mData->mFrameCount;
}

// FUNCTION: ENGINE 0x109865D0
GFxFrame GFxMovieDataDef::GetPlaylist(int frame) const
{
	return mData->GetPlaylist(frame);
}

// FUNCTION: ENGINE 0x109865F0
bool GFxMovieDataDef::GetInitActions(GFxFrame* actions, int frame) const
{
	return mData->GetInitActions(actions, frame);
}

// FUNCTION: ENGINE 0x10986AF0
unsigned int GFxMovieDefImpl::GetResourceTypeCode() const
{
	return 0x300;
}

// FUNCTION: ENGINE 0x10986BD0
unsigned int GFxMovieDefImpl::GetFrameCount() const
{
	return mBindData->mDataDef->GetFrameCount();
}

// FUNCTION: ENGINE 0x10986BE0
float GFxMovieDefImpl::GetFrameRate() const
{
	return mBindData->mDataDef->mData->mFrameRate;
}

// FUNCTION: ENGINE 0x10986BF0
float GFxMovieDefImpl::GetWidth() const
{
	const GRectF& rect = mBindData->mDataDef->mData->mFrameRect;
	return (float)ceil(GFxTwipsToPixels(rect.Right - rect.Left));
}

// FUNCTION: ENGINE 0x10986C20
float GFxMovieDefImpl::GetHeight() const
{
	const GRectF& rect = mBindData->mDataDef->mData->mFrameRect;
	return (float)ceil(GFxTwipsToPixels(rect.Bottom - rect.Top));
}

// FUNCTION: ENGINE 0x10986C50
unsigned int GFxMovieDefImpl::GetVersion() const
{
	return mBindData->mDataDef->GetVersion();
}

// FUNCTION: ENGINE 0x10986C60
unsigned int GFxMovieDefImpl::GetSWFFlags() const
{
	return mBindData->mDataDef->Unknown38();
}

// FUNCTION: ENGINE 0x10986C70
const char* GFxMovieDefImpl::GetFileURL() const
{
	return mBindData->mDataDef->mData->mFileURL.ToCStr();
}

// FUNCTION: ENGINE 0x10986C80
void GFxMovieDefImpl::WaitForLoadFinish()
{
}

// FUNCTION: ENGINE 0x10986C90
void GFxMovieDefImpl::WaitForFrame(unsigned int frame)
{
}

// FUNCTION: ENGINE 0x10986CA0
const GFxMovieDataDefLoadData::Array* GFxMovieDefImpl::GetMetadata() const
{
	return mBindData->mDataDef->mData->mMetadata.GetIfSet();
}

// FUNCTION: ENGINE 0x10986CD0
unsigned int GFxMovieDefImpl::GetFileAttributes() const
{
	return mBindData->mDataDef->mData->mFileAttributes;
}

// FUNCTION: ENGINE 0x10986DB0
GRectF GFxMovieDefImpl::GetFrameRect() const
{
	const GRectF& rect = mBindData->mDataDef->mData->mFrameRect;
	GRectF result;
	result.Left = GFxTwipsToPixels(rect.Left);
	result.Top = GFxTwipsToPixels(rect.Top);
	result.Right = GFxTwipsToPixels(rect.Right);
	result.Bottom = GFxTwipsToPixels(rect.Bottom);
	return result;
}

// FUNCTION: ENGINE 0x10986E10
unsigned int GFxMovieDefImpl::GetLoadingFrame() const
{
	return mBindData->mLoadingFrame.Load();
}

// FUNCTION: ENGINE 0x10986E20
int GFxMovieDefImpl::Unknown3C() const
{
	return mBindData->mDataDef->mData->Unknown10985310();
}

// FUNCTION: ENGINE 0x1098AB70
bool GFxMovieDataDef::GetLabeledFrame(const char* label, unsigned int* frame, bool translateNumbers) const
{
	return mData->GetLabeledFrame(label, frame, translateNumbers);
}

// FUNCTION: ENGINE 0x109F8880
bool GFxSpriteDef::DefPointTestLocal(const void* point, bool testShape, const void* character) const
{
	return false;
}

// FUNCTION: ENGINE 0x10A01660
float GFxSpriteDef::GetWidth() const
{
	return 1.0f;
}

// FUNCTION: ENGINE 0x10A01670
float GFxSpriteDef::GetHeight() const
{
	return 1.0f;
}

// FUNCTION: ENGINE 0x10A01680
unsigned int GFxSpriteDef::GetFrameCount() const
{
	return mFrameCount;
}

// FUNCTION: ENGINE 0x10A01690
unsigned int GFxSpriteDef::GetLoadingFrame() const
{
	return mLoadingFrame;
}

// FUNCTION: ENGINE 0x10A016A0
unsigned int GFxSpriteDef::GetVersion() const
{
	return mMovieDef->GetVersion();
}

// FUNCTION: ENGINE 0x10A016B0
unsigned int GFxSpriteDef::GetSWFFlags() const
{
	return mMovieDef->Unknown38();
}

// FUNCTION: ENGINE 0x10A016C0
void* GFxSpriteDef::Unknown54() const
{
	return 0;
}

// FUNCTION: ENGINE 0x10A016D0
bool GFxSpriteDef::GetLabeledFrame(const char* label, unsigned int* frame, bool translateNumbers) const
{
	return GFxGetLabeledFrame((void*)&mNamedFrames, label, frame, translateNumbers);
}

// FUNCTION: ENGINE 0x10A016F0
bool GFxSpriteDef::GetInitActions(GFxFrame* actions, int frame) const
{
	return false;
}

// FUNCTION: ENGINE 0x10A01700
unsigned int GFxSpriteDef::GetResourceTypeCode() const
{
	return 0x8400;
}

// FUNCTION: ENGINE 0x10A01710
float GFxSpriteDef::GetFrameRate() const
{
	return mMovieDef->mData->mFrameRate;
}

// FUNCTION: ENGINE 0x10A01720
unsigned int GFxSpriteDef::Unknown58() const
{
	return mMovieDef->mData->mSWFFlags;
}

// FUNCTION: ENGINE 0x10A01730
const char* GFxSpriteDef::GetFileURL() const
{
	return mMovieDef->mData->mFileURL.ToCStr();
}

// FUNCTION: ENGINE 0x10A01740
void GFxSpriteDef::SetLoadingPlaylist(const GFxFrame& frame)
{
	mPlaylist[mLoadingFrame] = frame;
}

// FUNCTION: ENGINE 0x10A01760
GFxFrame GFxSpriteDef::GetPlaylist(int frame) const
{
	return mPlaylist[frame];
}

// FUNCTION: ENGINE 0x10A01780
GRectF GFxSpriteDef::GetFrameRect() const
{
	return GRectF(0.0f, 0.0f, 1.0f, 1.0f);
}
