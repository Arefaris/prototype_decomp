// The accessors of engine::CharacterIntention (declared in gameobjectmessages.h; 0x107E3090 - 0x107E30F0; no assert path,
// the file name is a guess).
#include "code/engine/gameobject/gameobjectmessages.h"

namespace engine
{
	// FUNCTION: ENGINE 0x107E2490
	void CharacterIntentionButton::Reset()
	{
		state = 0;
		value = 0.0f;
		time = 0.0f;
	}

	// FUNCTION: ENGINE 0x107E25C0
	void CharacterIntentionAxis::Reset()
	{
		x = 0.0f;
		y = 0.0f;
	}

	// FUNCTION: ENGINE 0x107E2620
	void CharacterIntentionUnknown28::Reset()
	{
		values[0] = 0.0f;
		values[1] = 0.0f;
		values[2] = 0.0f;
		values[3] = 0.0f;
	}

	// FUNCTION: ENGINE 0x107E3090
	CharacterIntentionButton* CharacterIntention::GetButton(int index)
	{
		return &buttons[index];
	}

	// FUNCTION: ENGINE 0x107E30A0
	CharacterIntentionButton* CharacterIntention::GetButtonOther(int index)
	{
		return &buttons[index];
	}

	// FUNCTION: ENGINE 0x107E30B0
	CharacterIntentionAxis* CharacterIntention::GetAxis(int index)
	{
		return &axes[index];
	}

	// FUNCTION: ENGINE 0x107E30F0
	void CharacterIntention::SetStateName(const core::Name<core::CaseSensitiveKey>& newName)
	{
		stateName = newName;
	}

	// FUNCTION: ENGINE 0x107E31F0
	void CharacterIntention::Reset()
	{
		unsigned int buttonCount = buttonsEnd - buttons;
		for (unsigned int i = 0; i < buttonCount; ++i)
		{
			buttons[i].Reset();
		}
		unsigned int j = 0;
		unsigned int axisCount = axesEnd - axes;
		for (; j < axisCount; ++j)
		{
			axes[j].Reset();
		}
		unsigned int count = unknown2C - unknown28;
		for (unsigned int k = 0; k < count; ++k)
		{
			unknown28[k].Reset();
		}
		unknown34.Reset();
		core::Name<core::CaseSensitiveKey> empty("", 1);
		SetStateName(empty);
	}
}
