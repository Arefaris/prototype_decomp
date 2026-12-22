// The description of the whole numbers and the other plain values the om library reflects (0x10AA2770 - 0x10AA2E90): the
// functions that make one description when there is none yet and let go of a user of it, per type, in the order the
// compiler emitted them (a guess: the translation unit of the dynamic properties).
#include "code/om/memorytracker.h"
#include "code/movie/audiorenderer.h"
#include "code/core/criticalsection.h"
#include "code/core/interlocked.h"
#include "code/om/dictionary.h"
#include "code/om/dynamicproperty.h"
#include "code/om/metaenum.h"
#include "code/om/metaproperty.h"
#include "code/om/metasimpletype.h"
#include "code/om/vector.h"

#pragma warning(disable: 4661)

namespace movie
{
	// FUNCTION: ENGINE 0x10A9B110
	void AudioRenderer::Open(int newChannelCount, int newSampleRate)
	{
		sampleRate = newSampleRate;
		channelCount = newChannelCount;
		frameSize = newChannelCount * 2;
		readFrame = 0;
		usedFrames = 0;
		frameCount = (newSampleRate * 600u / 1000 + 0x3FF) & ~0x3FF;
		writtenFrames = 0;
		delete[] buffer;
		buffer = new char[frameCount * frameSize];
		volume = 1.0f;
		pan = 0.0f;
		Start();
	}

	// FUNCTION: ENGINE 0x10A9B1A0
	void AudioRenderer::SetPaused(bool newPaused)
	{
		_InterlockedExchange(&paused, newPaused != 0);
	}

	// FUNCTION: ENGINE 0x10A9B1C0
	int AudioRenderer::GetError()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9B1D0
	void AudioRenderer::SetVolume(float newVolume)
	{
		volume = newVolume;
	}

	// FUNCTION: ENGINE 0x10A9B1E0
	void AudioRenderer::SetPan(float newPan)
	{
		pan = newPan;
	}

	// FUNCTION: ENGINE 0x10A9B1F0
	void AudioRenderer::SetChannelMap(const int* channels, unsigned int count)
	{
		channelMapCount = count;
		for (unsigned int i = 0; i < count; i++)
		{
			channelMap[i] = channels[i];
		}
	}

	// FUNCTION: ENGINE 0x10A9B220
	int AudioRenderer::GetBufferSize()
	{
		return frameCount * frameSize;
	}

	// FUNCTION: ENGINE 0x10A9B230
	void AudioRenderer::Lock(void** data, int* size)
	{
		core::CriticalSectionEnter(lock);
		unsigned int count = frameCount - usedFrames;
		unsigned int writeFrame = (readFrame + usedFrames) % frameCount;
		if (writeFrame + count > frameCount)
		{
			count = frameCount - writeFrame;
		}
		*data = buffer + frameSize * writeFrame;
		*size = frameSize * count;
		core::CriticalSectionLeave(lock);
	}

	// FUNCTION: ENGINE 0x10A9B290
	void AudioRenderer::Unlock(unsigned int size)
	{
		core::CriticalSectionEnter(lock);
		unsigned int count = size / frameSize;
		usedFrames += count;
		writtenFrames += count;
		core::CriticalSectionLeave(lock);
	}
}

namespace om
{
	// The enumerations of the om library (RTTI: om::Endian and om::Platform, as in initialize.cpp)
	enum Endian
	{
		EndianBig,
		EndianLittle
	};
	enum Platform
	{
		PlatformWin32,
		PlatformXenon = 2,
		PlatformWin32Tools,
		PlatformPs3
	};
	// The forms of the two other kinds of name (their bodies are the engine's)
	bool ReadText(const TextValue* text, Name<CaseInsensitive64BitKey>* value);
	bool ReadBinary(BinaryStream* stream, Name<CaseInsensitive64BitKey>* value);
	bool WriteBinary(BinaryStream* stream, const Name<CaseInsensitive64BitKey>& value);
	bool ReadText(const TextValue* text, Name<CaseSensitive32BitKey>* value);
	bool ReadBinary(BinaryStream* stream, Name<CaseSensitive32BitKey>* value);

	// Left to the engine: the slots whose instances differ from the engine's (the engine writes the 64-bit and boolean forms
	// and the values of the types that cannot be made through their own code)
	template<> bool MetaSimpleType<Name<CaseSensitive32BitKey> >::WriteBinary(BinaryStream*, void const*);
	template<> bool MetaSimpleType<unsigned __int64>::ReadBinary(BinaryStream*, void*);
	template<> bool MetaSimpleType<unsigned __int64>::WriteBinary(BinaryStream*, void const*);
	template<> int MetaSimpleType<float>::Slot5();
	template<> void MetaSimpleType<float>::Slot6(void*);
	template<> bool MetaSimpleType<bool>::ReadBinary(BinaryStream*, void*);
	template<> bool MetaSimpleType<bool>::WriteBinary(BinaryStream*, void const*);
	template<> int MetaSimpleType<bool>::Slot5();
	template<> void MetaSimpleType<bool>::Slot6(void*);
	template<> int MetaSimpleType<String>::Slot5();
	template<> bool MetaSimpleType<String>::WriteBinary(BinaryStream*, void const*);
	template<> void MetaSimpleType<String>::Slot6(void*);
	template<> bool MetaSimpleType<Vector>::ReadBinary(BinaryStream*, void*);
	template<> bool MetaSimpleType<__int64>::ReadText(TextValue const*, void*);
	template<> void MetaSimpleType<__int64>::WriteText(TextValue*, void const*);
	template<> bool MetaSimpleType<__int64>::ReadBinary(BinaryStream*, void*);
	template<> bool MetaSimpleType<__int64>::WriteBinary(BinaryStream*, void const*);

	// FUNCTION: ENGINE 0x10A9C320
	template<> bool MetaSimpleType<unsigned __int64>::ReadBinary(BinaryStream* stream, void* value)
	{
		StreamBuffer* buffer = stream->buffer;
		return buffer->Read(value, 8);
	}

	// FUNCTION: ENGINE 0x10A9C340
	template<> bool MetaSimpleType<unsigned __int64>::WriteBinary(BinaryStream* stream, const void* value)
	{
		unsigned __int64 copy = *static_cast<const unsigned __int64*>(value);
		StreamBuffer* buffer = stream->buffer;
		return buffer->Write(&copy, 8);
	}

	// FUNCTION: ENGINE 0x10A9C730
	template<> bool MetaSimpleType<bool>::ReadBinary(BinaryStream* stream, void* value)
	{
		StreamBuffer* buffer = stream->buffer;
		char byte;
		bool read = buffer->Read(&byte, 1);
		*static_cast<bool*>(value) = byte != 0;
		return read;
	}

	// FUNCTION: ENGINE 0x10A9C760
	template<> bool MetaSimpleType<bool>::WriteBinary(BinaryStream* stream, const void* value)
	{
		unsigned char byte = *static_cast<const bool*>(value) != 0;
		StreamBuffer* buffer = stream->buffer;
		return buffer->Write(&byte, 1);
	}

	// FUNCTION: ENGINE 0x10A9C680
	template<> int MetaSimpleType<float>::Slot5()
	{
		return reinterpret_cast<int>(new float);
	}

	// FUNCTION: ENGINE 0x10A9C690
	template<> void MetaSimpleType<float>::Slot6(void* value)
	{
		delete static_cast<float*>(value);
	}

	// FUNCTION: ENGINE 0x10A9C790
	template<> int MetaSimpleType<bool>::Slot5()
	{
		return reinterpret_cast<int>(new bool);
	}

	// FUNCTION: ENGINE 0x10A9C7A0
	template<> void MetaSimpleType<bool>::Slot6(void* value)
	{
		delete static_cast<bool*>(value);
	}

	// FUNCTION: ENGINE 0x10A9C830
	template<> int MetaSimpleType<String>::Slot5()
	{
		return reinterpret_cast<int>(new String);
	}

	// FUNCTION: ENGINE 0x10A9D640
	template<> void MetaSimpleType<String>::Slot6(void* value)
	{
		delete static_cast<String*>(value);
	}

	// FUNCTION: ENGINE 0x10A9D6A0
	template<> bool MetaSimpleType<Vector>::ReadBinary(BinaryStream* stream, void* value)
	{
		Vector* vector = static_cast<Vector*>(value);
		return om::ReadBinary(stream, &vector->values[0]) && om::ReadBinary(stream, &vector->values[1])
			&& om::ReadBinary(stream, &vector->values[2]);
	}

	// The text and binary forms of the 64-bit numbers go through the cached description of the type (the engine jumps into it)
	// FUNCTION: ENGINE 0x10AA6E10
	template<> bool MetaSimpleType<__int64>::ReadText(const TextValue* text, void* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<__int64>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(__int64));
		}
		return cache->ReadText(text, value);
	}
	// FUNCTION: ENGINE 0x10AA6E40
	template<> void MetaSimpleType<__int64>::WriteText(TextValue* text, const void* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<__int64>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(__int64));
		}
		cache->WriteText(text, value);
	}
	// FUNCTION: ENGINE 0x10AA6E70
	template<> bool MetaSimpleType<__int64>::ReadBinary(BinaryStream* stream, void* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<__int64>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(__int64));
		}
		return cache->ReadBinary(stream, value);
	}
	// FUNCTION: ENGINE 0x10AA6EA0
	template<> bool MetaSimpleType<__int64>::WriteBinary(BinaryStream* stream, const void* value)
	{
		MetaTypeBase*& cache = MetaTypeCache<__int64>::type;
		if (cache == 0)
		{
			cache = FindMetaType(typeid(__int64));
		}
		return cache->WriteBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x10AA2770
	template void MetaSimpleType<unsigned char>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA27D0
	template void MetaSimpleType<unsigned char>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2800
	template void MetaSimpleType<unsigned short>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2860
	template void MetaSimpleType<unsigned short>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2890
	template void MetaSimpleType<unsigned int>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA28F0
	template void MetaSimpleType<unsigned int>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2920
	template void MetaSimpleType<unsigned __int64>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2980
	template void MetaSimpleType<unsigned __int64>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA29B0
	template void MetaSimpleType<char>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2A10
	template void MetaSimpleType<char>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2A40
	template void MetaSimpleType<short>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2AA0
	template void MetaSimpleType<short>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2AD0
	template void MetaSimpleType<int>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2B30
	template void MetaSimpleType<int>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2B60
	template void MetaSimpleType<__int64>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2BC0
	template void MetaSimpleType<__int64>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2BF0
	template void MetaSimpleType<float>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2C50
	template void MetaSimpleType<float>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2C80
	template void MetaSimpleType<bool>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2CE0
	template void MetaSimpleType<bool>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2D10
	template void MetaSimpleType<String>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2D70
	template void MetaSimpleType<String>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2DA0
	template void MetaSimpleType<Vector>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2E00
	template void MetaSimpleType<Vector>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2F00
	template void MetaSimpleType<ClassName>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA2F60
	template void MetaSimpleType<ClassName>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA2F90
	template bool MetaSimpleType<ClassName>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10AA2FB0
	template bool MetaSimpleType<ClassName>::WriteBinary(BinaryStream*, void const*);
	// FUNCTION: ENGINE 0x10AA6EF0
	template bool MetaSimpleType<ClassName>::ReadText(TextValue const*, void*);
	typedef Dictionary<ClassName, ClassName, Comparer<ClassName> > NameDictionary;
	// FUNCTION: ENGINE 0x10AA30C0
	template void MetaSimpleType<NameDictionary>::Create(ClassName const&);
	// FUNCTION: ENGINE 0x10AA3120
	template void MetaSimpleType<NameDictionary>::ReleaseType();
	// FUNCTION: ENGINE 0x10AA8240
	template void MetaSimpleType<NameDictionary>::WriteText(TextValue*, void const*);
	// FUNCTION: ENGINE 0x10AA8260
	template bool MetaSimpleType<NameDictionary>::WriteBinary(BinaryStream*, void const*);
	// FUNCTION: ENGINE 0x10AA9890
	template bool MetaSimpleType<NameDictionary>::ReadText(TextValue const*, void*);
	// FUNCTION: ENGINE 0x10AA98B0
	template bool MetaSimpleType<NameDictionary>::ReadBinary(BinaryStream*, void*);

	// FUNCTION: ENGINE 0x10A9B7B0
	void Unknown10A9B7B0()
	{
	}

	// FUNCTION: ENGINE 0x10A9B7C0
	void Unknown10A9B7C0()
	{
	}

	// FUNCTION: ENGINE 0x10A9B840
	void Unknown10A9B840()
	{
	}

	// FUNCTION: ENGINE 0x10A9BFA0
	void Unknown10A9BFA0()
	{
	}

	// FUNCTION: ENGINE 0x10A9BFB0
	void Unknown10A9BFB0()
	{
	}

	// FUNCTION: ENGINE 0x10A9BFC0
	void Unknown10A9BFC0()
	{
	}

	// FUNCTION: ENGINE 0x10A9BFE0
	void MemoryTracker::Slot4()
	{
	}

	// FUNCTION: ENGINE 0x10A9C000
	void AtgCoreMemoryMonitorMemoryTracker::Slot1(int a, int b)
	{
	}

	// FUNCTION: ENGINE 0x10A9C010
	void AtgCoreMemoryMonitorMemoryTracker::Slot4()
	{
	}

	// FUNCTION: ENGINE 0x10A9C050
	void AtgCoreMemoryMonitorMemoryTracker::Slot0(int a, int b, int c, int d, int e)
	{
	}

	// FUNCTION: ENGINE 0x10A9C060
	void AtgCoreMemoryMonitorMemoryTracker::Slot2(int a, int b, int c)
	{
	}

	// FUNCTION: ENGINE 0x10A9C070
	void AtgCoreMemoryMonitorMemoryTracker::Slot3(int a)
	{
	}

	// FUNCTION: ENGINE 0x10A9C020
	void Unknown10A9C020()
	{
	}

	// FUNCTION: ENGINE 0x10A9CAB0
	int Unknown10A9CAB0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CAC0
	void Unknown10A9CAC0()
	{
	}

	// FUNCTION: ENGINE 0x10A9CAD0
	int Unknown10A9CAD0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CAE0
	void Unknown10A9CAE0()
	{
	}

	// FUNCTION: ENGINE 0x10A9CAF0
	int Unknown10A9CAF0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CB00
	void Unknown10A9CB00()
	{
	}

	// FUNCTION: ENGINE 0x10A9CB10
	int Unknown10A9CB10()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CB20
	void Unknown10A9CB20()
	{
	}

	// FUNCTION: ENGINE 0x10A9CB30
	int Unknown10A9CB30()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CB40
	void Unknown10A9CB40()
	{
	}

	// FUNCTION: ENGINE 0x10A9CB50
	int Unknown10A9CB50()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CB60
	void Unknown10A9CB60()
	{
	}

	// FUNCTION: ENGINE 0x10A9CB70
	int Unknown10A9CB70()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CB80
	void Unknown10A9CB80()
	{
	}

	// FUNCTION: ENGINE 0x10A9CB90
	int Unknown10A9CB90()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CBA0
	void Unknown10A9CBA0()
	{
	}

	// FUNCTION: ENGINE 0x10A9CBB0
	int Unknown10A9CBB0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CBC0
	void Unknown10A9CBC0()
	{
	}

	// FUNCTION: ENGINE 0x10A9CBD0
	void Unknown10A9CBD0()
	{
	}

	// FUNCTION: ENGINE 0x10A9CBE0
	int Unknown10A9CBE0()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CBF0
	void Unknown10A9CBF0()
	{
	}

	// FUNCTION: ENGINE 0x10A9CC00
	int Unknown10A9CC00()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CC10
	void Unknown10A9CC10()
	{
	}

	// FUNCTION: ENGINE 0x10A9CC20
	void Unknown10A9CC20()
	{
	}

	// FUNCTION: ENGINE 0x10A9CC30
	int Unknown10A9CC30()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CC40
	void Unknown10A9CC40()
	{
	}

	// FUNCTION: ENGINE 0x10A9CC50
	int Unknown10A9CC50()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CC60
	void Unknown10A9CC60()
	{
	}

	// FUNCTION: ENGINE 0x10A9CC70
	int Unknown10A9CC70()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CC80
	void Unknown10A9CC80()
	{
	}

	// FUNCTION: ENGINE 0x10A9CC90
	int Unknown10A9CC90()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10A9CCA0
	void Unknown10A9CCA0()
	{
	}

	// FUNCTION: ENGINE 0x10A9D1A0
	const char* Unknown10A9D1A0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10A9D1C0
	const char* Unknown10A9D1C0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10A9D1E0
	const char* Unknown10A9D1E0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10A9D1F0
	const char* Unknown10A9D1F0()
	{
		return "";
	}
	// FUNCTION: ENGINE 0x10A9D820
	template int MetaEnum<Endian>::Slot5();
	// FUNCTION: ENGINE 0x10A9D830
	template void MetaEnum<Endian>::Slot6(void*);
	// FUNCTION: ENGINE 0x10A9C9D0
	template const type_info* MetaEnum<Endian>::GetType();
	// FUNCTION: ENGINE 0x10A9D880
	template int MetaEnum<Platform>::Slot5();
	// FUNCTION: ENGINE 0x10A9D890
	template void MetaEnum<Platform>::Slot6(void*);
	// FUNCTION: ENGINE 0x10A9CA50
	template const type_info* MetaEnum<Platform>::GetType();
	// FUNCTION: ENGINE 0x10AA6F30
	template bool MetaEnum<Endian>::ReadText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x10A9D7F0
	template void MetaEnum<Endian>::WriteText(TextValue*, void const*);
	// FUNCTION: ENGINE 0x10A9D800
	template bool MetaEnum<Endian>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10A9C9F0
	template bool MetaEnum<Endian>::WriteBinary(BinaryStream*, void const*);
	// FUNCTION: ENGINE 0x10AA6FA0
	template bool MetaEnum<Platform>::ReadText(const TextValue*, void*);
	// FUNCTION: ENGINE 0x10A9D850
	template void MetaEnum<Platform>::WriteText(TextValue*, void const*);
	// FUNCTION: ENGINE 0x10A9D860
	template bool MetaEnum<Platform>::ReadBinary(BinaryStream*, void*);
	// FUNCTION: ENGINE 0x10A9CA70
	template bool MetaEnum<Platform>::WriteBinary(BinaryStream*, void const*);
	// FUNCTION: ENGINE 0x10A9D730
	template<> void MetaSimpleType<Name<CaseInsensitive64BitKey> >::WriteText(TextValue* text, const void* value)
	{
	}
	// FUNCTION: ENGINE 0x10A9D740
	template int MetaSimpleType<Name<CaseInsensitive64BitKey> >::Slot5();
	// FUNCTION: ENGINE 0x10A9D750
	template void MetaSimpleType<Name<CaseInsensitive64BitKey> >::Slot6(void*);
	// FUNCTION: ENGINE 0x10A9C8D0
	template const type_info* MetaSimpleType<Name<CaseInsensitive64BitKey> >::GetType();
	// FUNCTION: ENGINE 0x10A9D790
	template<> void MetaSimpleType<Name<CaseSensitive32BitKey> >::WriteText(TextValue* text, const void* value)
	{
	}
	// FUNCTION: ENGINE 0x10A9D7A0
	template int MetaSimpleType<Name<CaseSensitive32BitKey> >::Slot5();
	// FUNCTION: ENGINE 0x10A9D7B0
	template void MetaSimpleType<Name<CaseSensitive32BitKey> >::Slot6(void*);
	// FUNCTION: ENGINE 0x10A9C970
	template const type_info* MetaSimpleType<Name<CaseSensitive32BitKey> >::GetType();

	// FUNCTION: ENGINE 0x10A9DE90 @ public: virtual void * __thiscall om::MetaSimpleType<unsigned __int64>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DF80 @ public: virtual void * __thiscall om::MetaSimpleType<float>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DFB0 @ public: virtual void * __thiscall om::MetaSimpleType<bool>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DFE0 @ public: virtual void * __thiscall om::MetaSimpleType<class om::String>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9E010 @ public: virtual void * __thiscall om::MetaSimpleType<class om::Vector>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DF50 @ public: virtual void * __thiscall om::MetaSimpleType<__int64>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DE00 @ public: virtual void * __thiscall om::MetaSimpleType<unsigned char>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DE30 @ public: virtual void * __thiscall om::MetaSimpleType<unsigned short>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DE60 @ public: virtual void * __thiscall om::MetaSimpleType<unsigned int>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DEC0 @ public: virtual void * __thiscall om::MetaSimpleType<char>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DEF0 @ public: virtual void * __thiscall om::MetaSimpleType<short>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9DF20 @ public: virtual void * __thiscall om::MetaSimpleType<int>::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9E070 @ public: virtual void * __thiscall om::MetaSimpleType<class om::Name<struct om::CaseSensitive64BitKey> >::`scalar deleting destructor'(unsigned int)
	// FUNCTION: ENGINE 0x10A9E0D0 @ public: virtual void * __thiscall om::MetaSimpleType<class om::Dictionary<class om::Name<struct om::CaseSensitive64BitKey>,class om::Name<struct om::CaseSensitive64BitKey>,struct om::Comparer<class om::Name<struct om::CaseSensitive64BitKey> > > >::`scalar deleting destructor'(unsigned int)
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10A9C0C0
// FUNCTION: ENGINE 0x10A9C0D0
// FUNCTION: ENGINE 0x10A9C0F0
// FUNCTION: ENGINE 0x10A9C110
// FUNCTION: ENGINE 0x10A9C130
// FUNCTION: ENGINE 0x10A9C170
// FUNCTION: ENGINE 0x10A9C180
// FUNCTION: ENGINE 0x10A9C1A0
// FUNCTION: ENGINE 0x10A9C1C0
// FUNCTION: ENGINE 0x10A9C1E0
// FUNCTION: ENGINE 0x10A9C220
// FUNCTION: ENGINE 0x10A9C230
// FUNCTION: ENGINE 0x10A9C250
// FUNCTION: ENGINE 0x10A9C270
// FUNCTION: ENGINE 0x10A9C290
// FUNCTION: ENGINE 0x10A9C2D0
// FUNCTION: ENGINE 0x10A9C2E0
// FUNCTION: ENGINE 0x10A9C300
// FUNCTION: ENGINE 0x10A9C390
// FUNCTION: ENGINE 0x10A9C3A0
// FUNCTION: ENGINE 0x10A9C3C0
// FUNCTION: ENGINE 0x10A9C3E0
// FUNCTION: ENGINE 0x10A9C400
// FUNCTION: ENGINE 0x10A9C440
// FUNCTION: ENGINE 0x10A9C450
// FUNCTION: ENGINE 0x10A9C470
// FUNCTION: ENGINE 0x10A9C490
// FUNCTION: ENGINE 0x10A9C4B0
// FUNCTION: ENGINE 0x10A9C4F0
// FUNCTION: ENGINE 0x10A9C500
// FUNCTION: ENGINE 0x10A9C520
// FUNCTION: ENGINE 0x10A9C540
// FUNCTION: ENGINE 0x10A9C560
// FUNCTION: ENGINE 0x10A9C5A0
// FUNCTION: ENGINE 0x10A9C5F0
// FUNCTION: ENGINE 0x10A9C600
// FUNCTION: ENGINE 0x10A9C620
// FUNCTION: ENGINE 0x10A9C640
// FUNCTION: ENGINE 0x10A9C660
// FUNCTION: ENGINE 0x10A9C6E0
// FUNCTION: ENGINE 0x10A9C6F0
// FUNCTION: ENGINE 0x10A9C710
// FUNCTION: ENGINE 0x10A9C7F0
// FUNCTION: ENGINE 0x10A9C800
// FUNCTION: ENGINE 0x10A9C870
// FUNCTION: ENGINE 0x10A9C900
// FUNCTION: ENGINE 0x10A9C9A0
// FUNCTION: ENGINE 0x10A9D0E0
// FUNCTION: ENGINE 0x10A9D0F0
// FUNCTION: ENGINE 0x10A9D100
// FUNCTION: ENGINE 0x10A9D110
// FUNCTION: ENGINE 0x10A9D120
// FUNCTION: ENGINE 0x10A9D130
// FUNCTION: ENGINE 0x10A9D140
// FUNCTION: ENGINE 0x10A9D150
// FUNCTION: ENGINE 0x10A9D160
// FUNCTION: ENGINE 0x10A9D170
// FUNCTION: ENGINE 0x10A9D180
// FUNCTION: ENGINE 0x10A9D190
// FUNCTION: ENGINE 0x10A9D1B0
// FUNCTION: ENGINE 0x10A9D1D0
// FUNCTION: ENGINE 0x10A9D4B0
// FUNCTION: ENGINE 0x10A9D4C0
// FUNCTION: ENGINE 0x10A9D4D0
// FUNCTION: ENGINE 0x10A9D4E0
// FUNCTION: ENGINE 0x10A9D4F0
// FUNCTION: ENGINE 0x10A9D500
// FUNCTION: ENGINE 0x10A9D510
// FUNCTION: ENGINE 0x10A9D520
// FUNCTION: ENGINE 0x10A9D530
// FUNCTION: ENGINE 0x10A9D540
// FUNCTION: ENGINE 0x10A9D550
// FUNCTION: ENGINE 0x10A9D560
// FUNCTION: ENGINE 0x10A9D570
// FUNCTION: ENGINE 0x10A9D580
// FUNCTION: ENGINE 0x10A9D590
// FUNCTION: ENGINE 0x10A9D5A0
// FUNCTION: ENGINE 0x10A9D5B0
// FUNCTION: ENGINE 0x10A9D5D0
// FUNCTION: ENGINE 0x10A9D660
// FUNCTION: ENGINE 0x10A9D680
// FUNCTION: ENGINE 0x10A9D6F0
// FUNCTION: ENGINE 0x10A9D710
// FUNCTION: ENGINE 0x10A9D720
// FUNCTION: ENGINE 0x10A9D760
// FUNCTION: ENGINE 0x10A9D770
// FUNCTION: ENGINE 0x10A9D780
// FUNCTION: ENGINE 0x10A9D7C0
// FUNCTION: ENGINE 0x10A9D7D0

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10A9C0A0
// FUNCTION: ENGINE 0x10A9C150
// FUNCTION: ENGINE 0x10A9C200
// FUNCTION: ENGINE 0x10A9C2B0
// FUNCTION: ENGINE 0x10A9C370
// FUNCTION: ENGINE 0x10A9C420
// FUNCTION: ENGINE 0x10A9C4D0
// FUNCTION: ENGINE 0x10A9C580
// FUNCTION: ENGINE 0x10A9C5B0
// FUNCTION: ENGINE 0x10A9C6A0
// FUNCTION: ENGINE 0x10A9C7B0
// FUNCTION: ENGINE 0x10A9C850
// FUNCTION: ENGINE 0x10A9C8E0
// FUNCTION: ENGINE 0x10A9C980
// FUNCTION: ENGINE 0x10A9D900
// FUNCTION: ENGINE 0x10A9D930
// FUNCTION: ENGINE 0x10A9D960
// FUNCTION: ENGINE 0x10A9D990
// FUNCTION: ENGINE 0x10A9D9C0
// FUNCTION: ENGINE 0x10A9D9F0
// FUNCTION: ENGINE 0x10A9DA20
// FUNCTION: ENGINE 0x10A9DA50
// FUNCTION: ENGINE 0x10A9DA80
// FUNCTION: ENGINE 0x10A9DAB0
// FUNCTION: ENGINE 0x10A9DAE0
// FUNCTION: ENGINE 0x10A9DB10
// FUNCTION: ENGINE 0x10A9DB70
// FUNCTION: ENGINE 0x10A9DBD0
// FUNCTION: ENGINE 0x10462220
// FUNCTION: ENGINE 0x105B9480
// FUNCTION: ENGINE 0x105B9A90
// FUNCTION: ENGINE 0x105B9AA0
// FUNCTION: ENGINE 0x10AE8C20

namespace om
{
	// The descriptions of the two other kinds of name, of the byte orders and of the platforms, made when the om library
	// starts (names guessed)

	// FUNCTION: ENGINE 0x10AA2E30
	void CreateCaseInsensitiveNameType(const ClassName& name)
	{
		MetaTypeBase* type = FindMetaType(typeid(Name<CaseInsensitive64BitKey>));
		if (type == 0)
		{
			type = new MetaSimpleType<Name<CaseInsensitive64BitKey> >(name);
		}
		ThreadSafeRefCount::AddRef(&type->count);
	}

	// FUNCTION: ENGINE 0x10AA2FD0
	void CreateCaseSensitive32NameType(const ClassName& name)
	{
		MetaTypeBase* type = FindMetaType(typeid(Name<CaseSensitive32BitKey>));
		if (type == 0)
		{
			type = new MetaSimpleType<Name<CaseSensitive32BitKey> >(name);
		}
		ThreadSafeRefCount::AddRef(&type->count);
	}

	// FUNCTION: ENGINE 0x10AA3150
	void CreateEndianType(const ClassName& name)
	{
		MetaTypeBase* type = FindMetaType(typeid(Endian));
		if (type == 0)
		{
			type = new MetaEnum<Endian>(name);
		}
		ThreadSafeRefCount::AddRef(&type->count);
	}

	// FUNCTION: ENGINE 0x10AA31E0
	void CreatePlatformType(const ClassName& name)
	{
		MetaTypeBase* type = FindMetaType(typeid(Platform));
		if (type == 0)
		{
			type = new MetaEnum<Platform>(name);
		}
		ThreadSafeRefCount::AddRef(&type->count);
	}
}
// FUNCTION: ENGINE 0x10A9D8A0
// FUNCTION: ENGINE 0x10A9D8D0
// FUNCTION: ENGINE 0x10A9E040
// FUNCTION: ENGINE 0x10A9E0A0
// FUNCTION: ENGINE 0x10AA2EC0
// FUNCTION: ENGINE 0x10AA2EE0
// FUNCTION: ENGINE 0x10AA3060
// FUNCTION: ENGINE 0x10AA6ED0
// FUNCTION: ENGINE 0x10AA6F10

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10A9C880
// FUNCTION: ENGINE 0x10A9C910
// FUNCTION: ENGINE 0x10A9C9B0
// FUNCTION: ENGINE 0x10A9CA30
