#include <math.h>
#include "code/engine/fight/fightbranchref.h"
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

	// FUNCTION: ENGINE 0x103DDCC0
	float HelicopterMovementBehaviour::GetMinAngleToOrient() const
	{
		return acosf(minAngleToOrientCos) * 57.295776f;
	}

	// FUNCTION: ENGINE 0x103DDCE0
	void HelicopterMovementBehaviour::SetMinAngleToOrient(float degrees)
	{
		minAngleToOrientCos = cosf(degrees * 0.017453292f);
	}

	// FUNCTION: ENGINE 0x103E0990
	content::MemberList* HelicopterMovementBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<FlyingBehaviour>();
		static content::BaseClassCasterImpl<FlyingBehaviour, HelicopterMovementBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, bool, 0>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, canOrientBeforeMoving), "canOrientBeforeMoving" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, float, 1>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, lookAheadDistance), "lookAheadDistance" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, float, 2>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, avoidObstaclesLookAhead), "avoidObstaclesLookAhead" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, float, 3>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, defaultTurnFactor), "defaultTurnFactor" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, float, 4>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, recoverTurnFactorAcceleration), "recoverTurnFactorAcceleration" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, float, 5>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, sprintTurnAccelerationScale), "sprintTurnAccelerationScale" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, float, 6>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, heightMovementScale), "heightMovementScale" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, bool, 7>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, dragBrake), "dragBrake" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, bool, 8>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, avoidObstacles), "avoidObstacles" },
			{ content::GetMemberPrimitiveMetaType<HelicopterMovementBehaviour, float, 9>("p"),
				ENGINE_OFFSET(HelicopterMovementBehaviour, maxMotionAngle), "maxMotionAngle" },
			{ content::GetMemberMetaType<HelicopterMovementBehaviour, float>(
				&HelicopterMovementBehaviour::GetMinAngleToOrient, &HelicopterMovementBehaviour::SetMinAngleToOrient, "p"),
				0, "minAngleToOrient" }
		};
		sList.members = sMembers;
		sList.count = 11;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103E3830
	content::ClassInfo* HunterMovementBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HunterMovementBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103E37D0
	float HunterMovementBehaviour::GetJumpVerticalThreshold() const
	{
		return jumpVerticalThreshold;
	}

	// FUNCTION: ENGINE 0x103E37E0
	float HunterMovementBehaviour::GetJumpHorizontalThreshold() const
	{
		return jumpHorizontalThreshold;
	}

	// FUNCTION: ENGINE 0x103E37F0
	void HunterMovementBehaviour::SetJumpVerticalThreshold(float threshold)
	{
		jumpVerticalThreshold = threshold;
	}

	// FUNCTION: ENGINE 0x103E3810
	void HunterMovementBehaviour::SetJumpHorizontalThreshold(float threshold)
	{
		jumpHorizontalThreshold = threshold;
	}

	// FUNCTION: ENGINE 0x103E3D60
	void HunterMovementBehaviour::SetJumpToBranch(fight::Branch* branch)
	{
		if (branch != jumpToBranch.branch)
		{
			if (jumpToBranch.branch != 0)
			{
				jumpToBranch.branch->Unregister(&jumpToBranch);
			}
			jumpToBranch.branch = branch;
			if (branch != 0)
			{
				branch->Register(&jumpToBranch);
			}
		}
	}

	// FUNCTION: ENGINE 0x103E51E0
	fight::Branch* HunterMovementBehaviour::GetJumpToBranch() const
	{
		return jumpToBranch.branch;
	}

	// FUNCTION: ENGINE 0x103E53C0
	content::MemberList* HunterMovementBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<MovementBehaviour>();
		static content::BaseClassCasterImpl<MovementBehaviour, HunterMovementBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ engine::GetFightBranchRefMetaType<HunterMovementBehaviour>("GameObject",
				&HunterMovementBehaviour::GetJumpToBranch, &HunterMovementBehaviour::SetJumpToBranch, "p"), 0, "jumpToBranch" },
			{ content::GetMemberMetaType<HunterMovementBehaviour, float, 1>(
				&HunterMovementBehaviour::GetJumpVerticalThreshold, &HunterMovementBehaviour::SetJumpVerticalThreshold, "p"), 0, "jumpVerticalThreshold" },
			{ content::GetMemberMetaType<HunterMovementBehaviour, float, 2>(
				&HunterMovementBehaviour::GetJumpHorizontalThreshold, &HunterMovementBehaviour::SetJumpHorizontalThreshold, "p"), 0, "jumpHorizontalThreshold" },
			{ content::GetMemberPrimitiveMetaType<HunterMovementBehaviour, float, 3>("p"),
				ENGINE_OFFSET(HunterMovementBehaviour, minHeight), "minHeight" },
			{ content::GetMemberPrimitiveMetaType<HunterMovementBehaviour, float, 4>("p"),
				ENGINE_OFFSET(HunterMovementBehaviour, maxHeight), "maxHeight" },
			{ content::GetMemberPrimitiveMetaType<HunterMovementBehaviour, float, 5>("p"),
				ENGINE_OFFSET(HunterMovementBehaviour, width), "width" },
			{ content::GetMemberPrimitiveMetaType<HunterMovementBehaviour, float, 6>("p"),
				ENGINE_OFFSET(HunterMovementBehaviour, radius), "radius" },
			{ content::GetMemberPrimitiveMetaType<HunterMovementBehaviour, float, 7>("p"),
				ENGINE_OFFSET(HunterMovementBehaviour, maxTimeBlocked), "maxTimeBlocked" },
			{ content::GetMemberReferenceMetaType<HunterMovementBehaviour, ravenphysics::IntersectionPropertiesLoader, 0>("pn"),
				ENGINE_OFFSET(HunterMovementBehaviour, intersectionProperties), "intersectionProperties" },
			{ content::GetMemberPrimitiveMetaType<HunterMovementBehaviour, bool, 9>("p"),
				ENGINE_OFFSET(HunterMovementBehaviour, useShortRangePathfinder), "useShortRangePathfinder" },
			{ content::GetMemberPrimitiveMetaType<HunterMovementBehaviour, float, 10>("p"),
				ENGINE_OFFSET(HunterMovementBehaviour, volumeRadius), "volumeRadius" },
			{ content::GetMemberPrimitiveMetaType<HunterMovementBehaviour, float, 11>("p"),
				ENGINE_OFFSET(HunterMovementBehaviour, volumeVerticalOffset), "volumeVerticalOffset" }
		};
		sList.members = sMembers;
		sList.count = 12;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103E6E10
	content::ClassInfo* HydraMovementBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HydraMovementBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103E76D0
	content::MemberList* HydraMovementBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<MovementBehaviour>();
		static content::BaseClassCasterImpl<MovementBehaviour, HydraMovementBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 0>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, maxTimeInPosition), "maxTimeInPosition" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 1>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, minTimeInPosition), "minTimeInPosition" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 2>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, weightTimeInPosition), "weightTimeInPosition" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 3>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, weightHysteresis), "weightHysteresis" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 4>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, weightDistance), "weightDistance" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 5>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, preferredDistance), "preferredDistance" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 6>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, maxDistance), "maxDistance" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 7>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, maxReach), "maxReach" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 8>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, weightTargetInReach), "weightTargetInReach" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 9>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, weightOtherEnemyInReach), "weightOtherEnemyInReach" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 10>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, maxReachThrow), "maxReachThrow" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 11>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, weightTargetInReachThrow), "weightTargetInReachThrow" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 12>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, weightOtherEnemyInReachThrow), "weightOtherEnemyInReachThrow" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 13>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, maxDistComingOutAttack), "maxDistComingOutAttack" },
			{ content::GetMemberPrimitiveMetaType<HydraMovementBehaviour, float, 14>("p"),
				ENGINE_OFFSET(HydraMovementBehaviour, weightComingOutAttackTarget), "weightComingOutAttackTarget" }
		};
		sList.members = sMembers;
		sList.count = 15;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103EC090
	content::ClassInfo* MovementBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "MovementBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103ECBD0
	content::MemberList* MovementBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, MovementBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<MovementBehaviour, float, 0>("p"),
				ENGINE_OFFSET(MovementBehaviour, speed), "speed" },
			{ content::GetMemberPrimitiveMetaType<MovementBehaviour, float, 1>("p"),
				ENGINE_OFFSET(MovementBehaviour, brakingDistance), "brakingDistance" },
			{ content::GetMemberPrimitiveMetaType<MovementBehaviour, bool, 0>("p"),
				ENGINE_OFFSET(MovementBehaviour, softRestriction), "softRestriction" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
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

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103D7A10
// FUNCTION: ENGINE 0x103DA740
// FUNCTION: ENGINE 0x103E71E0
// FUNCTION: ENGINE 0x103FC4C0
// FUNCTION: ENGINE 0x103D7F80
// FUNCTION: ENGINE 0x103E7310
// FUNCTION: ENGINE 0x103E7350
// FUNCTION: ENGINE 0x103E7390
// FUNCTION: ENGINE 0x103E73D0
// FUNCTION: ENGINE 0x103E7410
// FUNCTION: ENGINE 0x103E7450
// FUNCTION: ENGINE 0x103E7490
// FUNCTION: ENGINE 0x103E74D0
// FUNCTION: ENGINE 0x103E7510
// FUNCTION: ENGINE 0x103E7550
// FUNCTION: ENGINE 0x103E7590
// FUNCTION: ENGINE 0x103E75D0
// FUNCTION: ENGINE 0x103E7610
// FUNCTION: ENGINE 0x103E7650
// FUNCTION: ENGINE 0x103E7690
// FUNCTION: ENGINE 0x103FD770
// FUNCTION: ENGINE 0x103FD7B0
// FUNCTION: ENGINE 0x103FD7F0
// FUNCTION: ENGINE 0x103FD830
// FUNCTION: ENGINE 0x103FD870
// FUNCTION: ENGINE 0x103FD8B0
// FUNCTION: ENGINE 0x103FD900
// FUNCTION: ENGINE 0x103FD960
// FUNCTION: ENGINE 0x103D79A0
// FUNCTION: ENGINE 0x103EC6D0
// FUNCTION: ENGINE 0x103ECB10
// FUNCTION: ENGINE 0x103ECB50
// FUNCTION: ENGINE 0x103ECB90

// Kept copies of this unit's member getter and setter classes (content/metatype.h)
// FUNCTION: ENGINE 0x103DF1C0
// FUNCTION: ENGINE 0x103DF1E0

// Kept copies
// FUNCTION: ENGINE 0x103DDDD0

// Kept copies of this unit's member getter and setter classes (content/metatype.h)
// FUNCTION: ENGINE 0x103E43C0
// FUNCTION: ENGINE 0x103E43E0
// FUNCTION: ENGINE 0x103E3A80
// FUNCTION: ENGINE 0x103E4360
// FUNCTION: ENGINE 0x103E4380
// FUNCTION: ENGINE 0x103D7A00
// FUNCTION: ENGINE 0x103DA730
// FUNCTION: ENGINE 0x103DDDC0
// FUNCTION: ENGINE 0x103DEF20
// FUNCTION: ENGINE 0x103DEF60
// FUNCTION: ENGINE 0x103DEFA0
// FUNCTION: ENGINE 0x103DEFE0
// FUNCTION: ENGINE 0x103DF020
// FUNCTION: ENGINE 0x103DF060
// FUNCTION: ENGINE 0x103DF0A0
// FUNCTION: ENGINE 0x103DF0E0
// FUNCTION: ENGINE 0x103DF120
// FUNCTION: ENGINE 0x103DF160
// FUNCTION: ENGINE 0x103DF1A0
// FUNCTION: ENGINE 0x103E0910
// FUNCTION: ENGINE 0x103E3A70
// FUNCTION: ENGINE 0x103E4140
// FUNCTION: ENGINE 0x103E4180
// FUNCTION: ENGINE 0x103E41C0
// FUNCTION: ENGINE 0x103E4200
// FUNCTION: ENGINE 0x103E4240
// FUNCTION: ENGINE 0x103E4280
// FUNCTION: ENGINE 0x103E42C0
// FUNCTION: ENGINE 0x103E4300
// FUNCTION: ENGINE 0x103E4340
// FUNCTION: ENGINE 0x103E43A0
// FUNCTION: ENGINE 0x103E51F0
// FUNCTION: ENGINE 0x103E5260
// FUNCTION: ENGINE 0x103E52E0
// FUNCTION: ENGINE 0x103E5360
// FUNCTION: ENGINE 0x103E71D0
// FUNCTION: ENGINE 0x103EC6C0
// FUNCTION: ENGINE 0x103FC4B0
