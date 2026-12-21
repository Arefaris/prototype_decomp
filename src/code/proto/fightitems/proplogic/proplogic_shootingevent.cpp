// Fight items of the proplogic group: ShootingEventCondition (unit 0x1025E0E0 - 0x1025EFA0; no assert path, the file name is a guess).
#include "code/proto/fightitems/proplogic/proplogic_shootingevent.h"

namespace proto
{
	namespace fightitems
	{
		namespace proplogic
		{
			fight::Property** gShootingEventConditionProperties;  // 0x11255D08

			// FUNCTION: ENGINE 0x1025EC50
			bool ShootingEventCondition::SetEvent(int newValue)
			{
				event = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1025EC60
			fight::Property* ShootingEventCondition::GetProperty(int index)
			{
				return gShootingEventConditionProperties[index];
			}

			// FUNCTION: ENGINE 0x1025EC80
			void ShootingEventCondition::ClearProperties()
			{
				fight::FreePropertyList(&gShootingEventConditionProperties);
			}

			// FUNCTION: ENGINE 0x1025EC90
			ShootingEventCondition::ShootingEventCondition() : fight::Condition(0), event(0)
			{
			}

			// FUNCTION: ENGINE 0x1025ECC0
			ShootingEventCondition::~ShootingEventCondition()
			{
			}

			// FUNCTION: ENGINE 0x1025EE20
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void ShootingEventCondition::RegisterProperties()
			{
				if (gShootingEventConditionProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyEnumConstList<ShootingEventCondition>("event", gShootingEventConditionEventTable, 4, &ShootingEventCondition::SetEvent);
					properties[0] = property;
					fight::RegisterPropertyList(properties, &gShootingEventConditionProperties);
				}
			}

			// FUNCTION: ENGINE 0x1025EDF0
			fight::ConditionFactory* CreateShootingEventConditionFactory(const char* name)
			{
				fight::ConditionFactoryCasterTemplate<ShootingEventCondition> caster;
				return fight::FindConditionFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x1025EED0
			void RegisterShootingEventConditionFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::ConditionFactoryCasterTemplate<ShootingEventCondition> caster;
				registry->AddFactory(fight::FindConditionFactory(name, &caster));
			}

			template class fight::PropertyEnumConstList<ShootingEventCondition>;
			template class fight::ConditionFactoryTemplate<ShootingEventCondition>;
			template class fight::ConditionFactoryCasterTemplate<ShootingEventCondition>;

			// FUNCTION: ENGINE 0x1025E130
			// EQUIVALENT: the same test and comparison; ours places the failure exit after the comparison and materialises the flag through edx (best 34%)
			bool ShootingEventCondition::Evaluate(int a, int b, int c, int d)
			{
				const ShootingEvent* shot = reinterpret_cast<const ShootingEvent*>(c);
				if (shot == 0 || shot->type != 0x2100a)
				{
					return false;
				}
				return shot->shot == event + 0x17;
			}

			// FUNCTION: ENGINE 0x10D82300
			void Unknown10D82300()
			{
			}

			// FUNCTION: ENGINE 0x1025E250
			void* ShootingEventCondition::Unknown1025E250()
			{
				return (void*)((char*)this + 0x10);
			}

			// FUNCTION: ENGINE 0x1025E270
			void* ShootingEventCondition::Unknown1025E270()
			{
				return (void*)((char*)this + 0x34);
			}

			// FUNCTION: ENGINE 0x1025E2A0
			void* ShootingEventCondition::Unknown1025E2A0()
			{
				return (void*)((char*)this + 0x5C);
			}

			// FUNCTION: ENGINE 0x1025E330
			int ShootingEventCondition::Unknown1025E330()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x1025E340
			int ShootingEventCondition::Unknown1025E340()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x1025E3F0
			int ShootingEventCondition::Unknown1025E3F0()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x1025E450
			int ShootingEventCondition::Unknown1025E450()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x1025E5E0
			int ShootingEventCondition::Unknown1025E5E0()
			{
				return *(int*)((char*)this + 0x0);
			}
		}
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace proplogic
		{
			fight::EnumEntry gShootingEventConditionEventTable[4] =
				{
					{ fight::Name("ShootBegin", 0) },
					{ fight::Name("ShootEnd", 0) },
					{ fight::Name("ShotFired", 0) },
					{ fight::Name("ClipEmpty", 0) }
				};
		}
	}
}

// The dynamic initialisers and atexit stubs of the unit's names:
// FUNCTION: ENGINE 0x10D52020
// FUNCTION: ENGINE 0x10D822F0


// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1025ECD0
// FUNCTION: ENGINE 0x1025ED00
// FUNCTION: ENGINE 0x1025ED10
// FUNCTION: ENGINE 0x1025ED40
// FUNCTION: ENGINE 0x1025ED80
// FUNCTION: ENGINE 0x1025ED90
// FUNCTION: ENGINE 0x1025EDC0
// FUNCTION: ENGINE 0x1025EDE0
// FUNCTION: ENGINE 0x1025EF00
// FUNCTION: ENGINE 0x1025EF30
// FUNCTION: ENGINE 0x1025EF50
