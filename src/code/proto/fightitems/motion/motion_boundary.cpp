// Fight items of the motion group: InsideJumpInBoundaryCondition, DistanceFromWaterSurfaceCondition, HeliBoundaryStatusCondition, FromWaterSetJumpToTrack, IgnoreWaterReactionTrack, JumpFromWaterTrack, OrientTowardsJumpInPositionTrack (unit 0x10144950 - 0x10146A60; no assert path, the file name is a guess).
#include "code/proto/fightitems/motion/motion_boundary.h"
#include "code/proto/fightitems/motion/motioncommon.h"
#include <math.h>

namespace proto
{
	// 0x104E7900 (protoutil.cpp)
	float InterpolateClamped(float x0, float y0, float x1, float y1, float x);
}

namespace math
{
	// 0x1006FBA0 (another unit): -1, 0 or 1 by the sign of the value (name guess)
	float Sign(float value);
}

namespace engine
{
	// 0x1009E210 / 0x1009E250: this unit's copies of the helpers that store a reference counted object in a slot (releasing the previous one) and let one go
	void AssignRefCountedCopy5(core::IRefCount** slot, core::IRefCount* value);
	void SafeReleaseRefCopy5(core::IRefCount** slot);
}

// FUNCTION: ENGINE 0x1009DFA0
proto::GetJumpDestinationMovementMessage::GetJumpDestinationMovementMessage() : MovementMessage(0x26), found(false)
{
}

// FUNCTION: ENGINE 0x1009E210
void engine::AssignRefCountedCopy5(core::IRefCount** slot, core::IRefCount* value)
{
	if (value != 0)
	{
		value->AddRef();
	}
	if (*slot != 0)
	{
		(*slot)->Release();
	}
	*slot = value;
}

// FUNCTION: ENGINE 0x1009E250
void engine::SafeReleaseRefCopy5(core::IRefCount** slot)
{
	if (*slot != 0)
	{
		(*slot)->Release();
		*slot = 0;
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::Property** gInsideJumpInBoundaryConditionProperties;  // 0x112542EC

			// FUNCTION: ENGINE 0x10144950
			bool InsideJumpInBoundaryCondition::SetInsideJumpInBoundary(bool newValue)
			{
				insideJumpInBoundary = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144CD0
			fight::Property* InsideJumpInBoundaryCondition::GetProperty(int index)
			{
				return gInsideJumpInBoundaryConditionProperties[index];
			}

			// FUNCTION: ENGINE 0x10144CF0
			void InsideJumpInBoundaryCondition::ClearProperties()
			{
				fight::FreePropertyList(&gInsideJumpInBoundaryConditionProperties);
			}

			// FUNCTION: ENGINE 0x10144D00
			InsideJumpInBoundaryCondition::InsideJumpInBoundaryCondition() : fight::Condition(0), insideJumpInBoundary(true)
			{
			}

			// FUNCTION: ENGINE 0x10144D20
			InsideJumpInBoundaryCondition::~InsideJumpInBoundaryCondition()
			{
			}

			// FUNCTION: ENGINE 0x10145A70
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void InsideJumpInBoundaryCondition::RegisterProperties()
			{
				if (gInsideJumpInBoundaryConditionProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyBool<InsideJumpInBoundaryCondition>("insideJumpInBoundary", &InsideJumpInBoundaryCondition::SetInsideJumpInBoundary);
					properties[0] = property;
					fight::RegisterPropertyList(properties, &gInsideJumpInBoundaryConditionProperties);
				}
			}

			// FUNCTION: ENGINE 0x10145920
			fight::ConditionFactory* CreateInsideJumpInBoundaryConditionFactory(const char* name)
			{
				fight::ConditionFactoryCasterTemplate<InsideJumpInBoundaryCondition> caster;
				return fight::FindConditionFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x101464B0
			void RegisterInsideJumpInBoundaryConditionFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::ConditionFactoryCasterTemplate<InsideJumpInBoundaryCondition> caster;
				registry->AddFactory(fight::FindConditionFactory(name, &caster));
			}

			fight::Property** gDistanceFromWaterSurfaceConditionProperties;  // 0x112542F0

			// FUNCTION: ENGINE 0x10144960
			bool DistanceFromWaterSurfaceCondition::SetCompare(int newValue)
			{
				compare = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144970
			bool DistanceFromWaterSurfaceCondition::SetDistanceFromSurface(float newValue)
			{
				distanceFromSurface = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144D30
			fight::Property* DistanceFromWaterSurfaceCondition::GetProperty(int index)
			{
				return gDistanceFromWaterSurfaceConditionProperties[index];
			}

			// FUNCTION: ENGINE 0x10144D50
			void DistanceFromWaterSurfaceCondition::ClearProperties()
			{
				fight::FreePropertyList(&gDistanceFromWaterSurfaceConditionProperties);
			}

			// FUNCTION: ENGINE 0x10144D60
			DistanceFromWaterSurfaceCondition::DistanceFromWaterSurfaceCondition() : fight::Condition(0), distanceFromSurface(0.0f), compare(0)
			{
			}

			// FUNCTION: ENGINE 0x10144D90
			DistanceFromWaterSurfaceCondition::~DistanceFromWaterSurfaceCondition()
			{
			}

			// FUNCTION: ENGINE 0x10145B10
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void DistanceFromWaterSurfaceCondition::RegisterProperties()
			{
				if (gDistanceFromWaterSurfaceConditionProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyEnumConstList<DistanceFromWaterSurfaceCondition>("compare", gDistanceFromWaterSurfaceConditionCompareTable, gDistanceFromWaterSurfaceConditionCompareCount, &DistanceFromWaterSurfaceCondition::SetCompare);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<DistanceFromWaterSurfaceCondition>("distanceFromSurface", &DistanceFromWaterSurfaceCondition::SetDistanceFromSurface);
					properties[1] = property;
					fight::RegisterPropertyList(properties, &gDistanceFromWaterSurfaceConditionProperties);
				}
			}

			// FUNCTION: ENGINE 0x10145950
			fight::ConditionFactory* CreateDistanceFromWaterSurfaceConditionFactory(const char* name)
			{
				fight::ConditionFactoryCasterTemplate<DistanceFromWaterSurfaceCondition> caster;
				return fight::FindConditionFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x101464E0
			void RegisterDistanceFromWaterSurfaceConditionFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::ConditionFactoryCasterTemplate<DistanceFromWaterSurfaceCondition> caster;
				registry->AddFactory(fight::FindConditionFactory(name, &caster));
			}

			fight::Property** gHeliBoundaryStatusConditionProperties;  // 0x112542F4

			// FUNCTION: ENGINE 0x10144990
			bool HeliBoundaryStatusCondition::SetHeliBoundaryStatus(int newValue)
			{
				heliBoundaryStatus = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144DA0
			fight::Property* HeliBoundaryStatusCondition::GetProperty(int index)
			{
				return gHeliBoundaryStatusConditionProperties[index];
			}

			// FUNCTION: ENGINE 0x10144DC0
			void HeliBoundaryStatusCondition::ClearProperties()
			{
				fight::FreePropertyList(&gHeliBoundaryStatusConditionProperties);
			}

			// FUNCTION: ENGINE 0x10144DD0
			HeliBoundaryStatusCondition::HeliBoundaryStatusCondition() : fight::Condition(0), heliBoundaryStatus(0)
			{
			}

			// FUNCTION: ENGINE 0x10144E00
			HeliBoundaryStatusCondition::~HeliBoundaryStatusCondition()
			{
			}

			// FUNCTION: ENGINE 0x10145C00
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void HeliBoundaryStatusCondition::RegisterProperties()
			{
				if (gHeliBoundaryStatusConditionProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyEnumConstList<HeliBoundaryStatusCondition>("heliBoundaryStatus", gHeliBoundaryStatusConditionHeliBoundaryStatusTable, gHeliBoundaryStatusConditionHeliBoundaryStatusCount, &HeliBoundaryStatusCondition::SetHeliBoundaryStatus);
					properties[0] = property;
					fight::RegisterPropertyList(properties, &gHeliBoundaryStatusConditionProperties);
				}
			}

			// FUNCTION: ENGINE 0x10145980
			fight::ConditionFactory* CreateHeliBoundaryStatusConditionFactory(const char* name)
			{
				fight::ConditionFactoryCasterTemplate<HeliBoundaryStatusCondition> caster;
				return fight::FindConditionFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10146510
			void RegisterHeliBoundaryStatusConditionFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::ConditionFactoryCasterTemplate<HeliBoundaryStatusCondition> caster;
				registry->AddFactory(fight::FindConditionFactory(name, &caster));
			}

			fight::Property** gFromWaterSetJumpToTrackProperties;  // 0x112542F8

			// FUNCTION: ENGINE 0x101449A0
			bool FromWaterSetJumpToTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144E10
			fight::Property* FromWaterSetJumpToTrack::GetProperty(int index)
			{
				return gFromWaterSetJumpToTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10144E30
			void FromWaterSetJumpToTrack::ClearProperties()
			{
				fight::FreePropertyList(&gFromWaterSetJumpToTrackProperties);
			}

			// FUNCTION: ENGINE 0x10144E40
			FromWaterSetJumpToTrack::FromWaterSetJumpToTrack() : timeBegin(0.0f)
			{
			}

			// FUNCTION: ENGINE 0x10144E60
			float FromWaterSetJumpToTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10144E70
			float FromWaterSetJumpToTrack::Slot10() const
			{
				return 0.0f;
			}

			// FUNCTION: ENGINE 0x10144E80
			FromWaterSetJumpToTrack::~FromWaterSetJumpToTrack()
			{
			}

			// FUNCTION: ENGINE 0x10145CB0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void FromWaterSetJumpToTrack::RegisterProperties()
			{
				if (gFromWaterSetJumpToTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<FromWaterSetJumpToTrack>("timeBegin", &FromWaterSetJumpToTrack::SetTimeBegin);
					properties[0] = property;
					fight::RegisterPropertyList(properties, &gFromWaterSetJumpToTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x101459B0
			fight::TrackFactory* CreateFromWaterSetJumpToTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<FromWaterSetJumpToTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10146540
			void RegisterFromWaterSetJumpToTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<FromWaterSetJumpToTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gIgnoreWaterReactionTrackProperties;  // 0x112542FC

			// FUNCTION: ENGINE 0x101449C0
			bool IgnoreWaterReactionTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101449E0
			bool IgnoreWaterReactionTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144E90
			fight::Property* IgnoreWaterReactionTrack::GetProperty(int index)
			{
				return gIgnoreWaterReactionTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10144EB0
			void IgnoreWaterReactionTrack::ClearProperties()
			{
				fight::FreePropertyList(&gIgnoreWaterReactionTrackProperties);
			}

			// FUNCTION: ENGINE 0x10144EC0
			IgnoreWaterReactionTrack::IgnoreWaterReactionTrack() : timeBegin(0.0f), timeEnd(-1.0f)
			{
				unknownC = 1;
			}

			// FUNCTION: ENGINE 0x10144F00
			float IgnoreWaterReactionTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10144F10
			float IgnoreWaterReactionTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10144F20
			IgnoreWaterReactionTrack::~IgnoreWaterReactionTrack()
			{
			}

			// FUNCTION: ENGINE 0x10145D50
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void IgnoreWaterReactionTrack::RegisterProperties()
			{
				if (gIgnoreWaterReactionTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<IgnoreWaterReactionTrack>("timeBegin", &IgnoreWaterReactionTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<IgnoreWaterReactionTrack>("timeEnd", &IgnoreWaterReactionTrack::SetTimeEnd);
					properties[1] = property;
					fight::RegisterPropertyList(properties, &gIgnoreWaterReactionTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x101459E0
			fight::TrackFactory* CreateIgnoreWaterReactionTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<IgnoreWaterReactionTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10146570
			void RegisterIgnoreWaterReactionTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<IgnoreWaterReactionTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gJumpFromWaterTrackProperties;  // 0x11254300

			// FUNCTION: ENGINE 0x10144A00
			bool JumpFromWaterTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144A20
			bool JumpFromWaterTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144A40
			bool JumpFromWaterTrack::SetFlightTimeMin(float newValue)
			{
				flightTimeMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144A60
			bool JumpFromWaterTrack::SetFlightTimeMax(float newValue)
			{
				flightTimeMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144A80
			bool JumpFromWaterTrack::SetUpOvershootDistance(float newValue)
			{
				upOvershootDistance = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144AA0
			bool JumpFromWaterTrack::SetForwardDistanceMin(float newValue)
			{
				forwardDistanceMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144AC0
			bool JumpFromWaterTrack::SetForwardDistanceMax(float newValue)
			{
				forwardDistanceMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144AE0
			bool JumpFromWaterTrack::SetTurningVelocityMin(float newValue)
			{
				turningVelocityMin = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10144B00
			bool JumpFromWaterTrack::SetTurningVelocityMinForwardSpeedCap(float newValue)
			{
				turningVelocityMinForwardSpeedCap = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144B20
			bool JumpFromWaterTrack::SetTurningVelocityMax(float newValue)
			{
				turningVelocityMax = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10144B40
			bool JumpFromWaterTrack::SetTurningVelocityMaxForwardSpeedCap(float newValue)
			{
				turningVelocityMaxForwardSpeedCap = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144B60
			bool JumpFromWaterTrack::SetMaxFallSpeed(float newValue)
			{
				maxFallSpeed = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144B80
			bool JumpFromWaterTrack::SetForwardVelocityScale(float newValue)
			{
				forwardVelocityScale = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144BA0
			bool JumpFromWaterTrack::SetPriority(int newValue)
			{
				priority = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144BB0
			bool JumpFromWaterTrack::SetBlendInTime(float newValue)
			{
				blendInTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144BD0
			bool JumpFromWaterTrack::SetBlendOutTime(float newValue)
			{
				blendOutTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144F30
			fight::Property* JumpFromWaterTrack::GetProperty(int index)
			{
				return gJumpFromWaterTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10144F50
			void JumpFromWaterTrack::ClearProperties()
			{
				fight::FreePropertyList(&gJumpFromWaterTrackProperties);
			}

			// FUNCTION: ENGINE 0x10144F60
			JumpFromWaterTrack::JumpFromWaterTrack() : blendInTime(0.0f), blendOutTime(0.0f), flightTimeMax(-1.0f), flightTimeMin(-1.0f), forwardDistanceMax(1.0f), forwardDistanceMin(1.0f), forwardVelocityScale(1.0f), maxFallSpeed(5e+01f), timeBegin(0.0f), timeEnd(-1.0f), turningVelocityMax(0.0f), turningVelocityMaxForwardSpeedCap(0.0f), turningVelocityMin(0.0f), turningVelocityMinForwardSpeedCap(0.0f), upOvershootDistance(0.0f), priority(-5)
			{
			}

			// FUNCTION: ENGINE 0x10145000
			float JumpFromWaterTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10145010
			float JumpFromWaterTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10145020
			JumpFromWaterTrack::~JumpFromWaterTrack()
			{
			}

			// FUNCTION: ENGINE 0x10145E30
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void JumpFromWaterTrack::RegisterProperties()
			{
				if (gJumpFromWaterTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("timeBegin", &JumpFromWaterTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("timeEnd", &JumpFromWaterTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("flightTimeMin", &JumpFromWaterTrack::SetFlightTimeMin);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("flightTimeMax", &JumpFromWaterTrack::SetFlightTimeMax);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("upOvershootDistance", &JumpFromWaterTrack::SetUpOvershootDistance);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("forwardDistanceMin", &JumpFromWaterTrack::SetForwardDistanceMin);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("forwardDistanceMax", &JumpFromWaterTrack::SetForwardDistanceMax);
					properties[6] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("turningVelocityMin", &JumpFromWaterTrack::SetTurningVelocityMin);
					properties[7] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("turningVelocityMinForwardSpeedCap", &JumpFromWaterTrack::SetTurningVelocityMinForwardSpeedCap);
					properties[8] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("turningVelocityMax", &JumpFromWaterTrack::SetTurningVelocityMax);
					properties[9] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("turningVelocityMaxForwardSpeedCap", &JumpFromWaterTrack::SetTurningVelocityMaxForwardSpeedCap);
					properties[10] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("maxFallSpeed", &JumpFromWaterTrack::SetMaxFallSpeed);
					properties[11] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("forwardVelocityScale", &JumpFromWaterTrack::SetForwardVelocityScale);
					properties[12] = property;
					property = new fight::PropertyIntConstRange<JumpFromWaterTrack>("priority", &JumpFromWaterTrack::SetPriority);
					properties[13] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("blendInTime", &JumpFromWaterTrack::SetBlendInTime);
					properties[14] = property;
					property = new fight::PropertyFloatConstRange<JumpFromWaterTrack>("blendOutTime", &JumpFromWaterTrack::SetBlendOutTime);
					properties[15] = property;
					fight::RegisterPropertyList(properties, &gJumpFromWaterTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10145A10
			fight::TrackFactory* CreateJumpFromWaterTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<JumpFromWaterTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x101465A0
			void RegisterJumpFromWaterTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<JumpFromWaterTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gOrientTowardsJumpInPositionTrackProperties;  // 0x11254304

			// FUNCTION: ENGINE 0x10144BF0
			bool OrientTowardsJumpInPositionTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144C10
			bool OrientTowardsJumpInPositionTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144C30
			bool OrientTowardsJumpInPositionTrack::SetTurningVelocity(float newValue)
			{
				turningVelocity = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10144C50
			bool OrientTowardsJumpInPositionTrack::SetOrientationCutOffDistance(float newValue)
			{
				orientationCutOffDistance = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144C70
			bool OrientTowardsJumpInPositionTrack::SetPriority(int newValue)
			{
				priority = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144C80
			bool OrientTowardsJumpInPositionTrack::SetBlendInTime(float newValue)
			{
				blendInTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144CA0
			bool OrientTowardsJumpInPositionTrack::SetBlendOutTime(float newValue)
			{
				blendOutTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10144CC0
			bool OrientTowardsJumpInPositionTrack::SetUseJumpDestination(bool newValue)
			{
				useJumpDestination = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10145030
			fight::Property* OrientTowardsJumpInPositionTrack::GetProperty(int index)
			{
				return gOrientTowardsJumpInPositionTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10145050
			void OrientTowardsJumpInPositionTrack::ClearProperties()
			{
				fight::FreePropertyList(&gOrientTowardsJumpInPositionTrackProperties);
			}

			// FUNCTION: ENGINE 0x10145060
			OrientTowardsJumpInPositionTrack::OrientTowardsJumpInPositionTrack() : blendInTime(0.0f), blendOutTime(0.0f), orientationCutOffDistance(5.0f), timeBegin(0.0f), timeEnd(-1.0f), turningVelocity(0.0f), priority(-5), useJumpDestination(false)
			{
				unknownC = 1;
			}

			// FUNCTION: ENGINE 0x101450D0
			float OrientTowardsJumpInPositionTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x101450E0
			float OrientTowardsJumpInPositionTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x101450F0
			OrientTowardsJumpInPositionTrack::~OrientTowardsJumpInPositionTrack()
			{
			}

			// FUNCTION: ENGINE 0x10146260
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void OrientTowardsJumpInPositionTrack::RegisterProperties()
			{
				if (gOrientTowardsJumpInPositionTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<OrientTowardsJumpInPositionTrack>("timeBegin", &OrientTowardsJumpInPositionTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<OrientTowardsJumpInPositionTrack>("timeEnd", &OrientTowardsJumpInPositionTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<OrientTowardsJumpInPositionTrack>("turningVelocity", &OrientTowardsJumpInPositionTrack::SetTurningVelocity);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<OrientTowardsJumpInPositionTrack>("orientationCutOffDistance", &OrientTowardsJumpInPositionTrack::SetOrientationCutOffDistance);
					properties[3] = property;
					property = new fight::PropertyIntConstRange<OrientTowardsJumpInPositionTrack>("priority", &OrientTowardsJumpInPositionTrack::SetPriority);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<OrientTowardsJumpInPositionTrack>("blendInTime", &OrientTowardsJumpInPositionTrack::SetBlendInTime);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<OrientTowardsJumpInPositionTrack>("blendOutTime", &OrientTowardsJumpInPositionTrack::SetBlendOutTime);
					properties[6] = property;
					property = new fight::PropertyBool<OrientTowardsJumpInPositionTrack>("useJumpDestination", &OrientTowardsJumpInPositionTrack::SetUseJumpDestination);
					properties[7] = property;
					fight::RegisterPropertyList(properties, &gOrientTowardsJumpInPositionTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10145A40
			fight::TrackFactory* CreateOrientTowardsJumpInPositionTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<OrientTowardsJumpInPositionTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x101465D0
			void RegisterOrientTowardsJumpInPositionTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<OrientTowardsJumpInPositionTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			// ---- actions begin
			// FUNCTION: ENGINE 0x1009F1B0
			JumpFromWaterAction::JumpFromWaterAction(JumpFromWaterTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), target(newTarget), link(newTrack), unknown2C(true), unknown30(0.0f), driver(0), unknown38(0.0f), unknown3C(0.0f), unknown40(math::kZeroVector)
			{
			}

			// FUNCTION: ENGINE 0x1009E850
			JumpFromWaterAction::~JumpFromWaterAction()
			{
				engine::ReleaseDriverCopy2(&driver);
			}

			// FUNCTION: ENGINE 0x1009F5B0
			fight::Action* JumpFromWaterTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new JumpFromWaterAction(this, handle);
			}

			// FUNCTION: ENGINE 0x1009E060
			float JumpFromWaterAction::GetInitialSpeed(float height, float time)
			{
				if (0.0f >= time)
				{
					return 0.0f;
				}
				return height / time * 2.0f;
			}

			// FUNCTION: ENGINE 0x1009E090
			float JumpFromWaterAction::GetGravity(float height, float time)
			{
				if (0.0f >= time)
				{
					return 0.0f;
				}
				return height * 2.0f / (time * time);
			}

			// FUNCTION: ENGINE 0x1009F290
			float JumpFromWaterAction::GetForwardSpeed(float distance, float time)
			{
				if (0.0f >= time)
				{
					return 0.0f;
				}
				float speed = distance / time;
				return speed * link.Get()->forwardVelocityScale;
			}

			// FUNCTION: ENGINE 0x1009F2C0
			float JumpFromWaterAction::GetTurningVelocity(float forwardSpeed)
			{
				JumpFromWaterTrack* track = link.object;
float max = track->turningVelocityMax;
float maxCap = track->turningVelocityMaxForwardSpeedCap;
float min = track->turningVelocityMin;
float minCap = track->turningVelocityMinForwardSpeedCap;
return InterpolateClamped(minCap, min, maxCap, max, forwardSpeed);
			}

			// FUNCTION: ENGINE 0x1009F310
			float JumpFromWaterAction::GetForwardDistance(const math::Vector* from, const math::Vector* to)
			{
				float x = to->x - from->x;
				float z = to->z - from->z;
				float length = sqrtf(x * x + z * z);
				float minimum = link.Get()->forwardDistanceMin;
				float maximum = link.Get()->forwardDistanceMax;
				float distance = length - minimum >= 0.0f ? length : minimum;
				if (distance - maximum >= 0.0f)
				{
					distance = maximum;
				}
				return distance;
			}

			// FUNCTION: ENGINE 0x1009F600
			// NONMATCHING: the engine keeps this in ecx across its helpers (they do not touch it), ours reloads it, and the comparison of the height with zero is built the other way round (best 64.1 %)
#ifdef NONMATCHING
			bool JumpFromWaterAction::Slot5(int arg, float value)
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
				choreo::Puppet* puppet = engine::GetPuppet(object);
				if (puppet == 0)
				{
					return false;
				}
				ChargeEatMessage message(1);
				object->SendMessage(&message);
				const math::Matrix& matrix = object->transform->value;
				math::Vector position(matrix.m[3][0], matrix.m[3][1], matrix.m[3][2]);
				gAISystem->Unknown10360C80(&position, &unknown40);
				driver = new choreo::RootDriver;
				fight::Name driverName("jump", 1);
				driver->SetName(driverName);
				driver->AddRef();
				puppet->SetDriver(driver, choreo::gMinusOne, link.Get()->priority, 1.0f, link.Get()->blendInTime, link.Get()->blendOutTime, choreo::gMinusOne);
				const math::Matrix& placement = object->transform->value;
				float height = unknown40.y - placement.m[3][1];
				height = 0.0f < height ? height : engine::driving::gOne;
				float apex = link.Get()->upOvershootDistance + height;
				position.x = placement.m[3][0];
				position.y = placement.m[3][1];
				position.z = placement.m[3][2];
				float distance = GetForwardDistance(&position, &unknown40);
				float flightTime = GetFlightTime(distance);
				float upSpeed = GetInitialSpeed(apex, flightTime);
				unknown3C = upSpeed;
				float gravity = GetGravity(apex, flightTime);
				unknown30 = gravity;
				float forwardSpeed = GetForwardSpeed(distance, flightTime);
				unknown38 = forwardSpeed;
				gCameraManager->ChaseCameraVector(*(int*)&target, forwardSpeed, upSpeed, gravity);
				return true;
			}
#endif

			// FUNCTION: ENGINE 0x1009E890
			void JumpFromWaterAction::Slot6()
			{
				engine::GameObject* object = target.Get();
				if (object != 0)
				{
					choreo::Puppet* puppet = engine::GetPuppet(object);
					if (puppet != 0)
					{
						puppet->RemoveDriver(driver, false);
					}
					engine::ReleaseDriverCopy2(&driver);
				}
			}

			// FUNCTION: ENGINE 0x1009ECB0
			OrientTowardsJumpInPositionAction::OrientTowardsJumpInPositionAction(OrientTowardsJumpInPositionTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), target(newTarget), link(newTrack), driver(0), unknown30(false), found(false), unknown44(0.0f)
			{
			}

			// FUNCTION: ENGINE 0x1009E620
			bool HeliBoundaryStatusCondition::Evaluate(int a, int b, int c, int d)
			{
				engine::GameObject* object = engine::GetObjectHandle(reinterpret_cast<core::IRefCount*>(c)).Get();
				if (object == 0)
					return false;
				math::Matrix& world = object->transform->value;
				math::Vector position;
				position.Set(world.m[3][0], world.m[3][1], world.m[3][2]);
				int wanted = heliBoundaryStatus;
				return gAISystem->HeliBoundaryStatus(&position) == wanted ? true : false;
			}

			// FUNCTION: ENGINE 0x1009E6D0
			bool DistanceFromWaterSurfaceCondition::Evaluate(int a, int b, int c, int d)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(reinterpret_cast<core::IRefCount*>(c));
				if (handle.Get() == 0)
					return false;
				float distance = gWorldTriggerCollisionCallback->GetWaterDistance(handle);
				int op = compare;
				float wanted = distanceFromSurface;
				return fight::CompareFloats(op, &distance, &wanted);
			}

			// FUNCTION: ENGINE 0x1009E790
			OrientTowardsJumpInPositionAction::~OrientTowardsJumpInPositionAction()
			{
			}

			// FUNCTION: ENGINE 0x1009F560
			fight::Action* OrientTowardsJumpInPositionTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new OrientTowardsJumpInPositionAction(this, handle);
			}

			// FUNCTION: ENGINE 0x1009ED60
			bool OrientTowardsJumpInPositionAction::Slot5(int arg, float value)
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
				choreo::Puppet* puppet = engine::GetPuppet(object);
				if (puppet == 0)
				{
					return false;
				}
				if (link.Get()->useJumpDestination)
				{
					GetJumpDestinationMovementMessage message;
					object->SendMessage(&message);
					found = message.found;
					message.destination.Update();
					destination.x = message.destination.position.x;
					destination.y = message.destination.position.y;
					destination.z = message.destination.position.z;
				}
				else
				{
					const math::Matrix& matrix = object->transform->value;
					math::Vector position(matrix.m[3][0], matrix.m[3][1], matrix.m[3][2]);
					found = gAISystem->Unknown10360C80(&position, &destination);
				}
				if (found)
				{
					unknown44 = link.Get()->orientationCutOffDistance * link.Get()->orientationCutOffDistance;
					driver = new choreo::RootDriver;
					fight::Name driverName("orient_towards_jump_in", 1);
					driver->SetName(driverName);
					driver->AddRef();
					driver->SetMask(2);
					puppet->SetDriver(driver, choreo::gMinusOne, link.Get()->priority, 1.0f, link.Get()->blendInTime, link.Get()->blendOutTime, choreo::gMinusOne);
				}
				return found;
			}

			// FUNCTION: ENGINE 0x1009EF70
			// NONMATCHING: the engine keeps the turning velocity and the target heading in the other order in its frame and leaves the heading on the x87 stack (best 88.6 %)
#ifdef NONMATCHING
			bool OrientTowardsJumpInPositionAction::Slot7(int arg, float value)
			{
				if (arg != 0)
				{
					return true;
				}
				if (driver == 0)
				{
					return false;
				}
				if (link.Get() == 0)
				{
					return false;
				}
				engine::GameObject* object = target.Get();
				if (object == 0)
				{
					return false;
				}
				if (!found)
				{
					return false;
				}
				TransformCopy rootMatrix(object->transform->value);
				const math::Matrix& matrix = object->transform->value;
				math::Vector row(matrix.m[2][0], matrix.m[2][1], matrix.m[2][2]);
				math::Vector forward = -row;
				float currentHeading = choreo::Heading(forward);
				const math::Matrix& placement = object->transform->value;
				math::Vector position(placement.m[3][0], placement.m[3][1], placement.m[3][2]);
				math::Vector toTarget;
				toTarget.Sub(destination, position);
				if (unknown44 > toTarget.x * toTarget.x + toTarget.z * toTarget.z)
				{
					return false;
				}
				float targetHeading = choreo::Heading(toTarget);
				float turningVelocity = link.Get()->turningVelocity;
				float orientation;
				if (turningVelocity > choreo::gZero)
				{
					float difference = choreo::AngleDifference(currentHeading, targetHeading);
					float step = turningVelocity * value;
					if (fabsf(difference) > step)
					{
						orientation = math::Sign(difference) * step + currentHeading;
					}
					else
					{
						orientation = targetHeading;
					}
				}
				else
				{
					orientation = targetHeading;
				}
				driver->mDelta.SetOrientation(orientation, rootMatrix.value);
				return true;
			}
#endif

			// FUNCTION: ENGINE 0x1009E7C0
			void OrientTowardsJumpInPositionAction::Slot6()
			{
				engine::GameObject* object = target.Get();
				if (object != 0)
				{
					choreo::Puppet* puppet = engine::GetPuppet(object);
					if (puppet != 0)
					{
						puppet->RemoveDriver(driver, false);
					}
					engine::ReleaseDriverCopy2((choreo::Driver**)&driver);
				}
			}

			// FUNCTION: ENGINE 0x1009F400
			FromWaterSetJumpToAction::FromWaterSetJumpToAction(FromWaterSetJumpToTrack* newTrack, engine::GameObjectHandle newTarget, core::IRefCount* newEvent) : fight::Action(0xE00), target(newTarget), link(newTrack), event(0)
			{
				engine::AssignRefCountedCopy5(&event, newEvent);
			}

			// FUNCTION: ENGINE 0x1009E920
			FromWaterSetJumpToAction::~FromWaterSetJumpToAction()
			{
				engine::SafeReleaseRefCopy5(&event);
			}

			// FUNCTION: ENGINE 0x1009FD70
			fight::Action* FromWaterSetJumpToTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				core::IRefCount* jumpEvent = AsJumpDestinationEvent(owner);
				return new FromWaterSetJumpToAction(this, handle, jumpEvent);
			}

			// FUNCTION: ENGINE 0x1009E960
			// NONMATCHING: the engine's locals (the destination, then the handle, sharing the slot of the looked-up position) sit at other frame offsets (best 94.7 %)
#ifdef NONMATCHING
			bool FromWaterSetJumpToAction::Slot5(int arg, float value)
			{
				engine::GameObject* object = target.Get();
				if (object == 0)
				{
					return false;
				}
				{
					math::Vector destination = math::kZeroVector;
					JumpDestinationEvent* jumpEvent = (JumpDestinationEvent*)event;
					if (jumpEvent != 0)
					{
						destination.x = jumpEvent->position.x;
						destination.y = jumpEvent->position.y;
						destination.z = jumpEvent->position.z;
					}
					else
					{
						const math::Matrix& matrix = object->transform->value;
						math::Vector position(matrix.m[3][0], matrix.m[3][1], matrix.m[3][2]);
						gAISystem->Unknown10360C80(&position, &destination);
					}
					JumpToMovementMessage message(engine::GameObjectHandle(), destination);
					object->SendMessage(&message);
				}
				return false;
			}
#endif

			// FUNCTION: ENGINE 0x1009F4C0
			IgnoreWaterReactionAction::IgnoreWaterReactionAction(IgnoreWaterReactionTrack* newTrack) : fight::Action(0x600), link(newTrack)
			{
			}

			// FUNCTION: ENGINE 0x1009EB00
			IgnoreWaterReactionAction::~IgnoreWaterReactionAction()
			{
			}

			// FUNCTION: ENGINE 0x1009FDF0
			fight::Action* IgnoreWaterReactionTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				return new IgnoreWaterReactionAction(this);
			}

			// FUNCTION: ENGINE 0x1009E0C0
			bool IgnoreWaterReactionAction::Slot5(int arg, float value)
			{
				if (gWorldTriggerCollisionCallback != 0)
				{
					gWorldTriggerCollisionCallback->ignoreWaterReaction = true;
				}
				return true;
			}

			// FUNCTION: ENGINE 0x1009E0E0
			void IgnoreWaterReactionAction::Slot6()
			{
				if (gWorldTriggerCollisionCallback != 0)
				{
					gWorldTriggerCollisionCallback->ignoreWaterReaction = false;
				}
			}

			// ---- actions end
			template class fight::PropertyBool<InsideJumpInBoundaryCondition>;
			template class fight::ConditionFactoryTemplate<InsideJumpInBoundaryCondition>;
			template class fight::ConditionFactoryCasterTemplate<InsideJumpInBoundaryCondition>;
			template class fight::PropertyEnumConstList<DistanceFromWaterSurfaceCondition>;
			template class fight::PropertyFloatConstRange<DistanceFromWaterSurfaceCondition>;
			template class fight::ConditionFactoryTemplate<DistanceFromWaterSurfaceCondition>;
			template class fight::ConditionFactoryCasterTemplate<DistanceFromWaterSurfaceCondition>;
			template class fight::PropertyEnumConstList<HeliBoundaryStatusCondition>;
			template class fight::ConditionFactoryTemplate<HeliBoundaryStatusCondition>;
			template class fight::ConditionFactoryCasterTemplate<HeliBoundaryStatusCondition>;
			template class fight::PropertyFloatConstRange<FromWaterSetJumpToTrack>;
			template class fight::TrackFactoryTemplate<FromWaterSetJumpToTrack>;
			template class fight::TrackFactoryCasterTemplate<FromWaterSetJumpToTrack>;
			template class fight::PropertyFloatConstRange<IgnoreWaterReactionTrack>;
			template class fight::TrackFactoryTemplate<IgnoreWaterReactionTrack>;
			template class fight::TrackFactoryCasterTemplate<IgnoreWaterReactionTrack>;
			template class fight::PropertyFloatConstRange<JumpFromWaterTrack>;
			template class fight::PropertyIntConstRange<JumpFromWaterTrack>;
			template class fight::TrackFactoryTemplate<JumpFromWaterTrack>;
			template class fight::TrackFactoryCasterTemplate<JumpFromWaterTrack>;
			template class fight::PropertyFloatConstRange<OrientTowardsJumpInPositionTrack>;
			template class fight::PropertyIntConstRange<OrientTowardsJumpInPositionTrack>;
			template class fight::PropertyBool<OrientTowardsJumpInPositionTrack>;
			template class fight::TrackFactoryTemplate<OrientTowardsJumpInPositionTrack>;
			template class fight::TrackFactoryCasterTemplate<OrientTowardsJumpInPositionTrack>;
		}
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::EnumEntry gHeliBoundaryStatusConditionHeliBoundaryStatusTable[3] =
				{
					{ fight::Name("Heli_OK", 0) },
					{ fight::Name("Heli_Warn", 0) },
					{ fight::Name("Heli_Kill", 0) }
				};
		}
	}
}

// The dynamic initialisers and atexit stubs of the unit's names:
// FUNCTION: ENGINE 0x10D4D7F0
// FUNCTION: ENGINE 0x10D81310


// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10145100
// FUNCTION: ENGINE 0x10145130
// FUNCTION: ENGINE 0x10145160
// FUNCTION: ENGINE 0x10145190
// FUNCTION: ENGINE 0x101451C0
// FUNCTION: ENGINE 0x101451F0
// FUNCTION: ENGINE 0x10145220
// FUNCTION: ENGINE 0x10145250
// FUNCTION: ENGINE 0x10145260
// FUNCTION: ENGINE 0x10145290
// FUNCTION: ENGINE 0x101452A0
// FUNCTION: ENGINE 0x101452D0
// FUNCTION: ENGINE 0x101452E0
// FUNCTION: ENGINE 0x10145310
// FUNCTION: ENGINE 0x10145320
// FUNCTION: ENGINE 0x10145350
// FUNCTION: ENGINE 0x10145360
// FUNCTION: ENGINE 0x10145390
// FUNCTION: ENGINE 0x101453A0
// FUNCTION: ENGINE 0x101453D0
// FUNCTION: ENGINE 0x101453E0
// FUNCTION: ENGINE 0x10145410
// FUNCTION: ENGINE 0x10145440
// FUNCTION: ENGINE 0x10145460
// FUNCTION: ENGINE 0x10145470
// FUNCTION: ENGINE 0x101454B0
// FUNCTION: ENGINE 0x101454C0
// FUNCTION: ENGINE 0x101454F0
// FUNCTION: ENGINE 0x10145510
// FUNCTION: ENGINE 0x10145520
// FUNCTION: ENGINE 0x10145550
// FUNCTION: ENGINE 0x10145580
// FUNCTION: ENGINE 0x10145590
// FUNCTION: ENGINE 0x101455D0
// FUNCTION: ENGINE 0x101455E0
// FUNCTION: ENGINE 0x10145610
// FUNCTION: ENGINE 0x10145630
// FUNCTION: ENGINE 0x10145640
// FUNCTION: ENGINE 0x10145670
// FUNCTION: ENGINE 0x101456A0
// FUNCTION: ENGINE 0x101456B0
// FUNCTION: ENGINE 0x101456E0
// FUNCTION: ENGINE 0x10145710
// FUNCTION: ENGINE 0x10145720
// FUNCTION: ENGINE 0x10145750
// FUNCTION: ENGINE 0x10145780
// FUNCTION: ENGINE 0x10145790
// FUNCTION: ENGINE 0x101457C0
// FUNCTION: ENGINE 0x101457E0
// FUNCTION: ENGINE 0x101457F0
// FUNCTION: ENGINE 0x10145820
// FUNCTION: ENGINE 0x10145850
// FUNCTION: ENGINE 0x10145860
// FUNCTION: ENGINE 0x10145890
// FUNCTION: ENGINE 0x101458B0
// FUNCTION: ENGINE 0x101458C0
// FUNCTION: ENGINE 0x101458F0
// FUNCTION: ENGINE 0x10145910
// FUNCTION: ENGINE 0x10146600
// FUNCTION: ENGINE 0x10146630
// FUNCTION: ENGINE 0x10146650
// FUNCTION: ENGINE 0x10146680
// FUNCTION: ENGINE 0x101466A0
// FUNCTION: ENGINE 0x101466D0
// FUNCTION: ENGINE 0x101466F0
// FUNCTION: ENGINE 0x10146720
// FUNCTION: ENGINE 0x10146740
// FUNCTION: ENGINE 0x10146770
// FUNCTION: ENGINE 0x10146790
// FUNCTION: ENGINE 0x101467C0
// FUNCTION: ENGINE 0x101467E0
// FUNCTION: ENGINE 0x10146810
// FUNCTION: ENGINE 0x10146830
// FUNCTION: ENGINE 0x10146880
// FUNCTION: ENGINE 0x101468D0
// FUNCTION: ENGINE 0x10146920
// FUNCTION: ENGINE 0x10146970
// FUNCTION: ENGINE 0x101469C0
// FUNCTION: ENGINE 0x10146A10

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1009E770
// FUNCTION: ENGINE 0x1009E830
// FUNCTION: ENGINE 0x1009EB30
// FUNCTION: ENGINE 0x1009EBA0
// FUNCTION: ENGINE 0x1009ED30
// FUNCTION: ENGINE 0x1009F260

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1009DD30
// FUNCTION: ENGINE 0x1009EC10
// FUNCTION: ENGINE 0x1009E900
// FUNCTION: ENGINE 0x1009EC60
// FUNCTION: ENGINE 0x1009EAE0
// FUNCTION: ENGINE 0x1009F490
// FUNCTION: ENGINE 0x1009F530

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1009DF60
// FUNCTION: ENGINE 0x1009E010
// FUNCTION: ENGINE 0x1009E2D0

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1009EBF0
