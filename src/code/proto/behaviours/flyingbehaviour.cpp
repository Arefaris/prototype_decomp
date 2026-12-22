#include "code/proto/reflectedstubs.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/physics/setintersectionpropertiesmessage.h"
#include "code/engine/playbackmessage.h"

// proto::FlyingBehaviour's virtual functions, declared in proto/reflectedstubs.h until its layout is recovered. No
// assert path; the file name is a guess.
namespace engine
{
	extern const char* gInitialStateName;
}

namespace proto
{
	// FUNCTION: ENGINE 0x103D78F0
	void FlyingBehaviour::Update(float dt, unsigned short mask)
	{
		MovementBehaviour::Update(dt, mask);
	}

	// FUNCTION: ENGINE 0x103D7A40
	void FlyingBehaviour::Slot1()
	{
		MovementBehaviour::Slot1();
		engine::SetIntersectionPropertiesMessage intersection(0x100000, true, 0, false);
		owner->SendMessage(&intersection);
		float height = unknown1D4;
		if (minHeight > height)
		{
			height = minHeight;
		}
		targetHeight = height;
		const core::Name<core::CaseSensitiveKey> none("", 1);
		const core::Name<core::CaseSensitiveKey> initial(engine::gInitialStateName, 1);
		engine::PlaybackMessage playback(initial, none, false, false, 0.0f);
		owner->SendMessage(&playback);
		velocity.x = velocity.y = velocity.z = 0.0f;
	}

	// FUNCTION: ENGINE 0x103D7C00
	void FlyingBehaviour::Slot10()
	{
		unknown524 = 0;
		for (int index = 0; index < 31; index++)
		{
			positionSamples[index].x = positionSamples[index].y = positionSamples[index].z = 0.0f;
			velocitySamples[index].x = velocitySamples[index].y = velocitySamples[index].z = 0.0f;
		}
		unknown1D4 = -3.402823466e+38f;
		unknown1E0 = 250.0f;
		unknown1DC = 0.0f;
		MovementBehaviour::Slot10();
	}

	// FUNCTION: ENGINE 0x103D80F0
	void FlyingBehaviour::Slot11(const math::Vector* destination, float maxSpeed, bool newBrake, bool newFlag)
	{
		MovementBehaviour::Slot11(destination, maxSpeed, newBrake, newFlag);
	}
}
