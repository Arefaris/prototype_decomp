#include "code/proto/ai/ambientmanager/ambientstreampackage.h"

namespace proto
{
#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x10421200
	content::ClassInfo* AmbientStreamPackage::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::AmbientStreamPackage";
		sInfo.code = "p";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10423CF0
	content::MemberList* AmbientStreamPackage::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetNameMetaType<AmbientStreamPackage>(true, true, "p"),
				content::MemberOffset((core::Name<core::CaseSensitiveKey>*)&((AmbientStreamPackage*)0)->name,
					(int)&((AmbientStreamPackage*)0)->name), "name" },
			{ content::GetMemberPrimitiveMetaType<AmbientStreamPackage, float, 0>("p"),
				PROTO_OFFSET(AmbientStreamPackage, percent), "percent" },
			{ content::GetMemberPrimitiveMetaType<AmbientStreamPackage, int, 0>("p"),
				PROTO_OFFSET(AmbientStreamPackage, maxNumberSpawned), "maxNumberSpawned" },
			{ content::GetMemberPrimitiveMetaType<AmbientStreamPackage, int, 1>("p"),
				PROTO_OFFSET(AmbientStreamPackage, priority), "priority" },
			{ content::GetMemberPrimitiveMetaType<AmbientStreamPackage, unsigned int, 0>("p"),
				PROTO_OFFSET(AmbientStreamPackage, packageType), "packageType" },
			{ content::GetMemberPrimitiveMetaType<AmbientStreamPackage, bool, 0>("p"),
				PROTO_OFFSET(AmbientStreamPackage, recycle), "recycle" }
		};
		sList.members = sMembers;
		sList.count = 6;
		return &sList;
	}

	// FUNCTION: ENGINE 0x104213A0
	void Unknown104213A0()
	{
	}

	// FUNCTION: ENGINE 0x10421720
	void Unknown10421720()
	{
	}

	// FUNCTION: ENGINE 0x104217B0
	void Unknown104217B0()
	{
	}

	// FUNCTION: ENGINE 0x10421830
	void Unknown10421830()
	{
	}

	// FUNCTION: ENGINE 0x10421880
	void Unknown10421880()
	{
	}

	// FUNCTION: ENGINE 0x104219E0
	void Unknown104219E0()
	{
	}

	// FUNCTION: ENGINE 0x104219F0
	void Unknown104219F0()
	{
	}

	// FUNCTION: ENGINE 0x10421A00
	void Unknown10421A00()
	{
	}

	// FUNCTION: ENGINE 0x10421B30
	int Unknown10421B30()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10421B40
	int Unknown10421B40()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10421B50
	int Unknown10421B50()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10421B60
	int Unknown10421B60()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10421B70
	int Unknown10421B70()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10421B80
	int Unknown10421B80()
	{
		return 0;
	}

	// FUNCTION: ENGINE 0x10422B30
	void Unknown10422B30()
	{
	}

	// FUNCTION: ENGINE 0x10422390
	void Unknown10422390()
	{
	}

	// FUNCTION: ENGINE 0x10424840
	void Unknown10424840()
	{
	}

	// FUNCTION: ENGINE 0x104248A0
	void Unknown104248A0()
	{
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10421890
// FUNCTION: ENGINE 0x10423030
// FUNCTION: ENGINE 0x10423070
// FUNCTION: ENGINE 0x104230B0
// FUNCTION: ENGINE 0x104230F0
// FUNCTION: ENGINE 0x10423130
