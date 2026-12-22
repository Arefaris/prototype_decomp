#include "code/proto/npctype.h"
#include "code/core/refptr.h"
#include "code/proto/ai/ambientmanager/ambientmanager.h"
#include "code/proto/faction.h"
#include "code/engine/gameobject/gameobject.h"

namespace engine
{
	// The faction names (incidentnames.cpp)
	extern core::Name<core::CaseSensitiveKey> gMilitary;
	extern core::Name<core::CaseSensitiveKey> gCommander4;
	extern core::Name<core::CaseSensitiveKey> gBlackwatch3;
	extern core::Name<core::CaseSensitiveKey> gBwcommander;
	extern core::Name<core::CaseSensitiveKey> gUav3;
	extern core::Name<core::CaseSensitiveKey> gTank2;
	extern core::Name<core::CaseSensitiveKey> gHelicopter2;
	extern core::Name<core::CaseSensitiveKey> gInfected3;

	// engine::ConstAttribute<proto::Faction> and engine::Attribute<proto::Faction> (RTTI names; reflected as
	// "FactionAttribute"; 0x10 bytes, the faction at a multiple of 8)
	template<> class ConstAttribute<proto::Faction> : public BaseAttribute
	{
	public:
		int unknown4;
		proto::Faction value;  // +8: "faction"
	};

	template<> class Attribute<proto::Faction> : public ConstAttribute<proto::Faction>
	{
	public:
		virtual proto::Faction& Get();

		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();
	};
}

namespace proto
{
#define PROTO_OFFSET(type, member) 	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

#define PROTO_NAME_OFFSET(type, member) 	content::MemberOffset((core::Name<core::CaseSensitiveKey>*)&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x1047AFE0
	content::ClassInfo* NPCRender::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::NPCRender";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1047B020
	content::ClassInfo* NPCType::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::NPCType";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1047B060
	NPCDrawable* NPCRender::GetLod(int level) const
	{
		return lods[level];
	}

	// FUNCTION: ENGINE 0x1047B190
	NPCRender::NPCRender() : shaderPalette(0)
	{
		lods[0] = 0;
		lods[1] = 0;
	}

	// FUNCTION: ENGINE 0x1047B200
	NPCRender::~NPCRender()
	{
		for (int i = 0; i < 2; i++)
		{
			if (lods[i] != 0)
			{
				core::SafeRelease(lods[i]);
			}
		}
		core::SafeRelease(shaderPalette);
	}

	// FUNCTION: ENGINE 0x1047B090
	bool NPCType::IsReady()
	{
		gAmbientManager->Unknown104124E0(this);
		return true;
	}

	// FUNCTION: ENGINE 0x1047B250
	NPCType::NPCType() : lodCharacter(0), gender("male", 1), characterTemplate(0), instancePool(0), voice("p_ctf", 1)
	{
	}

	// FUNCTION: ENGINE 0x1047B2B0
	NPCType::~NPCType()
	{
		core::SafeRelease(instancePool);
		core::SafeRelease(characterTemplate);
		core::SafeRelease((core::IRefCount*&)lodCharacter);
	}

	// FUNCTION: ENGINE 0x1047B2F0
	void NPCType::SetName(const content::ObjectName& newName)
	{
		name = newName;
	}

	// FUNCTION: ENGINE 0x1047B620
	content::MemberList* NPCRender::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberReferenceMetaType<NPCRender, NPCDrawable, 0>("p"),
				PROTO_OFFSET(NPCRender, lods[0]), "lod_Medium" },
			{ content::GetMemberReferenceMetaType<NPCRender, NPCDrawable, 1>("p"),
				PROTO_OFFSET(NPCRender, lods[1]), "lod_Low" },
			{ content::GetReferenceMetaType<NPCRender, ShaderPalette>("p"),
				PROTO_OFFSET(NPCRender, shaderPalette), "shaderPalette" }
		};
		sList.members = sMembers;
		sList.count = 3;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1047B720
	content::MemberList* NPCType::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<NPCRender>();
		static content::BaseClassCasterImpl<NPCRender, NPCType> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetReferenceMetaType<NPCType, content::MetaObjectTemplate>("p"),
				PROTO_OFFSET(NPCType, characterTemplate), "characterTemplate" },
			{ content::GetReferenceMetaType<NPCType, NPCInstancePool>("p"),
				PROTO_OFFSET(NPCType, instancePool), "instancePool" },
			{ content::GetMemberNameMetaType<NPCType, 0>(true, true, "pn"),
				PROTO_NAME_OFFSET(NPCType, gender), "gender" },
			{ content::GetMemberNameMetaType<NPCType, 1>(true, true, "pn"),
				PROTO_NAME_OFFSET(NPCType, voice), "voice" },
			{ content::GetReferenceMetaType<NPCType, engine::render::DrawableArchetype>("p"),
				PROTO_OFFSET(NPCType, lodCharacter), "lod_Character" }
		};
		sList.members = sMembers;
		sList.count = 5;
		return &sList;
	}
	// FUNCTION: ENGINE 0x1047B070
	void NPCType::Slot3(int unused)
	{
		gAmbientManager->Unknown104124B0(this);
	}

	// FUNCTION: ENGINE 0x1047B8D0
	content::ClassInfo* Faction::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "Faction";
		sInfo.code = "pn";
		return &sInfo;
	}

}

namespace engine
{
	// FUNCTION: ENGINE 0x1047B910
	content::ClassInfo* Attribute<proto::Faction>::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "FactionAttribute";
		sInfo.code = "pn";
		return &sInfo;
	}
}

namespace proto
{
	// FUNCTION: ENGINE 0x1047B9B0
	content::MemberList* Faction::GetMembers()
	{
		static content::MemberList sList;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberNameMetaType<Faction, 0>(true, true, "pn"),
				PROTO_NAME_OFFSET(Faction, name), "name" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1047BA90
	Faction::Faction()
	{
	}

	// FUNCTION: ENGINE 0x1047BAA0
	Faction::Faction(core::Name<core::CaseSensitiveKey> newName) : name(newName)
	{
	}

	// FUNCTION: ENGINE 0x1047BAC0
	Faction::~Faction()
	{
	}

	// FUNCTION: ENGINE 0x1047BAD0
	bool Faction::IsInfected() const
	{
		return name == engine::gInfected3;
	}

	// FUNCTION: ENGINE 0x1047BAE0
	bool Faction::IsMilitary() const
	{
		return name == engine::gMilitary || name == engine::gCommander4 || name == engine::gBlackwatch3
			|| name == engine::gBwcommander || name == engine::gUav3 || name == engine::gTank2
			|| name == engine::gHelicopter2;
	}

	// FUNCTION: ENGINE 0x1047BB80
	bool Faction::IsHumanMilitary() const
	{
		return name == engine::gMilitary || name == engine::gCommander4 || name == engine::gBlackwatch3
			|| name == engine::gBwcommander;
	}

}

namespace engine
{
	// FUNCTION: ENGINE 0x1047BC20
	content::MemberList* Attribute<proto::Faction>::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<BaseAttribute>();
		static content::BaseClassCasterImpl<BaseAttribute, Attribute<proto::Faction> > sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetClassMetaType<proto::Faction>(),
				content::MemberOffset(&((Attribute<proto::Faction>*)0)->value, (int)&((Attribute<proto::Faction>*)0)->value), "faction" }
		};
		sList.members = sMembers;
		sList.count = 1;
		return &sList;
	}
}

namespace proto
{
	// FUNCTION: ENGINE 0x1047BE30
	void Unknown1047BE30()
	{
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1047B0B0
// FUNCTION: ENGINE 0x1047B0C0
// FUNCTION: ENGINE 0x1047B0D0
// FUNCTION: ENGINE 0x1047B110
// FUNCTION: ENGINE 0x1047B150
// FUNCTION: ENGINE 0x1047B170
// FUNCTION: ENGINE 0x1047B1C0
// FUNCTION: ENGINE 0x1047B1D0
// FUNCTION: ENGINE 0x1047B300
// FUNCTION: ENGINE 0x1047B310
// FUNCTION: ENGINE 0x1047B340
// FUNCTION: ENGINE 0x1047B350
// FUNCTION: ENGINE 0x1047B380
// FUNCTION: ENGINE 0x1047B3B0
// FUNCTION: ENGINE 0x1047B3E0
// FUNCTION: ENGINE 0x1047B440
// FUNCTION: ENGINE 0x1047B4A0
// FUNCTION: ENGINE 0x1047B500
// FUNCTION: ENGINE 0x1047B560
// FUNCTION: ENGINE 0x1047B5C0
// FUNCTION: ENGINE 0x1047B970
// FUNCTION: ENGINE 0x1047BA50
// FUNCTION: ENGINE 0x1047BA60
