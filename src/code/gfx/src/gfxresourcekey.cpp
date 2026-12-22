// The key interfaces of the resources of the Scaleform GFx library inside the engine DLL (file name guessed).
#include "code/gfx/gfxresourcekey.h"
#include <string.h>

// FUNCTION: ENGINE 0x109AAD10
bool GFxSystemFontResourceKey::operator==(const GFxSystemFontResourceKey& other) const
{
	return strcmp(mFontName.ToCStr(), other.mFontName.ToCStr()) == 0 && mFontFlags == other.mFontFlags &&
		mUnknown18 == other.mUnknown18;
}

// FUNCTION: ENGINE 0x109AAD80
void GFxSystemFontResourceKeyInterface::AddRef(void* data)
{
	((GFxSystemFontResourceKey*)data)->AddRef();
}

// FUNCTION: ENGINE 0x109AAD90
void GFxSystemFontResourceKeyInterface::Release(void* data)
{
	((GFxSystemFontResourceKey*)data)->Release();
}

// FUNCTION: ENGINE 0x109AADB0
int GFxSystemFontResourceKeyInterface::GetKeyType(void* data) const
{
	return 0;
}

// FUNCTION: ENGINE 0x109AAE20
unsigned int GFxSystemFontResourceKeyInterface::GetHashCode(void* data) const
{
	GFxSystemFontResourceKey* key = (GFxSystemFontResourceKey*)data;
	unsigned int hash = GString::BernsteinHashFunctionCIS(key->mFontName.ToCStr(), key->mFontName.GetSize(), 5381);
	unsigned int flags = key->mFontFlags;
	return (flags >> 7) ^ key->mUnknown18 ^ flags ^ hash;
}

// FUNCTION: ENGINE 0x109AAE60
bool GFxSystemFontResourceKeyInterface::KeyEquals(void* data, const GFxResourceKey& other)
{
	if (this != other.mKeyInterface)
	{
		return false;
	}
	return *(GFxSystemFontResourceKey*)data == *(GFxSystemFontResourceKey*)other.mKeyData;
}

// FUNCTION: ENGINE 0x10983620
const char* GFxResourceKey::KeyInterface::GetFileURL(void* data) const
{
	return 0;
}

// FUNCTION: ENGINE 0x10983B30
void GFxMovieDefImplKeyInterface::AddRef(void* data)
{
	((GFxMovieDefImplKey*)data)->AddRef();
}

// FUNCTION: ENGINE 0x10983B40
void GFxMovieDefImplKeyInterface::Release(void* data)
{
	((GFxMovieDefImplKey*)data)->Release();
}

// FUNCTION: ENGINE 0x10983B60
int GFxMovieDefImplKeyInterface::GetKeyType(void* data) const
{
	return 1;
}

// FUNCTION: ENGINE 0x109854A0
bool GFxMovieDataDefFileKeyData::operator==(const GFxMovieDataDefFileKeyData& other) const
{
	return mUnknown14 == other.mUnknown14 && mUnknown20 == other.mUnknown20 && mModifyTime == other.mModifyTime &&
		mFileName == other.mFileName && mUnknown24 == other.mUnknown24;
}

// FUNCTION: ENGINE 0x10985430
void GFxMovieDataDefFileKeyInterface::AddRef(void* data)
{
	((GFxMovieDataDefFileKeyData*)data)->AddRef();
}

// FUNCTION: ENGINE 0x10985440
void GFxMovieDataDefFileKeyInterface::Release(void* data)
{
	((GFxMovieDataDefFileKeyData*)data)->Release();
}

// FUNCTION: ENGINE 0x10985460
int GFxMovieDataDefFileKeyInterface::GetKeyType(void* data) const
{
	return 2;
}

// FUNCTION: ENGINE 0x10985470
const char* GFxMovieDataDefFileKeyInterface::GetFileURL(void* data) const
{
	return ((GFxMovieDataDefFileKeyData*)data)->mFileName.ToCStr();
}

// FUNCTION: ENGINE 0x10985540
unsigned int GFxMovieDataDefFileKeyInterface::GetHashCode(void* data) const
{
	GFxMovieDataDefFileKeyData* key = (GFxMovieDataDefFileKeyData*)data;
	unsigned int hash = GString::BernsteinHashFunction(key->mFileName.ToCStr(), key->mFileName.GetSize(), 5381);
	unsigned int value = key->mUnknown24 ^ key->mUnknown20 ^ key->mUnknown14;
	return (value >> 7) ^ (unsigned int)key->mModifyTime ^ value ^ hash;
}

// FUNCTION: ENGINE 0x10985580
bool GFxMovieDataDefFileKeyInterface::KeyEquals(void* data, const GFxResourceKey& other)
{
	if (this != other.mKeyInterface)
	{
		return false;
	}
	return *(GFxMovieDataDefFileKeyData*)data == *(GFxMovieDataDefFileKeyData*)other.mKeyData;
}

// FUNCTION: ENGINE 0x109857D0
unsigned int GFxMovieDefBindStates::GetHashCode() const
{
	unsigned int value = (unsigned int)mStates[7] ^ (unsigned int)mStates[6] ^ (unsigned int)mStates[5] ^
		(unsigned int)mStates[4] ^ (unsigned int)mStates[3] ^ (unsigned int)mStates[2] ^ (unsigned int)mStates[1] ^
		(unsigned int)mStates[0];
	return (value >> 7) ^ value;
}

// FUNCTION: ENGINE 0x109857F0
bool GFxMovieDefBindStates::operator==(const GFxMovieDefBindStates& other) const
{
	return mStates[0] == other.mStates[0] && mStates[1] == other.mStates[1] && mStates[2] == other.mStates[2] &&
		mStates[3] == other.mStates[3] && mStates[4] == other.mStates[4] && mStates[5] == other.mStates[5] &&
		mStates[6] == other.mStates[6] && mStates[7] == other.mStates[7];
}

// FUNCTION: ENGINE 0x10985920
unsigned int GFxMovieDefImplKeyInterface::GetHashCode(void* data) const
{
	GFxMovieDefImplKey* key = (GFxMovieDefImplKey*)data;
	unsigned int def = (unsigned int)key->mDataDef;
	return key->mBindStates->GetHashCode() ^ (def >> 7) ^ def;
}

// FUNCTION: ENGINE 0x10985940
bool GFxMovieDefImplKeyInterface::KeyEquals(void* data, const GFxResourceKey& other)
{
	if (this != other.mKeyInterface)
	{
		return false;
	}
	GFxMovieDefImplKey* key = (GFxMovieDefImplKey*)data;
	GFxMovieDefImplKey* otherKey = (GFxMovieDefImplKey*)other.mKeyData;
	return key->mDataDef == otherKey->mDataDef && *key->mBindStates == *otherKey->mBindStates;
}

// FUNCTION: ENGINE 0x10A0AEF0
void GFxImageFileKeyInterface::AddRef(void* data)
{
	((GFxImageFileInfoKeyData*)data)->AddRef();
}

// FUNCTION: ENGINE 0x10A0AF00
void GFxImageFileKeyInterface::Release(void* data)
{
	((GFxImageFileInfoKeyData*)data)->Release();
}

// FUNCTION: ENGINE 0x10A0AF20
int GFxImageFileKeyInterface::GetKeyType(void* data) const
{
	return 2;
}

// FUNCTION: ENGINE 0x10A0B190
unsigned int GFxImageFileKeyInterface::GetHashCode(void* data) const
{
	GFxImageFileInfoKeyData* key = (GFxImageFileInfoKeyData*)data;
	GFxImageFileInfo* info = key->mFileInfo;
	unsigned int hash = GString::BernsteinHashFunction(info->mFileName.ToCStr(), info->mFileName.GetSize(), 5381);
	unsigned int value = key->mUnknown14 ^ key->mUnknown10;
	return (value >> 7) ^ info->mUnknown10 ^ value ^ hash;
}

// FUNCTION: ENGINE 0x10A0B1D0
bool GFxImageFileKeyInterface::KeyEquals(void* data, const GFxResourceKey& other)
{
	if (this != other.mKeyInterface)
	{
		return false;
	}
	GFxImageFileInfoKeyData* key = (GFxImageFileInfoKeyData*)data;
	GFxImageFileInfoKeyData* otherKey = (GFxImageFileInfoKeyData*)other.mKeyData;
	return key->mUnknown10 == otherKey->mUnknown10 && key->mUnknown14 == otherKey->mUnknown14 &&
		key->mFileInfo->mFileName == otherKey->mFileInfo->mFileName;
}

// FUNCTION: ENGINE 0x10A0B220
const char* GFxImageFileKeyInterface::GetFileURL(void* data) const
{
	return ((GFxImageFileInfoKeyData*)data)->mFileInfo->mFileName.ToCStr();
}

// FUNCTION: ENGINE 0x10A11B10
void GFxGradientImageResourceKey::AddRef(void* data)
{
	((GRefCountBaseImpl*)data)->AddRef();
}

// FUNCTION: ENGINE 0x10A11B20
void GFxGradientImageResourceKey::Release(void* data)
{
	((GRefCountBaseImpl*)data)->Release();
}

// FUNCTION: ENGINE 0x10A11B40
int GFxGradientImageResourceKey::GetKeyType(void* data) const
{
	return 3;
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10961DD0
