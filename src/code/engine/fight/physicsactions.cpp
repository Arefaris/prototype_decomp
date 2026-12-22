// The actions of the physics and collision tracks and the decal and effect timer tracks (unit 0x108AAFB0 - 0x108AD070, no assert path; file name guessed). The tracks are in physicstracks.cpp and effecttimertracks.cpp.
#include "code/engine/fight/physicsactions.h"
#include "code/engine/physics/physicsmessages.h"
#include "code/ravenphysics/collision/collisionobject.h"
#include "code/ravenphysics/physicsobject.h"

namespace proto
{
	extern content::ObjectName gDrawableAttributeName;
}

namespace engine
{
	extern content::ObjectName gPhysicsObjectAttributeName;

	// RTTI: engine::PhysicsSetCollisionObjectEnabledMessage: switches one collision object of a physics object (names
	// guessed)
	struct PhysicsSetCollisionObjectEnabledMessage : public IntrusiveMessage
	{
		PhysicsSetCollisionObjectEnabledMessage(int newIndex, bool newEnabled);
		virtual ~PhysicsSetCollisionObjectEnabledMessage()
		{
		}

		int unknownC;
		core::Name<core::CaseSensitiveKey> name;  // +0x10
		int index;  // +0x18
		bool enabled;  // +0x1C
	};

	// FUNCTION: ENGINE 0x108ABB90
	PhysicsEnableAction::PhysicsEnableAction(PhysicsEnableTrack* newTrack, GameObjectHandle newTarget)
		: fight::Action(0x600), link(newTrack), target(newTarget), unknown2c(false)
	{
	}

	// FUNCTION: ENGINE 0x108AB560
	PhysicsEnableAction::~PhysicsEnableAction()
	{
	}

	// FUNCTION: ENGINE 0x108AC540
	fight::Action* PhysicsEnableTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new PhysicsEnableAction(this, handle);
	}

	// FUNCTION: ENGINE 0x108AC3A0
	PhysicsDisallowSleepingAction::PhysicsDisallowSleepingAction(PhysicsDisallowSleepingTrack* newTrack, GameObjectHandle newTarget)
		: fight::Action(0x600), link(newTrack), target(newTarget)
	{
	}

	// FUNCTION: ENGINE 0x108AB910
	PhysicsDisallowSleepingAction::~PhysicsDisallowSleepingAction()
	{
	}

	// FUNCTION: ENGINE 0x108AC6E0
	fight::Action* PhysicsDisallowSleepingTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new PhysicsDisallowSleepingAction(this, handle);
	}

	// FUNCTION: ENGINE 0x108AC200
	PhysicsSetKeyframedAction::PhysicsSetKeyframedAction(PhysicsSetKeyframedTrack* newTrack, GameObjectHandle newTarget)
		: fight::Action(0x200), link(newTrack), target(newTarget)
	{
	}

	// FUNCTION: ENGINE 0x108AB800
	PhysicsSetKeyframedAction::~PhysicsSetKeyframedAction()
	{
	}

	// FUNCTION: ENGINE 0x108AC6A0
	fight::Action* PhysicsSetKeyframedTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new PhysicsSetKeyframedAction(this, handle);
	}

	// FUNCTION: ENGINE 0x108AC780
	bool DeleteAllDecalsAction::Slot5(int arg, float value)
	{
		render::GetEffectManager()->ReleaseAttached();
		return false;
	}

	// FUNCTION: ENGINE 0x108AC870
	DeleteAllDecalsAction::DeleteAllDecalsAction(DeleteAllDecalsTrack* newTrack, core::IRefCount* owner)
		: fight::Action(0xE00), link(newTrack)
	{
	}

	// FUNCTION: ENGINE 0x108AC800
	DeleteAllDecalsAction::~DeleteAllDecalsAction()
	{
	}

	// FUNCTION: ENGINE 0x108AC8E0
	fight::Action* DeleteAllDecalsTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		return new DeleteAllDecalsAction(this, owner);
	}

	// FUNCTION: ENGINE 0x108ACB70
	bool SetEffectTimerAction::Slot5(int arg, float value)
	{
		render::EffectManager* manager = render::GetEffectManager();
		manager->SetTimer(link.object->name, link.object->time);
		return false;
	}

	// FUNCTION: ENGINE 0x108ACB00
	SetEffectTimerAction::SetEffectTimerAction(SetEffectTimerTrack* newTrack, core::IRefCount* owner)
		: fight::Action(0xE00), link(newTrack)
	{
	}

	// FUNCTION: ENGINE 0x108ACA80
	SetEffectTimerAction::~SetEffectTimerAction()
	{
	}

	// FUNCTION: ENGINE 0x108ACBA0
	fight::Action* SetEffectTimerTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		return new SetEffectTimerAction(this, owner);
	}

	namespace animation
	{
		// FUNCTION: ENGINE 0x108ACD50
		ShaderAnimationAction::ShaderAnimationAction(ShaderAnimationTrack* newTrack, GameObjectHandle newTarget)
			: fight::Action(0xE00), link(newTrack), target(newTarget)
		{
		}

		// FUNCTION: ENGINE 0x108ACCC0
		ShaderAnimationAction::~ShaderAnimationAction()
		{
		}

		// FUNCTION: ENGINE 0x108AD070
		fight::Action* ShaderAnimationTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
		{
			GameObjectHandle handle = GetObjectHandle(owner);
			return new ShaderAnimationAction(this, handle);
		}

		// FUNCTION: ENGINE 0x108ACD30
		int ShaderAnimationAction::Unknown108ACD30()
		{
			return *(int*)((char*)this + 0x0);
		}

		// FUNCTION: ENGINE 0x108ACD40
		int ShaderAnimationAction::Unknown108ACD40()
		{
			return *(int*)((char*)this + 0x0);
		}
	}


	// FUNCTION: ENGINE 0x108AAFB0
	CollisionEnableBaseAction::CollisionEnableBaseAction(GameObjectHandle newTarget)
		: fight::Action(0x600), target(newTarget), unknown20(0), unknown24(false)
	{
	}

	// FUNCTION: ENGINE 0x108AAFE0
	CollisionEnableBaseAction::~CollisionEnableBaseAction()
	{
	}

	// FUNCTION: ENGINE 0x108AB160
	PhysicsSetCollisionObjectEnabledMessage::PhysicsSetCollisionObjectEnabledMessage(int newIndex, bool newEnabled)
		: IntrusiveMessage(3, 0x13)
	{
		index = newIndex;
		enabled = newEnabled;
	}

	// FUNCTION: ENGINE 0x108AB590
	static ravenphysics::PhysicsObject* GetPhysicsObject(GameObject* object)
	{
		BaseAttribute* attribute = object->FindAttribute(gPhysicsObjectAttributeName);
		ravenphysics::ObjectHandle* value = attribute != 0 ? (ravenphysics::ObjectHandle*)((char*)attribute + 4) : 0;
		if (value == 0)
		{
			return 0;
		}
		ravenphysics::ObjectHandle handle = *value;
		if (!handle.IsValid())
		{
			return 0;
		}
		return handle.GetObject();
	}

	// FUNCTION: ENGINE 0x108AB5E0
	bool CollisionEnableBaseAction::Slot5(int arg, float value)
	{
		GameObject* object = target.Get();
		if (object == 0)
		{
			return false;
		}
		ravenphysics::PhysicsObject* body = GetPhysicsObject(object);
		if (body == 0)
		{
			return false;
		}
		unknown20 = FindObject(body);
		if (unknown20 < 0)
		{
			return false;
		}
		unknown24 = (body->objects[unknown20]->state >> 31) != 0;
		switch (GetActionOnBegin())
		{
		case 1:
		{
			PhysicsSetCollisionObjectEnabledMessage message(unknown20, true);
			object->SendMessage(&message);
			break;
		}
		case 2:
		{
			PhysicsSetCollisionObjectEnabledMessage message(unknown20, false);
			object->SendMessage(&message);
			break;
		}
		}
		return true;
	}

	// FUNCTION: ENGINE 0x108AB6C0
	void CollisionEnableBaseAction::Slot6()
	{
		if (unknown20 >= 0)
		{
			GameObject* object = target.Get();
			if (object != 0)
			{
				switch (GetActionOnEnd())
				{
				case 3:
				{
					PhysicsSetCollisionObjectEnabledMessage message(unknown20, false);
					object->SendMessage(&message);
					break;
				}
				case 2:
				{
					PhysicsSetCollisionObjectEnabledMessage message(unknown20, true);
					object->SendMessage(&message);
					break;
				}
				case 1:
				{
					PhysicsSetCollisionObjectEnabledMessage message(unknown20, unknown24);
					object->SendMessage(&message);
					break;
				}
				}
			}
		}
	}

	// FUNCTION: ENGINE 0x108AC140
	void CollisionEnableFromRootJointAction::Slot6()
	{
		if (link.object != 0)
		{
			GameObject* object = target.Get();
			if (object != 0)
			{
				ravenphysics::PhysicsObject* body = GetPhysicsObject(object);
				if (body != 0 && body->id == unknown2c)
				{
					int action = link.object->actionOnEnd;
					CollisionSwitch* end = switches.end;
					for (CollisionSwitch* entry = switches.begin; entry != end; entry++)
					{
						switch (action)
						{
						case 3:
						{
							PhysicsSetCollisionObjectEnabledMessage message(entry->index, false);
							object->SendMessage(&message);
							break;
						}
						case 2:
						{
							PhysicsSetCollisionObjectEnabledMessage message(entry->index, true);
							object->SendMessage(&message);
							break;
						}
						case 1:
						{
							PhysicsSetCollisionObjectEnabledMessage message(entry->index, entry->enabled);
							object->SendMessage(&message);
							break;
						}
						}
					}
				}
			}
		}
	}

	// FUNCTION: ENGINE 0x108ABD70
	CollisionEnableByNameAction::CollisionEnableByNameAction(CollisionEnableByNameTrack* newTrack, GameObjectHandle newTarget)
		: CollisionEnableBaseAction(newTarget), link(newTrack)
	{
	}

	// FUNCTION: ENGINE 0x108AB770
	CollisionEnableByNameAction::~CollisionEnableByNameAction()
	{
	}

	// FUNCTION: ENGINE 0x108ABE50
	int CollisionEnableByNameAction::GetActionOnBegin()
	{
		if (link.object != 0)
		{
			return link.object->actionOnBegin;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x108ABE60
	int CollisionEnableByNameAction::GetActionOnEnd()
	{
		if (link.object != 0)
		{
			return link.object->actionOnEnd;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x108ABE70
	CollisionEnableOnJointAction::CollisionEnableOnJointAction(CollisionEnableOnJointTrack* newTrack, GameObjectHandle newTarget)
		: CollisionEnableBaseAction(newTarget), link(newTrack)
	{
	}

	// FUNCTION: ENGINE 0x108AB7B0
	CollisionEnableOnJointAction::~CollisionEnableOnJointAction()
	{
	}

	// FUNCTION: ENGINE 0x108ABF80
	int CollisionEnableOnJointAction::GetActionOnBegin()
	{
		if (link.object != 0)
		{
			return link.object->actionOnBegin;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x108ABF90
	int CollisionEnableOnJointAction::GetActionOnEnd()
	{
		if (link.object != 0)
		{
			return link.object->actionOnEnd;
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x108ABC00
	bool PhysicsEnableAction::Slot5(int arg, float value)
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
		PhysicsGetEnabledMessage query;
		object->PostMessage(&query);
		unknown2c = query.enabled;
		switch (link.object->actionOnBegin)
		{
		case 1:
		{
			PhysicsSetEnabledMessage message(true);
			object->SendMessage(&message);
			break;
		}
		case 2:
		{
			PhysicsSetEnabledMessage message(false);
			object->SendMessage(&message);
			break;
		}
		}
		return true;
	}

	// FUNCTION: ENGINE 0x108ABCE0
	void PhysicsEnableAction::Slot6()
	{
		if (link.object == 0)
		{
			return;
		}
		GameObject* object = target.Get();
		if (object == 0)
		{
			return;
		}
		switch (link.object->actionOnEnd)
		{
		case 1:
		{
			PhysicsSetEnabledMessage message(unknown2c);
			object->SendMessage(&message);
			break;
		}
		case 2:
		{
			PhysicsSetEnabledMessage message(true);
			object->SendMessage(&message);
			break;
		}
		case 3:
		{
			PhysicsSetEnabledMessage message(false);
			object->SendMessage(&message);
			break;
		}
		}
	}

	// FUNCTION: ENGINE 0x108AC290
	// EQUIVALENT: the engine saves esi after the first test (the early exit has no pop), ours before it (shrink-wrap); every
	// other instruction is the engine's
	bool PhysicsSetKeyframedAction::Slot5(int arg, float value)
	{
		if (link.object != 0)
		{
			GameObject* object = target.Get();
			if (object != 0)
			{
				if (link.object->keyframed)
				{
					SetPhysicsObjectKeyframedMessage keyframed(true);
					object->SendMessage(&keyframed);
					SetKeyframedPhysicsUpdateEnabledMessage updates(true);
					object->SendMessage(&updates);
					return false;
				}
				else
				{
					SetPhysicsObjectKeyframedMessage keyframed(false);
					object->SendMessage(&keyframed);
					PhysicsWakeUpMessage wakeUp(false);
					object->SendMessage(&wakeUp);
				}
			}
		}
		return false;
	}

	// FUNCTION: ENGINE 0x108AC430
	bool PhysicsDisallowSleepingAction::Slot5(int arg, float value)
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
		PhysicsSetSleepingAllowedMessage message(false, link.object->keepPhysicsObjectAwake);
		object->SendMessage(&message);
		return true;
	}

	// FUNCTION: ENGINE 0x108AC4B0
	void PhysicsDisallowSleepingAction::Slot6()
	{
		if (link.object == 0)
		{
			return;
		}
		GameObject* object = target.Get();
		if (object == 0)
		{
			return;
		}
		PhysicsSetSleepingAllowedMessage message(true, link.object->keepPhysicsObjectAwake);
		object->SendMessage(&message);
	}

	// FUNCTION: ENGINE 0x108AC600
	CollisionEnableFromRootJointAction::CollisionEnableFromRootJointAction(CollisionEnableFromRootJointTrack* newTrack, GameObjectHandle newTarget)
		: fight::Action(0x600), link(newTrack), target(newTarget), unknown2c(-1)
	{
	}

	// FUNCTION: ENGINE 0x108AC660
	CollisionEnableFromRootJointAction::~CollisionEnableFromRootJointAction()
	{
	}

	// FUNCTION: ENGINE 0x108AAFF0
	PhysicsKeyframedEnableAction::PhysicsKeyframedEnableAction(GameObjectHandle newTarget)
		: fight::Action(0x600), target(newTarget)
	{
	}

	// FUNCTION: ENGINE 0x108AB830
	bool PhysicsKeyframedEnableAction::Slot5(int arg, float value)
	{
		GameObject* object = target.Get();
		if (object == 0)
		{
			return false;
		}
		SetPhysicsObjectKeyframedMessage message(true);
		object->SendMessage(&message);
		return true;
	}

	// FUNCTION: ENGINE 0x108AB8A0
	void PhysicsKeyframedEnableAction::Slot6()
	{
		GameObject* object = target.Get();
		if (object != 0)
		{
			SetPhysicsObjectKeyframedMessage message(false);
			object->SendMessage(&message);
		}
	}

	// FUNCTION: ENGINE 0x108AB010
	PhysicsKeyframedEnableAction::~PhysicsKeyframedEnableAction()
	{
	}

	// FUNCTION: ENGINE 0x108AC5C0
	fight::Action* CollisionEnableOnJointTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new CollisionEnableOnJointAction(this, handle);
	}

	// FUNCTION: ENGINE 0x108AC580
	fight::Action* CollisionEnableByNameTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new CollisionEnableByNameAction(this, handle);
	}

	// FUNCTION: ENGINE 0x108AC720
	fight::Action* CollisionEnableFromRootJointTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new CollisionEnableFromRootJointAction(this, handle);
	}

	// FUNCTION: ENGINE 0x108AB1F0
	fight::Action* PhysicsKeyframedEnableTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		GameObjectHandle handle = GetObjectHandle(owner);
		return new PhysicsKeyframedEnableAction(handle);
	}

	// FUNCTION: ENGINE 0x108AB0A0
	void Unknown108AB0A0()
	{
	}

	// FUNCTION: ENGINE 0x108AB130
	void Unknown108AB130()
	{
	}

	// FUNCTION: ENGINE 0x108AB520
	void Unknown108AB520()
	{
	}

	// FUNCTION: ENGINE 0x108ACAF0
	int SetEffectTimerAction::Unknown108ACAF0()
	{
		return *(int*)((char*)this + 0x0);
	}
}

// Kept copies (template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x108AAE70
// FUNCTION: ENGINE 0x108AAEA0
// FUNCTION: ENGINE 0x108AC520
// FUNCTION: ENGINE 0x108AB140
// FUNCTION: ENGINE 0x108AB1B0
// FUNCTION: ENGINE 0x108AB1D0
// FUNCTION: ENGINE 0x108AB230
// FUNCTION: ENGINE 0x108ABBE0
// FUNCTION: ENGINE 0x108ABDC0
// FUNCTION: ENGINE 0x108ABEC0
// FUNCTION: ENGINE 0x108AC270
// FUNCTION: ENGINE 0x108AC410
// FUNCTION: ENGINE 0x108AC760
// FUNCTION: ENGINE 0x108AC8C0
// FUNCTION: ENGINE 0x108ACB50
// FUNCTION: ENGINE 0x108ACDC0
