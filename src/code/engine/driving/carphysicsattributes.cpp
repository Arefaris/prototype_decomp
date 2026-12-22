#include "code/math/mathutils.h"
#include "code/engine/driving/physicsattributes.h"

namespace engine
{
	namespace driving
	{
		// FUNCTION: ENGINE 0x10936B40
		void CarAttributesGroup3::Unknown10936B40()
		{
			unknown40 = math::Clamp(unknown40, 0.0f, 1.0f);
			unknown44 = math::Clamp(unknown44, 0.0f, 1.0f);
			unknown54 = unknown50 * (1.0f / 3.6f);
			unknown58 = math::Max(unknown50 + 0.1f, unknown58);
			unknown5C = unknown58 * (1.0f / 3.6f);
		}

		// FUNCTION: ENGINE 0x10936BD0
		CarAttributesGroup3::CarAttributesGroup3()
		{
			pairs[0].first = 1.0f;
			pairs[0].second = 0.8f;
			pairs[1].second = 0.8f;
			pairs[2].second = 0.8f;
			pairs[3].second = 0.8f;
			pairs[4].second = 0.8f;
			pairs[5].second = 0.8f;
			pairs[6].second = 0.8f;
			pairs[7].second = 0.8f;
			unknown48 = 20.0f;
			pairs[1].first = 1.0f;
			pairs[2].first = 1.0f;
			pairs[3].first = 1.0f;
			pairs[4].first = 1.0f;
			pairs[5].first = 1.0f;
			pairs[6].first = 1.0f;
			pairs[7].first = 1.0f;
			unknown40 = 1.0f;
			unknown44 = 1.0f;
			unknown4C = 1.0f;
			unknown50 = 10.0f;
			unknown58 = 40.0f;
			unknown60 = 1.0f;
			unknown64 = 0.0f;
			Unknown10936B40();
		}

		// FUNCTION: ENGINE 0x10906C40
		content::ClassInfo* CarPhysicsAttributes::GetClassInfo()
		{
			static content::ClassInfo sInfo;
			sInfo.version = 1;
			sInfo.name = "CarPhysicsAttributes";
			sInfo.code = "p";
			return &sInfo;
		}

		// FUNCTION: ENGINE 0x10906C80
		CarSuspensionAttributes* CarPhysicsAttributes::GetSuspension()
		{
			return &suspension;
		}

		// FUNCTION: ENGINE 0x10906C90
		CarControlAttributes* CarPhysicsAttributes::GetControl()
		{
			return &control;
		}

		// FUNCTION: ENGINE 0x10906CA0
		CarAttributesGroup3* CarPhysicsAttributes::GetGroup3()
		{
			return &group3;
		}

		// FUNCTION: ENGINE 0x10906CB0
		CarAttributesGroup4* CarPhysicsAttributes::GetGroup4()
		{
			return &group4;
		}

		// FUNCTION: ENGINE 0x10906D80
		content::MemberList* CarPhysicsAttributes::GetMembers()
		{
			static content::MemberList sList;
			static content::MemberInfo sMembers[] =
			{
				{ content::GetClassMetaType<CarSuspensionAttributes>(),
					content::MemberOffset(&((CarPhysicsAttributes*)0)->suspension,
					(int)&((CarPhysicsAttributes*)0)->suspension), "suspension" },
				{ content::GetClassMetaType<CarControlAttributes>(),
					content::MemberOffset(&((CarPhysicsAttributes*)0)->control,
					(int)&((CarPhysicsAttributes*)0)->control), "control" }
			};
			sList.members = sMembers;
			sList.count = 2;
			return &sList;
		}

		// FUNCTION: ENGINE 0x10906E20
		// EQUIVALENT: the engine's lea of the first member sits behind the reference count store, ours before it, 85.9 %
		CarPhysicsAttributes::CarPhysicsAttributes()
		{
		}
	}
}


// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10906CC0
// FUNCTION: ENGINE 0x10906D10
// FUNCTION: ENGINE 0x10906D60
// FUNCTION: ENGINE 0x10906D70
// FUNCTION: ENGINE 0x10906E70
