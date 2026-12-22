#include "code/proto/reflectedstubs.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/physics/physicsmessages.h"

// proto::HydraMovementBehaviour's virtual functions, declared in proto/reflectedstubs.h until its layout is recovered.
// No assert path; the file name is a guess.
namespace engine
{
	// Sets whether the physics object uses the joint translations of its rest pose (id 0x1C; RTTI name, the member
	// names are guesses)
	struct PhysicsSetUseRestPoseJointTranslationMessage : public IntrusiveMessage
	{
		PhysicsSetUseRestPoseJointTranslationMessage(bool newEnabled, bool newFlag) : IntrusiveMessage(3, 0x1c)
		{
			enabled = newEnabled;
			flag = newFlag;
		}
		virtual ~PhysicsSetUseRestPoseJointTranslationMessage()
		{
		}

		bool enabled;
		bool flag;
	};
}

namespace proto
{
	// FUNCTION: ENGINE 0x103E6FB0
	void HydraMovementBehaviour::Slot1()
	{
		MovementBehaviour::Slot1();
		engine::GameObject* object = owner;
		engine::SetIntersectionPropertiesMessage intersection(0x200000, true, 0, false);
		object->SendMessage(&intersection);
		engine::SetPhysicsObjectKeyframedMessage keyframed(true);
		object->SendMessage(&keyframed);
		engine::SetKeyframedPhysicsUpdateEnabledMessage updating(true);
		object->SendMessage(&updating);
		engine::PhysicsSetUseRestPoseJointTranslationMessage restPose(true, true);
		owner->SendMessage(&restPose);
	}

	// FUNCTION: ENGINE 0x103E70C0
	void HydraMovementBehaviour::Update(float dt, unsigned short mask)
	{
		MovementBehaviour::Update(dt, mask);
	}

	// FUNCTION: ENGINE 0x103E70E0
	void HydraMovementBehaviour::Slot9(float dt)
	{
		timeInPosition += dt;
	}
}
