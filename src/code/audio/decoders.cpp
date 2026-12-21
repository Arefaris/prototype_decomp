// The decoders of the audio library's files (0x10AAE4A0 - 0x10AB0200).
#include "code/audio/decoders.h"

namespace engine
{
	extern om::String gRadp;
	extern om::String gWav;
	extern om::String gP3d;
}

namespace audio
{
	// FUNCTION: ENGINE 0x105C8360
	void FileManager::AddDecoder(FileDecoder* decoder)
	{
		decoders.InsertDecoder(decoder);
	}

	// The decoders the registration made (statics of the engine, names guessed)
	extern RadicalAdpcmFileDecoder* gRadicalAdpcmDecoder;  // 0x11327610
	extern WavFileDecoder* gWavDecoder;  // 0x11327620
	extern P3dFileDecoder* gP3dDecoder;  // 0x11327634

	// FUNCTION: ENGINE 0x10AAE8A0
	const char* PageStreamer::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAE8C0
	const char* RadicalAdpcmFile::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAE8D0
	const char* RadicalAdpcmDecoder::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAF640
	const char* WavData::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAF660
	const char* WavDataDecoder::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAE8B0
	const char* RadicalAdpcmFileDecoder::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAF650
	const char* WavFileDecoder::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAFFE0
	const char* P3dFileDecoder::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAE510
	RadicalAdpcmFileDecoder::RadicalAdpcmFileDecoder() :
		FileDecoder(engine::gRadp)
	{
	}

	// FUNCTION: ENGINE 0x10AAE550
	inline RadicalAdpcmFileDecoder::~RadicalAdpcmFileDecoder()
	{
	}

	// FUNCTION: ENGINE 0x10AAF4C0
	WavFileDecoder::WavFileDecoder() :
		FileDecoder(om::String::Wrap("wav"))
	{
	}

	// FUNCTION: ENGINE 0x10AAF520
	inline WavFileDecoder::~WavFileDecoder()
	{
	}

	// FUNCTION: ENGINE 0x10AAFF30
	P3dFileDecoder::P3dFileDecoder() :
		FileDecoder(engine::gP3d)
	{
	}

	// FUNCTION: ENGINE 0x10AAFF70
	inline P3dFileDecoder::~P3dFileDecoder()
	{
	}

	// FUNCTION: ENGINE 0x10AAEA10
	void RadicalAdpcmFileDecoder::Register()
	{
		RadicalAdpcmFileDecoder* decoder = new RadicalAdpcmFileDecoder;
		if (gRadicalAdpcmDecoder != decoder)
		{
			delete gRadicalAdpcmDecoder;
			gRadicalAdpcmDecoder = decoder;
		}
		gFileManager->AddDecoder(gRadicalAdpcmDecoder);
	}

	// FUNCTION: ENGINE 0x10AAEA70
	void RadicalAdpcmFileDecoder::Unregister()
	{
		gFileManager->RemoveDecoder(gRadicalAdpcmDecoder);
		if (gRadicalAdpcmDecoder != 0)
		{
			delete gRadicalAdpcmDecoder;
			gRadicalAdpcmDecoder = 0;
		}
	}

	// FUNCTION: ENGINE 0x10AAF6F0
	void WavFileDecoder::Register()
	{
		WavFileDecoder* decoder = new WavFileDecoder;
		if (gWavDecoder != decoder)
		{
			delete gWavDecoder;
			gWavDecoder = decoder;
		}
		gFileManager->AddDecoder(gWavDecoder);
	}

	// FUNCTION: ENGINE 0x10AAF750
	void WavFileDecoder::Unregister()
	{
		gFileManager->RemoveDecoder(gWavDecoder);
		if (gWavDecoder != 0)
		{
			delete gWavDecoder;
			gWavDecoder = 0;
		}
	}

	// FUNCTION: ENGINE 0x10AB0070
	void P3dFileDecoder::Register()
	{
		P3dFileDecoder* decoder = new P3dFileDecoder;
		if (gP3dDecoder != decoder)
		{
			delete gP3dDecoder;
			gP3dDecoder = decoder;
		}
		gFileManager->AddDecoder(gP3dDecoder);
	}

	// FUNCTION: ENGINE 0x10AB00D0
	void P3dFileDecoder::Unregister()
	{
		gFileManager->RemoveDecoder(gP3dDecoder);
		if (gP3dDecoder != 0)
		{
			delete gP3dDecoder;
			gP3dDecoder = 0;
		}
	}

	// FUNCTION: ENGINE 0x105C6E60
	bool Equal(int const* first, int const* second)
	{
		if (*first == *second)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x105C6D30
	void Unknown105C6D30()
	{
	}

	// FUNCTION: ENGINE 0x105C6D50
	const char* Unknown105C6D50()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105C6D60
	const char* Unknown105C6D60()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105C6DE0
	const char* Unknown105C6DE0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105C6E80
	const char* Unknown105C6E80()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105C6F80
	const char* Unknown105C6F80()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105C6F90
	const char* Unknown105C6F90()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAE370
	const char* Unknown10AAE370()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAF630
	const char* Unknown10AAF630()
	{
		return "";
	}

}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10AAE4A0
// FUNCTION: ENGINE 0x10AAE4D0
// FUNCTION: ENGINE 0x10AAE930
// FUNCTION: ENGINE 0x10AAE990
// FUNCTION: ENGINE 0x10AAF6B0
// FUNCTION: ENGINE 0x10AAF780
// FUNCTION: ENGINE 0x10AB0050
// FUNCTION: ENGINE 0x10AB0100
