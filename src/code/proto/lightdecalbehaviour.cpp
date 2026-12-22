#include "code/proto/reflectedstubs.h"
#include "code/content/colourmetatype.h"
#include "code/proto/arrayhelper.h"

// The arrays of the lights and of their drawables erase through a range copy
namespace container
{
	template<> struct ArrayEraseInline<proto::LightDecalInfo::DrawableInfo>
	{
		enum
		{
			value = 4
		};
	};
	template<> struct ArrayEraseInline<proto::ProtoLightManagerDecalLight>
	{
		enum
		{
			value = 4
		};
	};
}

PROTO_ARRAY_HELPER(proto::ProtoLightManagerDecalLight)

// The reflection of the decal lights (unit 0x102EF600 - 0x102F0E50; no assert path names it, the file name is a guess)
namespace proto
{
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x102F0390
	ProtoLightManagerDecalLight::ProtoLightManagerDecalLight() :
		transform(math::Matrix::IDENTITY), colour(1.0f, 1.0f, 1.0f, 1.0f), intensity(1.0f), umbra(1.0f), penumbra(0.25f),
		innerDecay(15.0f), outerDecay(30.0f), ambientShade(0.0f)
	{
	}

	// FUNCTION: ENGINE 0x102EF600
	content::ClassInfo* ProtoLightManagerDecalLight::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::ProtoLightManagerDecalLight";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102EF640
	content::ClassInfo* LightDecalInfo::DrawableInfo::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::LightDecalInfo::DrawableInfo";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102EFA50
	content::MemberList* LightDecalInfo::DrawableInfo::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetNameMetaType<LightDecalInfo::DrawableInfo>(true, true, "p"),
				PROTO_OFFSET(DrawableInfo, name), "name" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102F0500
	content::MemberList* ProtoLightManagerDecalLight::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMatrixMetaType<ProtoLightManagerDecalLight>(false, false, "pn"),
				PROTO_OFFSET(ProtoLightManagerDecalLight, transform), "transform" },
			{ content::GetMemberColourMetaType<ProtoLightManagerDecalLight, 0>("pn"),
				PROTO_OFFSET(ProtoLightManagerDecalLight, colour), "colour" },
			{ content::GetMemberPrimitiveMetaType<ProtoLightManagerDecalLight, float, 0>("p"),
				PROTO_OFFSET(ProtoLightManagerDecalLight, intensity), "intensity" },
			{ content::GetMemberPrimitiveMetaType<ProtoLightManagerDecalLight, float, 1>("p"),
				PROTO_OFFSET(ProtoLightManagerDecalLight, umbra), "umbra" },
			{ content::GetMemberPrimitiveMetaType<ProtoLightManagerDecalLight, float, 2>("p"),
				PROTO_OFFSET(ProtoLightManagerDecalLight, penumbra), "penumbra" },
			{ content::GetMemberPrimitiveMetaType<ProtoLightManagerDecalLight, float, 3>("p"),
				PROTO_OFFSET(ProtoLightManagerDecalLight, innerDecay), "inner_decay" },
			{ content::GetMemberPrimitiveMetaType<ProtoLightManagerDecalLight, float, 4>("p"),
				PROTO_OFFSET(ProtoLightManagerDecalLight, outerDecay), "outer_decay" },
			{ content::GetMemberPrimitiveMetaType<ProtoLightManagerDecalLight, float, 5>("p"),
				PROTO_OFFSET(ProtoLightManagerDecalLight, ambientShade), "ambientShade" }
		};
		sList.members = sMembers;
		sList.count = 8;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102F0CC0
	content::MemberList* LightDecalInfo::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetNameMetaType<LightDecalInfo>(true, true, "p"), PROTO_OFFSET(LightDecalInfo, lightName),
				"lightName" },
			{ content::GetArrayDynamicMetaType<LightDecalInfo,
				container::ArrayDynamic<DrawableInfo, container::AllocatorNew> >(
				content::GetClassMetaType<DrawableInfo>(), "p"), PROTO_OFFSET(LightDecalInfo, drawables), "drawables" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x102F0DA0
	content::MemberList* LightDecalBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, LightDecalBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetArrayDynamicMetaType<LightDecalBehaviour,
				container::ArrayDynamic<ProtoLightManagerDecalLight, container::AllocatorNew> >(
				content::GetClassMetaType<ProtoLightManagerDecalLight>(), "pn"),
				PROTO_OFFSET(LightDecalBehaviour, lights), "lights" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x102EFB00
// FUNCTION: ENGINE 0x102EFD80
// FUNCTION: ENGINE 0x102EFDA0
// FUNCTION: ENGINE 0x102EFFC0
// FUNCTION: ENGINE 0x102EFFE0
// FUNCTION: ENGINE 0x102F0000
// FUNCTION: ENGINE 0x102F0030
// FUNCTION: ENGINE 0x102F0050
// FUNCTION: ENGINE 0x102F0070
// FUNCTION: ENGINE 0x102F15C0
// FUNCTION: ENGINE 0x102F1610
// FUNCTION: ENGINE 0x102F18B0
// FUNCTION: ENGINE 0x102EF8D0
// FUNCTION: ENGINE 0x102EF920
// FUNCTION: ENGINE 0x102EF960
// FUNCTION: ENGINE 0x102EF9A0
// FUNCTION: ENGINE 0x102EF9E0
// FUNCTION: ENGINE 0x102EF9F0
// FUNCTION: ENGINE 0x102EFAF0
// FUNCTION: ENGINE 0x102EFB70
// FUNCTION: ENGINE 0x102EFBD0
// FUNCTION: ENGINE 0x102EFC10
// FUNCTION: ENGINE 0x102EFC50
// FUNCTION: ENGINE 0x102EFC90
// FUNCTION: ENGINE 0x102EFCD0
// FUNCTION: ENGINE 0x102EFD10
// FUNCTION: ENGINE 0x102EFD70
// FUNCTION: ENGINE 0x102EFDC0
// FUNCTION: ENGINE 0x102EFEA0
// FUNCTION: ENGINE 0x102F0830
// FUNCTION: ENGINE 0x102F08A0
// FUNCTION: ENGINE 0x102F0900
// FUNCTION: ENGINE 0x102F0A80
// FUNCTION: ENGINE 0x102EFEB0
// FUNCTION: ENGINE 0x102EFF50
// FUNCTION: ENGINE 0x102F09A0
// FUNCTION: ENGINE 0x102F1020
// FUNCTION: ENGINE 0x102F1050
// FUNCTION: ENGINE 0x102F16C0
// FUNCTION: ENGINE 0x102F1700
// FUNCTION: ENGINE 0x102F19E0
