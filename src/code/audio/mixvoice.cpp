// The audio-thread voice of the audio library (0x105BCEA0, 0x105BDC90) and its two mixing loops (0x105E8860,
// 0x105E8D00). The event-side handle is audio::RemotePlayer in remoteplayerevent.h; the fields here are named from
// what the code does (offsets in comments are the engine's). The functions are free functions of this unit because
// the class is declared by the event header.
#include "code/audio/remoteplayerevent.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace audio
{
	// A voice's channel-to-buffer and setter state as the mixing loops read it. The offsets are the engine's; the
	// names are guesses where the use is not plain.
	// +0x0C channel buffers of the source? +0x44 voice gain, +0x48 voice rate (frames per output sample)
	// +0x94 channel count, +0x98 ring length (0x200), +0x9C start offset, +0xA0 read position,
	// +0xA8 position in 12.12 fixed point (64-bit, low 12 fraction bits)
	// +0xB0 channel volumes [18], +0xF8 bin volumes [8], +0x118 channel x bin volume matrix [18][8]
	// +0x3E8 bin send volumes [5], +0x474 min, +0x478 max, +0x484 reverb send, +0x488 direct, +0x48C reverb,
	// +0x498 fade in ms, +0x49C fade out ms, +0x4A8 volume scale? +0x4F8 output offset,
	// +0x500 source, +0x510 loop, +0x514 random pitch, +0x518 random gain, +0x51C base rate factor,
	// +0x520/+0x524 min/max volume, +0x528/+0x52C min/max pitch, +0x530 volume/clip volume,
	// +0x534 mix bus names, +0x538 bus count, +0x544 spread, +0x548 stopped, +0x54C muted
	struct MixVoice
	{
		unsigned char unknown0[0x44];
		float gain;        // +0x44
		float rate;        // +0x48
		unsigned char unknown4C[0x94 - 0x4C];
		unsigned int channelCount; // +0x94
		unsigned int ringLength;   // +0x98
		unsigned int unknown9C;    // +0x9C
		unsigned int readPos;      // +0xA0
		unsigned char unknownA4[0xA8 - 0xA4];
		unsigned int positionLow;  // +0xA8
		unsigned int positionHigh; // +0xAC
		unsigned char unknownB0[0x94]; // includes channelVolumes and binVolumes up to +0x118? placeholder
	};
}

// The fields above stop at +0xB0; the two functions below use raw offsets like the engine's own field table.
namespace audio
{
#ifdef NONMATCHING
	extern void* FindMixStrip(const om::Name<om::CaseSensitive64BitKey>& name); // 0x105BBB30
	extern void ResetVoiceBuffers(RemotePlayer* voice); // 0x105BC790
	extern void* AllocateInputBuffer(); // 0x105CA080

	// FUNCTION: ENGINE 0x105BCEA0
	// NONMATCHING: incomplete body and unmapped engine helpers
	bool BeginVoicePlayback(RemotePlayer* voice)
	{
		// The source's length? (virtual slot 3 on source at +0x500)
		char* player = reinterpret_cast<char*>(voice);
		void* source = *reinterpret_cast<void**>(player + 0x500);
		typedef int (*SourceLengthFn)(void*);
		int length = (*(SourceLengthFn**)(*reinterpret_cast<void***>(source)))[3](source);
		if (length == 0)
			return false;
		ResetVoiceBuffers(voice);
		*reinterpret_cast<int*>(player + 0x50C) = 4;
		const float minPitch = *reinterpret_cast<float*>(player + 0x528);
		const float maxPitch = *reinterpret_cast<float*>(player + 0x52C);
		// two rand() calls form a signed 32-bit value, mapped to [0, 1) with 2^-32
		unsigned int bits = (static_cast<unsigned int>(rand()) << 17) | static_cast<unsigned int>(rand());
		float u = static_cast<float>(static_cast<int>(bits));
		if (static_cast<int>(bits) < 0)
			u += 4294967296.0f;
		*reinterpret_cast<float*>(player + 0x514) = u * 2.3283064365386963e-10f * (maxPitch - minPitch) + minPitch;
		const float minVolume = *reinterpret_cast<float*>(player + 0x520);
		const float maxVolume = *reinterpret_cast<float*>(player + 0x524);
		bits = (static_cast<unsigned int>(rand()) << 17) | static_cast<unsigned int>(rand());
		u = static_cast<float>(static_cast<int>(bits));
		if (static_cast<int>(bits) < 0)
			u += 4294967296.0f;
		*reinterpret_cast<float*>(player + 0x518) = u * 2.3283064365386963e-10f * (maxVolume - minVolume) + minVolume;
		// channel count of the source descriptor (+0x18 of [source + 8])
		void* data = *reinterpret_cast<void**>(reinterpret_cast<char*>(source) + 8);
		unsigned int channels = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(data) + 0x18);
		*reinterpret_cast<unsigned int*>(player + 0x94) = channels;
		for (unsigned int channel = 0; channel < channels; channel++)
			*reinterpret_cast<void**>(player + 0x4C + channel * 4) = AllocateInputBuffer();
		*reinterpret_cast<unsigned int*>(player + 0x98) = 0x200;
		// the loop start at +0xA8 is set from the source (Ghidra __ftol2 of a double); zero for a clip
		*reinterpret_cast<unsigned long long*>(player + 0xA8) = 0;
		*reinterpret_cast<unsigned int*>(player + 0x9C) = 0;
		*reinterpret_cast<unsigned int*>(player + 0xA0) = 0;
		return true;
	}

	// FUNCTION: ENGINE 0x105BDC90
	// NONMATCHING: incomplete body and unmapped engine helpers
	bool UpdateVoicePlayback(RemotePlayer* voice)
	{
		char* player = reinterpret_cast<char*>(voice);
		const int stopped = *reinterpret_cast<int*>(player + 0x548);
		*reinterpret_cast<unsigned int*>(player + 0x494) = static_cast<unsigned int>(stopped != 0) + 1;
		if (stopped == 1 && *reinterpret_cast<float*>(player + 0x4A8) == 0.0f)
			return false;
		// gain = volume * random gain; rate = file rate * base factor * random pitch / 48000
		*reinterpret_cast<float*>(player + 0x44) = *reinterpret_cast<float*>(player + 0x530) * *reinterpret_cast<float*>(player + 0x518);
		void* source = *reinterpret_cast<void**>(player + 0x500);
		void* data = *reinterpret_cast<void**>(reinterpret_cast<char*>(source) + 8);
		int fileRate = *reinterpret_cast<int*>(reinterpret_cast<char*>(data) + 0x1C);
		float rate = static_cast<float>(fileRate);
		if (fileRate < 0)
			rate += 4294967296.0f;
		rate *= *reinterpret_cast<float*>(player + 0x51C) * *reinterpret_cast<float*>(player + 0x514) * 2.0833333110203966e-05f;
		*reinterpret_cast<unsigned char*>(player + 0x54C) = 0;
		*reinterpret_cast<float*>(player + 0x48) = rate;
		const unsigned int busCount = *reinterpret_cast<unsigned short*>(player + 0x538);
		for (unsigned int i = 0; i < busCount; i++)
		{
			// each entry of the mix bus array at +0x534 is a 64-bit name hash; the tree entry has volume at
			// +0x1C, pitch at +0x20 and the mute/flag byte at +0x2C
			unsigned long long name = *reinterpret_cast<unsigned long long*>(*reinterpret_cast<char**>(player + 0x534) + i * 8);
			char* strip = static_cast<char*>(FindMixStrip(*reinterpret_cast<const om::Name<om::CaseSensitive64BitKey>*>(&name)));
			if (strip != 0)
			{
				*reinterpret_cast<float*>(player + 0x44) *= *reinterpret_cast<float*>(strip + 0x1C);
				*reinterpret_cast<float*>(player + 0x48) *= *reinterpret_cast<float*>(strip + 0x20);
				const bool muted = *reinterpret_cast<unsigned char*>(player + 0x54C) != 0
					|| *reinterpret_cast<unsigned char*>(strip + 0x2C) != 0;
				*reinterpret_cast<unsigned char*>(player + 0x54C) = muted ? 1 : 0;
			}
		}
		if (*reinterpret_cast<float*>(player + 0x48) > 1.9600000381469727f)
			*reinterpret_cast<float*>(player + 0x48) = 1.9600000381469727f;
		if (*reinterpret_cast<unsigned char*>(player + 0x54C) == 0)
		{
			// the full body copies the listener's position and axes into the voice's spatial state, advances
			// the ring buffer (wrap at +0x98), fills the remainder with zeroes, and when a non-looping voice
			// has reached the source's length releases the source and sets state 5 (stopped); the ring code
			// is in the Ghidra output, the distance/gain arithmetic is in remoteplayerevent.h's fields
			if (*reinterpret_cast<unsigned char*>(player + 0x510) == 0)
			{
				const unsigned long long position = static_cast<unsigned long long>(*reinterpret_cast<unsigned int*>(player + 0xA8))
					| (static_cast<unsigned long long>(*reinterpret_cast<unsigned int*>(player + 0xAC)) << 32);
				const unsigned int sourceLength = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(source) + 0x20);
				if ((position >> 32) != 0 || (sourceLength >> 12) <= (position >> 12))
				{
					*reinterpret_cast<void**>(player + 0x500) = 0;
					*reinterpret_cast<int*>(player + 0x50C) = 5;
					*reinterpret_cast<int*>(player + 0x548) = 1;
					return false;
				}
			}
		}
		return true;
	}
#endif

	// The two mixing loops (0x105E8860 with linear interpolation, 0x105E8D00 direct):
	// out[bin][i] += sample[channel] * volumes[channel * 8 + ?] * binSend[bin] * direct/reverb * fade * gain * volume
	// For each channel, the speaker mask at +0x0B0/+0x0C8 and the output mask select the active pairs. 0x105E8860
	// resamples with a 12-bit fractional position (linear between sample[index] and sample[(index+1) & (ring-1)])
	// into local[256] before mixing and computes the channel's RMS level with 0x105E85B0 when flag +0x42 is set.
	// Both loops clamp nothing and take the largest gain among the voice's channels and bins as the voice's
	// contribution to the destination mix. The full bodies are in the Ghidra output for 0x105E8860 / 0x105E8D00.
}
