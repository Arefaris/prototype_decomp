#include "code/proto/reflectedstubs.h"
#include "code/proto/behaviours/helicoptersolverproperties.h"
#include "code/proto/behaviours/wheelconstraint.h"
#include "code/ravenphysics/physicsobjectfactory.h"

// Left to the engine: what makes, copies or destroys the elements, whose reference and storage are not declared
namespace container
{
	template<> void ArrayDynamic<proto::WheelConstraint, AllocatorNew>::Reserve(int count);
}

namespace content
{
	template<> void ArrayDynamicHelper<container::ArrayDynamic<proto::WheelConstraint, container::AllocatorNew> >::Insert(void* array, int index, int unused);
	template<> void ArrayDynamicHelper<container::ArrayDynamic<proto::WheelConstraint, container::AllocatorNew> >::Erase(void* array, int index, int unused);
}

namespace proto
{
	// FUNCTION: ENGINE 0x10312760
	content::ClassInfo* HelicopterSolverBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverBehaviour";
		sInfo.code = "p";
		return &sInfo;
	}

#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x1031C150
	content::MemberList* WheelWeightDistributionContainer::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetArrayDynamicMetaType<WheelWeightDistributionContainer,
				container::ArrayDynamic<WheelConstraint, container::AllocatorNew> >(
				content::GetClassMetaType<WheelConstraint>(), "p"), PROTO_OFFSET(WheelWeightDistributionContainer, wheels),
				"array" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1031CBB0
	content::MemberList* HelicopterSolverBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, HelicopterSolverBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetReferenceMetaType<HelicopterSolverBehaviour, ravenphysics::AbstractPhysicsObjectFactory>("p"),
				PROTO_OFFSET(HelicopterSolverBehaviour, rotorPhysicsObject), "rotorPhysicsObject" },
			{ content::GetMemberNameMetaType<HelicopterSolverBehaviour, 1>(true, true, "p"),
				PROTO_OFFSET(HelicopterSolverBehaviour, rotorJointName), "rotorJointName" },
			{ content::GetReferenceMetaType<HelicopterSolverBehaviour, HelicopterSolverGenericProperties>("p"),
				PROTO_OFFSET(HelicopterSolverBehaviour, genericProperties), "genericProperties" },
			{ content::GetMemberReferenceMetaType<HelicopterSolverBehaviour, HelicopterSolverProperties, 1>("p"),
				PROTO_OFFSET(HelicopterSolverBehaviour, humanProperties), "humanProperties" },
			{ content::GetMemberReferenceMetaType<HelicopterSolverBehaviour, HelicopterSolverProperties, 2>("p"),
				PROTO_OFFSET(HelicopterSolverBehaviour, aiProperties), "aiProperties" },
			{ content::GetClassMetaType<WheelWeightDistributionContainer>(),
				content::MemberOffset((WheelWeightDistributionContainer*)&((HelicopterSolverBehaviour*)0)->wheels,
					(int)&((HelicopterSolverBehaviour*)0)->wheels), "wheels" },
			{ content::GetMemberNameMetaType<HelicopterSolverBehaviour, 2>(true, true, "p"),
				PROTO_OFFSET(HelicopterSolverBehaviour, rotorPitchControlJointName), "rotorPitchControlJointName" }
		};
		sList.members = sMembers;
		sList.count = 7;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1031DFE0
	content::ClassInfo* HelicopterSolverGenericProperties::CameraParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverGenericProperties::CameraParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E020
	content::ClassInfo* HelicopterSolverGenericProperties::EffectsParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverGenericProperties::EffectsParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E060
	content::ClassInfo* HelicopterSolverGenericProperties::HealthParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverGenericProperties::HealthParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E0A0
	content::ClassInfo* HelicopterSolverGenericProperties::PowerParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverGenericProperties::PowerParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E0E0
	content::ClassInfo* HelicopterSolverGenericProperties::RotorParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverGenericProperties::RotorParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E120
	content::ClassInfo* HelicopterSolverGenericProperties::SoundParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverGenericProperties::SoundParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E160
	content::ClassInfo* HelicopterSolverProperties::AIParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties::AIParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E1A0
	content::ClassInfo* HelicopterSolverProperties::HoverParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties::HoverParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E1E0
	content::ClassInfo* HelicopterSolverProperties::LateralAxisLinearParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties::LateralAxisLinearParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E220
	content::ClassInfo* HelicopterSolverProperties::LateralAxisAngularParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties::LateralAxisAngularParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E260
	content::ClassInfo* HelicopterSolverProperties::LongitudinalAxisLinearParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties::LongitudinalAxisLinearParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E2A0
	content::ClassInfo* HelicopterSolverProperties::LongitudinalAxisAngularParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties::LongitudinalAxisAngularParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E2E0
	content::ClassInfo* HelicopterSolverProperties::VerticalAxisParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties::VerticalAxisParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E320
	content::ClassInfo* HelicopterSolverProperties::YawAxisParams::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties::YawAxisParams";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E360
	content::ClassInfo* HelicopterSolverGenericProperties::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverGenericProperties";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1031E3A0
	content::ClassInfo* HelicopterSolverProperties::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::HelicopterSolverProperties";
		sInfo.code = "p";
		return &sInfo;
	}
}

// The engine's copy of the reflection's caster of the behaviour
template class content::BaseClassCasterImpl<engine::Behaviour, proto::HelicopterSolverBehaviour>;
// FUNCTION: ENGINE 0x10313740

// Kept copies of inline functions and template members this unit emits
// FUNCTION: ENGINE 0x10310160
// FUNCTION: ENGINE 0x10310400
// FUNCTION: ENGINE 0x10313540
// FUNCTION: ENGINE 0x10313550
// FUNCTION: ENGINE 0x10313590
// FUNCTION: ENGINE 0x103135A0
// FUNCTION: ENGINE 0x103135B0
// FUNCTION: ENGINE 0x10316940
// FUNCTION: ENGINE 0x1031A600
// FUNCTION: ENGINE 0x1031A6C0
// FUNCTION: ENGINE 0x1031A720
// FUNCTION: ENGINE 0x1031A780
// FUNCTION: ENGINE 0x1031BE00
// FUNCTION: ENGINE 0x1031C960
// FUNCTION: ENGINE 0x10313730
// FUNCTION: ENGINE 0x10316950
// FUNCTION: ENGINE 0x10316970
// FUNCTION: ENGINE 0x10316990
// FUNCTION: ENGINE 0x10316B20
// FUNCTION: ENGINE 0x10316C20
// FUNCTION: ENGINE 0x10316C40
// FUNCTION: ENGINE 0x1031D670
