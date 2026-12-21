// Fight items of the motion group: ButtonHintShowingCondition, EnableButtonHintsTrack, ButtonHintShowTrack (unit 0x10146A60 - 0x101479B0; no assert path, the file name is a guess).
#include "code/proto/fightitems/motion/motion_buttonhint.h"
#include "code/proto/fightitems/motion/motionmessages.h"
#include "code/proto/fightitems/motion/motionactionmessages.h"
#include <new>
#include "code/engine/controller/characterintentioninputmap.h"

namespace proto
{
	// FUNCTION: ENGINE 0x100A01E0
	ButtonHintParams::ButtonHintParams(int newButton, int newPressType, const char* newText, const core::Name<core::CaseSensitiveKey>& newScenarioMessage, int newPriority,
		bool newPersistent, bool new5D, bool new5E, bool new5F, const core::Name<core::CaseSensitiveKey>& new68)
		: button(newButton), pressType(newPressType), text(newText), scenarioMessage(newScenarioMessage), priority(newPriority), persistent(newPersistent),
		unknown5D(new5D), unknown5E(new5E), unknown5F(new5F), unknown60(false), unknown68(new68)
	{
		unknown4 = 0x1f;
	}

	// FUNCTION: ENGINE 0x100A02A0
	AddButtonHintMessage::AddButtonHintMessage(int newButton, int newPressType, const char* newText, const core::Name<core::CaseSensitiveKey>& newScenarioMessage, int newPriority,
		bool newPersistent, bool new5D, bool new5E, bool new5F, const core::Name<core::CaseSensitiveKey>& new68)
		: ButtonHintMessage(0), params(newButton, newPressType, newText, newScenarioMessage, newPriority, newPersistent, new5D, new5E, new5F, new68)
	{
	}

	// FUNCTION: ENGINE 0x1009FFB0
	RemoveButtonHintMessage::RemoveButtonHintMessage(const core::Name<core::CaseSensitiveKey>& newScenarioMessage) : ButtonHintMessage(1), scenarioMessage(newScenarioMessage)
	{
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::Property** gButtonHintShowingConditionProperties;  // 0x11254310

			// FUNCTION: ENGINE 0x10146C40
			bool ButtonHintShowingCondition::SetButtonHint(const fight::Name& newValue)
			{
				buttonHint = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146B20
			fight::Property* ButtonHintShowingCondition::GetProperty(int index)
			{
				return gButtonHintShowingConditionProperties[index];
			}

			// FUNCTION: ENGINE 0x10146B40
			void ButtonHintShowingCondition::ClearProperties()
			{
				fight::FreePropertyList(&gButtonHintShowingConditionProperties);
			}

			// FUNCTION: ENGINE 0x10146C80
			ButtonHintShowingCondition::ButtonHintShowingCondition() : fight::Condition(0)
			{
			}

			// FUNCTION: ENGINE 0x10146CB0
			ButtonHintShowingCondition::~ButtonHintShowingCondition()
			{
			}

			// FUNCTION: ENGINE 0x10147510
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void ButtonHintShowingCondition::RegisterProperties()
			{
				if (gButtonHintShowingConditionProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyName<ButtonHintShowingCondition>("buttonHint", &ButtonHintShowingCondition::SetButtonHint);
					properties[0] = property;
					fight::RegisterPropertyList(properties, &gButtonHintShowingConditionProperties);
				}
			}

			// FUNCTION: ENGINE 0x10147220
			fight::ConditionFactory* CreateButtonHintShowingConditionFactory(const char* name)
			{
				fight::ConditionFactoryCasterTemplate<ButtonHintShowingCondition> caster;
				return fight::FindConditionFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10147390
			void RegisterButtonHintShowingConditionFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::ConditionFactoryCasterTemplate<ButtonHintShowingCondition> caster;
				registry->AddFactory(fight::FindConditionFactory(name, &caster));
			}

			fight::Property** gEnableButtonHintsTrackProperties;  // 0x11254314

			// FUNCTION: ENGINE 0x10146A60
			bool EnableButtonHintsTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146A80
			bool EnableButtonHintsTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146B50
			fight::Property* EnableButtonHintsTrack::GetProperty(int index)
			{
				return gEnableButtonHintsTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10146B70
			void EnableButtonHintsTrack::ClearProperties()
			{
				fight::FreePropertyList(&gEnableButtonHintsTrackProperties);
			}

			// FUNCTION: ENGINE 0x10146B80
			EnableButtonHintsTrack::EnableButtonHintsTrack() : timeBegin(0.0f), timeEnd(-1.0f)
			{
			}

			// FUNCTION: ENGINE 0x10146BB0
			float EnableButtonHintsTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10146BC0
			float EnableButtonHintsTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10146BD0
			EnableButtonHintsTrack::~EnableButtonHintsTrack()
			{
			}

			// FUNCTION: ENGINE 0x101472B0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void EnableButtonHintsTrack::RegisterProperties()
			{
				if (gEnableButtonHintsTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<EnableButtonHintsTrack>("timeBegin", &EnableButtonHintsTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<EnableButtonHintsTrack>("timeEnd", &EnableButtonHintsTrack::SetTimeEnd);
					properties[1] = property;
					fight::RegisterPropertyList(properties, &gEnableButtonHintsTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10147250
			fight::TrackFactory* CreateEnableButtonHintsTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<EnableButtonHintsTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x101473C0
			void RegisterEnableButtonHintsTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<EnableButtonHintsTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gButtonHintShowTrackProperties;  // 0x11254318

			// FUNCTION: ENGINE 0x10146AA0
			bool ButtonHintShowTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146AC0
			bool ButtonHintShowTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146AE0
			bool ButtonHintShowTrack::SetButton(int newValue)
			{
				button = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146AF0
			bool ButtonHintShowTrack::SetPressType(int newValue)
			{
				pressType = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146C10
			bool ButtonHintShowTrack::SetDisplayMessage(const char* newValue)
			{
				displayMessage = fight::ReplaceString(displayMessage, newValue);
				return true;
			}

			// FUNCTION: ENGINE 0x10146C60
			bool ButtonHintShowTrack::SetScenarioMessage(const fight::Name& newValue)
			{
				scenarioMessage = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146B00
			bool ButtonHintShowTrack::SetPriority(int newValue)
			{
				priority = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146B10
			bool ButtonHintShowTrack::SetPersistent(bool newValue)
			{
				persistent = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10146BE0
			fight::Property* ButtonHintShowTrack::GetProperty(int index)
			{
				return gButtonHintShowTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10146C00
			void ButtonHintShowTrack::ClearProperties()
			{
				fight::FreePropertyList(&gButtonHintShowTrackProperties);
			}

			// FUNCTION: ENGINE 0x10146CF0
			ButtonHintShowTrack::ButtonHintShowTrack() : displayMessage(0), timeBegin(0.0f), timeEnd(-1.0f), button(0), pressType(0), priority(0), persistent(true)
			{
			}

			// FUNCTION: ENGINE 0x10146D50
			float ButtonHintShowTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10146D60
			float ButtonHintShowTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10146D70
			ButtonHintShowTrack::~ButtonHintShowTrack()
			{
				delete[] displayMessage;
			}

			// FUNCTION: ENGINE 0x101475B0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void ButtonHintShowTrack::RegisterProperties()
			{
				if (gButtonHintShowTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<ButtonHintShowTrack>("timeBegin", &ButtonHintShowTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<ButtonHintShowTrack>("timeEnd", &ButtonHintShowTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyEnum<ButtonHintShowTrack>("button", &ButtonHintShowTrack::GetButtonEntry, &ButtonHintShowTrack::GetButtonCount, &ButtonHintShowTrack::SetButton);
					properties[2] = property;
					property = new fight::PropertyEnumConstList<ButtonHintShowTrack>("pressType", gButtonHintShowTrackPressTypeTable, gButtonHintShowTrackPressTypeCount, &ButtonHintShowTrack::SetPressType);
					properties[3] = property;
					property = new fight::PropertyString<ButtonHintShowTrack>("displayMessage", &ButtonHintShowTrack::SetDisplayMessage);
					properties[4] = property;
					property = new fight::PropertyName<ButtonHintShowTrack>("scenarioMessage", &ButtonHintShowTrack::SetScenarioMessage);
					properties[5] = property;
					property = new fight::PropertyIntConstRange<ButtonHintShowTrack>("priority", &ButtonHintShowTrack::SetPriority);
					properties[6] = property;
					property = new fight::PropertyBool<ButtonHintShowTrack>("persistent", &ButtonHintShowTrack::SetPersistent);
					properties[7] = property;
					fight::RegisterPropertyList(properties, &gButtonHintShowTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10147280
			fight::TrackFactory* CreateButtonHintShowTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<ButtonHintShowTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x101473F0
			void RegisterButtonHintShowTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<ButtonHintShowTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			// ---- actions begin
			// FUNCTION: ENGINE 0x100A0840
			EnableButtonHintsAction::EnableButtonHintsAction(EnableButtonHintsTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0x600), link(newTrack), target(newTarget)
			{
			}

			// FUNCTION: ENGINE 0x100A04E0
			EnableButtonHintsAction::~EnableButtonHintsAction()
			{
			}

			// FUNCTION: ENGINE 0x100A0A50
			fight::Action* EnableButtonHintsTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new EnableButtonHintsAction(this, handle);
			}

			// FUNCTION: ENGINE 0x100A05E0
			ButtonHintShowAction::ButtonHintShowAction(ButtonHintShowTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0x600), link(newTrack), target(newTarget)
			{
			}

			// FUNCTION: ENGINE 0x100A0490
			ButtonHintShowAction::~ButtonHintShowAction()
			{
			}

			// FUNCTION: ENGINE 0x1009FF10
			const fight::EnumEntry* ButtonHintShowTrack::GetButtonEntry(int index)
			{
				return (const fight::EnumEntry*)(engine::CharacterIntentionInputMap::GetButtonNames() + index);
			}

			// FUNCTION: ENGINE 0x1009FF30
			int ButtonHintShowTrack::GetButtonCount()
			{
				return engine::CharacterIntentionInputMap::GetButtonCount();
			}

			// FUNCTION: ENGINE 0x100A0A00
			fight::Action* ButtonHintShowTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new ButtonHintShowAction(this, handle);
			}

			// FUNCTION: ENGINE 0x100A0690
			bool ButtonHintShowAction::Slot5(int arg, float value)
			{
				if (link.Get() == 0)
				{
					return false;
				}
				engine::GameObject* object = target.Get();
				if (object == 0)
				{
					return false;
				}
				AddButtonHintMessage addMessage(link.Get()->button, link.Get()->pressType, link.Get()->displayMessage, link.Get()->scenarioMessage, link.Get()->priority, link.Get()->persistent, false, false, false, gNoButtonHint);
				object->SendMessage(&addMessage);
				EnableButtonHintsMessage enableMessage(true);
				object->SendMessage(&enableMessage);
				return true;
			}

			// FUNCTION: ENGINE 0x100A0790
			void ButtonHintShowAction::Slot6()
			{
				ButtonHintShowTrack* track = link.Get();
				if (track == 0)
				{
					return;
				}
				engine::GameObject* object = target.Get();
				if (object == 0)
				{
					return;
				}
				if (track->persistent)
				{
					RemoveButtonHintMessage removeMessage(track->scenarioMessage);
					object->SendMessage(&removeMessage);
				}
				EnableButtonHintsMessage enableMessage(false);
				object->SendMessage(&enableMessage);
			}

			// ---- actions end
			// FUNCTION: ENGINE 0x100A03A0
			bool ButtonHintShowingCondition::Evaluate(int a, int b, int c, int d)
			{
				engine::GameObject* object = engine::GetObjectHandle(AsOwner(c)).Get();
				if (object == 0)
				{
					return false;
				}
				IsButtonHintShowingMessasge message;
				object->SendMessage(&message);
				if (message.showing)
				{
					return message.name == buttonHint;
				}
				return false;
			}

			// FUNCTION: ENGINE 0x100A08F0
			bool EnableButtonHintsAction::Slot5(int arg, float value)
			{
				if (link.object == 0)
				{
					return false;
				}
				engine::GameObject* object = target.Get();
				if (object == 0)
				{
					return false;
				}
				EnableButtonHintsMessage message(true);
				object->SendMessage(&message);
				return true;
			}

			// FUNCTION: ENGINE 0x100A0980
			void EnableButtonHintsAction::Slot6()
			{
				if (link.object != 0)
				{
					engine::GameObject* object = target.Get();
					if (object != 0)
					{
						EnableButtonHintsMessage message(false);
						object->SendMessage(&message);
					}
				}
			}

			template class fight::PropertyName<ButtonHintShowingCondition>;
			template class fight::ConditionFactoryTemplate<ButtonHintShowingCondition>;
			template class fight::ConditionFactoryCasterTemplate<ButtonHintShowingCondition>;
			template class fight::PropertyFloatConstRange<EnableButtonHintsTrack>;
			template class fight::TrackFactoryTemplate<EnableButtonHintsTrack>;
			template class fight::TrackFactoryCasterTemplate<EnableButtonHintsTrack>;
			template class fight::PropertyFloatConstRange<ButtonHintShowTrack>;
			template class fight::PropertyEnum<ButtonHintShowTrack>;
			template class fight::PropertyEnumConstList<ButtonHintShowTrack>;
			template class fight::PropertyString<ButtonHintShowTrack>;
			template class fight::PropertyName<ButtonHintShowTrack>;
			template class fight::PropertyIntConstRange<ButtonHintShowTrack>;
			template class fight::PropertyBool<ButtonHintShowTrack>;
			template class fight::TrackFactoryTemplate<ButtonHintShowTrack>;
			template class fight::TrackFactoryCasterTemplate<ButtonHintShowTrack>;
		}
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::EnumEntry gButtonHintShowTrackPressTypeTable[3] =
				{
					{ fight::Name("TAP", 0) },
					{ fight::Name("HOLD", 0) },
					{ fight::Name("MASH", 0) }
				};
		}
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			extern const core::Name<core::CaseSensitiveKey> gNoButtonHint("INVALID_HINT", 0);
		}
	}
}

// The dynamic initialisers and atexit stubs of the unit's names:
// FUNCTION: ENGINE 0x10D4D840
// FUNCTION: ENGINE 0x10D81320
// FUNCTION: ENGINE 0x10D4C7B0
// FUNCTION: ENGINE 0x10D80FE0


// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10146CC0
// FUNCTION: ENGINE 0x10146DA0
// FUNCTION: ENGINE 0x10146DB0
// FUNCTION: ENGINE 0x10146DE0
// FUNCTION: ENGINE 0x10146DF0
// FUNCTION: ENGINE 0x10146E20
// FUNCTION: ENGINE 0x10146E30
// FUNCTION: ENGINE 0x10146E60
// FUNCTION: ENGINE 0x10146E90
// FUNCTION: ENGINE 0x10146EC0
// FUNCTION: ENGINE 0x10146EF0
// FUNCTION: ENGINE 0x10146F20
// FUNCTION: ENGINE 0x10146F30
// FUNCTION: ENGINE 0x10146F60
// FUNCTION: ENGINE 0x10146F90
// FUNCTION: ENGINE 0x10146FA0
// FUNCTION: ENGINE 0x10146FE0
// FUNCTION: ENGINE 0x10147000
// FUNCTION: ENGINE 0x10147020
// FUNCTION: ENGINE 0x10147040
// FUNCTION: ENGINE 0x10147050
// FUNCTION: ENGINE 0x10147090
// FUNCTION: ENGINE 0x101470A0
// FUNCTION: ENGINE 0x101470D0
// FUNCTION: ENGINE 0x101470F0
// FUNCTION: ENGINE 0x10147100
// FUNCTION: ENGINE 0x10147130
// FUNCTION: ENGINE 0x10147150
// FUNCTION: ENGINE 0x10147160
// FUNCTION: ENGINE 0x10147190
// FUNCTION: ENGINE 0x101471B0
// FUNCTION: ENGINE 0x101471C0
// FUNCTION: ENGINE 0x101471F0
// FUNCTION: ENGINE 0x10147210
// FUNCTION: ENGINE 0x10147420
// FUNCTION: ENGINE 0x10147450
// FUNCTION: ENGINE 0x10147470
// FUNCTION: ENGINE 0x101474A0
// FUNCTION: ENGINE 0x101474C0
// FUNCTION: ENGINE 0x101474F0
// FUNCTION: ENGINE 0x10147820
// FUNCTION: ENGINE 0x10147870
// FUNCTION: ENGINE 0x101478A0
// FUNCTION: ENGINE 0x101478C0
// FUNCTION: ENGINE 0x101478F0
// FUNCTION: ENGINE 0x10147910
// FUNCTION: ENGINE 0x10147960
// FUNCTION: ENGINE 0x100A0000
// FUNCTION: ENGINE 0x100A0030
// FUNCTION: ENGINE 0x100A0070
// FUNCTION: ENGINE 0x100A0080
// FUNCTION: ENGINE 0x100A00A0
// FUNCTION: ENGINE 0x100A0130
// FUNCTION: ENGINE 0x100A0190
// FUNCTION: ENGINE 0x100A0370
// FUNCTION: ENGINE 0x100A0660
// FUNCTION: ENGINE 0x100A08C0
// FUNCTION: ENGINE 0x1009FF00
// FUNCTION: ENGINE 0x1009FF60
// FUNCTION: ENGINE 0x1009FF90
// FUNCTION: ENGINE 0x1009FFF0
// FUNCTION: ENGINE 0x100A00C0
// FUNCTION: ENGINE 0x100A0310
// FUNCTION: ENGINE 0x100A0340
// FUNCTION: ENGINE 0x1009FF40

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x1009FE90
// FUNCTION: ENGINE 0x1009FED0
