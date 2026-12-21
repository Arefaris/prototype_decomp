// The audio library's mixer strips and the mixer's own properties (0x105C25C0 - 0x105CCBB0): the accessors the
// reflection of audio::Mix and audio::MixStrip registers, and the mixer's constructor.
#include "code/audio/mix.h"
#include "code/om/textvalue.h"

namespace audio
{
	// FUNCTION: ENGINE 0x105C25C0
	const om::ClassName& MixStrip::GetName() const
	{
		return name;
	}

	// FUNCTION: ENGINE 0x105C25D0
	float MixStrip::GetVolume() const
	{
		return volume;
	}

	// FUNCTION: ENGINE 0x105CC070
	void MixStrip::SetVolume(float newVolume)
	{
		volume = newVolume;
	}

	// FUNCTION: ENGINE 0x105C25E0
	float MixStrip::GetPitch() const
	{
		return pitch;
	}

	// FUNCTION: ENGINE 0x105CC080
	void MixStrip::SetPitch(float newPitch)
	{
		pitch = newPitch;
	}

	// FUNCTION: ENGINE 0x105C25F0
	bool MixStrip::GetMuted() const
	{
		return muted;
	}

	// FUNCTION: ENGINE 0x105CC090
	bool MixStrip::GetSolo() const
	{
		return solo;
	}

	// FUNCTION: ENGINE 0x105C2600
	float MixStrip::GetReverb1() const
	{
		return reverb1;
	}

	// FUNCTION: ENGINE 0x105CC0A0
	void MixStrip::SetReverb1(float newReverb1)
	{
		reverb1 = newReverb1;
	}

	// FUNCTION: ENGINE 0x105C2610
	float MixStrip::GetSub() const
	{
		return sub;
	}

	// FUNCTION: ENGINE 0x105CC0B0
	void MixStrip::SetSub(float newSub)
	{
		sub = newSub;
	}

	// FUNCTION: ENGINE 0x105C2620
	bool MixStrip::GetPause() const
	{
		return pause;
	}

	// FUNCTION: ENGINE 0x105CC0C0
	void MixStrip::SetPause(bool newPause)
	{
		pause = newPause;
	}

	// FUNCTION: ENGINE 0x105CC0D0
	unsigned int Mix::GetFadeInTime() const
	{
		return fadeInTime;
	}

	// FUNCTION: ENGINE 0x105CC0E0
	void Mix::SetFadeInTime(unsigned int newFadeInTime)
	{
		fadeInTime = newFadeInTime;
	}

	// FUNCTION: ENGINE 0x105CC0F0
	unsigned int Mix::GetFadeOutTime() const
	{
		return fadeOutTime;
	}

	// FUNCTION: ENGINE 0x105CC100
	void Mix::SetFadeOutTime(unsigned int newFadeOutTime)
	{
		fadeOutTime = newFadeOutTime;
	}

	// FUNCTION: ENGINE 0x105CCB70
	Mix::Mix(const om::ClassName& newName) :
		Entity(newName),
		fadeInTime(1000),
		fadeOutTime(1000)
	{
	}

	// FUNCTION: ENGINE 0x105CDFF0
	om::EntityTypeBase* Mix::GetEntityType()
	{
		return om::FindEntityType(typeid(Mix));
	}

	// FUNCTION: ENGINE 0x105CF7F0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	bool Mix::Slot5(void* argument)
	{
		Unknown105CF7C0();
		return Slot6(argument);
	}
#endif

	// FUNCTION: ENGINE 0x105D0C90
	Mix::~Mix()
	{
	Unknown105CF7C0();
}

	// FUNCTION: ENGINE 0x105C25A0
	void Unknown105C25A0()
	{
	}

	// FUNCTION: ENGINE 0x105C25B0
	void Unknown105C25B0()
	{
	}

	// FUNCTION: ENGINE 0x105C28B0
	const char* Unknown105C28B0()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105C2900
	const char* Unknown105C2900()
	{
		return "";
	}


	// FUNCTION: ENGINE 0x105D0FF0
	void Unknown105D0FF0()
	{
	}

	// FUNCTION: ENGINE 0x105D0FC0
	void Unknown105D0FC0(void* memory)
	{
		om::Release(memory, 4, 4);
	}

	// FUNCTION: ENGINE 0x105C2630
	void Unknown105C2630(void* memory)
	{
		om::Release(memory, 0x24, 4);
	}

	// FUNCTION: ENGINE 0x105C2650
	void Unknown105C2650(void* memory)
	{
		om::Release(memory, 0x48, 8);
	}

	// FUNCTION: ENGINE 0x105C2930
	void* __stdcall Unknown105C2930(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 0x2C;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C2950
	void* __stdcall Unknown105C2950(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) - 0x2C;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C29B0
	void* __stdcall Unknown105C29B0(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 0x38;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C29D0
	void* __stdcall Unknown105C29D0(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) + 0x28;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C29F0
	void* __stdcall Unknown105C29F0(void* value)
	{
		if (value != 0)
		{
			return static_cast<char*>(value) - 0x28;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x105C2A10
	void* Unknown105C2A10()
	{
		return om::Allocate(Unknown105C28B0(), 0x24, 4);
	}

	// FUNCTION: ENGINE 0x105C2A30
	void* Unknown105C2A30()
	{
		return om::Allocate(Unknown105C2900(), 0x48, 8);
	}

	extern void* gUnknown11276814;  // 0x11276814

	// FUNCTION: ENGINE 0x105CC120
	int Mix::Unknown105CC120()
	{
		return *(int*)((char*)this + 0x8);
	}

}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x105CCBB0
// FUNCTION: ENGINE 0x105D0F40
