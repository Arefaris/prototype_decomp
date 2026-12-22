// The sound of the movie player (RTTI: movie::MovieAudioRenderer and movie::AudioRenderer)
#ifndef MOVIE_AUDIORENDERER_H
#define MOVIE_AUDIORENDERER_H

#include "code/audio/renderervoice.h"

namespace movie
{
	// What the movie player plays its sound through (ten slots; the names are guesses)
	class MovieAudioRenderer
	{
	public:
		virtual ~MovieAudioRenderer();
		virtual int GetError() = 0;
		virtual int GetBufferSize() = 0;
		virtual void Open(int channelCount, int sampleRate) = 0;
		virtual void SetPaused(bool paused) = 0;
		virtual void SetVolume(float volume) = 0;
		virtual void SetPan(float pan) = 0;
		virtual void SetChannelMap(const int* channels, unsigned int count) = 0;
		virtual void Lock(void** data, int* size) = 0;
		virtual void Unlock(unsigned int size) = 0;
	};

	// The one that keeps the samples in a ring buffer and is a voice of the audio renderer
	class AudioRenderer : public audio::RendererVoice, public MovieAudioRenderer
	{
	public:
		virtual void Render();

		virtual int GetError();
		virtual int GetBufferSize();
		virtual void Open(int newChannelCount, int newSampleRate);
		virtual void SetPaused(bool newPaused);
		virtual void SetVolume(float newVolume);
		virtual void SetPan(float newPan);
		virtual void SetChannelMap(const int* channels, unsigned int count);
		virtual void Lock(void** data, int* size);
		virtual void Unlock(unsigned int size);

		int channelCount;              // 0x14
		int sampleRate;                // 0x18
		char* buffer;                  // 0x1C
		unsigned int frameSize;        // 0x20: the bytes of a sample of every channel
		unsigned int readFrame;        // 0x24
		unsigned int usedFrames;       // 0x28
		unsigned int frameCount;       // 0x2C
		unsigned int writtenFrames;    // 0x30
		float volume;                  // 0x34
		float pan;                     // 0x38
		long paused;                   // 0x3C
		int channelMap[8];             // 0x40
		unsigned int channelMapCount;  // 0x60
		char lock[0x18];               // 0x64: the critical section
	};
}

#endif
