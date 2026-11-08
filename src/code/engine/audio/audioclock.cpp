// The audio clock of the engine (0x10AA9B40 - 0x10AA9BB0): the singleton that tells the audio library how long the frame
// took.
#include "code/engine/audio/audiomanager.h"
#include "code/audio/remoteplayerevent.h"
#include "code/core/time.h"

namespace audio
{
	// The set of the sounds the audio library keeps running (0x11276814; class and member names guessed)
	class Scheduler
	{
	public:
		// 0x105C34A0: lets the sounds advance by that many milliseconds
		void Advance(float milliseconds);
	};
	extern Scheduler* gScheduler;
}

namespace engine
{
	// FUNCTION: ENGINE 0x10AA9B40
	AudioClock* AudioClock::Get()
	{
		return instance;
	}

	// FUNCTION: ENGINE 0x10AA9B50
	void AudioClock::Update()
	{
		unsigned int now = core::GetMilliseconds();
		audio::gScheduler->Advance(static_cast<float>(now - *lastTime));
		*lastTime = now;
		audio::gRemotePlayers->ReleaseFinished();
		audio::gEventQueue->Publish();
	}
}
