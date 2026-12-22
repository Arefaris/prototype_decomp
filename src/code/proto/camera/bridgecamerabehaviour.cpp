#include "code/proto/reflectedstubs.h"

#define ENGINE_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

// proto::BridgeCameraBehaviour (RTTI name; base engine::Behaviour): the reflection; the class is declared in
// proto/reflectedstubs.h (no assert path; the file name is a guess).
namespace proto
{
	// FUNCTION: ENGINE 0x1032AAF0
	content::ClassInfo* BridgeCameraBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::BridgeCameraBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1032AF20
	content::MemberList* BridgeCameraBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, BridgeCameraBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberVectorMetaType<BridgeCameraBehaviour, 0>("p"), 0xC, "cameraPosition" },
			{ content::GetMemberPrimitiveMetaType<BridgeCameraBehaviour, float, 0>("p"),
				ENGINE_OFFSET(BridgeCameraBehaviour, cameraFOV), "cameraFOV" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1032ACB0
// FUNCTION: ENGINE 0x1032AD50
// FUNCTION: ENGINE 0x1032AEA0
// FUNCTION: ENGINE 0x1032AD40
