// The accessors of engine::CharacterIntention (declared in gameobjectmessages.h; 0x107E3090 - 0x107E30F0; no assert path,
// the file name is a guess).
#include "code/engine/gameobject/gameobjectmessages.h"

namespace engine
{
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
}
