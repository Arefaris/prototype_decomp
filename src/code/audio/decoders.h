// The decoders of the audio library's files (RTTI: audio::FileDecoder and the decoders of the Radical ADPCM, wave and
// P3D formats): the content system keeps one decoder for each file format, and asks them in turn to open a file.
#ifndef AUDIO_DECODERS_H
#define AUDIO_DECODERS_H

#include "code/om/allocation.h"
#include "code/om/string.h"
#include "code/om/tree.h"

namespace audio
{
	class DecoderFile;
	class FileDecoder;

	// The audio library's manager of the files and their decoders (the object at 0x11276834; class and member names guessed)
	class FileManager
	{
	public:
		// 0x105C7B30
		FileManager(unsigned int unknown1, unsigned int unknown2, unsigned int unknown3, unsigned int unknown4,
			unsigned int unknown5);
		// 0x105C7CC0
		~FileManager();
		OM_ALLOCATION(FileManager);
		// 0x10AA9D20 / 0x10AA9D70: makes the manager the audio library uses, and deletes it
		static void Create(unsigned int unknown1, unsigned int unknown2, unsigned int unknown3, unsigned int unknown4,
			unsigned int unknown5);
		static void Destroy();
		// 0x105C8360 / 0x105C7DB0: takes a decoder into the list the manager asks, and out of it again
		void AddDecoder(FileDecoder* decoder);
		void RemoveDecoder(FileDecoder* decoder);

		unsigned int unknown0[3];
		// The decoders by their extension (0x105C8360 enters one, 0x105C7DB0 takes it out)
		om::TreeHead decoders;  // +0xC
		unsigned int unknown20[0x20];
	};
	extern FileManager* gFileManager;

	// Opens the files of one format (RTTI: audio::FileDecoder; the extension of the format is a counted string). The
	// engine allocates 0x20 bytes for each decoder; the part behind the extension is not used by them.
	class FileDecoder
	{
	public:
		explicit FileDecoder(const om::String& newExtension) :
			extension(newExtension)
		{
		}
		// Slot 0: opens the file the stream holds (the first argument receives the file, null when the format is not
		// the decoder's; the third describes where the stream comes from)
		virtual void Create(DecoderFile** result, void* stream, void* source) = 0;
		virtual ~FileDecoder()
		{
		}

		om::String extension;  // 4
		unsigned char unknown10[0x10];
	};

	// The classes of the decoded files and their readers, so far only as far as their allocations (RTTI: audio::PageStreamer,
	// audio::RadicalAdpcmFile, audio::RadicalAdpcmDecoder, audio::WavData and audio::WavDataDecoder; the sizes are the
	// engine's)
	class PageStreamer
	{
	public:
		static void* operator new(size_t size);
		static const char* AllocationTag();
		unsigned int unknown0[0x10];
	};
	class RadicalAdpcmFile
	{
	public:
		static void* operator new(size_t size);
		static const char* AllocationTag();
		unsigned int unknown0[0x1D];
	};
	class RadicalAdpcmDecoder
	{
	public:
		static void* operator new(size_t size);
		static const char* AllocationTag();
		unsigned int unknown0[0x10];
	};
	class WavData
	{
	public:
		static void* operator new(size_t size);
		static const char* AllocationTag();
		unsigned int unknown0[0x1D];
	};
	class WavDataDecoder
	{
	public:
		static void* operator new(size_t size);
		static const char* AllocationTag();
		unsigned int unknown0[8];
	};

	// The decoder of the Radical ADPCM format
	class RadicalAdpcmFileDecoder : public FileDecoder
	{
	public:
		// 0x10AAE510
		RadicalAdpcmFileDecoder();
		// Slot 0 (0x10AAEBC0)
		virtual void Create(DecoderFile** result, void* stream, void* source);
		// 0x10AAE550 (the deleting form is the scalar deleting destructor)
		virtual ~RadicalAdpcmFileDecoder();
		OM_ALLOCATION(RadicalAdpcmFileDecoder);

		// 0x10AAEA10 / 0x10AAEA70: makes the decoder and enters it with the manager, and takes it out and deletes it again
		static void Register();
		static void Unregister();
	};

	// The decoder of the wave format
	class WavFileDecoder : public FileDecoder
	{
	public:
		// 0x10AAF4C0
		WavFileDecoder();
		// Slot 0 (0x10AAFB80)
		virtual void Create(DecoderFile** result, void* stream, void* source);
		// 0x10AAF520 (the deleting form is the scalar deleting destructor)
		virtual ~WavFileDecoder();
		OM_ALLOCATION(WavFileDecoder);

		// 0x10AAF6F0 / 0x10AAF750
		static void Register();
		static void Unregister();
	};

	// The decoder of the files of the P3D chunk format
	class P3dFileDecoder : public FileDecoder
	{
	public:
		// 0x10AAFF30
		P3dFileDecoder();
		// Slot 0 (0x10AB0200)
		virtual void Create(DecoderFile** result, void* stream, void* source);
		// 0x10AAFF70 (the deleting form is the scalar deleting destructor)
		virtual ~P3dFileDecoder();
		OM_ALLOCATION(P3dFileDecoder);

		// 0x10AB0070 / 0x10AB00D0
		static void Register();
		static void Unregister();
	};
}

#endif
