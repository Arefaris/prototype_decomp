// proto::TunnelingBehaviour (RTTI and reflection names; base engine::Behaviour): moves its object under the ground and
// back. Reflected: the depth under the ground and the offset over it. Unit 0x10078A70 - 0x1007A210 (no assert path; the
// file name is a guess). The reflected names are original, the rest is guessed; only the reflection is reconstructed.
#ifndef PROTO_TUNNELINGBEHAVIOUR_H
#define PROTO_TUNNELINGBEHAVIOUR_H

#include "code/content/metatype.h"
#include "code/core/name.h"
#include "code/engine/gameobject/behaviour.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/message.h"
#include "code/math/vector.h"
#include "code/proto/fightitems/ai/aicodemessages.h"

namespace proto
{
	struct CheckpointStream;

	// RTTI: proto::GetAnchorPointStateChangeMessage (id 0xA): the object answers its anchor point
	struct GetAnchorPointStateChangeMessage : public StateChangeMessage
	{
		GetAnchorPointStateChangeMessage() : StateChangeMessage(0xa)
		{
		}
		virtual ~GetAnchorPointStateChangeMessage()
		{
		}

		math::Vector point;  // +0xC
	};

	class TunnelingBehaviour : public engine::Behaviour
	{
	public:
		// 0x10079130
		explicit TunnelingBehaviour(engine::GameObject* newOwner);
		// 0x10078DD0 (deleting destructor)
		virtual ~TunnelingBehaviour();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// vftable slots 1 (0x10079270), 3 (0x10078AC0), 4 (0x100792A0) and 6 (0x10079BD0)
		virtual void Slot1();
		virtual void OnActiveChanged(bool active);
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);

		// The states of the tunneling (names guessed)
		enum
		{
			STATE_OVERGROUND = 0,
			STATE_UNDERGROUND = 1,
			STATE_EMERGING = 2,
			STATE_SUBMERGING = 3
		};

		// Names guessed. 0x10078AE0 aims at the point under the ground and starts to sink, 0x10078B20 / 0x10078B40 set
		// the state above / under the ground, 0x10078B60 / 0x10079B40 save and load the state in a checkpoint,
		// 0x10078E10 sinks at once, 0x10078E40 whether the object has reached its aim, 0x10078E90 finds the ground
		// under the object, 0x10079500 aims at the point over the ground and starts to rise, 0x100795C0 does that or
		// (when told so) puts the object there at once, 0x10079650 puts it over the ground at once, 0x100796B0 under
		// the ground, 0x10079700 over the ground when it was not
		void StartSinking();
		void SetOverground();
		void SetUnderground();
		void Save(CheckpointStream* stream);
		void SinkNow();
		bool ReachedAim();
		void FindGround();
		void StartRising();
		void Emerge(bool instantly);
		void EmergeNow();
		void SubmergeNow();
		void SurfaceNow();
		void Load(CheckpointStream* stream);
		// 0x10079730 (name guess): the physics message (type 4); the object hit by the object is pushed away
		void OnPhysicsMessage(engine::Message* message);

		int state;  // +0xC
		math::Vector unknown10;
		math::Vector ground;  // +0x1C
		math::Vector aim;  // +0x28
		float depthUnderground;  // +0x34
		float offsetOverground;  // +0x38
		int unknown3C;
		int unknown40;
		int unknown44;
		engine::BaseAttribute* puppetAttribute;  // +0x48
		bool locked;  // +0x4C
		float timer;  // +0x50
		math::Vector unknown54;

	public:
		void Unknown10078B50(int a0);
	};

}

#endif
