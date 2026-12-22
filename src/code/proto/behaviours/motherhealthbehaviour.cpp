#include "code/proto/behaviours/motherhealthbehaviour.h"
#include "code/proto/behaviours/fightvariablesbehaviour.h"

namespace proto
{
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x102BFF80
	content::ClassInfo* MotherHealthBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::MotherHealthBehaviour";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102C02F0
	content::MemberList* MotherHealthBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<AdvancedHealthBehaviour>();
		static content::BaseClassCasterImpl<AdvancedHealthBehaviour, MotherHealthBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<MotherHealthBehaviour, float, 0>("p"),
				PROTO_OFFSET(MotherHealthBehaviour, redirectMultiplier), "redirectMultiplier" },
			{ content::GetMemberPrimitiveMetaType<MotherHealthBehaviour, bool, 0>("p"),
				PROTO_OFFSET(MotherHealthBehaviour, alwaysDoOwn), "alwaysDoOwn" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102C0120
	void MotherHealthBehaviour::Slot10(CheckpointStream* stream)
	{
		AdvancedHealthBehaviour::Slot10(stream);
		int count = parts.Size();
		stream->WriteInt(&count);
		for (int index = 0; index < count; index++)
		{
			stream->WriteHandle(parts[index]);
		}
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102C00A0
// FUNCTION: ENGINE 0x102C00B0
// FUNCTION: ENGINE 0x102C0270
// FUNCTION: ENGINE 0x102C02B0
