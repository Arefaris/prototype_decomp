// Fight items of the motion group: SlowMotionTrack (unit 0x101B3980 - 0x101B3FC0; no assert path, the file name is a guess).
#include "code/proto/fightitems/motion/motion_slowmotion.h"
#include "code/engine/driving/carattributes.h"
#include "code/engine/fight/fightcommon.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::Property** gSlowMotionTrackProperties;  // 0x11254ADC

			// FUNCTION: ENGINE 0x101B3980
			bool SlowMotionTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101B39A0
			bool SlowMotionTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101B39C0
			bool SlowMotionTrack::SetSimulationRate(float newValue)
			{
				simulationRate = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101B39E0
			bool SlowMotionTrack::SetFadeInTime(float newValue)
			{
				fadeInTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101B3A00
			bool SlowMotionTrack::SetSimulationDuration(float newValue)
			{
				simulationDuration = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101B3A20
			bool SlowMotionTrack::SetFadeOutTime(float newValue)
			{
				fadeOutTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101B3A40
			bool SlowMotionTrack::SetRealTime(bool newValue)
			{
				realTime = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101B3A50
			bool SlowMotionTrack::SetAbortOnEnd(bool newValue)
			{
				abortOnEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x101B3A60
			fight::Property* SlowMotionTrack::GetProperty(int index)
			{
				return gSlowMotionTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x101B3A80
			void SlowMotionTrack::ClearProperties()
			{
				fight::FreePropertyList(&gSlowMotionTrackProperties);
			}

			// FUNCTION: ENGINE 0x101B3A90
			SlowMotionTrack::SlowMotionTrack() : fadeInTime(1.0f), fadeOutTime(1.0f), simulationDuration(-1.0f), simulationRate(0.5f), timeBegin(0.0f), timeEnd(-1.0f), abortOnEnd(true), realTime(false)
			{
				unknownC = 1;
			}

			// FUNCTION: ENGINE 0x101B3B00
			float SlowMotionTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x101B3B10
			float SlowMotionTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x101B3B20
			SlowMotionTrack::~SlowMotionTrack()
			{
			}

			// FUNCTION: ENGINE 0x101B3CA0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void SlowMotionTrack::RegisterProperties()
			{
				if (gSlowMotionTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<SlowMotionTrack>("timeBegin", &SlowMotionTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<SlowMotionTrack>("timeEnd", &SlowMotionTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<SlowMotionTrack>("simulationRate", &SlowMotionTrack::SetSimulationRate);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<SlowMotionTrack>("fadeInTime", &SlowMotionTrack::SetFadeInTime);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<SlowMotionTrack>("simulationDuration", &SlowMotionTrack::SetSimulationDuration);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<SlowMotionTrack>("fadeOutTime", &SlowMotionTrack::SetFadeOutTime);
					properties[5] = property;
					property = new fight::PropertyBool<SlowMotionTrack>("realTime", &SlowMotionTrack::SetRealTime);
					properties[6] = property;
					property = new fight::PropertyBool<SlowMotionTrack>("abortOnEnd", &SlowMotionTrack::SetAbortOnEnd);
					properties[7] = property;
					fight::RegisterPropertyList(properties, &gSlowMotionTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x101B3C70
			fight::TrackFactory* CreateSlowMotionTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<SlowMotionTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x101B3EF0
			void RegisterSlowMotionTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<SlowMotionTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			// ---- actions begin
			// FUNCTION: ENGINE 0x10116340
			SlowMotionAction::SlowMotionAction(SlowMotionTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xA00), link(newTrack), target(newTarget), request(-1), elapsed(0.0f)
			{
				float fade = newTrack->fadeInTime;
				fadeInTime = (fade > 0.0f) ? fade : 0.0f;
				if (link.object->simulationDuration >= 0.0f)
				{
					SetFlag(0x800, false);
					SetFlag(0x400, link.object->abortOnEnd);
				}
			}

			// FUNCTION: ENGINE 0x101162A0
			SlowMotionAction::~SlowMotionAction()
			{
			}

			// FUNCTION: ENGINE 0x10116430
			bool SlowMotionAction::Slot5(int arg, float value)
			{
				if (link.object == 0)
				{
					return false;
				}
				float hold = link.object->simulationDuration;
				hold = (hold > 0.0f) ? hold : 0.0f;
				SlowMotionRequest params(hold, link.object->realTime, link.object->fadeOutTime, link.object->fadeInTime, link.object->simulationRate);
				request = gSlowMotionManager->Request(&params);
				return request >= 0 && (HasFlag11() || Notifies());
			}

			// FUNCTION: ENGINE 0x101161A0
			void SlowMotionAction::Slot6()
			{
				if (request >= 0)
				{
					gSlowMotionManager->End(request, true);
				}
			}

			// FUNCTION: ENGINE 0x101164F0
			bool SlowMotionAction::Slot7(int arg, float value)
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
				if (request < 0)
				{
					return false;
				}
				bool result = true;
				if (link.object->Slot10() > 0.0f)
				{
					float scalar = object->behaviours.updateTimeScalar;
					if (scalar > choreo::gZero)
					{
						value = (engine::driving::gOne / scalar) * value;
					}
					elapsed = elapsed + value;
					if (elapsed >= fadeInTime)
					{
						result = gSlowMotionManager->Advance(request, value);
					}
				}
				return result;
			}

			// FUNCTION: ENGINE 0x101165E0
			fight::Action* SlowMotionTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new SlowMotionAction(this, handle);
			}

			// ---- actions end
			template class fight::PropertyFloatConstRange<SlowMotionTrack>;
			template class fight::PropertyBool<SlowMotionTrack>;
			template class fight::TrackFactoryTemplate<SlowMotionTrack>;
			template class fight::TrackFactoryCasterTemplate<SlowMotionTrack>;

			// FUNCTION: ENGINE 0x10116320
			int SlowMotionAction::Unknown10116320()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x10116330
			int SlowMotionAction::Unknown10116330()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x10116180
			float SlowMotionAction::Unknown10116180()
			{
				return *(float*)((char*)this + 0xC);
			}

			// FUNCTION: ENGINE 0x10116190
			float SlowMotionAction::Unknown10116190()
			{
				return *(float*)((char*)this + 0x2C);
			}
		}
	}
}

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// FUNCTION: ENGINE 0x101160C0
			float SlowMotionTrack::GetSimulationRate() const
			{
				return simulationRate;
			}

			// FUNCTION: ENGINE 0x101160D0
			float SlowMotionTrack::GetFadeInTime() const
			{
				return fadeInTime;
			}

			// FUNCTION: ENGINE 0x101160E0
			float SlowMotionTrack::GetSimulationDuration() const
			{
				return simulationDuration;
			}

			// FUNCTION: ENGINE 0x101160F0
			float SlowMotionTrack::GetFadeOutTime() const
			{
				return fadeOutTime;
			}

			// FUNCTION: ENGINE 0x10116100
			bool SlowMotionTrack::GetRealTime() const
			{
				return realTime;
			}

			// FUNCTION: ENGINE 0x10116110
			bool SlowMotionTrack::GetAbortOnEnd() const
			{
				return abortOnEnd;
			}
		}
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x101B3B30
// FUNCTION: ENGINE 0x101B3B60
// FUNCTION: ENGINE 0x101B3B70
// FUNCTION: ENGINE 0x101B3BA0
// FUNCTION: ENGINE 0x101B3BD0
// FUNCTION: ENGINE 0x101B3C00
// FUNCTION: ENGINE 0x101B3C10
// FUNCTION: ENGINE 0x101B3C40
// FUNCTION: ENGINE 0x101B3C60
// FUNCTION: ENGINE 0x101B3F20
// FUNCTION: ENGINE 0x101B3F50
// FUNCTION: ENGINE 0x101B3F70
// FUNCTION: ENGINE 0x10116200
// FUNCTION: ENGINE 0x10116230
// FUNCTION: ENGINE 0x10116400
// FUNCTION: ENGINE 0x101161D0
