#include "code/proto/reflectedstubs.h"
#include "code/container/string.h"
#include "code/math/vector.h"
#include "code/engine/surfacedefinition.h"

// proto::PatrolPoint (RTTI name), the reflection of a point of a patrol path; the class is declared in
// proto/reflectedstubs.h (no assert path; the file name is a guess).
namespace proto
{
	// FUNCTION: ENGINE 0x103EE460
	content::ClassInfo* PatrolPoint::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::PatrolPoint";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103EEDC0
	content::MemberList* PatrolPoint::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberVectorMetaType<PatrolPoint, 0>("p"), 4, "pos" },
			{ content::GetMemberVectorMetaType<PatrolPoint, 1>("p"), 0x10, "ori" },
			{ content::GetMemberStringMetaType<0>(&((PatrolPoint*)content::gStringMemberBase)->text, "p"),
				content::StringBufferOffset(&((PatrolPoint*)content::gStringMemberBase)->text)
				+ (int)&((PatrolPoint*)0)->text, "text" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103EE6C0
// FUNCTION: ENGINE 0x103EE700
