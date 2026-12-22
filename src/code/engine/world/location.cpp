// engine::world::Location (RTTI name): only what is listed here is reconstructed. No assert path, the file name is a
// guess. The method and member names are guesses.
#include "code/engine/world/location.h"
#include "code/core/refptr.h"
#include "code/engine/render/drawablearchetype.h"

namespace engine
{
	namespace world
	{
		// FUNCTION: ENGINE 0x108D5F30
		render::DrawableArchetype* Location::GetSkybox() const
		{
			return skybox;
		}

		// FUNCTION: ENGINE 0x108D5F40
		render::DrawableArchetype* Location::GetLowDetailWorld() const
		{
			return lowDetailWorld;
		}

		// FUNCTION: ENGINE 0x108D5F50
		content::ClassInfo* Location::GetClassInfo()
		{
			static content::ClassInfo sInfo;
			sInfo.version = 1;
			sInfo.name = "engine::world::Location";
			sInfo.code = "pn";
			return &sInfo;
		}

		// FUNCTION: ENGINE 0x108D5FC0
		void Location::Slot3(int unused)
		{
			if (skybox != 0)
			{
				unknown14 = render::Drawable::CreateInstance(skybox, true, false);
				unknown14.SetUnknownCC(0);
			}
			if (lowDetailWorld != 0)
			{
				unknownC = render::Drawable::CreateInstance(lowDetailWorld, true, false);
				unknownC.SetUnknownCC(8);
			}
		}

		// FUNCTION: ENGINE 0x108D6210
		void Location::SetSkybox(render::DrawableArchetype* value)
		{
			core::RefAssign((core::IRefCount*&)skybox, (core::IRefCount*)value);
		}

		// FUNCTION: ENGINE 0x108D6230
		void Location::SetLowDetailWorld(render::DrawableArchetype* value)
		{
			core::RefAssign((core::IRefCount*&)lowDetailWorld, (core::IRefCount*)value);
		}

		// FUNCTION: ENGINE 0x108D64A0
		content::MemberList* Location::GetMembers()
		{
			static content::MemberList sList;
			static content::MemberInfo sMembers[] =
			{
				{ content::GetReferenceMemberMetaTypeAt<Location, render::DrawableArchetype, 0>(&Location::GetSkybox,
					&Location::SetSkybox, "p"), 0, "skybox" },
				{ content::GetReferenceMemberMetaTypeAt<Location, render::DrawableArchetype, 1>(&Location::GetLowDetailWorld,
					&Location::SetLowDetailWorld, "p"), 0, "lowDetailWorld" }
			};
			sList.members = sMembers;
			sList.count = 2;
			return &sList;
		}

	}
}

// Kept copies (the meta types of the members, template instances of this unit):
// FUNCTION: ENGINE 0x108D6390
// FUNCTION: ENGINE 0x108D6400

// Kept copies (compiler-generated and template members this unit emits):
// FUNCTION: ENGINE 0x108D62F0
// FUNCTION: ENGINE 0x108D6300
// FUNCTION: ENGINE 0x108D62D0
