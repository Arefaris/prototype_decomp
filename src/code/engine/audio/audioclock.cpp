// The audio clock of the engine (0x10AA9B40 - 0x10AA9BB0): the singleton that tells the audio library how long the frame
// took.
#include "code/engine/audio/audiomanager.h"
#include "code/audio/remoteplayerevent.h"
#include "code/core/time.h"

#include "code/audio/decoders.h"
#include "code/audio/drivers.h"
#include "code/audio/nulldriver.h"
#include "code/audio/outputmeter.h"
#include "code/audio/renderer.h"
#include "code/mgraph/envelope.h"
#include "code/mgraph/nodes.h"
#include "code/om/metatype.h"

namespace audio
{
	// The steps of the audio library's start-up and shut-down that nothing names yet (names guessed)
	void ShutdownMixer();  // 0x105C5680
	void ShutdownRemotePlayers();  // 0x105BB550
	void ShutdownMixVoices();  // 0x105BBB00
	void ShutdownEffects();  // 0x105BD710
	void ShutdownReverbs();  // 0x105BB410
	void StopRenderer();  // 0x105D2570
	void ReleaseAudioFileType();  // 0x10AB6C20
	void ReleaseMixTypes();  // 0x105B9B80
	void ShutdownContent();  // 0x105CEEB0
	void ShutdownStreams();  // 0x105C5370
	// 0x113275F4: what FindMetaType answered for the trigger data (a word of this unit)
	extern om::MetaTypeBase* gTriggerDataType;
}

namespace mgraph
{
	void ReleaseEnvelopeTypes();  // 0x10AB2300
}

namespace audio
{
	// The set of the sounds the audio library keeps running (0x11276814; class and member names guessed)
	class Scheduler
	{
	public:
		// 0x105C2AB0
		~Scheduler();
		// 0x105C34A0: lets the sounds advance by that many milliseconds
		void Advance(float milliseconds);
		OM_ALLOCATION(Scheduler);

		unsigned int unknown0[0xE];
	};
	extern Scheduler* gScheduler;

	// FUNCTION: ENGINE 0x10AA9C50
	const char* Scheduler::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AA9C70
	const char* OutputMeter::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AA9C60
	const char* FileManager::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AA9D20
	void FileManager::Create(unsigned int unknown1, unsigned int unknown2, unsigned int unknown3, unsigned int unknown4,
		unsigned int unknown5)
	{
		gFileManager = new FileManager(unknown1, unknown2, unknown3, unknown4, unknown5);
	}

	// FUNCTION: ENGINE 0x10AA9D70
	// NONMATCHING: shrink-wrap, the engine loads the manager into the register of the call and saves esi behind the test (78.3 %)
#ifdef NONMATCHING
	void FileManager::Destroy()
	{
		FileManager* manager = gFileManager;
		if (manager != 0)
		{
			delete manager;
		}
		gFileManager = 0;
	}
#endif

	// FUNCTION: ENGINE 0x10AA9C80
	const char* EventQueue::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AA9DE0
	void EventQueue::Create(unsigned int newCapacity)
	{
		gEventQueue = new EventQueue(newCapacity);
	}
}

namespace engine
{
	// FUNCTION: ENGINE 0x10AA9C40
	const char* AudioClock::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AA9C90
	const char* AudioClockInfo::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x10AAA420
	AudioClock::~AudioClock()
	{
		if (info->unknown10 == false)
		{
			audio::gRenderer->SetDriver(0);
			if (unknown4 == false || unknown5 == true)
			{
				{
					audio::Renderer* renderer = audio::gRenderer;
					renderer->RemoveDriverKey(audio::XAudio2RendererDriver::GetDriverKey());
				}
			}
			if (unknown4 == true || unknown5 == true)
			{
				{
					audio::Renderer* renderer = audio::gRenderer;
					renderer->RemoveDriverKey(audio::DirectSoundRendererDriverImpl::GetDriverKey());
				}
				{
					audio::Renderer* renderer = audio::gRenderer;
					renderer->RemoveDriverKey(audio::WdmKsRendererDriver::GetDriverKey());
				}
				{
					audio::Renderer* renderer = audio::gRenderer;
					renderer->RemoveDriverKey(audio::AsioRendererDriver::GetDriverKey());
				}
				{
					audio::Renderer* renderer = audio::gRenderer;
					renderer->RemoveDriverKey(audio::MmeRendererDriver::GetDriverKey());
				}
			}
			{
				audio::Renderer* renderer = audio::gRenderer;
				renderer->RemoveDriverKey(audio::NullRendererDriver::GetDriverKey());
			}
		}
		audio::ShutdownMixer();
		if (info->unknown10 == false)
		{
			audio::ShutdownRemotePlayers();
			audio::ShutdownMixVoices();
			audio::ShutdownEffects();
			audio::ShutdownReverbs();
			delete audio::gEventQueue;
		}
		audio::WavFileDecoder::Unregister();
		audio::RadicalAdpcmFileDecoder::Unregister();
		audio::P3dFileDecoder::Unregister();
		delete audio::gFileManager;
		audio::gFileManager = 0;
		if (info->unknown10 == false)
		{
			audio::StopRenderer();
		}
		delete audio::OutputMeter::Get();
		audio::ReleaseAudioFileType();
		audio::ReleaseMixTypes();
		mgraph::ReleaseEnvelopeTypes();
		om::MetaTypeBase*& cache = audio::gTriggerDataType;
		if (cache == 0)
		{
			cache = om::FindMetaType(typeid(mgraph::TriggerData));
		}
		om::MetaTypeBase* type = cache;
		if (om::ThreadSafeRefCount::Release(&cache->count) == 0 && type != 0)
		{
			delete type;
		}
		audio::Scheduler* scheduler = audio::gScheduler;
		cache = 0;
		delete scheduler;
		audio::ShutdownContent();
		audio::ShutdownStreams();
		AudioClockInfo* clockInfo = info;
		if (clockInfo != 0)
		{
			delete clockInfo;
		}
		instance = 0;
	}

	// FUNCTION: ENGINE 0x10AAA610
	void AudioClock::Create(const AudioConfig* config)
	{
		new AudioClock(config);
	}

	// FUNCTION: ENGINE 0x10AAA670
	// NONMATCHING: shrink-wrap, the engine loads the instance into the register of the call and saves esi behind the test (72.7 %)
#ifdef NONMATCHING
	void AudioClock::Destroy()
	{
		AudioClock* clock = instance;
		if (clock != 0)
		{
			delete clock;
		}
	}
#endif

	// FUNCTION: ENGINE 0x10AA9B40
	AudioClock* AudioClock::Get()
	{
		return instance;
	}

	// FUNCTION: ENGINE 0x10AA9B50
	void AudioClock::Update()
	{
		unsigned int now = core::GetMilliseconds();
		audio::gScheduler->Advance(static_cast<float>(now - info->lastTime));
		info->lastTime = now;
		audio::gRemotePlayers->ReleaseFinished();
		audio::gEventQueue->Publish();
	}
}
