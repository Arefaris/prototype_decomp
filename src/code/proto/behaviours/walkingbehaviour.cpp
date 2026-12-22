#include "code/proto/reflectedstubs.h"
#include "code/ravenphysics/context.h"

#define ENGINE_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

// proto::WalkingBehaviour (RTTI name; the ClassInfo names it without the namespace; base proto::MovementBehaviour): the class itself is declared
// in proto/reflectedstubs.h until its layout is recovered. Unit 0x104053A0 - 0x10406A70 (no assert path; the file
// name is a guess).
namespace proto
{
	// FUNCTION: ENGINE 0x104053A0
	content::ClassInfo* WalkingBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "WalkingBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10405CE0
	content::MemberList* WalkingBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<MovementBehaviour>();
		static content::BaseClassCasterImpl<MovementBehaviour, WalkingBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<WalkingBehaviour, float, 0>("p"),
				ENGINE_OFFSET(WalkingBehaviour, minHeight), "minHeight" },
			{ content::GetMemberPrimitiveMetaType<WalkingBehaviour, float, 1>("p"),
				ENGINE_OFFSET(WalkingBehaviour, maxHeight), "maxHeight" },
			{ content::GetMemberPrimitiveMetaType<WalkingBehaviour, float, 2>("p"),
				ENGINE_OFFSET(WalkingBehaviour, width), "width" },
			{ content::GetMemberPrimitiveMetaType<WalkingBehaviour, float, 3>("p"),
				ENGINE_OFFSET(WalkingBehaviour, radius), "radius" },
			{ content::GetMemberPrimitiveMetaType<WalkingBehaviour, float, 4>("p"),
				ENGINE_OFFSET(WalkingBehaviour, maxTimeBlocked), "maxTimeBlocked" },
			{ content::GetMemberReferenceMetaType<WalkingBehaviour, ravenphysics::IntersectionPropertiesLoader, 0>("pn"),
				ENGINE_OFFSET(WalkingBehaviour, intersectionProperties), "intersectionProperties" }
		};
		sList.members = sMembers;
		sList.count = 6;
		return &sList;
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10405580
// FUNCTION: ENGINE 0x104059E0
// FUNCTION: ENGINE 0x10405A20
// FUNCTION: ENGINE 0x10405A60
// FUNCTION: ENGINE 0x10405AA0
// FUNCTION: ENGINE 0x10405AE0
// FUNCTION: ENGINE 0x10405C80
// FUNCTION: ENGINE 0x10405570
