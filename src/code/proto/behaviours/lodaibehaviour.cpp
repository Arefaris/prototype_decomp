#include "code/proto/reflectedstubs.h"
#include "code/engine/render/drawablearchetype.h"

#define ENGINE_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

// proto::LODAIBehaviour (RTTI name; base engine::Behaviour): the reflection only; the class is declared in
// proto/reflectedstubs.h. Unit around 0x103E8830 - 0x103EBBA0 (no assert path; the file name is a guess).
namespace proto
{
	// FUNCTION: ENGINE 0x103E8830
	content::ClassInfo* LODAIBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::LODAIBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103EAEC0
	content::MemberList* LODAIBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, LODAIBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberReferenceMetaType<LODAIBehaviour, engine::render::DrawableArchetype, 0>("pn"),
				ENGINE_OFFSET(LODAIBehaviour, drawable), "drawable" },
			{ content::GetMemberReferenceMetaType<LODAIBehaviour, engine::render::DrawableArchetype, 1>("pn"),
				ENGINE_OFFSET(LODAIBehaviour, drawableMediumLOD), "drawableMediumLOD" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, float, 0>("p"),
				ENGINE_OFFSET(LODAIBehaviour, frozenSpeed), "frozenSpeed" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, float, 1>("p"),
				ENGINE_OFFSET(LODAIBehaviour, frozenVerticalSpeed), "frozenVerticalSpeed" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, bool, 0>("p"),
				ENGINE_OFFSET(LODAIBehaviour, horizontalPatrol), "horizontalPatrol" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, int, 0>("p"),
				ENGINE_OFFSET(LODAIBehaviour, numLODs), "numLODs" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, float, 2>("p"),
				ENGINE_OFFSET(LODAIBehaviour, stickToGroundPeriod), "stickToGroundPeriod" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, float, 3>("p"),
				ENGINE_OFFSET(LODAIBehaviour, stickToGroundLength), "stickToGroundLength" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, bool, 1>("p"),
				ENGINE_OFFSET(LODAIBehaviour, copyPose), "copyPose" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, bool, 2>("p"),
				ENGINE_OFFSET(LODAIBehaviour, ignorePatrolInLOD), "ignorePatrolInLOD" },
			{ content::GetMemberPrimitiveMetaType<LODAIBehaviour, bool, 3>("p"),
				ENGINE_OFFSET(LODAIBehaviour, copyPhysicsVelocity), "copyPhysicsVelocity" }
		};
		sList.members = sMembers;
		sList.count = 11;
		return &sList;
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103E8ED0
// FUNCTION: ENGINE 0x103E9680
// FUNCTION: ENGINE 0x103E96C0
// FUNCTION: ENGINE 0x103E9700
// FUNCTION: ENGINE 0x103E9740
// FUNCTION: ENGINE 0x103E9780
// FUNCTION: ENGINE 0x103E97C0
// FUNCTION: ENGINE 0x103E9800
// FUNCTION: ENGINE 0x103E9840
// FUNCTION: ENGINE 0x103E9880
// FUNCTION: ENGINE 0x103EAD70
// FUNCTION: ENGINE 0x103EADD0
// FUNCTION: ENGINE 0x103E8EC0
