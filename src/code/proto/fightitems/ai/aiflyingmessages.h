// The message that sets the constraints of a flying object's movement (RTTI proto::SetFlyingContraintsMessage, the spelling is the
// engine's), with the record it carries. The senders in the ai fight items (circle patrol, flying idle, reform, flight to a fixed
// destination) build the record on their stack and copy it into the message; the copy constructor of the record is out of line
// (0x101E1690). Member names are guesses.
#ifndef PROTO_FIGHTITEMS_AI_AIFLYINGMESSAGES_H
#define PROTO_FIGHTITEMS_AI_AIFLYINGMESSAGES_H

#include <float.h>

#include "code/container/arrayfixed.h"
#include "code/math/vector.h"
#include "code/proto/fightitems/ai/aicodemessages.h"

namespace engine
{
	namespace driving
	{
		extern const float gOne;
	}
}

namespace proto
{
	// A region the flying object keeps away from or inside of (20 bytes; the members are unknown)
	struct FlyingConstraintsRegion
	{
		float unknown0;
		float unknown4;
		float unknown8;
		float unknownC;
		float unknown10;
	};

	// The constraints of the flight: up to three points and one region behind a few numbers and flags (0x60 bytes)
	struct FlyingConstraints
	{
		FlyingConstraints()
			: unknown0(0.0f), unknown4(350.0f), unknown8(false), unknown9(false), unknownC(0.0f), unknown10(true), unknown14(FLT_MAX), unknown18(FLT_MAX), unknown1C(false), unknown1D(false)
		{
		}
		// 0x101E1690
		FlyingConstraints(const FlyingConstraints& other);

		float unknown0;  // +0
		float unknown4;  // +4: 350 by default
		bool unknown8;  // +8
		bool unknown9;  // +9
		float unknownC;  // +0xC
		bool unknown10;  // +0x10: set by default
		float unknown14;  // +0x14
		float unknown18;  // +0x18
		bool unknown1C;  // +0x1C
		bool unknown1D;  // +0x1D
		container::ArrayFixed<math::Vector, 3> points;  // +0x20
		container::ArrayFixed<FlyingConstraintsRegion, 1> regions;  // +0x48
	};

	// What a sender fills in before it makes the message: two numbers (the first one is the lowest value by default, the second 1)
	// and the constraints
	struct FlyingConstraintsRequest
	{
		FlyingConstraintsRequest() : unknown0(-FLT_MAX), unknown4(engine::driving::gOne)
		{
		}

		float unknown0;
		float unknown4;
		FlyingConstraints constraints;
	};

	// RTTI: proto::SetFlyingContraintsMessage (message type 0x26, id 0x33)
	struct SetFlyingContraintsMessage : public MovementMessage
	{
		explicit SetFlyingContraintsMessage(const FlyingConstraintsRequest& request) : MovementMessage(0x33), unknown0(request.unknown0), unknown4(request.unknown4), constraints(request.constraints)
		{
		}
		virtual ~SetFlyingContraintsMessage()
		{
		}

		float unknown0;  // +0xC
		float unknown4;  // +0x10
		FlyingConstraints constraints;  // +0x14
	};

	// RTTI: proto::SetVehicleSpeedsMessage (message type 0x31, id 8): the speed factors of the vehicle along its three axes
	struct SetVehicleSpeedsMessage : public VehicleMessage
	{
		explicit SetVehicleSpeedsMessage(math::Vector newSpeeds) : VehicleMessage(8), speeds(newSpeeds.x, newSpeeds.y, newSpeeds.z)
		{
		}
		virtual ~SetVehicleSpeedsMessage()
		{
		}

		math::Vector speeds;  // +0xC
	};
}

#endif
