#include "code/proto/reflectedstubs.h"
#include "code/ravenphysics/context.h"

#define ENGINE_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

// The ClassInfo of the flying, formation, helicopter movement and disguise behaviours, which are declared in
// proto/reflectedstubs.h until their layouts are recovered. Units 0x103CA070, 0x103D7880, 0x103DA2E0 and 0x103DD860 (no
// assert path; the file name is a guess).
namespace proto
{
	// FUNCTION: ENGINE 0x103CA070
	content::ClassInfo* DisguiseBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::DisguiseBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103D7880
	content::ClassInfo* FlyingBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "FlyingBehaviour";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103D7FC0
	content::MemberList* FlyingBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<MovementBehaviour>();
		static content::BaseClassCasterImpl<MovementBehaviour, FlyingBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<FlyingBehaviour, float, 0>("p"),
				ENGINE_OFFSET(FlyingBehaviour, minHeight), "minHeight" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103DA2E0
	content::ClassInfo* FormationBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::FormationBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103DB3C0
	content::MemberList* FormationBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<SquadCommanderBehaviour>();
		static content::BaseClassCasterImpl<SquadCommanderBehaviour, FormationBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103DD860
	content::ClassInfo* HelicopterMovementBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterMovementBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103DA630
	void Unknown103DA630()
	{
	}

	// FUNCTION: ENGINE 0x103DA640
	void Unknown103DA640()
	{
	}

	// FUNCTION: ENGINE 0x103DB290
	void Unknown103DB290()
	{
	}

	// FUNCTION: ENGINE 0x103FC290
	content::ClassInfo* TankMovementBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "TankMovementBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103FD9C0
	content::MemberList* TankMovementBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<MovementBehaviour>();
		static content::BaseClassCasterImpl<MovementBehaviour, TankMovementBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<TankMovementBehaviour, float, 0>("pn"),
				ENGINE_OFFSET(TankMovementBehaviour, lookAheadDistance), "lookAheadDistance" },
			{ content::GetMemberPrimitiveMetaType<TankMovementBehaviour, float, 1>("p"),
				ENGINE_OFFSET(TankMovementBehaviour, minHeight), "minHeight" },
			{ content::GetMemberPrimitiveMetaType<TankMovementBehaviour, float, 2>("p"),
				ENGINE_OFFSET(TankMovementBehaviour, maxHeight), "maxHeight" },
			{ content::GetMemberPrimitiveMetaType<TankMovementBehaviour, float, 3>("p"),
				ENGINE_OFFSET(TankMovementBehaviour, width), "width" },
			{ content::GetMemberPrimitiveMetaType<TankMovementBehaviour, float, 4>("p"),
				ENGINE_OFFSET(TankMovementBehaviour, radius), "radius" },
			{ content::GetMemberPrimitiveMetaType<TankMovementBehaviour, float, 5>("p"),
				ENGINE_OFFSET(TankMovementBehaviour, maxTimeBlocked), "maxTimeBlocked" },
			{ content::GetMemberReferenceMetaType<TankMovementBehaviour, ravenphysics::IntersectionPropertiesLoader, 0>("pn"),
				ENGINE_OFFSET(TankMovementBehaviour, combatIntersectionProperties), "combatIntersectionProperties" },
			{ content::GetMemberReferenceMetaType<TankMovementBehaviour, ravenphysics::IntersectionPropertiesLoader, 1>("pn"),
				ENGINE_OFFSET(TankMovementBehaviour, idleIntersectionProperties), "idleIntersectionProperties" }
		};
		sList.members = sMembers;
		sList.count = 8;
		return &sList;
	}
}
