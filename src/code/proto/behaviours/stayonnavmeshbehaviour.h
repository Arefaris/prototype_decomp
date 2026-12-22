// proto::StayOnNavmeshBehaviour (RTTI and reflection names; base engine::Behaviour): keeps the object on the navigation
// mesh of the city while it moves. Unit 0x103FA8F0 - 0x103FAFC0 (no assert path; the file name is a guess). Only the
// construction, the reflection and the small slots are reconstructed; the update that walks the mesh edges is left to the
// engine.
#ifndef PROTO_BEHAVIOURS_STAYONNAVMESHBEHAVIOUR_H
#define PROTO_BEHAVIOURS_STAYONNAVMESHBEHAVIOUR_H

#include "code/content/metatype.h"
#include "code/engine/gameobject/behaviour.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/message.h"
#include "code/math/vector.h"
#include "code/ravenphysics/intersectionproperties.h"

namespace proto
{
	// The movement message (type 0x26, id 0x59) that switches the behaviour on or off (name guessed)
	struct StayOnNavmeshEnableMessage : public engine::Message
	{
		bool enabled;  // +0xC
	};

	class StayOnNavmeshBehaviour : public engine::Behaviour
	{
	public:
		// 0x103FA930
		explicit StayOnNavmeshBehaviour(engine::GameObject* newOwner);
		// 0x103FA980 (deleting destructor 0x103FAAC0)
		virtual ~StayOnNavmeshBehaviour();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// vftable slots 1 (0x103FA990), 4 (0x103FAAF0, left to the engine) and 6 (0x103FA9B0)
		virtual void Slot1();
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);

		int unknownC;
		int unknown10;
		int unknown14;
		bool unknown18;
		bool enabled;  // +0x19
		float unknown1C;
		int unknown20;
	};

	// proto::SquadPerceptionBehaviour (RTTI; base engine::Behaviour; no reflected members)
	class SquadPerceptionBehaviour : public engine::Behaviour
	{
	public:
		explicit SquadPerceptionBehaviour(engine::GameObject* newOwner);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
		// vftable slot 6 (0x103FA790)
		virtual void OnMessage(engine::Message* message);
		// 0x103FA600: empties the list at +0xC
		void Unknown103FA600();

		unsigned char unknownTail[0x1C - sizeof(engine::Behaviour)];
	};

	// proto::StayOnRooftopBehaviour (RTTI; base engine::Behaviour): member names are the reflected strings
	class StayOnRooftopBehaviour : public engine::Behaviour
	{
	public:
		explicit StayOnRooftopBehaviour(engine::GameObject* newOwner);
		// 0x103FB330
		virtual void Slot1();
		// 0x103FC0E0
		virtual void Update(float dt, unsigned short mask);
		// 0x103FB910
		virtual void OnMessage(engine::Message* message);
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		int unknownC[6];
		// What the rooftop ray test collides with, and one more word the constructor clears (name guessed)
		struct Probe
		{
			Probe() : unknown8(0)
			{
			}

			ravenphysics::IntersectionProperties properties;
			int unknown8;
		};

		Probe probe;  // +0x24
		int unknown30;
		math::Vector unknown34;
		math::Vector unknown40;
		math::Vector unknown4C;
		math::Vector unknown58;
		float unknown64;
		float lookAheadLengthFar;  // +0x68
		float lookAheadLengthClose;
		float rayLength;
		float speed;
		float unknown78;
		float unknown7C;
		float updateRateFarCheck;  // +0x80
		float updateRateNearCheck;
		float unknown88;
		bool unknown8C;
		bool unknown8D;
		bool unknown8E;
	};
}

#endif
