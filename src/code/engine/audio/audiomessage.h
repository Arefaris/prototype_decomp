// engine::AudioMessage, AudioEmitterMessage and AudioEmitterTriggerMessage (RTTI names; classes): messages to an
// audio emitter. The emitter messages name a sound of the emitter and apply themselves to the emitter (slot 1);
// AudioEmitterTriggerMessage plays or stops the sound and sets its parameters. Unit 0x107FE2B0 - 0x107FE508 (no
// assert path; directory and file name are guesses). The audio emitter, its sounds and the audio system live in
// other units (0x1086xxxx - 0x1087xxxx) and are only declared; their names and the members' names are guesses.
#ifndef ENGINE_AUDIO_AUDIOMESSAGE_H
#define ENGINE_AUDIO_AUDIOMESSAGE_H

#include "code/core/name.h"
#include "code/engine/audio/audiomanager.h"
#include "code/engine/message.h"
#include "code/math/vector.h"
#include "code/om/allocation.h"
#include "code/om/tree.h"

namespace om
{
	class Vector;
	template<class T> class DynamicProperty;
}

namespace engine
{
	typedef core::Name<core::CaseSensitiveKey> AudioName;

	// A string of the audio library (4 bytes; another unit, 0x105B3xxx)
	struct AudioString
	{
		int handle;
	};

	// A value an audio parameter can be driven by (another unit)
	class AudioParameterSource
	{
	public:
		// 0x102FB570
		float GetValue();
	};

	// A name hash passed by value
	struct AudioHash
	{
		AudioHash(const AudioName& name)
		{
			const unsigned __int64& hash = name.GetHash();
			low = ((const unsigned int*)&hash)[0];
			high = ((const unsigned int*)&hash)[1];
		}

		unsigned int low;
		unsigned int high;
	};

	// The parameter sources of a sound bank by name hash (another unit)
	class AudioParameterTable
	{
	public:
		// 0x102F6470
		AudioParameterSource* Find(AudioHash hash);
	};

	struct AudioBank
	{
		struct Data
		{
			int unknown0[2];
			AudioName name;  // +8
			int unknown10[4];
			AudioParameterTable parameters;
		};

		AudioParameterTable* GetParameters() const
		{
			return &data->parameters;
		}

		int unknown0[2];
		Data* data;
		bool unknownC;
		bool unknownD;
		bool unknownE;  // read by the emitters' volume update
	};

	class AudioSoundList;

	// A sound an emitter plays
	class AudioSound
	{
	public:
		virtual ~AudioSound();
		// Slot 1 (0x1086E030): marks the sound with the value 2 at +0x50 (name guessed)
		virtual void Slot1();
		// Slot 2 (0x10870A30): nothing (name guessed)
		virtual void Slot2();

		// 0x108703A0: starts the event of the sound (name guessed)
		void Trigger(const AudioName& event);
		// 0x108714D0: lets the sound end (when it is not forced to stay) and moves it to the audio system's list
		void Release(int force);
		// 0x1086E000
		void MarkReleased();
		// 0x10306300: sets a parameter of the sound
		void SetParameter(const AudioName& name, const float* value);
		// 0x1093C3C0: hands the sound its position and velocity (name guessed)
		void SetSpatial(const math::Vector* newPosition, const math::Vector* newVelocity);

		void SetUnknown21(bool value)
		{
			unknown21 = value;
		}
		void UpdateUnknown24()
		{
			unknown24 = AudioSystem::Get()->GetUnknown28();
		}

		int unknown4;
		bool released;  // +8
		AudioSoundList* list;  // +0xC
		int unknown10;
		AudioBank* bank;
		int unknown18;
		float volume;  // +0x1C: scaled with the distance by the emitter
		bool unknown20;
		bool unknown21;
		int unknown24;
		unsigned char unknown28[0x50 - 0x28];
		int unknown50;  // +0x50: written by slot 1
		unsigned char unknown54[0x78 - 0x54];
		om::DynamicProperty<om::Vector>* positionProperty;  // +0x78
		om::DynamicProperty<om::Vector>* velocityProperty;  // +0x7C
		om::DynamicProperty<float>* distanceProperty;  // +0x80
		unsigned char unknown84[0x8c - 0x84];
		om::TreeNode node;  // +0x8C: in the tree of the list
		unsigned char unknown9C[0xa8 - 0x9c];
	};

	// The sounds of an emitter by name
	__declspec(align(8)) class AudioSoundList
	{
	public:
		// 0x10870AF0: an empty list of the name
		AudioSoundList(const AudioName& newName);
		// 0x10871620: takes every sound out
		~AudioSoundList();
		// 0x1086F2D0
		AudioSound* Find(const AudioName& name);
		// 0x10870D40: a new sound of name (radius unknown, category the sound's)
		AudioSound* Create(const AudioName& name, float radius, const AudioString& category);
		// 0x10871500
		void Remove(AudioSound* sound, int unknown);

		// 0x10871580: takes every sound out of the list (the flag is passed on to Release)
		void RemoveAll(int unknown);
		// 0x10870BA0: moves the sound into this list
		void Adopt(AudioSound* sound);

		AudioName name;  // 0
		om::TreeHead tree;  // 8: the tree of the sounds
		void* slots;  // 0x1C: the array of their slots (8 bytes each)
		unsigned short usedSlots;  // 0x20
		unsigned short slotCount;  // 0x22
	};

	class AudioEmitter
	{
	public:
		virtual void Slot0();
		virtual void Slot1();
		virtual void Slot2();
		virtual void Slot3();
		virtual void Slot4();
		virtual void Slot5();
		virtual void Slot6();
		virtual void Slot7();
		virtual void Update(float dt);

		// The sound list is 8-byte aligned, so the members start at +8 (the compiler pads behind the vftable)
		int unknown8[2];
		AudioSoundList sounds;  // 0x10
	};

	class AudioMessage : public IntrusiveMessage
	{
	public:
		AudioMessage(int newType, short newId) : IntrusiveMessage(newType, newId)
		{
		}
		virtual ~AudioMessage()
		{
		}

		int unknownC;
	};

	class AudioEmitterMessage : public AudioMessage
	{
	public:
		AudioEmitterMessage(int newType, short newId, const AudioName& newSound) : AudioMessage(newType, newId), sound(newSound)
		{
		}
		virtual void Apply(AudioEmitter* emitter) = 0;

		AudioName sound;
	};

	class AudioEmitterTriggerMessage : public AudioEmitterMessage
	{
	public:
		enum
		{
			MODE_KEEP = 1,
			MODE_RESTART = 2,
			MODE_ONCE = 3
		};

		// The sound and the event named, the volume, the distances and the pitches, the flag at +0x34 and the mode
		// (the engine keeps an out-of-line copy at 0x1008CEE0)
		AudioEmitterTriggerMessage(const AudioName& newSound, const AudioName& newEvent, float newVolume,
			float newMinDistance, float newMaxDistance, float newMinPitch, float newMaxPitch, bool newFlag, int newMode) :
			AudioEmitterMessage(0x15, 0, newSound),
			event(newEvent),
			minDistance(newMinDistance),
			maxDistance(newMaxDistance),
			minPitch(newMinPitch),
			maxPitch(newMaxPitch),
			volume(newVolume),
			unknown34(newFlag),
			mode(newMode)
		{
		}
		virtual void Apply(AudioEmitter* emitter);

		AudioName event;
		float minDistance;
		float maxDistance;
		float minPitch;
		float maxPitch;
		float volume;
		bool unknown34;
		int mode;
	};

	// The event and parameter names (0x11284130 - 0x11284240) and the default sound category ("!NONE!")
	extern AudioName gAudioPlay;
	extern AudioName gAudioStop;
	extern AudioName gAudioMin;
	extern AudioName gAudioMax;
	extern AudioName gAudioMinPitch;
	extern AudioName gAudioMaxPitch;
	extern AudioName gAudioVolume;
	extern AudioString gAudioNoCategory;
}

#endif
