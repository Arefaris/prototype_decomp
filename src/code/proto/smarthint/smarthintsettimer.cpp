#include "code/proto/smarthint/smarthintsettimer.h"

namespace proto
{
	fight::EnumEntry gSmartHintTimerTable[24] =
		{
			{ fight::Name("Sprint", 0) },
			{ fight::Name("WallRun", 0) },
			{ fight::Name("Target", 0) },
			{ fight::Name("Special", 0) },
			{ fight::Name("Attack", 0) },
			{ fight::Name("ThrowObject", 0) },
			{ fight::Name("CameraStick", 0) },
			{ fight::Name("CameraReset", 0) },
			{ fight::Name("Combo", 0) },
			{ fight::Name("AttackCharged", 0) },
			{ fight::Name("JumpCharged", 0) },
			{ fight::Name("JumpChargedSprinting", 0) },
			{ fight::Name("JumpMulti", 0) },
			{ fight::Name("CameraResetInTank", 0) },
			{ fight::Name("Consume", 0) },
			{ fight::Name("EPRemind", 0) },
			{ fight::Name("PowerUnused", 0) },
			{ fight::Name("ThermalVisionUnused", 0) },
			{ fight::Name("AirDash", 0) },
			{ fight::Name("WOINeglected", 0) },
			{ fight::Name("GlideRemind", 0) },
			{ fight::Name("StartMission", 0) },
			{ fight::Name("WeaponGrab", 0) },
			{ fight::Name("Devastator", 0) }
		};
	extern const int gSmartHintTimerCount;

	fight::Property** gSmartHintSetTimerTrackProperties;  // 0x11275B90

	// FUNCTION: ENGINE 0x1059EB90
	bool SmartHintSetTimerTrack::SetTimer(int newTimer)
	{
		timer = newTimer;
		return true;
	}

	// FUNCTION: ENGINE 0x1059EBA0
	bool SmartHintSetTimerTrack::SetValue(float newValue)
	{
		value = newValue;
		return true;
	}

	// FUNCTION: ENGINE 0x1059EBC0
	fight::Property* SmartHintSetTimerTrack::GetProperty(int index)
	{
		return gSmartHintSetTimerTrackProperties[index];
	}

	// FUNCTION: ENGINE 0x1059EBE0
	void SmartHintSetTimerTrack::ClearProperties()
	{
		fight::FreePropertyList(&gSmartHintSetTimerTrackProperties);
	}

	// FUNCTION: ENGINE 0x1059EBF0
	SmartHintSetTimerTrack::SmartHintSetTimerTrack() : value(0.0f), timer(0)
	{
	}

	// FUNCTION: ENGINE 0x1059EC20
	float SmartHintSetTimerTrack::GetTimeBegin() const
	{
		return 0.0f;
	}

	// FUNCTION: ENGINE 0x1059EC30
	float SmartHintSetTimerTrack::Slot10() const
	{
		return 0.0f;
	}

	// FUNCTION: ENGINE 0x1059EC40
	SmartHintSetTimerTrack::~SmartHintSetTimerTrack()
	{
	}

	// FUNCTION: ENGINE 0x1059EB40
	fight::Action* SmartHintSetTimerTrack::CreateAction(fight::Track* listener, core::IRefCount* effect,
		core::IRefCount* owner)
	{
		engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
		return new SmartHintSetTimerAction(this, handle);
	}

	// FUNCTION: ENGINE 0x1059EE10
	// EQUIVALENT: shrink-wrap (the engine saves esi and edi in the entry block, before the guard's branch; ours sinks the
	// pushes behind it)
	void SmartHintSetTimerTrack::RegisterProperties()
	{
		if (gSmartHintSetTimerTrackProperties == 0)
		{
			fight::Property* properties[256] = { 0 };
			fight::Property* property = 0;
			property = new fight::PropertyEnumConstList<SmartHintSetTimerTrack>("timer", gSmartHintTimerTable,
				gSmartHintTimerCount, &SmartHintSetTimerTrack::SetTimer);
			properties[0] = property;
			property = new fight::PropertyFloatConstRange<SmartHintSetTimerTrack>("value",
				&SmartHintSetTimerTrack::SetValue);
			properties[1] = property;
			fight::RegisterPropertyList(properties, &gSmartHintSetTimerTrackProperties);
		}
	}

	// FUNCTION: ENGINE 0x1059EDE0
	fight::TrackFactory* CreateSmartHintSetTimerTrackFactory(const char* name)
	{
		fight::TrackFactoryCasterTemplate<SmartHintSetTimerTrack> caster;
		return fight::FindTrackFactory(name, &caster);
	}

	// FUNCTION: ENGINE 0x1059EF00
	void RegisterSmartHintSetTimerTrackFactory(fight::TrackRegistry* registry, const char* name)
	{
		fight::TrackFactoryCasterTemplate<SmartHintSetTimerTrack> caster;
		registry->AddFactory(fight::FindTrackFactory(name, &caster));
	}

	template class fight::PropertyEnumConstList<SmartHintSetTimerTrack>;
	template class fight::PropertyFloatConstRange<SmartHintSetTimerTrack>;
	template class fight::TrackFactoryTemplate<SmartHintSetTimerTrack>;
	template class fight::TrackFactoryCasterTemplate<SmartHintSetTimerTrack>;

	// FUNCTION: ENGINE 0x1059EA40
	SmartHintSetTimerAction::SmartHintSetTimerAction(SmartHintSetTimerTrack* newTrack,
		engine::GameObjectHandle newTarget) : fight::Action(0x200), target(newTarget), link(newTrack)
	{
	}

	// FUNCTION: ENGINE 0x1059E9A0
	SmartHintSetTimerAction::~SmartHintSetTimerAction()
	{
	}

	// FUNCTION: ENGINE 0x1059EAE0
	bool SmartHintSetTimerAction::Slot5(int arg, float time)
	{
		if (link.object != 0 && target.IsValid())
		{
			gSmartHintManager->SetTimer(link.object->timer, link.object->value);
		}
		return false;
	}

	// FUNCTION: ENGINE 0x1059EA20
	int SmartHintSetTimerAction::Unknown1059EA20()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x1059EA30
	int SmartHintSetTimerAction::Unknown1059EA30()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x1059EFE0
	bool Unknown1059EFE0()
	{
		return false;
	}
}

// The dynamic initialisers and atexit stubs of the unit's names:
// FUNCTION: ENGINE 0x10D65E80
// FUNCTION: ENGINE 0x10D86520

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1059E900
// FUNCTION: ENGINE 0x1059E930
// FUNCTION: ENGINE 0x1059EAB0
// FUNCTION: ENGINE 0x1059EC50
// FUNCTION: ENGINE 0x1059EC80
// FUNCTION: ENGINE 0x1059EC90
// FUNCTION: ENGINE 0x1059ECC0
// FUNCTION: ENGINE 0x1059ED00
// FUNCTION: ENGINE 0x1059ED10
// FUNCTION: ENGINE 0x1059ED40
// FUNCTION: ENGINE 0x1059ED60
// FUNCTION: ENGINE 0x1059ED70
// FUNCTION: ENGINE 0x1059EDA0
// FUNCTION: ENGINE 0x1059EDD0
// FUNCTION: ENGINE 0x1059EF30
// FUNCTION: ENGINE 0x1059EF60
// FUNCTION: ENGINE 0x1059EF80
