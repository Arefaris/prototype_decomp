// The reflection of proto::SquadCommanderBehaviour (declared in reflectedstubs.h).
#include "code/proto/reflectedstubs.h"

namespace proto
{
	// FUNCTION: ENGINE 0x103F8A60
	content::ClassInfo* SquadCommanderBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "SquadCommanderBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103F8E30
	content::MemberList* SquadCommanderBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, SquadCommanderBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		return &sList;
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x103F8C80
// FUNCTION: ENGINE 0x103F8C90
