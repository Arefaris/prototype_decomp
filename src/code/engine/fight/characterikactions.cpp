// The actions of the character inverse kinematics and jump tracks (the code sits in 0x10930870 - 0x10931980, no assert
// path; file name guessed). The tracks are in characterik.cpp.
#include "code/engine/fight/characterikactions.h"
#include "code/engine/fight/driverrefs.h"
#include "code/engine/physics/supportinglimbmessages.h"
#include "code/choreo/rootdriver.h"
#include "code/content/loadinventory.h"
#include "code/core/utility.h"
#include "code/engine/physics/physicsmessages.h"
#include <math.h>
#include "code/engine/fight/supportingsurface.h"

namespace choreo
{
	// 0x10D94FF8: -1.0f
	extern const float gMinusOne;
}

namespace engine
{
	extern content::ObjectName gPuppetAttributeName;
	choreo::Puppet* GetPuppet(GameObject* object);

	// FUNCTION: ENGINE 0x10930E60
	CharacterIKAction::CharacterIKAction(CharacterIKTrack* newTrack, GameObjectHandle newTarget)
		: fight::Action(0xE00), link(newTrack), target(newTarget), driver(0), disabledLimbIK(false)
	{
	}

	// FUNCTION: ENGINE 0x10930CC0
	CharacterIKAction::~CharacterIKAction()
	{
		ReleaseDriverRef(driver);
	}

	// FUNCTION: ENGINE 0x10930970
	bool CharacterIKAction::Slot7(int arg, float value)
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10930CF0
	void CharacterIKAction::SetLimbIKEnabled(bool enabled)
	{
		SetLimbIKEnabledMessage message(enabled);
		target.Get()->SendMessage(&message);
	}

	// FUNCTION: ENGINE 0x10931150
	void CharacterIKAction::Slot6()
	{
		GameObject* object = target.Get();
		if (object != 0)
		{
			if (disabledLimbIK)
			{
				SetLimbIKEnabled(false);
			}
			Attribute<choreo::Puppet*>* attribute = (Attribute<choreo::Puppet*>*)object->FindAttribute(gPuppetAttributeName);
			if (attribute != 0)
			{
				choreo::Puppet** value = &attribute->value;
				if (value != 0 && *value != 0 && driver != 0)
				{
					(*value)->SetEndlessLifetime(driver, false, -1.0f);
				}
			}
		}
	}

	// FUNCTION: ENGINE 0x109313B0
	fight::Action* CharacterIKTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new CharacterIKAction(this, handle);
	}

	// FUNCTION: ENGINE 0x109311D0
	CharacterEnableLimbIKAction::CharacterEnableLimbIKAction(CharacterEnableLimbIKTrack* newTrack, GameObjectHandle newTarget)
		: fight::Action(0xE00), link(newTrack), target(newTarget), previousEnabled(false)
	{
	}

	// FUNCTION: ENGINE 0x10930D70
	CharacterEnableLimbIKAction::~CharacterEnableLimbIKAction()
	{
	}

	// FUNCTION: ENGINE 0x10930980
	bool CharacterEnableLimbIKAction::Slot7(int arg, float value)
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10931240
	bool CharacterEnableLimbIKAction::Slot5(int arg, float value)
	{
		if (link.object == 0)
		{
			return false;
		}
		GameObject* object = target.Get();
		if (object == 0)
		{
			return false;
		}
		GetLimbIKEnabledMessage query;
		object->PostMessage(&query);
		previousEnabled = query.enabled;
		switch (link.object->actionOnBegin)
		{
		case 1:
		{
			SetLimbIKEnabledMessage message(true);
			object->SendMessage(&message);
			break;
		}
		case 2:
		{
			SetLimbIKEnabledMessage message(false);
			object->SendMessage(&message);
			break;
		}
		}
		return true;
	}

	// FUNCTION: ENGINE 0x10931320
	void CharacterEnableLimbIKAction::Slot6()
	{
		CharacterEnableLimbIKTrack* track = link.object;
		if (track != 0)
		{
			GameObject* object = target.Get();
			if (object != 0)
			{
				switch (track->actionOnEnd)
				{
				case 0:
				{
					SetLimbIKEnabledMessage message(previousEnabled);
					object->SendMessage(&message);
					break;
				}
				case 1:
				{
					SetLimbIKEnabledMessage message(true);
					object->SendMessage(&message);
					break;
				}
				case 2:
				{
					SetLimbIKEnabledMessage message(false);
					object->SendMessage(&message);
					break;
				}
				}
			}
		}
	}

	// FUNCTION: ENGINE 0x109313F0
	fight::Action* CharacterEnableLimbIKTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new CharacterEnableLimbIKAction(this, handle);
	}

	// FUNCTION: ENGINE 0x10931640
	CharacterJumpAction::CharacterJumpAction(CharacterJumpTrack* newTrack, GameObjectHandle newTarget)
		: fight::Action(0xE00), link(newTrack), target(newTarget), driver(0), velocity(0.0f, 0.0f, 0.0f), landed(false)
	{
	}

	// FUNCTION: ENGINE 0x10931550
	CharacterJumpAction::~CharacterJumpAction()
	{
		ReleaseDriverRef(driver);
	}

	// FUNCTION: ENGINE 0x10931580
	void CharacterJumpAction::Slot6()
	{
		GameObject* object = target.Get();
		if (object != 0)
		{
			choreo::Puppet* puppet = GetPuppet(object);
			if (puppet != 0 && driver != 0)
			{
				puppet->SetEndlessLifetime(driver, false, -1.0f);
				ReleaseDriverRef(driver);
			}
		}
	}

	// FUNCTION: ENGINE 0x109316D0
	bool CharacterJumpAction::Slot5(int arg, float value)
	{
		if (link.object == 0)
		{
			return false;
		}
		if (target.Get() == 0)
		{
			return false;
		}
		GameObject* object = target.Get();
		choreo::Puppet* puppet = GetPuppet(object);
		if (content::gRootInventory == 0)
		{
			return false;
		}
		PhysicsGetLinearVelocityMessage query(0);
		object->PostMessage(&query);
		AssignDriverRef(driver, new choreo::RootDriver);
		driver->SetMask(3);
		float lifetime = link.object->Slot10();
		puppet->SetDriver(driver, lifetime, link.object->priority, 1.0f, link.object->blendInTime,
			link.object->blendOutTime, choreo::gMinusOne);
		landed = false;
		velocity.Set(query.velocity.x, query.velocity.y, query.velocity.z);
		velocity.y = sqrtf(2.0f * (link.object->jumpHeight * link.object->gravity));
		StickToSupportingSurfaceMessage stick(false);
		object->SendMessage(&stick);
		return true;
	}

	// FUNCTION: ENGINE 0x10931880
	bool CharacterJumpAction::Slot7(int arg, float value)
	{
		if (link.object == 0)
		{
			return false;
		}
		GameObject* object = target.Get();
		driver->mDelta.SetVelocity(velocity, object->transform->value);
		CharacterQueryCollisionStateMessage message;
		object->SendMessage(&message);
		const SupportingLimb::Support* support = message.support;
		if (support == 0)
		{
			return false;
		}
		if (!landed)
		{
			velocity.y -= link.object->gravity * value;
			velocity.y = core::Max(-50.0f, velocity.y);
		}
		else
		{
			velocity.y = 0.0f;
		}
		if (support->supported && velocity.y < 0.0f)
		{
			landed = true;
			velocity.y = 0.0f;
		}
		return !landed;
	}

	// FUNCTION: ENGINE 0x10931980
	fight::Action* CharacterJumpTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new CharacterJumpAction(this, handle);
	}

	// FUNCTION: ENGINE 0x10931620
	int CharacterJumpAction::Unknown10931620()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x10931630
	int CharacterJumpAction::Unknown10931630()
	{
		return *(int*)((char*)this + 0x0);
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x109309B0
// FUNCTION: ENGINE 0x10930A00
// FUNCTION: ENGINE 0x10930A20
// FUNCTION: ENGINE 0x10930EC0
// FUNCTION: ENGINE 0x10931220
// FUNCTION: ENGINE 0x10931490
// FUNCTION: ENGINE 0x109316B0
// FUNCTION: ENGINE 0x10930870
// FUNCTION: ENGINE 0x109308A0
// FUNCTION: ENGINE 0x109308B0
// FUNCTION: ENGINE 0x109308D0
// FUNCTION: ENGINE 0x10930CB0
// FUNCTION: ENGINE 0x10930D60
// FUNCTION: ENGINE 0x10931540
// FUNCTION: ENGINE 0x10064A80
