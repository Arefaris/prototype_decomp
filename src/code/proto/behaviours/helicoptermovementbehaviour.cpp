#include "code/proto/reflectedstubs.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/playbackmessage.h"

// proto::HelicopterMovementBehaviour's virtual functions, declared in proto/reflectedstubs.h until its layout is
// recovered. No assert path; the file name is a guess.
namespace engine
{
	extern const char* gInitialStateName;
}

namespace proto
{
	// FUNCTION: ENGINE 0x103DDA10
	void HelicopterMovementBehaviour::Slot11(const math::Vector* destination, float maxSpeed, bool newBrake, bool newFlag)
	{
		if (moveState != 2)
		{
			unknown534 = true;
		}
		MovementBehaviour::Slot11(destination, maxSpeed, newBrake, newFlag);
	}

	// FUNCTION: ENGINE 0x103DDE00
	void HelicopterMovementBehaviour::Slot1()
	{
		MovementBehaviour::Slot1();
		turnFactor = defaultTurnFactor;
		velocity.x = velocity.y = velocity.z = 0.0f;
		const core::Name<core::CaseSensitiveKey> none("", 1);
		const core::Name<core::CaseSensitiveKey> initial(engine::gInitialStateName, 1);
		engine::PlaybackMessage playback(initial, none, false, false, 0.0f);
		owner->SendMessage(&playback);
	}

	// FUNCTION: ENGINE 0x103DE1F0
	void HelicopterMovementBehaviour::Slot9(float dt)
	{
		FlyingBehaviour::Slot9(dt);
		Unknown103DD8B0(dt);
	}
}
