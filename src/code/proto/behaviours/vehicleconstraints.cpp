#include "code/proto/behaviours/vehicleconstraints.h"
#include "code/core/refptr.h"
#include "code/engine/driving/carattributes.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/physics/physicsmessages.h"
#include "code/ravenphysics/collision/collisionobject.h"
#include "code/pure3d/pose.h"

namespace content
{
	static const EnumValue sDoorSideValues[] =
	{
		{ "Left", 0 },
		{ "Right", 1 }
	};

	// FUNCTION: ENGINE 0x103075C0
	template<> void EnumInfo<proto::VehicleDoorProperties::DoorSide>::Get(const char** name, const EnumValue** values,
		int* count, const char** code)
	{
		*name = "proto::VehicleDoorProperties::DoorSide";
		*code = "p";
		*values = sDoorSideValues;
		*count = 2;
	}

	// FUNCTION: ENGINE 0x102EA2A0
	void Unknown102EA2A0()
	{
	}

	// FUNCTION: ENGINE 0x103082C0
	void Unknown103082C0()
	{
	}

	// FUNCTION: ENGINE 0x103085B0
	void Unknown103085B0()
	{
	}

	// FUNCTION: ENGINE 0x10308640
	void Unknown10308640()
	{
	}

	// FUNCTION: ENGINE 0x103086D0
	void Unknown103086D0()
	{
	}

	// FUNCTION: ENGINE 0x10308760
	void Unknown10308760()
	{
	}

	// FUNCTION: ENGINE 0x103087E0
	void Unknown103087E0()
	{
	}
}

namespace engine
{
	extern core::Name<core::CaseSensitiveKey> gPhysicsObjectAttributeName;
}

namespace proto
{
	// The message of type 3, id 0x23 (name unknown)
	struct UnknownFlagMessage : public engine::IntrusiveMessage
	{
		bool value;  // +0xC
	};

	extern core::Name<core::CaseSensitiveKey> gDrawableAttributeName;
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)
#define PROTO_NAME_OFFSET(type, member) \
	content::MemberOffset((core::Name<core::CaseSensitiveKey>*)&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x103077C0
	content::ClassInfo* VehicleConstraintsBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleConstraintsBehaviour";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1030CB80
	VehicleWheelList::LateralWheelGroup::LateralWheelGroup() : suspensionProperties(0)
	{
	}

	// FUNCTION: ENGINE 0x1030CBA0
	VehicleWheelList::LateralWheelGroup::~LateralWheelGroup()
	{
		core::SafeRelease(suspensionProperties);
	}

	// FUNCTION: ENGINE 0x1030CBD0
	VehicleDoorList::DoorGroup::DoorGroup() : doorProperties(0), doorSide(VehicleDoorProperties::DoorSideLeft)
	{
	}

	// FUNCTION: ENGINE 0x1030CBF0
	VehicleDoorList::DoorGroup::~DoorGroup()
	{
		core::SafeRelease(doorProperties);
	}

	// FUNCTION: ENGINE 0x10307580
	content::ClassInfo* VehicleWheelSuspensionProperties::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleWheelSuspensionProperties";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10307600
	content::ClassInfo* VehicleDoorProperties::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleDoorProperties";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10307640
	content::ClassInfo* VehicleWheelList::LateralWheelGroup::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleWheelList::LateralWheelGroup";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10307680
	content::ClassInfo* VehicleWheelList::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleWheelList";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103076C0
	content::ClassInfo* VehicleDoorList::DoorGroup::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleDoorList::DoorGroup";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10307700
	content::ClassInfo* VehicleDoorList::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleDoorList";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10307740
	content::ClassInfo* VehicleMassProperties::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleMassProperties";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10307780
	content::ClassInfo* VehicleConstraintProperties::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::VehicleConstraintProperties";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1030B090
	content::MemberList* VehicleWheelSuspensionProperties::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberPrimitiveMetaType<VehicleWheelSuspensionProperties, float, 0>("p"),
				PROTO_OFFSET(VehicleWheelSuspensionProperties, maxSuspensionStretch), "maxSuspensionStretch" },
			{ content::GetMemberPrimitiveMetaType<VehicleWheelSuspensionProperties, float, 1>("p"),
				PROTO_OFFSET(VehicleWheelSuspensionProperties, maxSuspensionCompression), "maxSuspensionCompression" },
			{ content::GetMemberPrimitiveMetaType<VehicleWheelSuspensionProperties, float, 2>("p"),
				PROTO_OFFSET(VehicleWheelSuspensionProperties, dampingScale), "dampingScale" },
			{ content::GetMemberPrimitiveMetaType<VehicleWheelSuspensionProperties, float, 3>("p"),
				PROTO_OFFSET(VehicleWheelSuspensionProperties, suspensionOffsetStretch), "suspensionOffsetStretch" },
			{ content::GetMemberPrimitiveMetaType<VehicleWheelSuspensionProperties, float, 4>("p"),
				PROTO_OFFSET(VehicleWheelSuspensionProperties, rollingFrictionScale), "rollingFrictionScale" }
		};
		sList.members = sMembers;
		sList.count = 5;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10308D60
	// NONMATCHING: the engine loads the constant before the base class stores and mixes the vftable store into the member stores, 41 %
#ifdef NONMATCHING
	VehicleWheelSuspensionProperties::VehicleWheelSuspensionProperties()
	{
		float one = engine::driving::gOne;
		maxSuspensionStretch = one;
		maxSuspensionCompression = one;
		dampingScale = one;
		suspensionOffsetStretch = 0.0f;
		rollingFrictionScale = 0.0f;
	}
#endif

	// FUNCTION: ENGINE 0x103090B0
	// NONMATCHING: the engine sets up the argument of the setter between the base class stores, 60 %
#ifdef NONMATCHING
	VehicleDoorProperties::VehicleDoorProperties()
	{
		SetDoorOpenAngle(engine::driving::gThirty);
	}
#endif

	// FUNCTION: ENGINE 0x10308DF0
	bool VehicleWheelSuspensionProperties::Slot5()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10309120
	bool VehicleDoorProperties::Slot5()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10309140
	VehicleMassProperties::VehicleMassProperties()
	{
		chassisMassProperties = 0;
		wheelMassProperties = 0;
		doorMassProperties = 0;
	}

	// FUNCTION: ENGINE 0x10309170
	VehicleMassProperties::~VehicleMassProperties()
	{
		core::SafeRelease(chassisMassProperties);
		core::SafeRelease(wheelMassProperties);
		core::SafeRelease(doorMassProperties);
	}

	// FUNCTION: ENGINE 0x10308260
	VehicleConstraintsBehaviour::VehicleConstraintsBehaviour(engine::GameObject* newOwner) :
		engine::Behaviour(newOwner), sharedProperties(0), unknown10(0), drawableAttribute(0), unknown18(true)
	{
		Listen(3, true);
		Listen(6, true);
		Listen(2, true);
	}

	// FUNCTION: ENGINE 0x1030DEA0
	// FUNCTION: ENGINE 0x1030DEC0
	void VehicleConstraintsBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 2:
			return;
		case 3:
			if (message->id == 0x23)
			{
				Unknown1030B2D0(((UnknownFlagMessage*)message)->value);
			}
			break;
		case 6:
			if (message->id == 0)
			{
				engine::PhysicsObjectAddedRemovedMessage* added = (engine::PhysicsObjectAddedRemovedMessage*)message;
				Unknown1030DA10(&added->physicsObject, added->awake);
			}
			break;
		}
	}

	// FUNCTION: ENGINE 0x1030DBA0
	void VehicleConstraintsBehaviour::Unknown1030DBA0()
	{
		engine::BaseAttribute* attribute = owner->FindAttribute(engine::gPhysicsObjectAttributeName);
		if (attribute != 0)
		{
			ravenphysics::ObjectHandle handle = *(const ravenphysics::ObjectHandle*)((const char*)attribute + 4);
			if (handle.IsValid())
			{
				Unknown1030DA10(&handle, true);
			}
		}
	}

	void VehicleConstraintsBehaviour::Slot1()
	{
		Unknown1030DBA0();
		drawableAttribute = owner->FindAttribute(gDrawableAttributeName);
	}

	// FUNCTION: ENGINE 0x10307A10
	float VehicleDoorProperties::GetDoorOpenAngle() const
	{
		return doorOpenAngle * 57.295776f;
	}

	// FUNCTION: ENGINE 0x10307A20
	void VehicleDoorProperties::SetDoorOpenAngle(float degrees)
	{
		doorOpenAngle = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x10307AF0
	float VehicleWheelList::GetMaxWheelTurnAngle() const
	{
		return maxWheelTurnAngle * 57.295776f;
	}

	// FUNCTION: ENGINE 0x10307B00
	void VehicleWheelList::SetMaxWheelTurnAngle(float degrees)
	{
		maxWheelTurnAngle = degrees * 0.017453292f;
	}

	// FUNCTION: ENGINE 0x10307550
	VehicleConstraintProperties* VehicleConstraintsBehaviour::GetSharedProperties() const
	{
		return sharedProperties;
	}

	// FUNCTION: ENGINE 0x1030BA00
	content::MemberList* VehicleDoorProperties::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<VehicleDoorProperties, float, 0>(&VehicleDoorProperties::GetDoorOpenAngle,
				&VehicleDoorProperties::SetDoorOpenAngle, "p"), 0, "doorOpenAngle" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1030BAA0
	content::MemberList* VehicleWheelList::LateralWheelGroup::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetReferenceMetaType<LateralWheelGroup, VehicleWheelSuspensionProperties>("p"),
				PROTO_OFFSET(LateralWheelGroup, suspensionProperties), "suspensionProperties" },
			{ content::GetArrayDynamicMetaType<LateralWheelGroup, JointNameArray>(
				content::GetNameMetaType<LateralWheelGroup>(true, true, "p"), "p"),
				PROTO_OFFSET(LateralWheelGroup, joints), "joints" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1030BB90
	content::MemberList* VehicleDoorList::DoorGroup::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetReferenceMetaType<DoorGroup, VehicleDoorProperties>("p"),
				PROTO_OFFSET(DoorGroup, doorProperties), "doorProperties" },
			{ content::GetEnumMetaType<VehicleDoorProperties::DoorSide>(), ((int)&((DoorGroup*)0)->doorSide),
				"doorSide" },
			{ content::GetArrayDynamicMetaType<DoorGroup, JointNameArray>(
				content::GetNameMetaType<DoorGroup>(true, true, "p"), "p"),
				PROTO_OFFSET(DoorGroup, joints), "joints" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1030BCA0
	content::MemberList* VehicleMassProperties::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetReferenceMetaType<ChassisMass, ravenphysics::MassProperties>("p"),
				PROTO_OFFSET(VehicleMassProperties, chassisMassProperties), "chassisMassProperties" },
			{ content::GetReferenceMetaType<WheelMass, ravenphysics::MassProperties>("p"),
				PROTO_OFFSET(VehicleMassProperties, wheelMassProperties), "wheelMassProperties" },
			{ content::GetReferenceMetaType<DoorMass, ravenphysics::MassProperties>("p"),
				PROTO_OFFSET(VehicleMassProperties, doorMassProperties), "doorMassProperties" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1030BDA0
	content::MemberList* VehicleConstraintsBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, VehicleConstraintsBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetReferenceMemberMetaType<VehicleConstraintsBehaviour, VehicleConstraintProperties>(
				&VehicleConstraintsBehaviour::GetSharedProperties,
				&VehicleConstraintsBehaviour::SetSharedProperties, "p"), 0, "sharedProperties" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1030C450
	content::MemberList* VehicleWheelList::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<VehicleWheelList, float, 0>(&VehicleWheelList::GetMaxWheelTurnAngle,
				&VehicleWheelList::SetMaxWheelTurnAngle, "p"), 0, "maxWheelTurnAngle" },
			{ content::GetClassMetaType<LateralWheelGroup>(), PROTO_OFFSET(VehicleWheelList, turningWheelGroup),
				"turningWheelGroup" },
			{ content::GetArrayDynamicMetaType<VehicleWheelList, GroupArray>(
				content::GetClassMetaType<LateralWheelGroup>(), "p"),
				PROTO_OFFSET(VehicleWheelList, nonTurningWheelGroups), "nonTurningWheelGroups" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1030C560
	content::MemberList* VehicleDoorList::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetArrayDynamicMetaType<VehicleDoorList, GroupArray>(
				content::GetClassMetaType<DoorGroup>(), "p"), PROTO_OFFSET(VehicleDoorList, doorGroups),
				"doorGroups" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1030CA50
	content::MemberList* VehicleConstraintProperties::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetReferenceMetaType<VehicleConstraintProperties, VehicleWheelList>("p"),
				PROTO_OFFSET(VehicleConstraintProperties, wheelListRef), "wheelListRef" },
			{ content::GetClassMetaType<VehicleDoorList>(), PROTO_OFFSET(VehicleConstraintProperties, doorList),
				"doorList" },
			{ content::GetNameMetaType<VehicleConstraintProperties>(true, true, "p"),
				PROTO_NAME_OFFSET(VehicleConstraintProperties, chassisJoint), "chassisJoint" },
			{ content::GetReferenceMetaType<VehicleConstraintProperties, VehicleMassProperties>("p"),
				PROTO_OFFSET(VehicleConstraintProperties, massType), "massType" }
		};
		sList.members = sMembers;
		sList.count = 4;
		return &sList;
	}

	// FUNCTION: ENGINE 0x10307800
	void Unknown10307800()
	{
	}

	// FUNCTION: ENGINE 0x10307A00
	void Unknown10307A00()
	{
	}

	// FUNCTION: ENGINE 0x10307AE0
	void Unknown10307AE0()
	{
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102EA1B0
// FUNCTION: ENGINE 0x102ECD00
// FUNCTION: ENGINE 0x10308480
// FUNCTION: ENGINE 0x103087F0
// FUNCTION: ENGINE 0x10308800
// FUNCTION: ENGINE 0x10308840
// FUNCTION: ENGINE 0x10308850
// FUNCTION: ENGINE 0x10308860
// FUNCTION: ENGINE 0x10308880
// FUNCTION: ENGINE 0x103088C0
// FUNCTION: ENGINE 0x103088E0
// FUNCTION: ENGINE 0x103088F0
// FUNCTION: ENGINE 0x10308900
// FUNCTION: ENGINE 0x10308940
// FUNCTION: ENGINE 0x1030A590
// FUNCTION: ENGINE 0x1030A5D0
// FUNCTION: ENGINE 0x1030A610
// FUNCTION: ENGINE 0x1030A650
// FUNCTION: ENGINE 0x1030A690
// FUNCTION: ENGINE 0x1030A980
// FUNCTION: ENGINE 0x1030AA20
// FUNCTION: ENGINE 0x1030AAC0
// FUNCTION: ENGINE 0x1030B000
// FUNCTION: ENGINE 0x1030B380
// FUNCTION: ENGINE 0x1030B400
// FUNCTION: ENGINE 0x1030B460
// FUNCTION: ENGINE 0x1030B4C0
// FUNCTION: ENGINE 0x1030B540
// FUNCTION: ENGINE 0x1030B5A0
// FUNCTION: ENGINE 0x1030B600
// FUNCTION: ENGINE 0x1030B660
// FUNCTION: ENGINE 0x1030B6C0
// FUNCTION: ENGINE 0x1030B720
// FUNCTION: ENGINE 0x1030B780
// FUNCTION: ENGINE 0x1030B7E0
// FUNCTION: ENGINE 0x1030B840
// FUNCTION: ENGINE 0x1030B8A0
// FUNCTION: ENGINE 0x1030C140
// FUNCTION: ENGINE 0x1030C1A0
// FUNCTION: ENGINE 0x1030C830
// FUNCTION: ENGINE 0x1030C950
// FUNCTION: ENGINE 0x1030C9A0
// FUNCTION: ENGINE 0x1030CE20
// FUNCTION: ENGINE 0x1030DDA0
// FUNCTION: ENGINE 0x1030DE00
// FUNCTION: ENGINE 0x1030E020
// FUNCTION: ENGINE 0x1030E160
// FUNCTION: ENGINE 0x10D82CE0
// FUNCTION: ENGINE 0x10D82CF0

// Kept copies (more template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103088D0
// FUNCTION: ENGINE 0x10308CA0
// FUNCTION: ENGINE 0x1030A8D0
// FUNCTION: ENGINE 0x1030A930
// FUNCTION: ENGINE 0x1030A960
// FUNCTION: ENGINE 0x1030AA80
// FUNCTION: ENGINE 0x1030ABB0
// FUNCTION: ENGINE 0x1030ABF0
// FUNCTION: ENGINE 0x1030AC30
// FUNCTION: ENGINE 0x1030AC70
// FUNCTION: ENGINE 0x1030ADC0
// FUNCTION: ENGINE 0x1030ADE0
// FUNCTION: ENGINE 0x1030AE20
// FUNCTION: ENGINE 0x1030AE40
// FUNCTION: ENGINE 0x1030AE60
// FUNCTION: ENGINE 0x1030AE80
// FUNCTION: ENGINE 0x1030AEB0
// FUNCTION: ENGINE 0x1030AEE0
// FUNCTION: ENGINE 0x1030AF00
// FUNCTION: ENGINE 0x1030AF20
// FUNCTION: ENGINE 0x1030AF70
// FUNCTION: ENGINE 0x1030AF90
// FUNCTION: ENGINE 0x1030DFA0
// FUNCTION: ENGINE 0x1030DFE0
// FUNCTION: ENGINE 0x1030E3C0
// FUNCTION: ENGINE 0x1030E430
// FUNCTION: ENGINE 0x1030E6B0
// FUNCTION: ENGINE 0x1030E790

// The engine's copy of the skeleton reference caster of the constraints' loader code
template class content::LoadInventory::DynamicCaster<pure3d::Skeleton>;

// The engine's copies of every member of the arrays of wheel groups and of door groups
template class container::ArrayDynamic<proto::VehicleWheelList::LateralWheelGroup, container::AllocatorNew>;
template class container::ArrayDynamic<proto::VehicleDoorList::DoorGroup, container::AllocatorNew>;
// FUNCTION: ENGINE 0x103082E0
// FUNCTION: ENGINE 0x10308310
// FUNCTION: ENGINE 0x10308330
// FUNCTION: ENGINE 0x103083B0
// FUNCTION: ENGINE 0x10308540
// FUNCTION: ENGINE 0x103085C0
// FUNCTION: ENGINE 0x10308C90
// FUNCTION: ENGINE 0x1030A200
// FUNCTION: ENGINE 0x1030A210
// FUNCTION: ENGINE 0x1030A8C0
// FUNCTION: ENGINE 0x1030A900
// FUNCTION: ENGINE 0x1030A910
// FUNCTION: ENGINE 0x1030A9E0
// FUNCTION: ENGINE 0x1030AA00
// FUNCTION: ENGINE 0x1030AA70
// FUNCTION: ENGINE 0x1030AAB0
// FUNCTION: ENGINE 0x1030AB20
// FUNCTION: ENGINE 0x1030AB60
// FUNCTION: ENGINE 0x1030AB80
// FUNCTION: ENGINE 0x1030ABA0
// FUNCTION: ENGINE 0x1030ABE0
// FUNCTION: ENGINE 0x1030AC20
// FUNCTION: ENGINE 0x1030AC60
// FUNCTION: ENGINE 0x1030ADA0
// FUNCTION: ENGINE 0x1030AE00
// FUNCTION: ENGINE 0x1030AF50
// FUNCTION: ENGINE 0x1030C3F0
// FUNCTION: ENGINE 0x1030C420
// FUNCTION: ENGINE 0x1030C9F0
// FUNCTION: ENGINE 0x1030CA20
// FUNCTION: ENGINE 0x1030CD70
// FUNCTION: ENGINE 0x1030CDA0
// FUNCTION: ENGINE 0x1030CDD0
// FUNCTION: ENGINE 0x1030CE80
// FUNCTION: ENGINE 0x1030CEB0
// FUNCTION: ENGINE 0x1030D980
// FUNCTION: ENGINE 0x1030D990
// FUNCTION: ENGINE 0x1030DC00
// FUNCTION: ENGINE 0x1030DC30
// FUNCTION: ENGINE 0x1030DC60
// FUNCTION: ENGINE 0x1030DCA0
// FUNCTION: ENGINE 0x1030DCE0
// FUNCTION: ENGINE 0x1030DD40
// FUNCTION: ENGINE 0x1030DF20
// FUNCTION: ENGINE 0x1030DF60
// FUNCTION: ENGINE 0x1030E2A0
// FUNCTION: ENGINE 0x1030E2F0
// FUNCTION: ENGINE 0x1030E340
// FUNCTION: ENGINE 0x1030E380
// FUNCTION: ENGINE 0x1030E4A0
// FUNCTION: ENGINE 0x1030EA70
// FUNCTION: ENGINE 0x1030ED20
// FUNCTION: ENGINE 0x1030B200
// FUNCTION: ENGINE 0x1030DE70
// FUNCTION: ENGINE 0x10308990
// FUNCTION: ENGINE 0x1030ACB0

namespace proto
{
	// FUNCTION: ENGINE 0x10309130
	bool VehicleWheelList::Slot5()
	{
		return true;
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x102EA330
// FUNCTION: ENGINE 0x102EA400
// FUNCTION: ENGINE 0x102EA7D0
// FUNCTION: ENGINE 0x102EA890
// FUNCTION: ENGINE 0x102EB9A0
// FUNCTION: ENGINE 0x102ECE30
// FUNCTION: ENGINE 0x102EA820
// FUNCTION: ENGINE 0x10308950
// FUNCTION: ENGINE 0x10308970
