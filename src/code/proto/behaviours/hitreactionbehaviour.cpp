#include "code/proto/behaviours/hitreactionbehaviour.h"

namespace proto
{
	struct UnknownHitFlagMessage : public engine::IntrusiveMessage
	{
		bool value;  // +0xC
	};

#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x102BEAE0
	content::ClassInfo* HitReactionBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HitReactionBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102BEBD0
	HitReactionBehaviour::HitReactionBehaviour(engine::GameObject* newOwner)
		: engine::HitReactionBehaviour(newOwner), uninterruptible(0), applyImpulse(true)
	{
		Listen(0x14, true);
	}

	// FUNCTION: ENGINE 0x102BF350
	content::MemberList* HitReactionBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::HitReactionBehaviour>();
		static content::BaseClassCasterImpl<engine::HitReactionBehaviour, HitReactionBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<HitReactionBehaviour, bool, 0>("pn"),
				PROTO_OFFSET(HitReactionBehaviour, applyImpulse), "applyImpulse" },
			{ content::GetMemberPrimitiveMetaType<HitReactionBehaviour, int, 0>("pn"),
				PROTO_OFFSET(HitReactionBehaviour, uninterruptible), "uninterruptible" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102BEB20
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	float HitReactionBehaviour::GetImpulseScale(const void* hit)
	{
		return impulseScale;
	}
#endif

	// FUNCTION: ENGINE 0x102BEB30
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	bool HitReactionBehaviour::IsInterruptible(const void* hit)
	{
		return uninterruptible > 0;
	}
#endif

	// FUNCTION: ENGINE 0x102BF810
	void HitReactionBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 0x14:
			switch ((unsigned short)message->id)
			{
			case 9:
				Unknown102BEB40(message);
				break;
			case 10:
				Unknown102BF460(message);
				break;
			case 0x19:
				((UnknownHitFlagMessage*)message)->value = uninterruptible > 0;
				break;
			}
			break;
		default:
			engine::HitReactionBehaviour::HandleMessage(message);
			break;
		}
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102BEB70
// FUNCTION: ENGINE 0x102BEC10
// FUNCTION: ENGINE 0x102BEC20
// FUNCTION: ENGINE 0x102BEC50
// FUNCTION: ENGINE 0x102BF2D0
// FUNCTION: ENGINE 0x102BF310
