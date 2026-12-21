// The actions of the expression, joint lock, puppet move and undamageable tracks (unit 0x108F4630 - 0x108F6660, no
// assert path; file name guessed). The tracks are in expressiontracks.cpp.
#include "code/engine/fight/expressionactions.h"
#include "code/engine/expressionmessages.h"
#include "code/engine/gameobject/gameobjectmessages.h"
#include "code/choreo/drivers.h"
#include "code/engine/driving/carattributes.h"
#include "code/pure3d/animation.h"
#include <math.h>

namespace engine
{
	// What the owner is seen as: an IRefCount-derived object whose kind says which handle it holds
	struct ExpressionOwner : core::IRefCount
	{
		int unknown4;
		unsigned int kind;  // +0x8
		GameObjectHandle handle;  // +0xC
	};

	// Whether a name is set
	static inline bool HasName(const content::ObjectName& name)
	{
		content::ObjectName none((const char*)0, 1);
		return name != none;
	}

	// FUNCTION: ENGINE 0x108F5CD0
	// The part lookup the drawable attribute of an object holds, or null
	proto::PartLookup* GetPartLookup(GameObject* object)
	{
		proto::PartLookup* lookup = 0;
		Attribute<proto::PartLookup*>* attribute = (Attribute<proto::PartLookup*>*)object->FindAttribute(proto::gDrawableAttributeName);
		if (attribute != 0)
		{
			proto::PartLookup** parts = &attribute->value;
			if (parts != 0)
			{
				lookup = *parts;
			}
		}
		return lookup;
	}

	namespace animation
	{
		// FUNCTION: ENGINE 0x108F48C0
		EnableMotionTrackedExpressionAction::EnableMotionTrackedExpressionAction(EnableMotionTrackedExpressionTrack* newTrack, GameObjectHandle newTarget)
			: fight::Action(0xE00), link(newTrack), target(newTarget)
		{
		}

		// FUNCTION: ENGINE 0x108F4790
		EnableMotionTrackedExpressionAction::~EnableMotionTrackedExpressionAction()
		{
		}

		// FUNCTION: ENGINE 0x108F4950
		bool EnableMotionTrackedExpressionAction::Slot5(int arg, float value)
		{
			EnableMotionTrackedExpressionTrack* track = link.object;
			if (track != 0 && target.IsValid())
			{
				GameObject* object = target.Get();
				SetExpressionBlendingEnabledMessage message(true, track->blendDuration);
				object->SendMessage(&message);
			}
			return false;
		}

		// FUNCTION: ENGINE 0x108F4B20
		fight::Action* EnableMotionTrackedExpressionTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
		{
			GameObjectHandle handle = GetObjectHandle(owner);
			return new EnableMotionTrackedExpressionAction(this, handle);
		}

		// FUNCTION: ENGINE 0x108F49F0
		DisableMotionTrackedExpressionAction::DisableMotionTrackedExpressionAction(DisableMotionTrackedExpressionTrack* newTrack, GameObjectHandle newTarget)
			: fight::Action(0xE00), link(newTrack), target(newTarget)
		{
		}

		// FUNCTION: ENGINE 0x108F47D0
		DisableMotionTrackedExpressionAction::~DisableMotionTrackedExpressionAction()
		{
		}

		// FUNCTION: ENGINE 0x108F4A80
		bool DisableMotionTrackedExpressionAction::Slot5(int arg, float value)
		{
			DisableMotionTrackedExpressionTrack* track = link.object;
			if (track != 0 && target.IsValid())
			{
				GameObject* object = target.Get();
				SetExpressionBlendingEnabledMessage message(false, track->blendDuration);
				object->SendMessage(&message);
			}
			return false;
		}

		// FUNCTION: ENGINE 0x108F4B60
		fight::Action* DisableMotionTrackedExpressionTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
		{
			GameObjectHandle handle = GetObjectHandle(owner);
			return new DisableMotionTrackedExpressionAction(this, handle);
		}

		// FUNCTION: ENGINE 0x108F4D50
		ExpressionAnimationAction::ExpressionAnimationAction(ExpressionAnimationTrack* newTrack, GameObjectHandle newTarget)
			: fight::Action(0xE00), link(newTrack), target(newTarget)
		{
		}

		// FUNCTION: ENGINE 0x108F4C90
		ExpressionAnimationAction::~ExpressionAnimationAction()
		{
		}

		// FUNCTION: ENGINE 0x108F4C00
		void ExpressionAnimationAction::Slot6()
		{
		}

		// FUNCTION: ENGINE 0x108F4CC0
		bool ExpressionAnimationAction::Slot7(int arg, float value)
		{
			if (!target.IsValid())
			{
				return false;
			}
			return true;
		}

		// FUNCTION: ENGINE 0x108F4DE0
		bool ExpressionAnimationAction::Slot5(int arg, float value)
		{
			ExpressionAnimationTrack* track = link.object;
			if (track == 0)
			{
				return false;
			}
			if (!target.IsValid())
			{
				return false;
			}
			content::LoadInventory* inventory = content::gRootInventory;
			pure3d::Animation* animation = 0;
			const content::ObjectName& name = track->animation;
			if (HasName(name))
			{
				animation = inventory->Find<pure3d::Animation>(name);
			}
			GameObject* object = target.Get();
			Attribute<render::Drawable>* attribute = (Attribute<render::Drawable>*)object->FindAttribute(proto::gDrawableHandleAttributeName);
			render::Drawable* pointer = attribute != 0 ? &attribute->value : 0;
			render::Drawable drawable = *pointer;
			if (!drawable.IsValid())
			{
				return false;
			}
			drawable.PlaySkinAnimation(animation, link.object->speed, link.object->initFrame, link.object->startFrame, link.object->endFrame,
				(pure3d::Animation::CycleMode)link.object->cyclic);
			return true;
		}

		// FUNCTION: ENGINE 0x108F4F00
		fight::Action* ExpressionAnimationTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
		{
			GameObjectHandle handle = GetObjectHandle(owner);
			return new ExpressionAnimationAction(this, handle);
		}

		// FUNCTION: ENGINE 0x108F5E20
		// EQUIVALENT: the engine stores the driver pointer after the three float members, ours before them; every other instruction is the engine's
		PuppetMoveAction::PuppetMoveAction(PuppetMoveTrack* newTrack, GameObjectHandle newTarget)
			: fight::Action(0xE00), link(newTrack), target(newTarget)
		{
			remaining.x = 0.0f;
			remaining.y = 0.0f;
			remaining.z = 0.0f;
			driver = 0;
		}

		// FUNCTION: ENGINE 0x108F5BF0
		PuppetMoveAction::~PuppetMoveAction()
		{
			ReleaseDriverCopy2((choreo::Driver**)&driver);
		}

		// FUNCTION: ENGINE 0x108F6470
		fight::Action* PuppetMoveTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
		{
			GameObjectHandle handle = GetObjectHandle(owner);
			return new PuppetMoveAction(this, handle);
		}

		// FUNCTION: ENGINE 0x108F5B00
		void ReleaseJointDriver(choreo::Driver** driver)
		{
			if (*driver != 0)
			{
				(*driver)->Release();
				*driver = 0;
			}
		}

		// FUNCTION: ENGINE 0x108F5C20
		void PuppetMoveAction::Slot6()
		{
			if (driver != 0)
			{
				driver->mDelta.Reset();
				GameObject* object = target.Get();
				if (object != 0)
				{
					choreo::Puppet* puppet = GetPuppet(object);
					if (puppet != 0)
					{
						puppet->RemoveDriver(driver, false);
						ReleaseDriverCopy2((choreo::Driver**)&driver);
					}
				}
			}
		}

		// FUNCTION: ENGINE 0x108F5EB0
		bool PuppetMoveAction::Slot5(int arg, float value)
		{
			if (link.object == 0)
			{
				return false;
			}
			GameObject* object = target.Get();
			choreo::Puppet* puppet = GetPuppet(object);
			if (puppet == 0)
			{
				return false;
			}
			float blendIn = link.object->blendInTime;
			int priority = link.object->priority;
			float blendOut = link.object->blendOutTime;
			driver = new choreo::RootDriver;
			content::ObjectName driverName("move", 1);
			driver->SetName(driverName);
			driver->AddRef();
			driver->SetMask(1);
			puppet->SetDriver(driver, -1.0f, priority, 1.0f, blendIn, blendOut, -1.0f);
			math::Vector distance = link.object->distance;
			remaining.x = distance.x;
			remaining.y = distance.y;
			remaining.z = distance.z;
			return true;
		}

		// FUNCTION: ENGINE 0x108F5FE0
		// EQUIVALENT: register allocation (the engine keeps the limited step in xmm3 and the direction in xmm0 - xmm2, ours the step in xmm0, with two more register moves); every operation, load and store is the engine's
		bool PuppetMoveAction::Slot7(int arg, float value)
		{
			if (link.object == 0)
			{
				return false;
			}
			if (arg == 0)
			{
				if (driver == 0)
				{
					return false;
				}
				float duration = link.object->Slot10();
				if (duration <= 0.0f)
				{
					return false;
				}
				math::Vector direction = link.object->distance;
				float length = direction.Normalize();
				float step = length * (value / duration);
				const math::Vector* rest = &remaining;
				float left = sqrtf(rest->x * rest->x + rest->y * rest->y + rest->z * rest->z);
				if (step > left)
				{
					step = left;
				}
				direction.x = direction.x * step;
				direction.y = direction.y * step;
				direction.z = direction.z * step;
				remaining.x = remaining.x - direction.x;
				remaining.y = remaining.y - direction.y;
				remaining.z = remaining.z - direction.z;
				if (value > 0.00001f)
				{
					float inverse = driving::gOne / value;
					math::Vector velocity(direction.x * inverse, direction.y * inverse, direction.z * inverse);
					driver->mDelta.SetVelocity(velocity);
					return true;
				}
				driver->mDelta.SetDelta(direction);
			}
			return true;
		}

		// FUNCTION: ENGINE 0x108F6150
		JointLockAction::JointLockAction(JointLockTrack* newTrack, GameObjectHandle newTarget)
			: fight::Action(0xE00), link(newTrack), target(newTarget), driver(0)
		{
		}

		// FUNCTION: ENGINE 0x108F5CA0
		JointLockAction::~JointLockAction()
		{
			ReleaseJointDriver((choreo::Driver**)&driver);
		}

		// FUNCTION: ENGINE 0x108F5D00
		void JointLockAction::Slot6()
		{
			if (driver != 0)
			{
				GameObject* object = target.Get();
				if (object != 0)
				{
					choreo::Puppet* puppet = GetPuppet(object);
					if (puppet != 0)
					{
						puppet->RemoveDriver(driver, false);
						ReleaseJointDriver((choreo::Driver**)&driver);
					}
				}
			}
		}

		// FUNCTION: ENGINE 0x108F61C0
		// EQUIVALENT: the engine loads the three angles onto the x87 stack (x, y, z) before storing them as arguments, ours loads and stores one at a time; every other instruction is the engine's
		bool JointLockAction::Slot5(int arg, float value)
		{
			if (link.object == 0)
			{
				return false;
			}
			GameObject* object = target.Get();
			choreo::Puppet* puppet = GetPuppet(object);
			if (puppet == 0)
			{
				return false;
			}
			const content::ObjectName& jointName = link.object->lockedJoint;
			{
				content::ObjectName none((const char*)0, 1);
				if (jointName == none)
				{
					return false;
				}
			}
			pure3d::Pose* pose = (pure3d::Pose*)GetPartLookup(object);
			if (pose == 0)
			{
				return false;
			}
			unsigned int joint = ((proto::PartLookup*)pose)->FindPart(jointName);
			driver = new choreo::JointLockDriver;
			{
				content::ObjectName driverName("jointLock", 1);
				driver->SetName(driverName);
			}
			driver->AddRef();
			driver->SetJoint(joint);
			{
				unsigned int modes[4] = { 3, 1, 2, 0 };
				unsigned int mode = modes[link.object->translationLock];
				driver->SetMode(mode);
			}
			math::Matrix offset;
			offset.Identity();
			offset.RotationEulerXYZ(link.object->offsetOrientation.x, link.object->offsetOrientation.y, link.object->offsetOrientation.z);
			{
				math::Vector translation = link.object->offsetTranslation;
				offset.SetTranslation(translation);
			}
			pure3d::Skeleton* skeleton = pose->mSkeleton;
			math::Matrix world;
			world.Multiply(skeleton->mData.mJoints[joint], offset);
			world.Multiply(world, skeleton->mData.mInverseJoints[joint]);
			driver->mTransform.SetMatrix(world);
			driver->mUnknownC8 = link.object->autoUpdate;
			driver->GrabMatrix(pose);
			puppet->SetDriver(driver, -1.0f, link.object->priority, 1.0f, link.object->blendInTime, link.object->blendOutTime, -1.0f);
			return true;
		}

		// FUNCTION: ENGINE 0x108F6400
		bool JointLockAction::Slot7(int arg, float value)
		{
			if (link.object == 0)
			{
				return false;
			}
			if (arg == 0)
			{
				if (driver == 0)
				{
					return false;
				}
				GameObject* object = target.Get();
				if (object == 0)
				{
					return false;
				}
				proto::PartLookup* lookup = GetPartLookup(object);
				if (lookup == 0)
				{
					return false;
				}
				if (!link.object->autoUpdate)
				{
					driver->GrabMatrix((pure3d::Pose*)lookup);
				}
			}
			return true;
		}

		// FUNCTION: ENGINE 0x108F64B0
		fight::Action* JointLockTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
		{
			GameObjectHandle handle = GetObjectHandle(owner);
			return new JointLockAction(this, handle);
		}

		// FUNCTION: ENGINE 0x108F4D30
		int ExpressionAnimationAction::Unknown108F4D30()
		{
			return *(int*)((char*)this + 0x0);
		}

		// FUNCTION: ENGINE 0x108F4D40
		int ExpressionAnimationAction::Unknown108F4D40()
		{
			return *(int*)((char*)this + 0x0);
		}

		// FUNCTION: ENGINE 0x108F4BA0
		void* ExpressionAnimationAction::Unknown108F4BA0()
		{
			return (void*)((char*)this + 0x10);
		}

		// FUNCTION: ENGINE 0x108F4BB0
		float ExpressionAnimationAction::Unknown108F4BB0()
		{
			return *(float*)((char*)this + 0x20);
		}

		// FUNCTION: ENGINE 0x108F4BC0
		float ExpressionAnimationAction::Unknown108F4BC0()
		{
			return *(float*)((char*)this + 0x1C);
		}

		// FUNCTION: ENGINE 0x108F4BD0
		float ExpressionAnimationAction::Unknown108F4BD0()
		{
			return *(float*)((char*)this + 0x24);
		}

		// FUNCTION: ENGINE 0x108F4BE0
		float ExpressionAnimationAction::Unknown108F4BE0()
		{
			return *(float*)((char*)this + 0x18);
		}

		// FUNCTION: ENGINE 0x108F4BF0
		int ExpressionAnimationAction::Unknown108F4BF0()
		{
			return *(int*)((char*)this + 0x30);
		}
	}

	// FUNCTION: ENGINE 0x108F64F0
	UndamageableAction::UndamageableAction(GameObjectHandle newTarget)
		: fight::Action(0x600), target(newTarget)
	{
	}

	// FUNCTION: ENGINE 0x108F6510
	UndamageableAction::~UndamageableAction()
	{
	}

	// FUNCTION: ENGINE 0x108F6590
	bool UndamageableAction::Slot5(int arg, float value)
	{
		GameObject* object = target.Get();
		if (object == 0)
		{
			return false;
		}
		SetUndamageableMessage message(true);
		object->SendMessage(&message);
		return true;
	}

	// FUNCTION: ENGINE 0x108F6600
	void UndamageableAction::Slot6()
	{
		GameObject* object = target.Get();
		if (object != 0)
		{
			SetUndamageableMessage message(false);
			object->SendMessage(&message);
		}
	}

	// FUNCTION: ENGINE 0x108F6520
	// EQUIVALENT: block order and add ecx, 0xFFFF0000 where ours has sub ecx, 0x10000 (the same value); the engine keeps the null return
	// between the range test and the allocation, ours puts it last
	fight::Action* UndamageableTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
	{
		ExpressionOwner* trackOwner = (ExpressionOwner*)owner;
		if (trackOwner == 0 || trackOwner->kind - 0x10000 > 0x1ffff)
		{
			return 0;
		}
		GameObjectHandle handle = trackOwner->handle;
		return new UndamageableAction(handle);
	}

	// FUNCTION: ENGINE 0x108F4680
	int SetExpressionBlendingEnabledMessage::Unknown108F4680()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x108F4690
	int SetExpressionBlendingEnabledMessage::Unknown108F4690()
	{
		return *(int*)((char*)this + 0x0);
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x108F4640
// FUNCTION: ENGINE 0x108F46A0
// FUNCTION: ENGINE 0x108F4930
// FUNCTION: ENGINE 0x108F4A60
// FUNCTION: ENGINE 0x108F4DC0
// FUNCTION: ENGINE 0x108F5E90
// FUNCTION: ENGINE 0x108F61A0
// FUNCTION: ENGINE 0x108F6570
// FUNCTION: ENGINE 0x108F4C20
// FUNCTION: ENGINE 0x108F4C40
// FUNCTION: ENGINE 0x108F4740
// FUNCTION: ENGINE 0x108F4780
// FUNCTION: ENGINE 0x108F5BA0
// FUNCTION: ENGINE 0x108F5BE0
// FUNCTION: ENGINE 0x108F5C90
