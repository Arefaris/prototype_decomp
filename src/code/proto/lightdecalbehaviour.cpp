#include "code/proto/reflectedstubs.h"
#include "code/content/colourmetatype.h"

// The reflection of the decal lights (unit 0x102EF600 - 0x102F0E50; no assert path names it, the file name is a guess)
namespace proto
{
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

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
