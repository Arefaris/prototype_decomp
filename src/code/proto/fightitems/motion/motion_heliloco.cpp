// Fight items of the motion group: HeliLocoTrack (unit 0x10179BB0 - 0x1017A690; no assert path, the file name is a guess).
#include "code/proto/fightitems/motion/motion_heliloco.h"
#include "code/proto/fightitems/motion/motioncommon.h"
#include "code/choreo/rootdriver.h"
#include "code/choreo/deltatransform.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::Property** gHeliLocoTrackProperties;  // 0x112546E8

			// FUNCTION: ENGINE 0x10179BB0
			bool HeliLocoTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179BD0
			bool HeliLocoTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179BF0
			bool HeliLocoTrack::SetAcceleration(float newValue)
			{
				acceleration = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179C10
			bool HeliLocoTrack::SetVelocity(float newValue)
			{
				velocity = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179C30
			bool HeliLocoTrack::SetExtraFallingVelocity(float newValue)
			{
				extraFallingVelocity = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179C50
			bool HeliLocoTrack::SetTurnAcceleration(float newValue)
			{
				turnAcceleration = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10179C70
			bool HeliLocoTrack::SetTurnVelocity(float newValue)
			{
				turnVelocity = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10179C90
			bool HeliLocoTrack::SetMinimum(const math::Vector& newValue)
			{
				minimum.x = newValue.x;
				minimum.y = newValue.y;
				minimum.z = newValue.z;
				return true;
			}

			// FUNCTION: ENGINE 0x10179CB0
			bool HeliLocoTrack::SetMaximum(const math::Vector& newValue)
			{
				maximum.x = newValue.x;
				maximum.y = newValue.y;
				maximum.z = newValue.z;
				return true;
			}

			// FUNCTION: ENGINE 0x10179CD0
			bool HeliLocoTrack::SetTiltMax(float newValue)
			{
				tiltMax = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10179CF0
			bool HeliLocoTrack::SetTiltDampingConstant(float newValue)
			{
				tiltDampingConstant = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179D10
			bool HeliLocoTrack::SetTiltSpringConstant(float newValue)
			{
				tiltSpringConstant = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179D30
			bool HeliLocoTrack::SetVelocityToAngleFactor(float newValue)
			{
				velocityToAngleFactor = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179D50
			bool HeliLocoTrack::SetMaxWashEffectHeight(float newValue)
			{
				maxWashEffectHeight = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179D70
			bool HeliLocoTrack::SetWashEffectFrequency(float newValue)
			{
				washEffectFrequency = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179D90
			bool HeliLocoTrack::SetPriority(int newValue)
			{
				priority = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179DA0
			bool HeliLocoTrack::SetBlendInTime(float newValue)
			{
				blendInTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179DC0
			bool HeliLocoTrack::SetBlendOutTime(float newValue)
			{
				blendOutTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10179DE0
			fight::Property* HeliLocoTrack::GetProperty(int index)
			{
				return gHeliLocoTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10179E00
			void HeliLocoTrack::ClearProperties()
			{
				fight::FreePropertyList(&gHeliLocoTrackProperties);
			}

			// FUNCTION: ENGINE 0x10179E10
			HeliLocoTrack::HeliLocoTrack() : maximum(0.0f, 0.0f, 0.0f), minimum(0.0f, 0.0f, 0.0f), acceleration(1e+02f), blendInTime(0.1f), blendOutTime(0.1f), extraFallingVelocity(5.0f), maxWashEffectHeight(0.0f), tiltDampingConstant(1.5f), tiltMax(0.5235988f), tiltSpringConstant(3.0f), timeBegin(0.0f), timeEnd(-1.0f), turnAcceleration(0.0f), turnVelocity(0.0f), velocity(25.0f), velocityToAngleFactor(0.03f), washEffectFrequency(0.1f), priority(0)
			{
			}

			// FUNCTION: ENGINE 0x10179F10
			float HeliLocoTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10179F20
			float HeliLocoTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10179F30
			HeliLocoTrack::~HeliLocoTrack()
			{
			}

			// FUNCTION: ENGINE 0x1017A110
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void HeliLocoTrack::RegisterProperties()
			{
				if (gHeliLocoTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("timeBegin", &HeliLocoTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("timeEnd", &HeliLocoTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("acceleration", &HeliLocoTrack::SetAcceleration);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("velocity", &HeliLocoTrack::SetVelocity);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("extraFallingVelocity", &HeliLocoTrack::SetExtraFallingVelocity);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("turnAcceleration", &HeliLocoTrack::SetTurnAcceleration);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("turnVelocity", &HeliLocoTrack::SetTurnVelocity);
					properties[6] = property;
					property = new fight::PropertyVector<HeliLocoTrack>("minimum", &HeliLocoTrack::SetMinimum);
					properties[7] = property;
					property = new fight::PropertyVector<HeliLocoTrack>("maximum", &HeliLocoTrack::SetMaximum);
					properties[8] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("tiltMax", &HeliLocoTrack::SetTiltMax);
					properties[9] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("tiltDampingConstant", &HeliLocoTrack::SetTiltDampingConstant);
					properties[10] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("tiltSpringConstant", &HeliLocoTrack::SetTiltSpringConstant);
					properties[11] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("velocityToAngleFactor", &HeliLocoTrack::SetVelocityToAngleFactor);
					properties[12] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("maxWashEffectHeight", &HeliLocoTrack::SetMaxWashEffectHeight);
					properties[13] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("washEffectFrequency", &HeliLocoTrack::SetWashEffectFrequency);
					properties[14] = property;
					property = new fight::PropertyIntConstRange<HeliLocoTrack>("priority", &HeliLocoTrack::SetPriority);
					properties[15] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("blendInTime", &HeliLocoTrack::SetBlendInTime);
					properties[16] = property;
					property = new fight::PropertyFloatConstRange<HeliLocoTrack>("blendOutTime", &HeliLocoTrack::SetBlendOutTime);
					properties[17] = property;
					fight::RegisterPropertyList(properties, &gHeliLocoTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x1017A0E0
			fight::TrackFactory* CreateHeliLocoTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<HeliLocoTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x1017A5C0
			void RegisterHeliLocoTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<HeliLocoTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			// ---- actions begin
			// FUNCTION: ENGINE 0x100D2D10
			// NONMATCHING: the engine schedules the stores of the float members differently (57.8 %)
#ifdef NONMATCHING
			HeliLocoAction::HeliLocoAction(HeliLocoTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), link(newTrack), target(newTarget), driver(0), unknown30(0.0f), unknown34(0.0f), unknown38(0.0f), unknown3C(0.0f), unknown40(0.0f), unknown44(0.0f), unknown48(0.0f), unknown4C(0.0f), unknown50(0.0f), unknown54(0.0f), unknown58(0.0f), unknown5C(0.0f), unknown60(0.0f), unknown64(0.05f), unknown68(0.0f)
			{
			}
#endif

			// FUNCTION: ENGINE 0x100D2B30
			HeliLocoAction::~HeliLocoAction()
			{
				engine::ReleaseDriverCopy2(&driver);
			}

			// FUNCTION: ENGINE 0x100D3AB0
			fight::Action* HeliLocoTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new HeliLocoAction(this, handle);
			}

			// FUNCTION: ENGINE 0x100D2B70
			void HeliLocoAction::Slot6()
			{
				if (driver != 0)
				{
					static_cast<choreo::RootDriver*>(driver)->mDelta.Reset();
					engine::GameObject* object = target.Get();
					if (object != 0)
					{
						choreo::Puppet* puppet = engine::GetPuppet(object);
						if (puppet != 0)
						{
							puppet->RemoveDriver(driver, false);
						}
					}
				}
			}

			// FUNCTION: ENGINE 0x100D2E10
			bool HeliLocoAction::Slot5(int arg, float value)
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
				float blendIn = link.Get()->blendInTime;
				int priority = link.Get()->priority;
				float blendOut = link.Get()->blendOutTime;
				driver = new choreo::RootDriver;
				content::ObjectName driverName("heliFly", 1);
				driver->SetName(driverName);
				driver->AddRef();
				puppet->SetDriver(driver, choreo::gMinusOne, priority, 1.0f, blendIn, blendOut, choreo::gMinusOne);
				unknown30 = 0.0f;
				unknown68 = 0.0f;
				return true;
			}

			// FUNCTION: ENGINE 0x100D2890
			float HeliLocoTrack::GetAcceleration() const
			{
				return acceleration;
			}

			// FUNCTION: ENGINE 0x100D28A0
			float HeliLocoTrack::GetVelocity() const
			{
				return velocity;
			}

			// FUNCTION: ENGINE 0x100D28B0
			float HeliLocoTrack::GetExtraFallingVelocity() const
			{
				return extraFallingVelocity;
			}

			// FUNCTION: ENGINE 0x100D28C0
			float HeliLocoTrack::GetTurnAcceleration() const
			{
				return turnAcceleration;
			}

			// FUNCTION: ENGINE 0x100D28D0
			float HeliLocoTrack::GetTurnVelocity() const
			{
				return turnVelocity;
			}

			// FUNCTION: ENGINE 0x100D28E0
			math::Vector HeliLocoTrack::GetMinimum() const
			{
				return minimum;
			}

			// FUNCTION: ENGINE 0x100D2900
			math::Vector HeliLocoTrack::GetMaximum() const
			{
				return maximum;
			}

			// FUNCTION: ENGINE 0x100D2920
			float HeliLocoTrack::GetTiltMax() const
			{
				return tiltMax;
			}

			// FUNCTION: ENGINE 0x100D2930
			float HeliLocoTrack::GetTiltDampingConstant() const
			{
				return tiltDampingConstant;
			}

			// FUNCTION: ENGINE 0x100D2940
			float HeliLocoTrack::GetTiltSpringConstant() const
			{
				return tiltSpringConstant;
			}

			// FUNCTION: ENGINE 0x100D2950
			float HeliLocoTrack::GetVelocityToAngleFactor() const
			{
				return velocityToAngleFactor;
			}

			// FUNCTION: ENGINE 0x100D2960
			float HeliLocoTrack::GetMaxWashEffectHeight() const
			{
				return maxWashEffectHeight;
			}

			// FUNCTION: ENGINE 0x100D2970
			float HeliLocoTrack::GetWashEffectFrequency() const
			{
				return washEffectFrequency;
			}

			// FUNCTION: ENGINE 0x100D2980
			int HeliLocoTrack::GetPriority() const
			{
				return priority;
			}

			// FUNCTION: ENGINE 0x100D2990
			float HeliLocoTrack::GetBlendInTime() const
			{
				return blendInTime;
			}

			// FUNCTION: ENGINE 0x100D29A0
			float HeliLocoTrack::GetBlendOutTime() const
			{
				return blendOutTime;
			}

			// ---- actions end
			template class fight::PropertyFloatConstRange<HeliLocoTrack>;
			template class fight::PropertyVector<HeliLocoTrack>;
			template class fight::PropertyIntConstRange<HeliLocoTrack>;
			template class fight::TrackFactoryTemplate<HeliLocoTrack>;
			template class fight::TrackFactoryCasterTemplate<HeliLocoTrack>;

			// FUNCTION: ENGINE 0x100D2CF0
			int HeliLocoAction::Unknown100D2CF0()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D2D00
			int HeliLocoAction::Unknown100D2D00()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D29F0
			void Unknown100D29F0()
			{
			}

			// FUNCTION: ENGINE 0x100D2A00
			void Unknown100D2A00()
			{
			}
		}
	}
}

// Explicit instance of the track link's constructor (the engine keeps a copy):
template core::Link<proto::fightitems::motion::HeliLocoTrack>::Link(proto::fightitems::motion::HeliLocoTrack*);

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x100D2A20
// FUNCTION: ENGINE 0x100D2A90
// FUNCTION: ENGINE 0x100D2AC0
// FUNCTION: ENGINE 0x100D2DE0
// FUNCTION: ENGINE 0x10179F40
// FUNCTION: ENGINE 0x10179F70
// FUNCTION: ENGINE 0x10179F80
// FUNCTION: ENGINE 0x10179FB0
// FUNCTION: ENGINE 0x10179FE0
// FUNCTION: ENGINE 0x1017A010
// FUNCTION: ENGINE 0x1017A020
// FUNCTION: ENGINE 0x1017A050
// FUNCTION: ENGINE 0x1017A070
// FUNCTION: ENGINE 0x1017A080
// FUNCTION: ENGINE 0x1017A0B0
// FUNCTION: ENGINE 0x1017A0D0
// FUNCTION: ENGINE 0x1017A5F0
// FUNCTION: ENGINE 0x1017A620
// FUNCTION: ENGINE 0x1017A640
