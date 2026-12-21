// The messages the action halves of the motion fight items in 0x10100000 - 0x10120000 send, whose classes no other unit of this source tree declares (RTTI names; the
// constructors are inline in the engine and expanded in every user, so the argument lists and member names are guesses from the users).
#ifndef PROTO_FIGHTITEMS_MOTION_MOTIONMESSAGES4_H
#define PROTO_FIGHTITEMS_MOTION_MOTIONMESSAGES4_H

#include "code/engine/message.h"
#include "code/engine/gameobject/gameobjecthandle.h"
#include "code/core/name.h"
#include "code/proto/fightitems/ai/aimessages.h"
#include "code/proto/fightitems/motion/motionmessages.h"
#include "code/proto/messages/airequestmessages.h"
#include "code/proto/behaviours/grabbehaviour.h"
#include "code/proto/fightitems/ai/aicodemessages.h"

namespace proto
{
	// RTTI: proto::SetPatsyDisguiseMsg: gives the object its patsy
	struct SetPatsyDisguiseMsg : public DisguiseMessage
	{
		// Defined in motion_patsy.cpp (only that unit makes these)
		explicit SetPatsyDisguiseMsg(engine::GameObjectHandle newPatsy);
		virtual ~SetPatsyDisguiseMsg();

		engine::GameObjectHandle patsy;  // +0xC
	};

	// RTTI: proto::GetPatsyDisguiseMsg: the object answers its patsy
	struct GetPatsyDisguiseMsg : public DisguiseMessage
	{
		GetPatsyDisguiseMsg() : DisguiseMessage(0x2d), patsy()
		{
		}
		virtual ~GetPatsyDisguiseMsg()
		{
		}

		engine::GameObjectHandle patsy;  // +0xC
	};

	// RTTI: proto::GetFailedPatsyDisguiseMsg: the object answers its failed patsy
	struct GetFailedPatsyDisguiseMsg : public DisguiseMessage
	{
		// Defined in motion_patsy.cpp (only that unit makes these)
		GetFailedPatsyDisguiseMsg();
		virtual ~GetFailedPatsyDisguiseMsg();

		engine::GameObjectHandle patsy;  // +0xC
	};

	// RTTI: proto::SetFailedPatsyDisguiseMsg: gives the object its failed patsy
	struct SetFailedPatsyDisguiseMsg : public DisguiseMessage
	{
		explicit SetFailedPatsyDisguiseMsg(engine::GameObjectHandle newPatsy) : DisguiseMessage(0x2f), patsy(newPatsy)
		{
		}
		virtual ~SetFailedPatsyDisguiseMsg()
		{
		}

		engine::GameObjectHandle patsy;  // +0xC
	};

	// RTTI: proto::SetStunnedMovementMessage: stuns the movement of the object or lets it move again
	struct SetStunnedMovementMessage : public MovementMessage
	{
		explicit SetStunnedMovementMessage(bool newStunned) : MovementMessage(0x45), stunned(newStunned)
		{
		}
		virtual ~SetStunnedMovementMessage()
		{
		}

		bool stunned;  // +0xC
	};

	// RTTI: proto::GetGrabSlotsMessage: the object answers the slots of its grab behaviour
	class GetGrabSlotsMessage : public GrabMessage
	{
	public:
		GetGrabSlotsMessage() : GrabMessage(3), slots(0)
		{
		}
		virtual ~GetGrabSlotsMessage()
		{
		}

		GrabBehaviour::SlotArray* slots;  // +0xC
	};

	// RTTI: proto::IsGrabbingGrabMessage: the object answers whether it grabs, and whether it holds the grabbed object
	class IsGrabbingGrabMessage : public GrabMessage
	{
	public:
		explicit IsGrabbingGrabMessage(engine::GameObjectHandle newGrabber) : GrabMessage(10), grabber(newGrabber), isGrabbing(false), isHolding(false)
		{
		}
		virtual ~IsGrabbingGrabMessage()
		{
		}

		engine::GameObjectHandle grabber;  // +0xC
		bool isGrabbing;  // +0x10
		bool isHolding;  // +0x11
	};

	// RTTI: proto::PushbackGetMessage: the object answers the direction and the velocity of its pushback
	class PushbackGetMessage : public CharacterMotionMessage
	{
	public:
		PushbackGetMessage() : CharacterMotionMessage(5), direction(math::kZeroVector), velocity(0.0f)
		{
		}
		virtual ~PushbackGetMessage()
		{
		}

		math::Vector direction;  // +0xC
		float velocity;  // +0x18
	};

	// RTTI: proto::SetFloatDelayTokenMsg: sets the delay of the object's token
	struct SetFloatDelayTokenMsg : public TokenMessage
	{
		// Defined in motion_reactionfloat.cpp (only that unit makes these)
		explicit SetFloatDelayTokenMsg(float newDelay);
		virtual ~SetFloatDelayTokenMsg();

		float delay;  // +0xC
	};

	// RTTI: proto::SetTargetMessage: names the target the object takes
	class SetTargetMessage : public TargetMessage
	{
	public:
		explicit SetTargetMessage(engine::GameObjectHandle newTarget) : TargetMessage(2), target(newTarget)
		{
		}
		virtual ~SetTargetMessage()
		{
		}

		engine::GameObjectHandle target;  // +0xC
	};
}

#endif
