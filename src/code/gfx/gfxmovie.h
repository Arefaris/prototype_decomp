// The movie definitions of the Scaleform GFx library inside the engine DLL: the movie read from a file, the timelines
// of its sprites and the view of it that the player is handed (class names from the RTTI; method and member names are
// guesses).
#ifndef GFX_GFXMOVIE_H
#define GFX_GFXMOVIE_H

#include "code/gfx/gfxresource.h"
#include "code/gfx/gfxsharedstate.h"

// 0x10986B10: a length in twentieths of a pixel as pixels
float GFxTwipsToPixels(float twips);

// The tags of one frame
struct GFxFrame
{
	GFxFrame()
	{
	}
	GFxFrame(const GFxFrame& other)
	{
		mTags = other.mTags;
		mCount = other.mCount;
	}
	GFxFrame& operator=(const GFxFrame& other)
	{
		mTags = other.mTags;
		mCount = other.mCount;
		return *this;
	}

	void* mTags;
	unsigned int mCount;
};

// 0x10989D60: the frame a label (or the digits of a number) names
bool GFxGetLabeledFrame(void* labels, const char* label, unsigned int* frame, bool translateNumbers);

// What is read of a movie file
class GFxMovieDataDefLoadData
{
public:
	// 0x10985310 / 0x10985390 / 0x109853E0 / 0x10989EF0
	int Unknown10985310();
	GFxFrame GetPlaylist(int frame) const;
	bool GetInitActions(GFxFrame* actions, int frame) const;
	bool GetLabeledFrame(const char* label, unsigned int* frame, bool translateNumbers) const;

	unsigned char unknown00[0x20];
	GString mFileURL;            // 0x20
	unsigned int mSWFFlags;      // 0x24
	unsigned int mVersion;       // 0x28
	GRectF mFrameRect;           // 0x2C
	float mFrameRate;            // 0x3C
	unsigned int mFrameCount;    // 0x40
	unsigned int mUnknown44;     // 0x44
	struct Array
	{
		const Array* GetIfSet() const
		{
			return mData ? this : 0;
		}

		void* mData;
		unsigned int mSize;
	} mMetadata;                 // 0x48
	unsigned char unknown50[0x64 - 0x50];
	unsigned int mFileAttributes; // 0x64
	unsigned char unknown68[0x74 - 0x68];
	unsigned int mUnknown74;     // 0x74
};

// The base of a timeline: the frames of a movie or of a sprite
class GFxTimelineDef : public GFxCharacterDef
{
public:
	// slots 9 - 12
	virtual unsigned int GetFrameCount() const = 0;
	virtual GFxFrame GetPlaylist(int frame) const = 0;
	virtual bool GetInitActions(GFxFrame* actions, int frame) const = 0;
	virtual bool GetLabeledFrame(const char* label, unsigned int* frame, bool translateNumbers) const = 0;
};

// The definition of a movie as it is read from a file (vftable 0x10E8ED74, fifteen slots)
class GFxMovieDataDef : public GFxTimelineDef
{
public:
	virtual GFxResourceKey GetKey();
	virtual unsigned int GetResourceTypeCode() const;
	virtual unsigned int GetVersion() const;
	virtual unsigned int GetFrameCount() const;
	virtual GFxFrame GetPlaylist(int frame) const;
	virtual bool GetInitActions(GFxFrame* actions, int frame) const;
	virtual bool GetLabeledFrame(const char* label, unsigned int* frame, bool translateNumbers) const;
	// slots 13 and 14
	virtual unsigned int Unknown34() const;
	virtual unsigned int Unknown38() const;

	GFxResourceKey mKey;            // 0x10
	unsigned char unknown18[0x1C - 0x18];
	GFxMovieDataDefLoadData* mData; // 0x1C
};

// A sprite of a movie (vftable 0x10E93E5C, twenty four slots)
class GFxSpriteDef : public GFxTimelineDef
{
public:
	virtual unsigned int GetResourceTypeCode() const;
	virtual bool DefPointTestLocal(const void* point, bool testShape, const void* character) const;
	virtual unsigned int GetVersion() const;
	virtual unsigned int GetFrameCount() const;
	virtual GFxFrame GetPlaylist(int frame) const;
	virtual bool GetInitActions(GFxFrame* actions, int frame) const;
	virtual bool GetLabeledFrame(const char* label, unsigned int* frame, bool translateNumbers) const;
	// slot 13
	virtual void SetLoadingPlaylist(const GFxFrame& frame);
	virtual void Unknown38();
	// slots 15 and 16
	virtual float GetWidth() const;
	virtual float GetHeight() const;
	virtual float GetFrameRate() const;
	virtual GRectF GetFrameRect() const;
	virtual unsigned int GetLoadingFrame() const;
	virtual unsigned int GetSWFFlags() const;
	virtual void* Unknown54() const;
	virtual unsigned int Unknown58() const;
	virtual const char* GetFileURL() const;

	class GFxMovieDataDef* mMovieDef; // 0x10
	int mNamedFrames;                 // 0x14
	unsigned int mFrameCount;         // 0x18
	unsigned int mLoadingFrame;       // 0x1C
	GFxFrame* mPlaylist;              // 0x20
};

// What a movie definition that was bound keeps of the binding
struct GFxMovieBindData
{
	struct LoadingFrame
	{
		unsigned int Load() const
		{
			return mValue;
		}

		volatile unsigned int mValue;
	};

	unsigned char unknown00[0x10];
	GFxMovieDataDef* mDataDef; // 0x10
	unsigned char unknown14[0x4C - 0x14];
	LoadingFrame mLoadingFrame; // 0x4C
};

// The movie definition the player is handed (vftable 0x10E8EEA4, twenty one slots, and one of the states)
class GFxMovieDef : public GFxResource, public GFxSharedState
{
public:
	virtual unsigned int GetVersion() const = 0;
	virtual unsigned int GetLoadingFrame() const = 0;
	virtual float GetWidth() const = 0;
	virtual float GetHeight() const = 0;
	virtual unsigned int GetFrameCount() const = 0;
	virtual float GetFrameRate() const = 0;
	virtual GRectF GetFrameRect() const = 0;
	virtual unsigned int GetSWFFlags() const = 0;
	virtual const char* GetFileURL() const = 0;
	virtual void WaitForLoadFinish() = 0;
	virtual void WaitForFrame(unsigned int frame) = 0;
	virtual unsigned int GetFileAttributes() const = 0;
	virtual int Unknown3C() const = 0;
	virtual const GFxMovieDataDefLoadData::Array* GetMetadata() const = 0;
};

// (vftables 0x10E8EF14 and 0x10E8EEFC)
class GFxMovieDefImpl : public GFxMovieDef
{
public:
	virtual GFxSharedState* GetStateBagImpl() const;
	virtual unsigned int GetResourceTypeCode() const;
	virtual unsigned int GetVersion() const;
	virtual unsigned int GetLoadingFrame() const;
	virtual float GetWidth() const;
	virtual float GetHeight() const;
	virtual unsigned int GetFrameCount() const;
	virtual float GetFrameRate() const;
	virtual GRectF GetFrameRect() const;
	virtual unsigned int GetSWFFlags() const;
	virtual const char* GetFileURL() const;
	virtual void WaitForLoadFinish();
	virtual void WaitForFrame(unsigned int frame);
	virtual unsigned int GetFileAttributes() const;
	virtual int Unknown3C() const;
	virtual const GFxMovieDataDefLoadData::Array* GetMetadata() const;

	class GFxSharedStateImpl* mStateBag; // 0x10
	unsigned char unknown14[0x1C - 0x14];
	GFxMovieBindData* mBindData; // 0x1C
};

#endif
