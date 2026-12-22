#include "code/proto/reflectedstubs.h"
#include "code/engine/physics/supportinglimb.h"
#include "code/engine/system/streampackage.h"
#include "code/proto/faction.h"
#include "code/proto/frontend/hudenums.h"
#include "code/proto/powers/power.h"
#include "code/ravenphysics/physicsobject.h"
#include "code/ravenphysics/physicsobjectfactory.h"

// The reflection of what the player can transform into (unit 0x100873E0 - 0x10087D70; no assert path names it, the
// file name is a guess)
namespace proto
{
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x10087AA0
	content::MemberList* TransformationDescription::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetNameMetaType<TransformationDescription>(true, true, "pn"),
				PROTO_OFFSET(TransformationDescription, name), "name" },
			{ content::GetReferenceMetaType<TransformationDescription, engine::StreamPackage>("p"),
				PROTO_OFFSET(TransformationDescription, streamPackage), "streamPackage" },
			{ content::GetMemberNameMetaType<TransformationDescription, 1>(true, true, "p"),
				PROTO_OFFSET(TransformationDescription, drawable), "drawable" },
			{ content::GetMemberNameMetaType<TransformationDescription, 2>(true, true, "p"),
				PROTO_OFFSET(TransformationDescription, bodyTemplate), "bodyTemplate" },
			{ content::GetMemberNameMetaType<TransformationDescription, 3>(true, true, "pn"),
				PROTO_OFFSET(TransformationDescription, bodyGrabSlot), "bodyGrabSlot" },
			{ content::GetReferenceMetaType<TransformationDescription, ravenphysics::PhysicsObject>("pn"),
				PROTO_OFFSET(TransformationDescription, physicsObject), "physicsObject" },
			{ content::GetReferenceMetaType<TransformationDescription, ravenphysics::SimplePhysicsObjectFactory>("pn"),
				PROTO_OFFSET(TransformationDescription, physicsObjectFactory), "physicsObjectFactory" },
			{ content::GetReferenceMetaType<TransformationDescription, engine::SupportingLimbDefinitionList>("pn"),
				PROTO_OFFSET(TransformationDescription, supportingLimbListObject), "supportingLimbListObject" },
			{ content::GetReferenceMetaType<TransformationDescription, Power>("pn"),
				PROTO_OFFSET(TransformationDescription, power), "power" },
			{ content::GetClassMetaType<Faction>(),
				content::MemberOffset((Faction*)&((TransformationDescription*)0)->faction,
					(int)&((TransformationDescription*)0)->faction), "faction" },
			{ content::GetMemberPrimitiveMetaType<TransformationDescription, float, 0>("p"),
				PROTO_OFFSET(TransformationDescription, damageMultiplier), "damageMultiplier" },
			{ content::GetMemberPrimitiveMetaType<TransformationDescription, float, 1>("p"),
				PROTO_OFFSET(TransformationDescription, healthDamageScale), "healthDamageScale" },
			{ content::GetMemberPrimitiveMetaType<TransformationDescription, float, 2>("p"),
				PROTO_OFFSET(TransformationDescription, damageAttackerAmount), "damageAttackerAmount" },
			{ content::GetEnumMetaType<HUDPower>(), 0x64, "hudPower" },
			{ content::GetMemberNameMetaType<TransformationDescription, 4>(true, true, "p"),
				PROTO_OFFSET(TransformationDescription, overrideLeftArmTemplate), "overrideLeftArmTemplate" },
			{ content::GetMemberPrimitiveMetaType<TransformationDescription, bool, 0>("p"),
				PROTO_OFFSET(TransformationDescription, leftArmNeeded), "leftArmNeeded" }
		};
		sList.members = sMembers;
		sList.count = 16;
		return &sList;
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x100877A0
// FUNCTION: ENGINE 0x100877E0
// FUNCTION: ENGINE 0x10087360
// FUNCTION: ENGINE 0x100873E0
// FUNCTION: ENGINE 0x10087420
// FUNCTION: ENGINE 0x10087430
// FUNCTION: ENGINE 0x10087470
// FUNCTION: ENGINE 0x100874B0
// FUNCTION: ENGINE 0x100874F0
// FUNCTION: ENGINE 0x10087500
// FUNCTION: ENGINE 0x10087550
// FUNCTION: ENGINE 0x10087690
// FUNCTION: ENGINE 0x100876D0
// FUNCTION: ENGINE 0x10087710
// FUNCTION: ENGINE 0x10087750
// FUNCTION: ENGINE 0x10087790
// FUNCTION: ENGINE 0x100877D0
// FUNCTION: ENGINE 0x100878C0
// FUNCTION: ENGINE 0x10087920
// FUNCTION: ENGINE 0x10087980
// FUNCTION: ENGINE 0x100879E0
// FUNCTION: ENGINE 0x10087A40
