// The decoders of the audio library's files (0x10AAE4A0 - 0x10AB0200).
#include "code/audio/decoders.h"
#include "code/audio/drivers.h"
#include "code/core/criticalsection.h"
#include "code/om/allocator.h"
#include "code/om/metaproperty.h"
#include "code/om/metatype.h"
#include "code/om/stream.h"
#include "code/om/refcount.h"
#include <string.h>

namespace engine
{
	extern om::String gRadp;
	extern om::String gWav;
	extern om::String gP3d;
}

namespace audio
{
	// FUNCTION: ENGINE 0x105C7DB0
	void FileManager::RemoveDecoder(FileDecoder* decoder)
	{
		decoders.Erase(decoder != 0 ? reinterpret_cast<om::TreeNode*>(&decoder->unknown10) : 0);
	}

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

	// FUNCTION: ENGINE 0x105C67C0
	void Unknown105C67C0(void* memory)
	{
		om::Release(memory, 0x38, 4);
	}

	// FUNCTION: ENGINE 0x105C67E0
	void Unknown105C67E0(void* memory)
	{
		om::Release(memory, 0x14, 4);
	}

	// FUNCTION: ENGINE 0x105C6810
	void Unknown105C6810(void* memory)
	{
		om::Release(memory, 0x10, 4);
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

	// FUNCTION: ENGINE 0x105C7030
	void* Unknown105C7030()
	{
		return om::Allocate(Unknown105C6D50(), 0x38, 4);
	}

	// FUNCTION: ENGINE 0x105C7050
	void* Unknown105C7050()
	{
		return om::Allocate(Unknown105C6D60(), 0x14, 4);
	}

	// FUNCTION: ENGINE 0x105C7070
	void* Unknown105C7070()
	{
		return om::Allocate(Unknown105C6DE0(), 0x10, 4);
	}

	// FUNCTION: ENGINE 0x105C6F40
	void Unknown105C6F40(void* memory)
	{
		om::Release(memory, 0x40, 4);
	}

	// FUNCTION: ENGINE 0x105C6F60
	void Unknown105C6F60(void* memory)
	{
		om::Release(memory, 0x40, 4);
	}

	// FUNCTION: ENGINE 0x105C6FA0
	void Unknown105C6FA0(void* memory)
	{
		om::Release(memory, 0x40, 4);
	}

	// FUNCTION: ENGINE 0x105C6FC0
	void Unknown105C6FC0(void* memory)
	{
		om::Release(memory, 0x40, 4);
	}

	// FUNCTION: ENGINE 0x105C6EC0
	void* __stdcall Unknown105C6EC0(void* memory)
	{
		if (memory != 0)
		{
			return static_cast<char*>(memory) + 0x10;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C6EE0
	void* __stdcall Unknown105C6EE0(void* memory)
	{
		if (memory != 0)
		{
			return static_cast<char*>(memory) - 0x10;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C6F00
	void* __stdcall Unknown105C6F00(void* memory)
	{
		if (memory != 0)
		{
			return static_cast<char*>(memory) + 0x60;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C6F20
	void* __stdcall Unknown105C6F20(void* memory)
	{
		if (memory != 0)
		{
			return static_cast<char*>(memory) - 0x60;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C6E80
	const char* Unknown105C6E80()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105C7230
	void* Unknown105C7230()
	{
		return om::Allocate(Unknown105C6E80(), 0x28, 4);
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

	// FUNCTION: ENGINE 0x105C7A20
	void* Unknown105C7A20()
	{
		return om::Allocate(Unknown105C6F80(), 0x40, 4);
	}

	// FUNCTION: ENGINE 0x105C7A40
	void* Unknown105C7A40()
	{
		return om::Allocate(Unknown105C6F80(), 0x40, 4);
	}

	// FUNCTION: ENGINE 0x105C7A60
	void* Unknown105C7A60()
	{
		return om::Allocate(Unknown105C6F90(), 0x40, 4);
	}

	// FUNCTION: ENGINE 0x105C7A80
	void* Unknown105C7A80()
	{
		return om::Allocate(Unknown105C6F90(), 0x40, 4);
	}

	// FUNCTION: ENGINE 0x105C7F10
	int Unknown105C7F10(int* refCount)
	{
		return om::ThreadSafeRefCount::AddRef(&refCount[1]);
	}

	// FUNCTION: ENGINE 0x105C8490
	void Unknown105C8490(void* memory)
	{
		om::Release(memory, 0x34, 4);
	}

	struct Unknown105C70D0Node
	{
		unsigned int unknown0;
		om::String text;  // 4
	};

	// FUNCTION: ENGINE 0x105C70D0
	int Unknown105C70D0(const om::String* key, const Unknown105C70D0Node* node)
	{
		return strcmp(key->GetText(), node->text.GetText());
	}

	struct Unknown105C7120Node
	{
		char unknown0[0x28];
		om::String text;  // 0x28
	};

	// FUNCTION: ENGINE 0x105C7120
	int Unknown105C7120Method(const om::String* key, const Unknown105C7120Node* node)
	{
		return strcmp(key->GetText(), node->text.GetText());
	}

	// FUNCTION: ENGINE 0x105C8A30
	void Unknown105C8A30(void* memory)
	{
		om::Release(memory, 0x28, 4);
	}

	// FUNCTION: ENGINE 0x105C8B10
	void Unknown105C8B10(void* memory)
	{
		om::Release(memory, 0x38, 4);
	}

	struct Unknown10AADE10Node
	{
		Unknown10AADE10Node* next;  // 0
		Unknown10AADE10Node* prev;  // 4
	};

	extern Unknown10AADE10Node* gUnknown11327604;  // 0x11327604
	extern Unknown10AADE10Node* gUnknown11327608;  // 0x11327608

	// FUNCTION: ENGINE 0x10AADEC0
	void Unknown10AADEC0(void* value)
	{
		Unknown10AADE10Node* node = value != 0 ? reinterpret_cast<Unknown10AADE10Node*>(reinterpret_cast<char*>(value) + 4) : 0;
		if (gUnknown11327604 == 0)
		{
			gUnknown11327604 = node;
			node->prev = 0;
			gUnknown11327608 = node;
			node->next = 0;
		}
		else
		{
			gUnknown11327608->next = node;
			node->prev = gUnknown11327608;
			gUnknown11327608 = node;
			node->next = 0;
		}
	}

	// FUNCTION: ENGINE 0x10AADF10
	void Unknown10AADF10(void* value)
	{
		Unknown10AADE10Node* node = value != 0 ? reinterpret_cast<Unknown10AADE10Node*>(reinterpret_cast<char*>(value) + 4) : 0;
		if (node->prev == 0)
		{
			gUnknown11327604 = node->next;
		}
		else
		{
			node->prev->next = node->next;
		}
		if (!(node->next != 0))
	{
			gUnknown11327608 = node->prev;
		}
	else
	{
			node->next->prev = node->prev;
		}
	}

	// FUNCTION: ENGINE 0x10AAE8E0
	unsigned int Unknown10AAE8E0(unsigned int size, unsigned int align)
	{
		if (align == 0)
		{
			return size;
		}
		return size / align * align;
	}

	// FUNCTION: ENGINE 0x10AAE300
	void Unknown10AAE300(void* memory)
	{
		om::Release(memory, 4, 4);
	}

	// FUNCTION: ENGINE 0x10AAE370
	const char* Unknown10AAE370()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAE380
	void* Unknown10AAE380()
	{
		return om::Allocate(Unknown10AAE370(), 4, 4);
	}

	// FUNCTION: ENGINE 0x10AAE5B0
	void Unknown10AAE5B0(void* memory)
	{
		om::Release(memory, 0x74, 4);
	}

	// FUNCTION: ENGINE 0x10AAF220
	void Unknown10AAF220(void* memory)
	{
		om::Release(memory, 0x40, 4);
	}

	// FUNCTION: ENGINE 0x10AAF4A0
	void Unknown10AAF4A0(void* memory)
	{
		om::Release(memory, 0x34, 4);
	}

	// FUNCTION: ENGINE 0x10AAF500
	void Unknown10AAF500(void* memory)
	{
		om::Release(memory, 0x20, 4);
	}

	// FUNCTION: ENGINE 0x10AAFD90
	void Unknown10AAFD90(void* memory)
	{
		om::Release(memory, 0x20, 4);
	}

	// FUNCTION: ENGINE 0x10AAF630
	const char* Unknown10AAF630()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAF670
	void* Unknown10AAF670()
	{
		return om::Allocate(Unknown10AAF630(), 0x34, 4);
	}

	// FUNCTION: ENGINE 0x10AAE910
	void* PageStreamer::operator new(size_t)
	{
		return om::Allocate(AllocationTag(), sizeof(PageStreamer), __alignof(PageStreamer));
	}

	// FUNCTION: ENGINE 0x10AAE950
	void* RadicalAdpcmFile::operator new(size_t)
	{
		return om::Allocate(AllocationTag(), sizeof(RadicalAdpcmFile), __alignof(RadicalAdpcmFile));
	}

	// FUNCTION: ENGINE 0x10AAE970
	void* RadicalAdpcmDecoder::operator new(size_t)
	{
		return om::Allocate(AllocationTag(), sizeof(RadicalAdpcmDecoder), __alignof(RadicalAdpcmDecoder));
	}

	// FUNCTION: ENGINE 0x10AB0000
	bool Unknown10AB0000(om::BinaryStream* stream, unsigned int* value)
	{
		return om::ReadBinary(stream, &value[0]) && om::ReadBinary(stream, &value[1]) && om::ReadBinary(stream, &value[2]);
	}

	// FUNCTION: ENGINE 0x10AB0130
	bool Unknown10AB0130(om::BinaryStream* stream, unsigned int* value)
	{
		return om::ReadBinary(stream, &value[0]) && om::ReadBinary(stream, &value[1]) && om::ReadBinary(stream, &value[2]);
	}

	extern om::MetaTypeBase* gUnknown11327630;  // 0x11327630

	// FUNCTION: ENGINE 0x10AB0180
	om::MetaTypeBase* Unknown10AB0180()
	{
		if (gUnknown11327630 == 0)
		{
			gUnknown11327630 = om::FindMetaType(typeid(AudioFileType));
		}
		return gUnknown11327630;
	}

	// FUNCTION: ENGINE 0x10AB01A0
	bool Unknown10AB01A0(om::BinaryStream* stream, void* value)
	{
		if (gUnknown11327630 == 0)
		{
			gUnknown11327630 = om::FindMetaType(typeid(AudioFileType));
		}
		return gUnknown11327630->ReadBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x10AB01D0
	bool Unknown10AB01D0(om::BinaryStream* stream, void* value)
	{
		if (gUnknown11327630 == 0)
		{
			gUnknown11327630 = om::FindMetaType(typeid(AudioFileType));
		}
		return gUnknown11327630->ReadBinary(stream, value);
	}

	// FUNCTION: ENGINE 0x10AAF690
	void* WavData::operator new(size_t)
	{
		return om::Allocate(AllocationTag(), sizeof(WavData), __alignof(WavData));
	}

	// FUNCTION: ENGINE 0x10AAF6D0
	void* WavDataDecoder::operator new(size_t)
	{
		return om::Allocate(AllocationTag(), sizeof(WavDataDecoder), __alignof(WavDataDecoder));
	}
	// FUNCTION: ENGINE 0x105C6D30
	void Unknown105C6D30()
	{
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
// FUNCTION: ENGINE 0x10AAE4B0
