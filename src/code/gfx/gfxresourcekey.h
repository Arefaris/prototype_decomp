// The keys the resources of the Scaleform GFx library inside the engine DLL are looked up by: a key interface and the
// data it works on (class names from the RTTI, method names are those of the library; members are guesses).
#ifndef GFX_GFXRESOURCEKEY_H
#define GFX_GFXRESOURCEKEY_H

#include "code/gfx/grefcount.h"

// The string of the library: a pointer to the counted characters (only what the keys read is declared)
class GString
{
public:
	struct DataDesc
	{
		unsigned int mSize; // 0x00, the top bit is a flag
		int mLengthFlag;    // 0x04
		int mRefCount;      // 0x08
		char mData[1];      // 0x0C
	};

	// 0x1096C450: the empty string
	GString();
	unsigned int GetSize() const
	{
		return mData->mSize & 0x7FFFFFFF;
	}
	const char* ToCStr() const
	{
		return mData->mData;
	}
	bool operator==(const GString& other) const;

	// 0x1096C170 / 0x1096C1A0: the hash of the bytes, the second one ignoring case
	static unsigned int __stdcall BernsteinHashFunction(const void* data, unsigned int size, unsigned int seed);
	static unsigned int __stdcall BernsteinHashFunctionCIS(const void* data, unsigned int size, unsigned int seed);

	DataDesc* mData;
};

// The states a movie definition was bound with (the eight of them are what makes two definitions the same)
class GFxMovieDefBindStates : public GRefCountBase<GFxMovieDefBindStates>
{
public:
	// 0x109857D0
	unsigned int GetHashCode() const;
	// 0x109857F0
	bool operator==(const GFxMovieDefBindStates& other) const;

	void* mStates[8]; // 0x10
};

// The key data of a movie definition bound with a set of states
class GFxMovieDefImplKey : public GRefCountBase<GFxMovieDefImplKey>
{
public:
	void* mDataDef;                     // 0x10
	GFxMovieDefBindStates* mBindStates; // 0x14
};

// The key data of the definition read from a file
class GFxMovieDataDefFileKeyData : public GRefCountBase<GFxMovieDataDefFileKeyData>
{
public:
	// 0x109854A0
	bool operator==(const GFxMovieDataDefFileKeyData& other) const;

	GString mFileName;     // 0x10
	int mUnknown14;        // 0x14
	long long mModifyTime; // 0x18
	int mUnknown20;        // 0x20
	int mUnknown24;        // 0x24
};

// Where an image file is (only its name is read)
class GFxImageFileInfo : public GRefCountBase<GFxImageFileInfo>
{
public:
	int mUnknown10;    // 0x10
	int mUnknown14;    // 0x14
	GString mFileName; // 0x18
};

// The key data of an image loaded from a file
class GFxImageFileInfoKeyData : public GRefCountBase<GFxImageFileInfoKeyData>
{
public:
	int mUnknown10;              // 0x10
	int mUnknown14;              // 0x14
	GFxImageFileInfo* mFileInfo; // 0x18
};

// The key data of a font of the system
class GFxSystemFontResourceKey : public GRefCountBase<GFxSystemFontResourceKey>
{
public:
	// 0x109AAD10
	bool operator==(const GFxSystemFontResourceKey& other) const;

	int mFontFlags;    // 0x10
	GString mFontName; // 0x14
	int mUnknown18;    // 0x18
};

// A key of a resource: the interface that knows its data, and the data
class GFxResourceKey
{
public:
	// Every slot but the last is pure (vftable 0x10E8ED14, seven slots)
	class KeyInterface
	{
	public:
		virtual ~KeyInterface()
		{
		}
		virtual void AddRef(void* data) = 0;
		virtual void Release(void* data) = 0;
		virtual int GetKeyType(void* data) const = 0;
		virtual unsigned int GetHashCode(void* data) const = 0;
		virtual bool KeyEquals(void* data, const GFxResourceKey& other) = 0;
		virtual const char* GetFileURL(void* data) const;
	};

	KeyInterface* mKeyInterface; // 0x00
	void* mKeyData;              // 0x04
};

class GFxMovieDefImplKeyInterface : public GFxResourceKey::KeyInterface
{
public:
	virtual void AddRef(void* data);
	virtual void Release(void* data);
	virtual int GetKeyType(void* data) const;
	virtual unsigned int GetHashCode(void* data) const;
	virtual bool KeyEquals(void* data, const GFxResourceKey& other);
};

class GFxMovieDataDefFileKeyInterface : public GFxResourceKey::KeyInterface
{
public:
	virtual void AddRef(void* data);
	virtual void Release(void* data);
	virtual int GetKeyType(void* data) const;
	virtual unsigned int GetHashCode(void* data) const;
	virtual bool KeyEquals(void* data, const GFxResourceKey& other);
	virtual const char* GetFileURL(void* data) const;
};

class GFxImageFileKeyInterface : public GFxResourceKey::KeyInterface
{
public:
	virtual void AddRef(void* data);
	virtual void Release(void* data);
	virtual int GetKeyType(void* data) const;
	virtual unsigned int GetHashCode(void* data) const;
	virtual bool KeyEquals(void* data, const GFxResourceKey& other);
	virtual const char* GetFileURL(void* data) const;
};

class GFxSystemFontResourceKeyInterface : public GFxResourceKey::KeyInterface
{
public:
	virtual void AddRef(void* data);
	virtual void Release(void* data);
	virtual int GetKeyType(void* data) const;
	virtual unsigned int GetHashCode(void* data) const;
	virtual bool KeyEquals(void* data, const GFxResourceKey& other);
};

class GFxGradientImageResourceKey : public GFxResourceKey::KeyInterface
{
public:
	virtual void AddRef(void* data);
	virtual void Release(void* data);
	virtual int GetKeyType(void* data) const;
	virtual unsigned int GetHashCode(void* data) const;
	virtual bool KeyEquals(void* data, const GFxResourceKey& other);
};

#endif
