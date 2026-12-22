#include "code/proto/behaviours/stayonnavmeshbehaviour.h"

#define ENGINE_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

namespace proto
{
	// FUNCTION: ENGINE 0x103FA3D0
	content::ClassInfo* SquadPerceptionBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::SquadPerceptionBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103FA4C0
	content::MemberList* SquadPerceptionBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, SquadPerceptionBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103FA8F0
	content::ClassInfo* StayOnNavmeshBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::StayOnNavmeshBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103FA930
	StayOnNavmeshBehaviour::StayOnNavmeshBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner),
		unknown18(false), enabled(false), unknown1C(1.0f), unknown20(0)
	{
		Listen(0x26, true);
	}

	// FUNCTION: ENGINE 0x103FA980
	StayOnNavmeshBehaviour::~StayOnNavmeshBehaviour()
	{
	}

	// FUNCTION: ENGINE 0x103FA990
	void StayOnNavmeshBehaviour::Slot1()
	{
		Listen2(0x10, true);
		Listen2(0x40, true);
	}

	// FUNCTION: ENGINE 0x103FA9B0
	void StayOnNavmeshBehaviour::OnMessage(engine::Message* message)
	{
		if (message->type == 0x26 && (unsigned short)message->id == 0x59)
		{
			enabled = static_cast<StayOnNavmeshEnableMessage*>(message)->enabled;
		}
	}

	// FUNCTION: ENGINE 0x103FAFA0
	content::MemberList* StayOnNavmeshBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, StayOnNavmeshBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103FB020
	content::ClassInfo* StayOnRooftopBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::StayOnRooftopBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103FB060
	StayOnRooftopBehaviour::StayOnRooftopBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner),
		unknown30(3), unknown34(math::kZeroVector), unknown40(math::kZeroVector),
		unknown4C(math::kZeroVector), unknown58(math::kZeroVector), unknown64(0.0f), lookAheadLengthFar(6.0f),
		lookAheadLengthClose(1.0f), rayLength(1.0f), speed(0.1f), unknown78(0.0f), unknown7C(0.0f),
		updateRateFarCheck(0.25f), updateRateNearCheck(0.1f), unknown88(100.0f), unknown8C(true), unknown8D(true),
		unknown8E(false)
	{
		Listen(0x2B, true);
		Listen(0x11, true);
	}

	// FUNCTION: ENGINE 0x103FB730
	content::MemberList* StayOnRooftopBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, StayOnRooftopBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<StayOnRooftopBehaviour, float, 0>("p"),
				ENGINE_OFFSET(StayOnRooftopBehaviour, lookAheadLengthFar), "lookAheadLengthFar" },
			{ content::GetMemberPrimitiveMetaType<StayOnRooftopBehaviour, float, 1>("p"),
				ENGINE_OFFSET(StayOnRooftopBehaviour, lookAheadLengthClose), "lookAheadLengthClose" },
			{ content::GetMemberPrimitiveMetaType<StayOnRooftopBehaviour, float, 2>("p"),
				ENGINE_OFFSET(StayOnRooftopBehaviour, rayLength), "rayLength" },
			{ content::GetMemberPrimitiveMetaType<StayOnRooftopBehaviour, float, 3>("p"),
				ENGINE_OFFSET(StayOnRooftopBehaviour, speed), "speed" },
			{ content::GetMemberPrimitiveMetaType<StayOnRooftopBehaviour, float, 4>("p"),
				ENGINE_OFFSET(StayOnRooftopBehaviour, updateRateFarCheck), "updateRateFarCheck" },
			{ content::GetMemberPrimitiveMetaType<StayOnRooftopBehaviour, float, 5>("p"),
				ENGINE_OFFSET(StayOnRooftopBehaviour, updateRateNearCheck), "updateRateNearCheck" }
		};
		sList.members = sMembers;
		sList.count = 6;
		return &sList;
	}
	// The message that asks for the list the squad perceives with (name guessed)
	struct SquadPerceptionListMessage : public engine::Message
	{
		void* list;  // +0xC
	};

	// FUNCTION: ENGINE 0x103FA790
	void SquadPerceptionBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 2:
			Unknown103FA600();
			break;
		case 0x25:
			if (message->id == 0)
			{
				static_cast<SquadPerceptionListMessage*>(message)->list = unknownTail;
			}
			break;
		}
	}
}
// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103FAA80
// FUNCTION: ENGINE 0x103FAA90
// FUNCTION: ENGINE 0x103FAAC0
// FUNCTION: ENGINE 0x103FA460
// FUNCTION: ENGINE 0x103FB2D0
// FUNCTION: ENGINE 0x103FB5B0
// FUNCTION: ENGINE 0x103FB5F0
// FUNCTION: ENGINE 0x103FB630
// FUNCTION: ENGINE 0x103FB670
// FUNCTION: ENGINE 0x103FB6B0
// FUNCTION: ENGINE 0x103FB6F0
// FUNCTION: ENGINE 0x103FA450
// FUNCTION: ENGINE 0x103FB2C0
