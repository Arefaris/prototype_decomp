// engine::AudioCue: see the header.
#include "code/engine/audio/audiocue.h"
#include "code/engine/audio/audiomanager.h"
#include "code/om/metatype.h"

namespace engine
{
	// The global GetInstance hands out (name guess)
	extern MusicChannel* gMusicChannel;

	// FUNCTION: ENGINE 0x1087E450
	MusicChannel* MusicChannel::GetInstance()
	{
		return gMusicChannel;
	}

	// FUNCTION: ENGINE 0x1087EFF0
	void MusicChannel::Play(const core::Name<core::CaseSensitiveKey>& channel,
		const core::Name<core::CaseSensitiveKey>& music, const core::Name<core::CaseSensitiveKey>& group, int priority,
		bool loop)
	{
		PlayCue(channel, music, group, 0, 0, priority, loop);
	}

	// FUNCTION: ENGINE 0x1087EA50
	AudioCue::AudioCue(om::Entity* newEntity)
	{
		reference.entity = newEntity;
		if (newEntity != 0)
		{
			om::ThreadSafeRefCount::AddRef(&newEntity->count);
		}
	}

	// FUNCTION: ENGINE 0x1087E650
	void AudioCue::Slot3(int unused)
	{
		om::StreamContext context;
		context.Set(om::GetStreamContextObject(), om::GetStreamContextObject(), om::GetStreamContextObject(),
			om::GetStreamContextObject());
		om::StreamContext* pointer = &context;
		reference.entity->Slot8(&pointer);
	}

	// FUNCTION: ENGINE 0x1087E6B0
	bool AudioCue::IsReady()
	{
		return reference.entity->Slot1() ? true : false;
	}

	// FUNCTION: ENGINE 0x1087EAB0
	// The compiler's destructor of AudioCue (the class declares none)

	// FUNCTION: ENGINE 0x1087E540
	const char* AudioCue::AllocationTag()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x1087E510
	void Unknown1087E510()
	{
	}

	// FUNCTION: ENGINE 0x1087E520
	const char* Unknown1087E520()
	{
		return "";
	}

}

// Kept copies (inline members of this unit):
// FUNCTION: ENGINE 0x1087E970
// FUNCTION: ENGINE 0x1087EA90
// FUNCTION: ENGINE 0x1087EAF0
