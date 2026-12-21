// Fight items of the ai group: CirclePatrolTrack, IntersectionCirclePatrolTrack, CircleStrafeTrack (unit 0x1021CD90 - 0x1021E550; no assert path, the file name is a guess).
#include "code/proto/fightitems/ai/ai_circle.h"
#include "code/proto/fightitems/ai/aiflyingmessages.h"
#include "code/math/random.h"
#include <math.h>
#include "code/proto/heightmap.h"

namespace engine
{
	namespace driving
	{
		extern const float gHalf;
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace ai
		{
			fight::Property** gCirclePatrolTrackProperties;  // 0x11255830

			// FUNCTION: ENGINE 0x1021CD90
			bool CirclePatrolTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CDB0
			bool CirclePatrolTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CDD0
			bool CirclePatrolTrack::SetHeightMin(float newValue)
			{
				heightMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CDF0
			bool CirclePatrolTrack::SetHeightMax(float newValue)
			{
				heightMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CE10
			bool CirclePatrolTrack::SetRadius(float newValue)
			{
				radius = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CE30
			bool CirclePatrolTrack::SetFreeRadius(float newValue)
			{
				freeRadius = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CE50
			bool CirclePatrolTrack::SetAvoidRadius(float newValue)
			{
				avoidRadius = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CE70
			bool CirclePatrolTrack::SetAvoidCost(float newValue)
			{
				avoidCost = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CE90
			bool CirclePatrolTrack::SetTries(int newValue)
			{
				tries = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CEA0
			bool CirclePatrolTrack::SetMaxSpeed(float newValue)
			{
				maxSpeed = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CEC0
			bool CirclePatrolTrack::SetMinDistance(float newValue)
			{
				minDistance = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CEE0
			bool CirclePatrolTrack::SetMinAngle(float newValue)
			{
				minAngle = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CF00
			bool CirclePatrolTrack::SetMaxPathHeightDiffCurrent(float newValue)
			{
				maxPathHeightDiffCurrent = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D1F0
			fight::Property* CirclePatrolTrack::GetProperty(int index)
			{
				return gCirclePatrolTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x1021D210
			void CirclePatrolTrack::ClearProperties()
			{
				fight::FreePropertyList(&gCirclePatrolTrackProperties);
			}

			// FUNCTION: ENGINE 0x1021D220
			CirclePatrolTrack::CirclePatrolTrack() : avoidCost(1e+01f), avoidRadius(1e+01f), freeRadius(1e+01f), heightMax(1e+01f), heightMin(8.0f), maxPathHeightDiffCurrent(2e+02f), maxSpeed(1.0f), minAngle(1.5707964f), minDistance(5.0f), radius(1e+01f), timeBegin(0.0f), timeEnd(-1.0f), tries(10)
			{
			}

			// FUNCTION: ENGINE 0x1021D2E0
			float CirclePatrolTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x1021D2F0
			float CirclePatrolTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x1021D300
			CirclePatrolTrack::~CirclePatrolTrack()
			{
			}

			// FUNCTION: ENGINE 0x1021D920
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void CirclePatrolTrack::RegisterProperties()
			{
				if (gCirclePatrolTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("timeBegin", &CirclePatrolTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("timeEnd", &CirclePatrolTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("heightMin", &CirclePatrolTrack::SetHeightMin);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("heightMax", &CirclePatrolTrack::SetHeightMax);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("radius", &CirclePatrolTrack::SetRadius);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("freeRadius", &CirclePatrolTrack::SetFreeRadius);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("avoidRadius", &CirclePatrolTrack::SetAvoidRadius);
					properties[6] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("avoidCost", &CirclePatrolTrack::SetAvoidCost);
					properties[7] = property;
					property = new fight::PropertyIntConstRange<CirclePatrolTrack>("tries", &CirclePatrolTrack::SetTries);
					properties[8] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("maxSpeed", &CirclePatrolTrack::SetMaxSpeed);
					properties[9] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("minDistance", &CirclePatrolTrack::SetMinDistance);
					properties[10] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("minAngle", &CirclePatrolTrack::SetMinAngle);
					properties[11] = property;
					property = new fight::PropertyFloatConstRange<CirclePatrolTrack>("maxPathHeightDiffCurrent", &CirclePatrolTrack::SetMaxPathHeightDiffCurrent);
					properties[12] = property;
					fight::RegisterPropertyList(properties, &gCirclePatrolTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x1021D890
			fight::TrackFactory* CreateCirclePatrolTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<CirclePatrolTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x1021E2E0
			void RegisterCirclePatrolTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<CirclePatrolTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gIntersectionCirclePatrolTrackProperties;  // 0x11255834

			// FUNCTION: ENGINE 0x1021CF20
			bool IntersectionCirclePatrolTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CF40
			bool IntersectionCirclePatrolTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CF60
			bool IntersectionCirclePatrolTrack::SetHeightMin(float newValue)
			{
				heightMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CF80
			bool IntersectionCirclePatrolTrack::SetHeightMinFromTarget(float newValue)
			{
				heightMinFromTarget = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CFA0
			bool IntersectionCirclePatrolTrack::SetMinDistance(float newValue)
			{
				minDistance = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CFC0
			bool IntersectionCirclePatrolTrack::SetRadius(float newValue)
			{
				radius = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021CFE0
			bool IntersectionCirclePatrolTrack::SetFreeRadiusPath(float newValue)
			{
				freeRadiusPath = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D000
			bool IntersectionCirclePatrolTrack::SetFreeRadius(float newValue)
			{
				freeRadius = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D310
			fight::Property* IntersectionCirclePatrolTrack::GetProperty(int index)
			{
				return gIntersectionCirclePatrolTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x1021D330
			void IntersectionCirclePatrolTrack::ClearProperties()
			{
				fight::FreePropertyList(&gIntersectionCirclePatrolTrackProperties);
			}

			// FUNCTION: ENGINE 0x1021D340
			IntersectionCirclePatrolTrack::IntersectionCirclePatrolTrack() : freeRadius(1e+01f), freeRadiusPath(1e+01f), heightMin(8.0f), heightMinFromTarget(1e+01f), minDistance(5.0f), radius(1e+01f), timeBegin(0.0f), timeEnd(-1.0f)
			{
			}

			// FUNCTION: ENGINE 0x1021D3C0
			float IntersectionCirclePatrolTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x1021D3D0
			float IntersectionCirclePatrolTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x1021D3E0
			IntersectionCirclePatrolTrack::~IntersectionCirclePatrolTrack()
			{
			}

			// FUNCTION: ENGINE 0x1021DCA0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void IntersectionCirclePatrolTrack::RegisterProperties()
			{
				if (gIntersectionCirclePatrolTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>("timeBegin", &IntersectionCirclePatrolTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>("timeEnd", &IntersectionCirclePatrolTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>("heightMin", &IntersectionCirclePatrolTrack::SetHeightMin);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>("heightMinFromTarget", &IntersectionCirclePatrolTrack::SetHeightMinFromTarget);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>("minDistance", &IntersectionCirclePatrolTrack::SetMinDistance);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>("radius", &IntersectionCirclePatrolTrack::SetRadius);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>("freeRadiusPath", &IntersectionCirclePatrolTrack::SetFreeRadiusPath);
					properties[6] = property;
					property = new fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>("freeRadius", &IntersectionCirclePatrolTrack::SetFreeRadius);
					properties[7] = property;
					fight::RegisterPropertyList(properties, &gIntersectionCirclePatrolTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x1021D8C0
			fight::TrackFactory* CreateIntersectionCirclePatrolTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<IntersectionCirclePatrolTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x1021E310
			void RegisterIntersectionCirclePatrolTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<IntersectionCirclePatrolTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gCircleStrafeTrackProperties;  // 0x11255838

			// FUNCTION: ENGINE 0x1021D020
			bool CircleStrafeTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D040
			bool CircleStrafeTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D060
			bool CircleStrafeTrack::SetDistanceMin(float newValue)
			{
				distanceMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D080
			bool CircleStrafeTrack::SetDistanceMax(float newValue)
			{
				distanceMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D0A0
			bool CircleStrafeTrack::SetHeightMin(float newValue)
			{
				heightMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D0C0
			bool CircleStrafeTrack::SetHeightMax(float newValue)
			{
				heightMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D0E0
			bool CircleStrafeTrack::SetSafeHeight(float newValue)
			{
				safeHeight = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D100
			bool CircleStrafeTrack::SetMinSpeed(float newValue)
			{
				minSpeed = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D120
			bool CircleStrafeTrack::SetMaxSpeed(float newValue)
			{
				maxSpeed = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D140
			bool CircleStrafeTrack::SetShootingDistance(float newValue)
			{
				shootingDistance = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D160
			bool CircleStrafeTrack::SetUseMissiles(bool newValue)
			{
				useMissiles = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D170
			bool CircleStrafeTrack::SetMinFireTime(float newValue)
			{
				minFireTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D190
			bool CircleStrafeTrack::SetMaxFireTime(float newValue)
			{
				maxFireTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D1B0
			bool CircleStrafeTrack::SetMinWaitTime(float newValue)
			{
				minWaitTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D1D0
			bool CircleStrafeTrack::SetMaxWaitTime(float newValue)
			{
				maxWaitTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1021D3F0
			fight::Property* CircleStrafeTrack::GetProperty(int index)
			{
				return gCircleStrafeTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x1021D410
			void CircleStrafeTrack::ClearProperties()
			{
				fight::FreePropertyList(&gCircleStrafeTrackProperties);
			}

			// FUNCTION: ENGINE 0x1021D420
			CircleStrafeTrack::CircleStrafeTrack() : distanceMax(2e+01f), distanceMin(1e+01f), heightMax(1e+01f), heightMin(8.0f), maxFireTime(6.0f), maxSpeed(1.0f), maxWaitTime(3.0f), minFireTime(5.0f), minSpeed(0.8f), minWaitTime(2.0f), safeHeight(3.0f), shootingDistance(2e+01f), timeBegin(0.0f), timeEnd(-1.0f), useMissiles(false)
			{
			}

			// FUNCTION: ENGINE 0x1021D500
			float CircleStrafeTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x1021D510
			float CircleStrafeTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x1021D520
			CircleStrafeTrack::~CircleStrafeTrack()
			{
			}

			// FUNCTION: ENGINE 0x1021DEF0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void CircleStrafeTrack::RegisterProperties()
			{
				if (gCircleStrafeTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("timeBegin", &CircleStrafeTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("timeEnd", &CircleStrafeTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("distanceMin", &CircleStrafeTrack::SetDistanceMin);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("distanceMax", &CircleStrafeTrack::SetDistanceMax);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("heightMin", &CircleStrafeTrack::SetHeightMin);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("heightMax", &CircleStrafeTrack::SetHeightMax);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("safeHeight", &CircleStrafeTrack::SetSafeHeight);
					properties[6] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("minSpeed", &CircleStrafeTrack::SetMinSpeed);
					properties[7] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("maxSpeed", &CircleStrafeTrack::SetMaxSpeed);
					properties[8] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("shootingDistance", &CircleStrafeTrack::SetShootingDistance);
					properties[9] = property;
					property = new fight::PropertyBool<CircleStrafeTrack>("useMissiles", &CircleStrafeTrack::SetUseMissiles);
					properties[10] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("minFireTime", &CircleStrafeTrack::SetMinFireTime);
					properties[11] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("maxFireTime", &CircleStrafeTrack::SetMaxFireTime);
					properties[12] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("minWaitTime", &CircleStrafeTrack::SetMinWaitTime);
					properties[13] = property;
					property = new fight::PropertyFloatConstRange<CircleStrafeTrack>("maxWaitTime", &CircleStrafeTrack::SetMaxWaitTime);
					properties[14] = property;
					fight::RegisterPropertyList(properties, &gCircleStrafeTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x1021D8F0
			fight::TrackFactory* CreateCircleStrafeTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<CircleStrafeTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x1021E340
			void RegisterCircleStrafeTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<CircleStrafeTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			// ---- actions begin
			// FUNCTION: ENGINE 0x101E1450
			CirclePatrolAction::CirclePatrolAction(CirclePatrolTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), link(newTrack), target(newTarget), unknown2C(0), unknown30(0.0f), unknown34(false)
			{
			}

			// FUNCTION: ENGINE 0x101E0EF0
			CirclePatrolAction::~CirclePatrolAction()
			{
			}

			// FUNCTION: ENGINE 0x101E1CA0
			fight::Action* CirclePatrolTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new CirclePatrolAction(this, handle);
			}

			// FUNCTION: ENGINE 0x101E1330
			// EQUIVALENT: scheduling (the engine clears xmm0 before it loads the handle argument, ours after); the same stores (best 93.5 %)
			CircleStrafeAction::CircleStrafeAction(CircleStrafeTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), link(newTrack), target(newTarget), unknown2C(0.0f), unknown30(0.0f), unknown34(0.0f), unknown38(0.0f)
			{
			}

			// FUNCTION: ENGINE 0x101E0EA0
			CircleStrafeAction::~CircleStrafeAction()
			{
			}

			// FUNCTION: ENGINE 0x101E02F0
			void CircleStrafeAction::Slot6()
			{
			}

			// FUNCTION: ENGINE 0x101E1760
			fight::Action* CircleStrafeTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new CircleStrafeAction(this, handle);
			}

			// FUNCTION: ENGINE 0x101E13F0
			bool CircleStrafeAction::Slot5(int arg, float value)
			{
				CircleStrafeTrack* track = link.object;
				if (track == 0)
				{
					return false;
				}
				float high = track->maxSpeed;
				float low = track->minSpeed;
				unknown2C = math::gRandom->Range(low, high);
				unknown30 = 0.0f;
				unknown34 = 0.0f;
				unknown38 = 0.0f;
				return true;
			}

			// FUNCTION: ENGINE 0x101E3650
			bool CirclePatrolAction::Slot5(int arg, float value)
			{
				engine::GameObject* object = target.Get();
				engine::GameObjectHandle targetHandle = Unknown103B8B80(object);
				engine::GameObject* targetObject = targetHandle.Get();
				if (targetObject == 0)
				{
					return false;
				}
				if (gAISystem->GetHeightmap() == 0)
				{
					return false;
				}
				Patrol(object, targetObject);
				return true;
			}

			// FUNCTION: ENGINE 0x101E3700
			bool CirclePatrolAction::Slot7(int arg, float value)
			{
				engine::GameObject* object = target.Get();
				engine::GameObjectHandle targetHandle = Unknown103B8B80(object);
				engine::GameObject* targetObject = targetHandle.Get();
				if (targetObject != 0)
				{
					if (unknown34)
					{
						if (Unknown103B84B0(object))
						{
							return false;
						}
						unknown34 = false;
					}
					if (Unknown103B8440(object))
					{
						Patrol(object, targetObject);
					}
				}
				return true;
			}

			// FUNCTION: ENGINE 0x101E2250
			void CirclePatrolAction::Slot6()
			{
				engine::GameObject* object = target.Get();
				if (object != 0)
				{
					FlyingConstraintsRequest request;
					SetFlyingContraintsMessage message(request);
					object->SendMessage(&message);
				}
			}

			// FUNCTION: ENGINE 0x101E1F90
			IntersectionCirclePatrolAction::IntersectionCirclePatrolAction(IntersectionCirclePatrolTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), link(newTrack), target(newTarget), unknown3C(0)
			{
				candidates.Create(0x80);
			}

			// FUNCTION: ENGINE 0x101E2040
			IntersectionCirclePatrolAction::~IntersectionCirclePatrolAction()
			{
			}

			// FUNCTION: ENGINE 0x101E2DB0
			void IntersectionCirclePatrolAction::Slot6()
			{
				engine::GameObject* object = target.Get();
				if (object != 0)
				{
					FlyingConstraintsRequest request;
					SetFlyingContraintsMessage message(request);
					object->SendMessage(&message);
				}
			}

			// FUNCTION: ENGINE 0x101E37D0
			bool IntersectionCirclePatrolAction::Slot5(int arg, float value)
			{
				engine::GameObject* object = target.Get();
				engine::GameObjectHandle targetHandle = Unknown103B8B80(object);
				engine::GameObject* targetObject = targetHandle.Get();
				if (targetObject == 0)
				{
					return false;
				}
				if (gAISystem->GetHeightmap() == 0)
				{
					return false;
				}
				return Patrol(object, targetObject, true);
			}

			// FUNCTION: ENGINE 0x101E3880
			bool IntersectionCirclePatrolAction::Slot7(int arg, float value)
			{
				engine::GameObject* object = target.Get();
				engine::GameObjectHandle targetHandle = Unknown103B8B80(object);
				engine::GameObject* targetObject = targetHandle.Get();
				if (targetObject == 0)
				{
					return false;
				}
				if (Unknown103B8440(object))
				{
					return Patrol(object, targetObject, false);
				}
				return true;
			}

			// FUNCTION: ENGINE 0x101E2140
			fight::Action* IntersectionCirclePatrolTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new IntersectionCirclePatrolAction(this, handle);
			}

			// ---- actions end
			template class fight::PropertyFloatConstRange<CirclePatrolTrack>;
			template class fight::PropertyIntConstRange<CirclePatrolTrack>;
			template class fight::TrackFactoryTemplate<CirclePatrolTrack>;
			template class fight::TrackFactoryCasterTemplate<CirclePatrolTrack>;
			template class fight::PropertyFloatConstRange<IntersectionCirclePatrolTrack>;
			template class fight::TrackFactoryTemplate<IntersectionCirclePatrolTrack>;
			template class fight::TrackFactoryCasterTemplate<IntersectionCirclePatrolTrack>;
			template class fight::PropertyFloatConstRange<CircleStrafeTrack>;
			template class fight::PropertyBool<CircleStrafeTrack>;
			template class fight::TrackFactoryTemplate<CircleStrafeTrack>;
			template class fight::TrackFactoryCasterTemplate<CircleStrafeTrack>;
		}
	}
}

template core::Link<proto::fightitems::ai::CirclePatrolTrack>::~Link();
template core::Link<proto::fightitems::ai::IntersectionCirclePatrolTrack>::~Link();
template core::Link<proto::fightitems::ai::CircleStrafeTrack>::~Link();
template proto::fightitems::ai::CirclePatrolTrack* core::Link<proto::fightitems::ai::CirclePatrolTrack>::Get() const;
template core::Link<proto::fightitems::ai::CirclePatrolTrack>::Link(proto::fightitems::ai::CirclePatrolTrack*);
template proto::fightitems::ai::IntersectionCirclePatrolTrack* core::Link<proto::fightitems::ai::IntersectionCirclePatrolTrack>::Get() const;
template core::Link<proto::fightitems::ai::IntersectionCirclePatrolTrack>::Link(proto::fightitems::ai::IntersectionCirclePatrolTrack*);
template proto::fightitems::ai::CircleStrafeTrack* core::Link<proto::fightitems::ai::CircleStrafeTrack>::Get() const;
template core::Link<proto::fightitems::ai::CircleStrafeTrack>::Link(proto::fightitems::ai::CircleStrafeTrack*);

namespace proto
{
	// FUNCTION: ENGINE 0x101E0250
	// NONMATCHING: the engine loads the inverse grid size once for both products (best 40 % by bytes)
#ifdef NONMATCHING
	void Heightmap::GetCell(int* cell, float x, float y, float z) const
	{
		float half = gridSize * engine::driving::gHalf;
		float cellX = (x - minVec.x) + half;
		float cellZ = (z - minVec.z) + half;
		cell[0] = (int)(inverseGridSize * cellX);
		cell[1] = (int)(inverseGridSize * cellZ);
	}
#endif

	// FUNCTION: ENGINE 0x101E02C0
	bool Heightmap::IsInside(int x, int z) const
	{
		if (x >= 0 && x < sizeX && z >= 0 && z < sizeY)
		{
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x101E05D0
	float Heightmap::GetRawHeight(int x, int z) const
	{
		return (float)data.begin[sizeY * x + z];
	}

	// FUNCTION: ENGINE 0x101E0C70
	float Heightmap::GetWindowMax(int x, int z, unsigned int size, bool invalidOutside) const
	{
		if (size == 0)
		{
			return GetHeight(x, z, invalidOutside);
		}
		float highest = GetHeight(x, z, invalidOutside);
		if ((size & 1) == 0)
		{
			unsigned int half = size >> 1;
			int row = z - half;
			int lastZ = (half - 1) + z;
			for (; row <= lastZ; row++)
			{
				for (int column = x - half + 1; column <= (int)(half + x); column++)
				{
					float height = GetHeight(column, row, invalidOutside);
					if (highest < height)
					{
						highest = height;
					}
				}
			}
		}
		else
		{
			unsigned int half = (size - 1) >> 1;
			int row = z - half;
			int lastZ = half + z;
			for (; row <= lastZ; row++)
			{
				for (int column = x - half; column <= (int)(x + half); column++)
				{
					float height = GetHeight(column, row, invalidOutside);
					if (highest < height)
					{
						highest = height;
					}
				}
			}
		}
		return highest;
	}

	// FUNCTION: ENGINE 0x101E0E00
	float Heightmap::SearchWindow(int* x, int* z, unsigned int size, float limit, int arg, bool flag) const
	{
		float highest = GetWindowMax(*x, *z, size, flag);
		if (highest < limit)
		{
			return highest;
		}
		return Unknown10394440(x, z, size, limit, highest, 1, arg, flag);
	}

	// FUNCTION: ENGINE 0x101E1260
	float Heightmap::SearchAround(int* x, int* z, float distance, float limit, int arg, bool flag) const
	{
		if (distance < gridSize)
		{
			return GetHeight(*x, *z, flag);
		}
		unsigned int size = (unsigned int)ceil(distance / gridSize);
		if ((size & 1) == 0)
		{
			size = size + 1;
		}
		return SearchWindow(x, z, size, limit, arg, flag);
	}

	// FUNCTION: ENGINE 0x101E11A0
	float Heightmap::GetMaxAround(int x, int z, float distance, bool invalidOutside) const
	{
		if (distance < gridSize)
		{
			return GetHeight(x, z, invalidOutside);
		}
		unsigned int size = (unsigned int)ceil(distance / gridSize);
		if ((size & 1) == 0)
		{
			size = size + 1;
		}
		return GetWindowMax(x, z, size, invalidOutside);
	}

	// FUNCTION: ENGINE 0x101E0A80
	float Heightmap::GetHeight(int x, int z, bool invalidOutside) const
	{
		if (x >= 0 && x < sizeX && z >= 0 && z < sizeY)
		{
			float raw = (float)data.begin[sizeY * x + z];
			if (raw > (float)sMaxRawHeight)
			{
				if (invalidOutside)
				{
					return (float)sInvalidHeight;
				}
			}
			else
			{
				return quantum * raw + minHeight;
			}
		}
		else if (invalidOutside)
		{
			return (float)sInvalidHeight;
		}
		return 0.0f;
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x101E13C0
// FUNCTION: ENGINE 0x101E14D0
// FUNCTION: ENGINE 0x1021D530
// FUNCTION: ENGINE 0x1021D560
// FUNCTION: ENGINE 0x1021D590
// FUNCTION: ENGINE 0x1021D5C0
// FUNCTION: ENGINE 0x1021D5D0
// FUNCTION: ENGINE 0x1021D600
// FUNCTION: ENGINE 0x1021D610
// FUNCTION: ENGINE 0x1021D640
// FUNCTION: ENGINE 0x1021D650
// FUNCTION: ENGINE 0x1021D680
// FUNCTION: ENGINE 0x1021D6B0
// FUNCTION: ENGINE 0x1021D6E0
// FUNCTION: ENGINE 0x1021D6F0
// FUNCTION: ENGINE 0x1021D720
// FUNCTION: ENGINE 0x1021D740
// FUNCTION: ENGINE 0x1021D750
// FUNCTION: ENGINE 0x1021D780
// FUNCTION: ENGINE 0x1021D7B0
// FUNCTION: ENGINE 0x1021D7C0
// FUNCTION: ENGINE 0x1021D7F0
// FUNCTION: ENGINE 0x1021D820
// FUNCTION: ENGINE 0x1021D830
// FUNCTION: ENGINE 0x1021D860
// FUNCTION: ENGINE 0x1021D880
// FUNCTION: ENGINE 0x1021E370
// FUNCTION: ENGINE 0x1021E3A0
// FUNCTION: ENGINE 0x1021E3C0
// FUNCTION: ENGINE 0x1021E3F0
// FUNCTION: ENGINE 0x1021E410
// FUNCTION: ENGINE 0x1021E440
// FUNCTION: ENGINE 0x1021E460
// FUNCTION: ENGINE 0x1021E4B0
// FUNCTION: ENGINE 0x1021E500
// FUNCTION: ENGINE 0x101E0670
// FUNCTION: ENGINE 0x101E0730
// FUNCTION: ENGINE 0x101E0740
// FUNCTION: ENGINE 0x101E07A0
// FUNCTION: ENGINE 0x101E0E80
// FUNCTION: ENGINE 0x101E0ED0
// FUNCTION: ENGINE 0x101E0FA0
// FUNCTION: ENGINE 0x101E0FB0
// FUNCTION: ENGINE 0x101E0FC0
// FUNCTION: ENGINE 0x101E0440
// FUNCTION: ENGINE 0x101E0510
// FUNCTION: ENGINE 0x101E0230
// FUNCTION: ENGINE 0x101E0300
// FUNCTION: ENGINE 0x101E03B0
// FUNCTION: ENGINE 0x101E03C0
// FUNCTION: ENGINE 0x101E0570
// FUNCTION: ENGINE 0x101E0580
// FUNCTION: ENGINE 0x101E0850
// FUNCTION: ENGINE 0x101E08A0
// FUNCTION: ENGINE 0x101E1130
// FUNCTION: ENGINE 0x101E1140
// FUNCTION: ENGINE 0x101E1520
// FUNCTION: ENGINE 0x101E1570
// FUNCTION: ENGINE 0x101E15F0
// FUNCTION: ENGINE 0x101E1650
// FUNCTION: ENGINE 0x101E1660
// FUNCTION: ENGINE 0x101E1670
// FUNCTION: ENGINE 0x101E2090
// FUNCTION: ENGINE 0x101E21C0
// FUNCTION: ENGINE 0x101E0080
// FUNCTION: ENGINE 0x101E03D0
// FUNCTION: ENGINE 0x101E0600
// FUNCTION: ENGINE 0x101E0F40

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x101E2190
// FUNCTION: ENGINE 0x101E2210
