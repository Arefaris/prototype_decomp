// The fight tracks the engine registers and the factories that build them (see trackfactory.h). The unit runs
// 0x108078E0 - 0x10809000: the playback track, its properties and factory, then the same for the sound, music and
// scenario tracks.
#include "code/engine/fight/trackfactory.h"
#include "code/engine/audio/audiotracks.h"

namespace engine
{
	// The properties of the playback track, built by RegisterProperties and freed by ClearProperties
	fight::Property** gPlaybackTrackProperties;

	// ---- the members the properties write ------------------------------------------------------------------------

	// FUNCTION: ENGINE 0x108078E0
	bool PlaybackTrack::SetTimeBegin(float value)
	{
		timeBegin = value;
		return true;
	}

	// FUNCTION: ENGINE 0x108078F0
	bool PlaybackTrack::SetNotifyOnPlaybackFinished(bool value)
	{
		notifyOnPlaybackFinished = value;
		return true;
	}

	// FUNCTION: ENGINE 0x10807920
	bool PlaybackTrack::SetState(const fight::Name& value)
	{
		state = value;
		return true;
	}

	// FUNCTION: ENGINE 0x10807940
	bool PlaybackTrack::SetSpecificPlaybackSet(const fight::Name& value)
	{
		specificPlaybackSet = value;
		return true;
	}

	// FUNCTION: ENGINE 0x10807900
	fight::Property* PlaybackTrack::GetProperty(int index)
	{
		return gPlaybackTrackProperties[index];
	}

	// FUNCTION: ENGINE 0x10807910
	void PlaybackTrack::ClearProperties()
	{
		fight::FreePropertyList(&gPlaybackTrackProperties);
	}

	// FUNCTION: ENGINE 0x10807990
	float PlaybackTrack::GetTimeBegin() const
	{
		return timeBegin;
	}

	// FUNCTION: ENGINE 0x108079A0
	float PlaybackTrack::Slot10() const
	{
		return 0.0f;
	}

	// ---- the track itself ----------------------------------------------------------------------------------------

	// FUNCTION: ENGINE 0x10807960
	PlaybackTrack::PlaybackTrack()
		: timeBegin(0.0f), notifyOnPlaybackFinished(false)
	{
	}

	// FUNCTION: ENGINE 0x108079B0
	PlaybackTrack::~PlaybackTrack()
	{
	}

	// ---- the property list ---------------------------------------------------------------------------------------

	// FUNCTION: ENGINE 0x10807B50
	// EQUIVALENT: the engine saves esi in the entry block, before the guard's branch (cmp, push esi, jne); ours sinks
	// the push behind the branch and leaves the early exit without the pop; every other instruction is the engine's (98.1 %)
	void PlaybackTrack::RegisterProperties()
	{
		if (gPlaybackTrackProperties != 0)
		{
			return;
		}

		{
			fight::Property* properties[256] = { 0 };
			fight::Property* property = new fight::PropertyFloatConstRange<PlaybackTrack>("timeBegin", &PlaybackTrack::SetTimeBegin);
			properties[0] = property;
			property = new fight::PropertyName<PlaybackTrack>("state", &PlaybackTrack::SetState);
			properties[1] = property;
			property = new fight::PropertyName<PlaybackTrack>("specificPlaybackSet", &PlaybackTrack::SetSpecificPlaybackSet);
			properties[2] = property;
			property = new fight::PropertyBool<PlaybackTrack>("notifyOnPlaybackFinished", &PlaybackTrack::SetNotifyOnPlaybackFinished);
			properties[3] = property;
			fight::RegisterPropertyList(properties, &gPlaybackTrackProperties);
		}
	}

	// ---- the factory ---------------------------------------------------------------------------------------------

	// FUNCTION: ENGINE 0x10807AC0
	fight::TrackFactory* CreatePlaybackTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<PlaybackTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x10807AE0
	void RegisterPlaybackTrackFactory(fight::TrackRegistry* registry, const char* name)
	{
		fight::TrackFactoryCasterTemplate<PlaybackTrack> caster;
		registry->AddFactory(fight::FindTrackFactory(name, &caster));
	}

	// FUNCTION: ENGINE 0x108082A0
	fight::TrackFactory* CreateDialogueTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<DialogueTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x108082C0
	fight::TrackFactory* CreateSoundTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<SoundTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x108082E0
	fight::TrackFactory* CreateSoundBoolValueTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<SoundBoolValueTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x10808300
	fight::TrackFactory* CreateMixerTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<MixerTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x10808320
	fight::TrackFactory* CreateMusicTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<MusicTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x10808340
	fight::TrackFactory* CreateReverbTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<ReverbTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x10808360
	fight::TrackFactory* CreateSoundZoneTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<SoundZoneTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x10808380
	void RegisterAudioTrackFactories(fight::TrackRegistry* registry)
	{
		{
			fight::TrackFactoryCasterTemplate<DialogueTrack> caster;
			registry->AddFactory(fight::FindTrackFactory("dialogue", &caster));
		}
		{
			fight::TrackFactoryCasterTemplate<SoundTrack> caster;
			registry->AddFactory(fight::FindTrackFactory("sound", &caster));
		}
		{
			fight::TrackFactoryCasterTemplate<SoundBoolValueTrack> caster;
			registry->AddFactory(fight::FindTrackFactory("soundBoolValue", &caster));
		}
		{
			fight::TrackFactoryCasterTemplate<MixerTrack> caster;
			registry->AddFactory(fight::FindTrackFactory("mixer", &caster));
		}
		{
			fight::TrackFactoryCasterTemplate<MusicTrack> caster;
			registry->AddFactory(fight::FindTrackFactory("music", &caster));
		}
		{
			fight::TrackFactoryCasterTemplate<ReverbTrack> caster;
			registry->AddFactory(fight::FindTrackFactory("reverb", &caster));
		}
		{
			fight::TrackFactoryCasterTemplate<SoundZoneTrack> caster;
			registry->AddFactory(fight::FindTrackFactory("soundZone", &caster));
		}
	}

	template class fight::PropertyFloatConstRange<PlaybackTrack>;
	template class fight::PropertyBool<PlaybackTrack>;
	template class fight::PropertyName<PlaybackTrack>;
	template class fight::TrackFactoryTemplate<PlaybackTrack>;
	template class fight::TrackFactoryCasterTemplate<PlaybackTrack>;
	template class fight::TrackFactoryTemplate<DialogueTrack>;
	template class fight::TrackFactoryCasterTemplate<DialogueTrack>;
	template class fight::TrackFactoryTemplate<SoundTrack>;
	template class fight::TrackFactoryCasterTemplate<SoundTrack>;
	template class fight::TrackFactoryTemplate<SoundBoolValueTrack>;
	template class fight::TrackFactoryCasterTemplate<SoundBoolValueTrack>;
	template class fight::TrackFactoryTemplate<MixerTrack>;
	template class fight::TrackFactoryCasterTemplate<MixerTrack>;
	template class fight::TrackFactoryTemplate<MusicTrack>;
	template class fight::TrackFactoryCasterTemplate<MusicTrack>;
	template class fight::TrackFactoryTemplate<ReverbTrack>;
	template class fight::TrackFactoryCasterTemplate<ReverbTrack>;
	template class fight::TrackFactoryTemplate<SoundZoneTrack>;
	template class fight::TrackFactoryCasterTemplate<SoundZoneTrack>;
}

// The unit's template instances (the property and factory classes of its tracks and conditions), mapped in symbols.txt:
// FUNCTION: ENGINE 0x10807A20
// FUNCTION: ENGINE 0x10807A40
// FUNCTION: ENGINE 0x10807A60
// FUNCTION: ENGINE 0x10807A70
// FUNCTION: ENGINE 0x10807A90
// FUNCTION: ENGINE 0x10807AB0
// FUNCTION: ENGINE 0x10807B10
// FUNCTION: ENGINE 0x10807B30
// FUNCTION: ENGINE 0x10807CF0
// FUNCTION: ENGINE 0x10807D00
// FUNCTION: ENGINE 0x10807D30
// FUNCTION: ENGINE 0x10807D60
// FUNCTION: ENGINE 0x10807D80
// FUNCTION: ENGINE 0x10807DC0
// FUNCTION: ENGINE 0x10807DD0
// FUNCTION: ENGINE 0x10807E00
// FUNCTION: ENGINE 0x10807E30
// FUNCTION: ENGINE 0x10807E50
// FUNCTION: ENGINE 0x10807E90
// FUNCTION: ENGINE 0x10807EA0
// FUNCTION: ENGINE 0x10807ED0
// FUNCTION: ENGINE 0x10807F00
// FUNCTION: ENGINE 0x10807F20
// FUNCTION: ENGINE 0x10807F60
// FUNCTION: ENGINE 0x10807F70
// FUNCTION: ENGINE 0x10807FA0
// FUNCTION: ENGINE 0x10807FD0
// FUNCTION: ENGINE 0x10807FF0
// FUNCTION: ENGINE 0x10808030
// FUNCTION: ENGINE 0x10808040
// FUNCTION: ENGINE 0x10808070
// FUNCTION: ENGINE 0x108080A0
// FUNCTION: ENGINE 0x108080C0
// FUNCTION: ENGINE 0x10808100
// FUNCTION: ENGINE 0x10808110
// FUNCTION: ENGINE 0x10808140
// FUNCTION: ENGINE 0x10808170
// FUNCTION: ENGINE 0x10808190
// FUNCTION: ENGINE 0x108081D0
// FUNCTION: ENGINE 0x108081E0
// FUNCTION: ENGINE 0x10808210
// FUNCTION: ENGINE 0x10808240
// FUNCTION: ENGINE 0x10808260

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x10807A00
