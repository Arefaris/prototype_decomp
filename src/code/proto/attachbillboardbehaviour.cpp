#include "code/proto/reflectedstubs.h"

// Left to the engine: what makes, copies or destroys the elements, whose reference and storage are not declared
namespace container
{
	template<> void ArrayDynamic<proto::AttachBillboardBehaviourData, AllocatorNew>::Reserve(int count);
}

namespace content
{
	template<> void ArrayDynamicHelper<container::ArrayDynamic<proto::AttachBillboardBehaviourData, container::AllocatorNew> >::Insert(void* array, int index, int unused);
	template<> void ArrayDynamicHelper<container::ArrayDynamic<proto::AttachBillboardBehaviourData, container::AllocatorNew> >::Erase(void* array, int index, int unused);
}

// The reflection of the behaviour that attaches billboards (unit 0x102EA000 - 0x102ED400; no assert path names it, the
// file name is a guess)
namespace proto
{
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x102EA050
	content::ClassInfo* AttachBillboardBehaviourData::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::AttachBillboardBehaviourData";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x102ED300
	content::MemberList* AttachBillboardBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, AttachBillboardBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetNameMetaType<AttachBillboardBehaviour>(true, true, "pn"),
				PROTO_OFFSET(AttachBillboardBehaviour, sourcePackage), "sourcePackage" },
			{ content::GetMemberPrimitiveMetaType<AttachBillboardBehaviour, bool, 0>("p"),
				PROTO_OFFSET(AttachBillboardBehaviour, disableOnDeform), "disableOnDeform" },
			{ content::GetArrayDynamicMetaType<AttachBillboardBehaviour,
				container::ArrayDynamic<AttachBillboardBehaviourData, container::AllocatorNew> >(
				content::GetClassMetaType<AttachBillboardBehaviourData>(), "p"),
				PROTO_OFFSET(AttachBillboardBehaviour, drawables), "drawables" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x102EA4C0
// FUNCTION: ENGINE 0x102EA970
// FUNCTION: ENGINE 0x102EA990
// FUNCTION: ENGINE 0x102EAAF0
// FUNCTION: ENGINE 0x102EAB10
// FUNCTION: ENGINE 0x102EDA90
// FUNCTION: ENGINE 0x102EA340
// FUNCTION: ENGINE 0x102EA380
// FUNCTION: ENGINE 0x102EA4B0
// FUNCTION: ENGINE 0x102EA710
// FUNCTION: ENGINE 0x102EA960
// FUNCTION: ENGINE 0x102EA9B0
// FUNCTION: ENGINE 0x102EB8D0
// FUNCTION: ENGINE 0x102ED1D0
