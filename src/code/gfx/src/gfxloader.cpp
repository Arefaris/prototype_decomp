// The loader of the Scaleform GFx library inside the engine DLL and the states and resources it works with (see
// gfxloader.h).
#include "code/gfx/gfxloader.h"
#include <stdio.h>

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* text);

// FUNCTION: ENGINE 0x1096A8D0
template<>
void GFxLogBase<GFxLog>::LogError(const char* format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	static_cast<GFxLog*>(this)->LogMessageVarg(0x10, format, arguments);
	va_end(arguments);
}

// FUNCTION: ENGINE 0x1096A710
GFxSharedState* GFxLoader::GetStateBagImpl() const
{
	return mStateBag;
}

// FUNCTION: ENGINE 0x1096B1D0
void GFxLog::LogMessageVarg(int type, const char* format, va_list arguments)
{
	char buffer[0x800];
	buffer[0] = 0;
	if (_vsnprintf_s(buffer, 0x800, _TRUNCATE, format, arguments) == -1)
	{
		buffer[0x7FF] = 0;
	}
	OutputDebugStringA(buffer);
}

// FUNCTION: ENGINE 0x1096BDB0
GFile* GFxFileOpener::OpenFile(const char* url)
{
	return new GSysFile(url, 0x21, 0x1B6);
}

// FUNCTION: ENGINE 0x1096BDF0
long long GFxFileOpener::GetFileModifyTime(const char* url)
{
	GFileStat stat;
	if (GSysFile::GetFileStat(&stat, url))
	{
		return stat.ModifyTime;
	}
	return -1;
}

// FUNCTION: ENGINE 0x1096BE30
GFile* GFxFileOpener::OpenFileEx(const char* url, GFxLog* log)
{
	GPtr<GFile> file(0);
	file.SetRaw(OpenFile(url));
	if (file.GetPtr() && !file.GetPtr()->GetErrorCode())
	{
		return file.GetPtr();
	}
	if (log)
	{
		log->LogError("Error: GFxLoader failed to open '%s'\n", url);
	}
	file.ReleaseObject();
	return 0;
}

// FUNCTION: ENGINE 0x10977AB0
GFxResourceKey GFxImageResource::GetKey()
{
	GFxResourceKey::KeyInterface* keyInterface = mKey.mKeyInterface;
	if (keyInterface)
	{
		keyInterface->AddRef(mKey.mKeyData);
	}
	return mKey;
}

// FUNCTION: ENGINE 0x10977AE0
unsigned int GFxImageResource::GetResourceTypeCode() const
{
	return mUse | 0x100;
}

// FUNCTION: ENGINE 0x10978050
GFxSharedState* GFxLoaderImpl::GetStateBagImpl() const
{
	return mStateBag;
}

// FUNCTION: ENGINE 0x109851B0
GFxResourceKey GFxMovieDataDef::GetKey()
{
	GFxResourceKey::KeyInterface* keyInterface = mKey.mKeyInterface;
	if (keyInterface)
	{
		keyInterface->AddRef(mKey.mKeyData);
	}
	return mKey;
}

// FUNCTION: ENGINE 0x10986CC0
GFxSharedState* GFxMovieDefImpl::GetStateBagImpl() const
{
	return mStateBag;
}

// FUNCTION: ENGINE 0x1098D8D0
void GFxResourceData::DataInterface::AddRef(void* data)
{
	((GRefCountBaseImpl*)data)->AddRef();
}

// FUNCTION: ENGINE 0x1098D8E0
void GFxResourceData::DataInterface::Release(void* data)
{
	((GRefCountBaseImpl*)data)->Release();
}

// FUNCTION: ENGINE 0x109AACD0
unsigned int GFxFontResource::GetResourceTypeCode() const
{
	return 0x200;
}

// FUNCTION: ENGINE 0x109AACE0
GFxResourceKey GFxFontResource::GetKey()
{
	GFxResourceKey::KeyInterface* keyInterface = mKey.mKeyInterface;
	if (keyInterface)
	{
		keyInterface->AddRef(mKey.mKeyData);
	}
	return mKey;
}
