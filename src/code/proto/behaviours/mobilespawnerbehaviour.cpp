#include "code/proto/behaviours/encounterspawnerbehaviour.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/gameobject/gameobjectsystem.h"
#include "code/engine/gameobject/messagerouter.h"
#include "code/proto/fightitems/ai/aicodemessages.h"

namespace engine
{
	extern core::Name<core::CaseSensitiveKey> gEncounter4;
}

namespace proto
{
	// The messages of type 0x29 the spawner answers (names unknown)
	struct UnknownSpawnerNameMessage : public engine::IntrusiveMessage
	{
		int unknownC;
		core::Name<core::CaseSensitiveKey> name;  // +0x10
	};
	struct UnknownSpawnerKindMessage : public engine::IntrusiveMessage
	{
		int kind;  // +0xC
	};

	// FUNCTION: ENGINE 0x10559900
	content::ClassInfo* MobileSpawnerBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::MobileSpawnerBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10559AC0
	// NONMATCHING: the bytes are identical, but the call of the slot 12 override (a jump to an incremental link thunk) leads through three thunks and the check follows two (97.6 %)
#ifdef NONMATCHING
	MobileSpawnerBehaviour::MobileSpawnerBehaviour(engine::GameObject* newOwner) : EncounterSpawnerBehaviour(newOwner)
	{
		unknown480 = 0;
		Slot12();
	}
#endif

	// FUNCTION: ENGINE 0x10559940
	MobileSpawnerBehaviour::~MobileSpawnerBehaviour()
	{
	}

	// FUNCTION: ENGINE 0x10559950
	void MobileSpawnerBehaviour::Slot1()
	{
		Listen2(4, true);
		Remove(0x1e);
		engine::GameObject* object = owner;
		engine::GetHandle(object).RouterRemove(*static_cast<const engine::MessageListeners*>(&engine::gEncounter4));
	}

	// FUNCTION: ENGINE 0x105599A0
	void MobileSpawnerBehaviour::Update(float dt, unsigned short mask)
	{
		SpawnerBehaviour::Update(dt, mask);
		if (!readyToSpawn)
		{
			if (PruneSpawned() < (int)min)
			{
				readyToSpawn = true;
			}
		}
	}

	// FUNCTION: ENGINE 0x10559A90
	void MobileSpawnerBehaviour::Slot12()
	{
		EncounterSpawnerBehaviour::Slot12();
	}

	// FUNCTION: ENGINE 0x10559AA0
	void MobileSpawnerBehaviour::Slot9(CheckpointStream* stream)
	{
		EncounterSpawnerBehaviour::Slot9(stream);
	}

	// FUNCTION: ENGINE 0x10559AB0
	void MobileSpawnerBehaviour::Slot10(CheckpointStream* stream)
	{
		EncounterSpawnerBehaviour::Slot10(stream);
	}

	// FUNCTION: ENGINE 0x10559C40
	content::MemberList* MobileSpawnerBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<EncounterSpawnerBehaviour>();
		static content::BaseClassCasterImpl<EncounterSpawnerBehaviour, MobileSpawnerBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10559B70
	void MobileSpawnerBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 2:
			Slot12();
			break;
		case 0x29:
			switch ((unsigned short)message->id)
			{
			case 9:
				Unknown105599F0(message);
				break;
			case 0xc:
				((UnknownSpawnerNameMessage*)message)->name = templateName;
				break;
			case 1:
				readyToSpawn = false;
				EncounterSpawnerBehaviour::OnMessage(message);
				break;
			case 0x11:
				((UnknownSpawnerKindMessage*)message)->kind = 3;
				break;
			default:
				EncounterSpawnerBehaviour::OnMessage(message);
				break;
			}
			break;
		default:
			EncounterSpawnerBehaviour::OnMessage(message);
			break;
		}
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10559B00
// FUNCTION: ENGINE 0x10559B10
// FUNCTION: ENGINE 0x10559B40
