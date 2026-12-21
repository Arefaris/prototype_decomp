// The debug hooks of the audio system that do nothing in this build (code/engine/audio/audiodebug.cpp; the file name is a guess, the unit
// starts at 0x10895650). Names are guesses.
#include "code/om/string.h"

namespace engine
{
	class AudioDebug
	{
	public:
		// 0x10895650
		void SetVolume(float volume);

		int spewMode;
	};

	// FUNCTION: ENGINE 0x10895650
	void AudioDebug::SetVolume(float volume)
	{
	}

	// FUNCTION: ENGINE 0x10895720
	void SetAudioDebugOutput(bool enable)
	{
	}

	// FUNCTION: ENGINE 0x10895730
	void SetAudioDebugRendering(bool enable)
	{
	}

	// FUNCTION: ENGINE 0x10895740
	void SetAudioGroupVisible(const om::String& group, bool visible)
	{
	}

	// FUNCTION: ENGINE 0x10895660
	void Unknown10895660()
	{
	}

	// FUNCTION: ENGINE 0x108956F0
	void Unknown108956F0()
	{
	}

	// FUNCTION: ENGINE 0x10895580
	int Unknown10895580()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10895590
	void Unknown10895590()
	{
	}

	// FUNCTION: ENGINE 0x10895630
	void Unknown10895630()
	{
	}

	// FUNCTION: ENGINE 0x10895640
	void Unknown10895640()
	{
	}

	// FUNCTION: ENGINE 0x10895750
	void Unknown10895750()
	{
	}

	// FUNCTION: ENGINE 0x10895770
	const char* Unknown10895770()
	{
		return "";
	}


	// FUNCTION: ENGINE 0x108957C0
	void Unknown108957C0()
	{
	}
}
