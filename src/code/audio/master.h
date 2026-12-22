// The global at 0x11276374 that the game's sound players reach the audio library's filter through (the class of the
// object is a guess; audio::Filter is an RTTI name, derived from audio::Effect). Only what the game's events use is declared.
#ifndef AUDIO_MASTER_H
#define AUDIO_MASTER_H

#include "code/om/allocation.h"

namespace audio
{
	class Filter
	{
	public:
		// 0x105BBFF0 (name guess): sets the filter up for a cut-off frequency and a quality (the kind 0 is the low pass)
		void Set(int kind, float cutoff, float quality);
	};

	// 0x105BB600: the tag the object is allocated under
	const char* Unknown105BB600();

	class Master
	{
	public:
		// 0x105BB930 / 0x105BB510
		Master();
		~Master();

		static void* operator new(size_t size)
		{
			return om::Allocate(Unknown105BB600(), static_cast<unsigned int>(size), 4);
		}
		static void operator delete(void* memory)
		{
			om::Release(memory, sizeof(Master), 4);
		}

		unsigned char unknown0[0x2420];
		Filter filter;  // +0x2420
		unsigned char unknown2421[0x14020 - 0x2421];
	};

	extern Master* gMaster;
}

#endif
