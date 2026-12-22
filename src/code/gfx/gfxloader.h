// The loader of the Scaleform GFx library inside the engine DLL and the states and resources it works with (class names
// from the RTTI; method and member names are guesses).
#ifndef GFX_GFXLOADER_H
#define GFX_GFXLOADER_H

#include "code/gfx/gfile.h"
#include "code/gfx/gfxcharacter.h"
#include "code/gfx/gfxstate.h"
#include <stdarg.h>

// Where the library writes its messages (vftables 0x10E8D854 and 0x10E8D848)
class GFxLog : public GFxState, public GFxLogBase<GFxLog>
{
public:
	// slot 1
	virtual void LogMessageVarg(int type, const char* format, va_list arguments);
};

// Opens the files of the movies (vftable 0x10E8D8E0)
class GFxFileOpener : public GFxState
{
public:
	// slots 1 - 3
	virtual GFile* OpenFile(const char* url);
	virtual long long GetFileModifyTime(const char* url);
	virtual GFile* OpenFileEx(const char* url, GFxLog* log);
};

// Makes a loader (vftable 0x10E8DD00)
class GFxLoader : public GFxSharedState
{
public:
	virtual GFxSharedState* GetStateBagImpl() const;

	GFxSharedStateImpl* mStateBag; // 0x04
};

// The part of a loader that lives as long as what it loads (vftables 0x10E8E1D0, 0x10E8E1B8 and 0x10E8E1AC)
class GFxLoaderImpl : public GRefCountBase<GFxLoaderImpl>, public GFxSharedState, public GFxLogBase<GFxLoaderImpl>
{
public:
	virtual GFxSharedState* GetStateBagImpl() const;

	unsigned char unknown18[4];
	GFxSharedStateImpl* mStateBag; // 0x1C
};

// An image of a movie (vftable 0x10E8DFC0)
class GFxImageResource : public GFxResource
{
public:
	virtual GFxResourceKey GetKey();
	virtual unsigned int GetResourceTypeCode() const;

	GRefCountBaseImpl* mImageInfo; // 0x0C
	GFxResourceKey mKey;           // 0x10
	unsigned int mUse;             // 0x18
};

// A font of a movie
class GFxFontResource : public GFxResource
{
public:
	virtual GFxResourceKey GetKey();
	virtual unsigned int GetResourceTypeCode() const;

	unsigned char unknown0C[0x18 - 0x0C];
	GFxResourceKey mKey; // 0x18
};

// The data of a resource and what keeps count of it
class GFxResourceData
{
public:
	class DataInterface
	{
	public:
		virtual ~DataInterface()
		{
		}
		virtual void AddRef(void* data);
		virtual void Release(void* data);
	};
};

#endif
