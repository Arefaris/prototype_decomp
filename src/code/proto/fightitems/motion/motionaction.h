// What the actions of the motion fight items share: the track link and the object handle every action carries (the part of the
// actions' layout the engine's actions of 0x108F0370 and 0x108BA600 also have).
#ifndef PROTO_FIGHTITEMS_MOTION_MOTIONACTION_H
#define PROTO_FIGHTITEMS_MOTION_MOTIONACTION_H

#include "code/choreo/puppet.h"
#include "code/choreo/rootdriver.h"
#include "code/math/quaternion.h"
#include "code/core/linklist.h"
#include "code/core/refptr.h"
#include "code/engine/fight/sequencer.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/gameobject/gameobjecthandle.h"

namespace engine
{
	// 0x107FC7A0: the handle of the object an effect or action runs on
	GameObjectHandle GetObjectHandle(core::IRefCount* object);
	// 0x100A0C40 / 0x100A0C60: this unit's copies of the helpers that release a driver (clearing the pointer) and replace one
	// 0x107F2010: the puppet of an object (the value of its puppet attribute), or null
	choreo::Puppet* GetPuppet(GameObject* object);
	// 0x1005E1D0: sends the message that sticks an object to its supporting surface or lets it go (name guess)
	void SetStickToSupportingSurface(GameObject* object, bool stick);
	// the player that controls an object, or -1
	int GetControllingPlayer(GameObject* object);
	void ReleaseDriver(choreo::Driver*& driver);
	// 0x100C4B90: the handle of the object an object is attached to, or an empty handle (name guess)
	GameObjectHandle GetAttachmentParent(GameObject* object);
	// 0x1005E1D0: sticks the character to its supporting surface or lets it go (sends the stick message; name guess)
	void SetStickToSupportingSurface(GameObject* object, bool stick);
	void AssignDriver(choreo::Driver*& driver, choreo::Driver* newDriver);
	// 0x10098F50: stores a reference counted object in a slot, releasing the previous one
	void AssignRefCounted(core::IRefCount** slot, core::IRefCount* value);
	// 0x10098FB0: another unit's copy of the helper that releases a driver and clears the pointer (takes the address of the pointer)
	void ReleaseDriverCopy2(choreo::Driver** driver);
	// 0x100ADA70: another copy of the same helper, taking the pointer by reference (name guess)
	void ReleaseDriverCopy3(choreo::Driver*& driver);
	// 0x100953C0 / 0x100953E0: the animation blend unit's copies of the helpers that release a driver and replace one
	void ReleaseDriverCopy4(choreo::Driver*& driver);
	void AssignDriverCopy2(choreo::Driver*& driver, choreo::Driver* newDriver);
	// 0x100E4F40: the copy of the locomotion units (the climb and strafe actions)
	void AssignDriverLocomotionCopy(choreo::Driver*& driver, choreo::Driver* newDriver);
	// 0x10095410: the same unit's copy for the second driver of the vertical aim strafe action
	void ReleaseDriverCopy5(choreo::Driver*& driver);
	// 0x100E0190: the same helper's other copy, which the stop of the reaction hit animation calls
	void ReleaseDriverCopy(choreo::Driver*& driver);
	// 0x10098FD0: another copy of AssignRefCounted (name guess)
	void AssignRefCountedCopy3(core::IRefCount** slot, core::IRefCount* value);
	// 0x1011AAF0: the supporting limb unit's copy of AssignRefCounted
	void AssignRefCountedCopy2(core::IRefCount** slot, core::IRefCount* value);
	// 0x100ECE60: the magnetic boots unit's copy of AssignRefCounted
	void AssignRefCountedCopy4(core::IRefCount** slot, core::IRefCount* value);
	// 0x100F76F0: the obstacle unit's copy of AssignRefCounted
	void AssignRefCountedObstacleCopy(core::IRefCount** slot, core::IRefCount* value);
}

namespace core
{
	// 0x10099010: another copy of SafeReleaseRef, taking the address of the pointer (name guess)
	void SafeReleaseRefCopy3(IRefCount** object);
	// 0x1011AB30: the supporting limb unit's copy of SafeReleaseRef
	void SafeReleaseRefCopy2(IRefCount*& object);
	// 0x100ECEA0: the magnetic boots unit's copy of SafeReleaseRef, taking the address of the pointer
	void SafeReleaseRefCopy4(IRefCount** object);
	// 0x100F7730: the obstacle unit's copy of SafeReleaseRef, taking the address of the pointer
	void SafeReleaseRefCopy6(IRefCount** object);
}

namespace choreo
{
	// 0x10945B70: the inverse of the rotation of a matrix (name guess)
	math::Quaternion* InverseRotation(math::Quaternion* quaternion, const math::Matrix& matrix);
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// What a track runs for (and the fourth argument of a condition): an IRefCount-derived object whose kind says where the
			// game object handle is kept (a kind in 0x10000 - 0x2FFFF carries it at +0xC); the engine's class is not named
			struct TrackOwner : core::IRefCount
			{
				int unknown4;
				unsigned int kind;  // +0x8
				engine::GameObjectHandle handle;  // +0xC
			};

			// The owner of a track's action as the actions' CreateAction read it: null when the owner is none or not of a kind that
			// carries a game object handle
			inline TrackOwner* AsActionOwner(core::IRefCount* owner)
			{
				TrackOwner* trackOwner = (TrackOwner*)owner;
				if (trackOwner == 0)
				{
					return 0;
				}
				int ownerKind = (int)trackOwner->kind;
				return (ownerKind >= 0x10000 && ownerKind < 0x30000) ? trackOwner : 0;
			}

			// The owner of a reaction action as its constructor keeps it: null when the owner is none or not a reaction event (kinds
			// 0x21000 - 0x21005)
			inline TrackOwner* AsReactionEventOwner(TrackOwner* owner)
			{
				if (owner == 0)
				{
					return 0;
				}
				int ownerKind = (int)owner->kind;
				return (ownerKind >= 0x21000 && ownerKind < 0x21006) ? owner : 0;
			}

			// The owner of a reaction action as its constructor keeps it: null when the owner is none or not a hit event (kind 0x21001)
			inline core::IRefCount* AsHitEventOwner(core::IRefCount* owner)
			{
				if (owner == 0)
				{
					return 0;
				}
				return (((TrackOwner*)owner)->kind == 0x21001) ? owner : 0;
			}

			// The owner a magnetic boots action keeps: null when the owner is none or not a magnetic boots event (kind 0x2100E)
			inline core::IRefCount* AsMagneticBootsEventOwner(core::IRefCount* owner)
			{
				if (owner == 0)
				{
					return 0;
				}
				return (((TrackOwner*)owner)->kind == 0x2100E) ? owner : 0;
			}

			// The owner an obstacle action keeps: null when the owner is none or not an obstacle event (kind 0x21007)
			inline core::IRefCount* AsObstacleEventOwner(core::IRefCount* owner)
			{
				if (owner == 0)
				{
					return 0;
				}
				return (((TrackOwner*)owner)->kind == 0x21007) ? owner : 0;
			}

			// The owner the sequencer hands a condition in its third argument
			inline core::IRefCount* AsOwner(int value)
			{
				return reinterpret_cast<core::IRefCount*>(value);
			}
		}
	}
}

#endif
