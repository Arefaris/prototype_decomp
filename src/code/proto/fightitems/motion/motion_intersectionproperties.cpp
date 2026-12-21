// Fight items of the motion group: IntersectionPropertiesCondition (unit 0x10181350 - 0x10181890; no assert path, the file name is a guess).
#include "code/proto/fightitems/motion/motion_intersectionproperties.h"
#include "code/proto/fightitems/motion/motionaction.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/physics/getintersectionpropertiesmessage.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::Property** gIntersectionPropertiesConditionProperties;  // 0x11254750

			// FUNCTION: ENGINE 0x100DB800
			bool IntersectionPropertiesCondition::Evaluate(int a, int b, int c, int d)
			{
				engine::GameObject* object = engine::GetObjectHandle(AsOwner(c)).Get();
				if (object == 0)
				{
					return false;
				}
				engine::GetIntersectionPropertiesMessage message;
				object->PostMessage(&message);
				unsigned int bits = 0;
				switch (type)
				{
				case 0:
					bits = message.properties.unknown0;
					break;
				case 1:
					bits = message.properties.unknown4;
					break;
				}
				bool hit = (colliderBits & bits) != 0;
				return hit == match;
			}

			// FUNCTION: ENGINE 0x10181350
			bool IntersectionPropertiesCondition::SetType(int newValue)
			{
				type = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10181360
			bool IntersectionPropertiesCondition::SetColliderBits(int newValue)
			{
				colliderBits = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10181370
			bool IntersectionPropertiesCondition::SetMatch(bool newValue)
			{
				match = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10181380
			fight::Property* IntersectionPropertiesCondition::GetProperty(int index)
			{
				return gIntersectionPropertiesConditionProperties[index];
			}

			// FUNCTION: ENGINE 0x101813A0
			void IntersectionPropertiesCondition::ClearProperties()
			{
				fight::FreePropertyList(&gIntersectionPropertiesConditionProperties);
			}

			// FUNCTION: ENGINE 0x101813B0
			IntersectionPropertiesCondition::IntersectionPropertiesCondition() : fight::Condition(0), type(0), colliderBits(0), match(true)
			{
			}

			// FUNCTION: ENGINE 0x101813E0
			IntersectionPropertiesCondition::~IntersectionPropertiesCondition()
			{
			}

			// FUNCTION: ENGINE 0x10181680
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void IntersectionPropertiesCondition::RegisterProperties()
			{
				if (gIntersectionPropertiesConditionProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyEnumConstList<IntersectionPropertiesCondition>("type", gIntersectionPropertiesConditionTypeTable, 2, &IntersectionPropertiesCondition::SetType);
					properties[0] = property;
					property = new fight::PropertyBitfieldConstList<IntersectionPropertiesCondition>("colliderBits", gDetectObbCollisionConditionCollideWithTable, gDetectObbCollisionConditionCollideWithCount, &IntersectionPropertiesCondition::SetColliderBits);
					properties[1] = property;
					property = new fight::PropertyBool<IntersectionPropertiesCondition>("match", &IntersectionPropertiesCondition::SetMatch);
					properties[2] = property;
					fight::RegisterPropertyList(properties, &gIntersectionPropertiesConditionProperties);
				}
			}

			// FUNCTION: ENGINE 0x10181650
			fight::ConditionFactory* CreateIntersectionPropertiesConditionFactory(const char* name)
			{
				fight::ConditionFactoryCasterTemplate<IntersectionPropertiesCondition> caster;
				return fight::FindConditionFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x101817C0
			void RegisterIntersectionPropertiesConditionFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::ConditionFactoryCasterTemplate<IntersectionPropertiesCondition> caster;
				registry->AddFactory(fight::FindConditionFactory(name, &caster));
			}

			template class fight::PropertyEnumConstList<IntersectionPropertiesCondition>;
			template class fight::PropertyBitfieldConstList<IntersectionPropertiesCondition>;
			template class fight::PropertyBool<IntersectionPropertiesCondition>;
			template class fight::ConditionFactoryTemplate<IntersectionPropertiesCondition>;
			template class fight::ConditionFactoryCasterTemplate<IntersectionPropertiesCondition>;

			// FUNCTION: ENGINE 0x100DB7F0
			int IntersectionPropertiesCondition::Unknown100DB7F0()
			{
				return *(int*)((char*)this + 0x4);
			}

			// FUNCTION: ENGINE 0x10D81B90
			void Unknown10D81B90()
			{
			}

			// FUNCTION: ENGINE 0x10D81BA0
			void Unknown10D81BA0()
			{
			}
		}
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::EnumEntry gIntersectionPropertiesConditionTypeTable[2] =
				{
					{ fight::Name("ColliderType", 0) },
					{ fight::Name("CollideWithType", 0) }
				};
			// FUNCTION: ENGINE 0x100DB7C0
			int IntersectionPropertiesCondition::GetType() const
			{
				return type;
			}

			// FUNCTION: ENGINE 0x100DB7D0
			int IntersectionPropertiesCondition::GetColliderBits() const
			{
				return colliderBits;
			}

			// FUNCTION: ENGINE 0x100DB7E0
			bool IntersectionPropertiesCondition::GetMatch() const
			{
				return match;
			}

		}
	}
}

// The dynamic initialisers and atexit stubs of the unit's names:
// FUNCTION: ENGINE 0x10D4FDA0
// FUNCTION: ENGINE 0x10D81B80


// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x101813F0
// FUNCTION: ENGINE 0x10181420
// FUNCTION: ENGINE 0x10181430
// FUNCTION: ENGINE 0x10181460
// FUNCTION: ENGINE 0x101814A0
// FUNCTION: ENGINE 0x101814B0
// FUNCTION: ENGINE 0x101814E0
// FUNCTION: ENGINE 0x10181500
// FUNCTION: ENGINE 0x10181510
// FUNCTION: ENGINE 0x10181550
// FUNCTION: ENGINE 0x10181560
// FUNCTION: ENGINE 0x10181580
// FUNCTION: ENGINE 0x10181590
// FUNCTION: ENGINE 0x101815F0
// FUNCTION: ENGINE 0x10181620
// FUNCTION: ENGINE 0x10181640
// FUNCTION: ENGINE 0x101817F0
// FUNCTION: ENGINE 0x10181820
// FUNCTION: ENGINE 0x10181840
