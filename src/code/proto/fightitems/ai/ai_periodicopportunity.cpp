// Fight items of the ai group: PeriodicOpportunityTrack, DelayedSequenceTrack (unit 0x10244160 - 0x10244F30; no assert path, the file name is a guess).
#include "code/proto/fightitems/ai/ai_periodicopportunity.h"
#include "code/engine/fight/fightcommon.h"
#include "code/engine/fight/lodactions.h"
#include "code/math/random.h"

namespace fight
{
	// 0x111BBD5C: the random generator of the fight code
	extern math::Random* gFightRandom;
}

namespace proto
{
	namespace fightitems
	{
		namespace ai
		{
			fight::Property** gPeriodicOpportunityTrackProperties;  // 0x11255B30

			// FUNCTION: ENGINE 0x10244160
			bool PeriodicOpportunityTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10244180
			bool PeriodicOpportunityTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102441A0
			bool PeriodicOpportunityTrack::SetTimeHook(float newValue)
			{
				timeHook = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102441C0
			bool PeriodicOpportunityTrack::SetPeriod(float newValue)
			{
				period = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102441E0
			fight::BranchHolder* PeriodicOpportunityTrack::SetBranch()
			{
				return &branch;
			}

			// FUNCTION: ENGINE 0x102441F0
			bool PeriodicOpportunityTrack::SetPriority(int newValue)
			{
				priority = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10244200
			fight::ConditionList* PeriodicOpportunityTrack::SetConditions()
			{
				return &conditions;
			}

			// FUNCTION: ENGINE 0x102442D0
			fight::Property* PeriodicOpportunityTrack::GetProperty(int index)
			{
				return gPeriodicOpportunityTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x102442F0
			void PeriodicOpportunityTrack::ClearProperties()
			{
				fight::FreePropertyList(&gPeriodicOpportunityTrackProperties);
			}

			// FUNCTION: ENGINE 0x10244300
			PeriodicOpportunityTrack::PeriodicOpportunityTrack() : branch(0), period(0.0f), timeBegin(0.0f), timeEnd(-1.0f), timeHook(0.0f), priority(0)
			{
				unknownC = 1;
			}

			// FUNCTION: ENGINE 0x10244370
			float PeriodicOpportunityTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10244380
			float PeriodicOpportunityTrack::Slot10() const
			{
				return -1.0f;
			}

			// FUNCTION: ENGINE 0x10244390
			PeriodicOpportunityTrack::~PeriodicOpportunityTrack()
			{
			}

			// FUNCTION: ENGINE 0x10244930
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void PeriodicOpportunityTrack::RegisterProperties()
			{
				if (gPeriodicOpportunityTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<PeriodicOpportunityTrack>("timeBegin", &PeriodicOpportunityTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<PeriodicOpportunityTrack>("timeEnd", &PeriodicOpportunityTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<PeriodicOpportunityTrack>("timeHook", &PeriodicOpportunityTrack::SetTimeHook);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<PeriodicOpportunityTrack>("period", &PeriodicOpportunityTrack::SetPeriod);
					properties[3] = property;
					property = new fight::PropertyBranch<PeriodicOpportunityTrack>("branch", &PeriodicOpportunityTrack::SetBranch);
					properties[4] = property;
					property = new fight::PropertyIntConstRange<PeriodicOpportunityTrack>("priority", &PeriodicOpportunityTrack::SetPriority);
					properties[5] = property;
					property = new fight::PropertyConditionGroup<PeriodicOpportunityTrack>("conditions", &PeriodicOpportunityTrack::SetConditions);
					properties[6] = property;
					fight::RegisterPropertyList(properties, &gPeriodicOpportunityTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x102448D0
			fight::TrackFactory* CreatePeriodicOpportunityTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<PeriodicOpportunityTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10244D90
			void RegisterPeriodicOpportunityTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<PeriodicOpportunityTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gDelayedSequenceTrackProperties;  // 0x11255B34

			// FUNCTION: ENGINE 0x10244210
			bool DelayedSequenceTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10244230
			bool DelayedSequenceTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10244250
			bool DelayedSequenceTrack::SetMinDelay(float newValue)
			{
				minDelay = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10244270
			bool DelayedSequenceTrack::SetMaxDelay(float newValue)
			{
				maxDelay = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10244290
			bool DelayedSequenceTrack::SetForceSequenceWhenNotBusy(bool newValue)
			{
				forceSequenceWhenNotBusy = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102442A0
			fight::BranchHolder* DelayedSequenceTrack::SetBranch()
			{
				return &branch;
			}

			// FUNCTION: ENGINE 0x102442B0
			bool DelayedSequenceTrack::SetPriority(int newValue)
			{
				priority = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102442C0
			fight::ConditionList* DelayedSequenceTrack::SetConditions()
			{
				return &conditions;
			}

			// FUNCTION: ENGINE 0x102443C0
			fight::Property* DelayedSequenceTrack::GetProperty(int index)
			{
				return gDelayedSequenceTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x102443E0
			void DelayedSequenceTrack::ClearProperties()
			{
				fight::FreePropertyList(&gDelayedSequenceTrackProperties);
			}

			// FUNCTION: ENGINE 0x102443F0
			DelayedSequenceTrack::DelayedSequenceTrack() : branch(0), maxDelay(0.0f), minDelay(0.0f), timeBegin(0.0f), timeEnd(-1.0f), priority(0), forceSequenceWhenNotBusy(false)
			{
			}

			// FUNCTION: ENGINE 0x10244460
			float DelayedSequenceTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10244470
			float DelayedSequenceTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10244480
			DelayedSequenceTrack::~DelayedSequenceTrack()
			{
			}

			// FUNCTION: ENGINE 0x10244B40
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void DelayedSequenceTrack::RegisterProperties()
			{
				if (gDelayedSequenceTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<DelayedSequenceTrack>("timeBegin", &DelayedSequenceTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<DelayedSequenceTrack>("timeEnd", &DelayedSequenceTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<DelayedSequenceTrack>("minDelay", &DelayedSequenceTrack::SetMinDelay);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<DelayedSequenceTrack>("maxDelay", &DelayedSequenceTrack::SetMaxDelay);
					properties[3] = property;
					property = new fight::PropertyBool<DelayedSequenceTrack>("forceSequenceWhenNotBusy", &DelayedSequenceTrack::SetForceSequenceWhenNotBusy);
					properties[4] = property;
					property = new fight::PropertyBranch<DelayedSequenceTrack>("branch", &DelayedSequenceTrack::SetBranch);
					properties[5] = property;
					property = new fight::PropertyIntConstRange<DelayedSequenceTrack>("priority", &DelayedSequenceTrack::SetPriority);
					properties[6] = property;
					property = new fight::PropertyConditionGroup<DelayedSequenceTrack>("conditions", &DelayedSequenceTrack::SetConditions);
					properties[7] = property;
					fight::RegisterPropertyList(properties, &gDelayedSequenceTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10244900
			fight::TrackFactory* CreateDelayedSequenceTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<DelayedSequenceTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10244DC0
			void RegisterDelayedSequenceTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<DelayedSequenceTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			// ---- actions begin

			// FUNCTION: ENGINE 0x102066F0
			PeriodicOpportunityAction::PeriodicOpportunityAction(fight::Track* newListener, PeriodicOpportunityTrack* newTrack, float newDuration, float newHook, fight::Branch* newBranch, int newPriority, fight::Sequencer* newParent, core::IRefCount* newOwner) : fight::Action(0x600), watch(newListener), link(newTrack), duration(newDuration), hook(newHook), branchWatch(newBranch), priority(newPriority), parent(newParent), owner(0), first(0), second(0), elapsed(0.0f), started(0)
			{
				engine::AssignRefCounted(&owner, newOwner);
			}

			// FUNCTION: ENGINE 0x102064E0
			PeriodicOpportunityAction::~PeriodicOpportunityAction()
			{
				core::SafeReleaseRef(owner);
			}

			// FUNCTION: ENGINE 0x10206360
			bool PeriodicOpportunityAction::Slot5(int arg, float value)
			{
				first = arg - 1;
				second = arg - 1;
				SetFlag(0x800 << first, true);
				SetFlag(0x800 << second, true);
				return true;
			}

			// FUNCTION: ENGINE 0x10206560
			void PeriodicOpportunityAction::Slot6()
			{
				if (hook < 0.0f)
				{
					fight::Branch* branch = started.branch;
					if (branch != 0)
					{
						branch->Slot11(parent, owner, priority);
					}
				}
			}

			// FUNCTION: ENGINE 0x10206820
			bool PeriodicOpportunityAction::Slot7(int arg, float value)
			{
				if (link.object == 0)
				{
					return false;
				}
				float limit = duration;
				float hookTime = hook;
				if (first == arg)
				{
					if (started.branch == 0 && (limit < 0.0f || elapsed <= limit) && branchWatch.branch != 0)
					{
						fight::ConditionList* conditions = &link.object->conditions;
						bool pass = true;
						if (conditions != 0)
						{
							int listener = (int)watch.track;
							pass = conditions->Evaluate(listener, (int)parent, (int)owner, 0);
						}
						if (pass)
						{
							fight::Branch* branch = branchWatch.branch->Slot10(parent, owner, 0, 0);
							if (branch != 0 && branch != parent->track)
							{
								started.Assign(branch);
							}
						}
					}
					elapsed = elapsed + value;
				}
				if (second == arg && hookTime >= 0.0f && started.branch != 0 && elapsed >= hookTime)
				{
					started.branch->Slot11(parent, owner, priority);
					return false;
				}
				return limit < 0.0f || limit >= elapsed || started.branch != 0;
			}

			// FUNCTION: ENGINE 0x10206980
			fight::Action* PeriodicOpportunityAction::Slot8(fight::Action* other, core::IRefCount* effect, core::IRefCount* newOwner)
			{
				if (other == 0)
				{
					PeriodicOpportunityTrack* track = link.object;
					if (track == 0)
					{
						return 0;
					}
					fight::Track* listener = watch.track;
					other = track->CreateAction(listener, effect, newOwner);
				}
				PeriodicOpportunityAction* copy = (PeriodicOpportunityAction*)other;
				copy->first = first;
				copy->second = second;
				copy->elapsed = elapsed;
				fight::BranchWatch* target = &copy->started;
				fight::Branch* branch = started.branch;
				if (branch != target->branch)
				{
					if (target->branch != 0)
					{
						target->branch->Unregister(target);
					}
					target->branch = branch;
					if (branch != 0)
					{
						branch->Register(target);
					}
				}
				return fight::Action::Slot8(other, effect, newOwner);
			}

			// FUNCTION: ENGINE 0x10206C40
			fight::Action* PeriodicOpportunityTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				float begin = timeBegin;
				float end = timeEnd;
				float length = end - begin;
				float hookTime = timeHook - begin;
				if (hookTime < 0.0f && 0.0f <= timeHook)
				{
					hookTime = 0.0f;
				}
				return new PeriodicOpportunityAction(listener, this, length, hookTime, branch.GetBranch(), priority, (fight::Sequencer*)effect, owner);
			}

			// FUNCTION: ENGINE 0x10206270
			// NONMATCHING: the engine's inline expansion of the generator step keeps the second state by reference (its pointer in edx), ours addresses it directly, best 23 %
#ifdef NONMATCHING
			float FightRandomRange(float low, float high)
			{
				return (high - low) * fight::gFightRandom->NextFloat01() + low;
			}
#endif

			// FUNCTION: ENGINE 0x10206A30
			DelayedSequenceAction::DelayedSequenceAction(DelayedSequenceTrack* newTrack, engine::GameObjectHandle newTarget, int newEffect, fight::Track* newListener, core::IRefCount* newOwner) : fight::Action(0xE00), effect(newEffect), owner(0), listener(newListener), link(newTrack), target(newTarget)
			{
				engine::AssignRefCounted(&owner, newOwner);
			}

			// FUNCTION: ENGINE 0x102065C0
			DelayedSequenceAction::~DelayedSequenceAction()
			{
				core::SafeReleaseRef(owner);
			}

			// FUNCTION: ENGINE 0x102062F0
			void DelayedSequenceAction::Slot6()
			{
			}

			// FUNCTION: ENGINE 0x10206B10
			bool DelayedSequenceAction::Slot5(int arg, float value)
			{
				if (link.object == 0)
				{
					return false;
				}
				float high = link.Get()->maxDelay;
				float low = link.Get()->minDelay;
				delay = FightRandomRange(low, high);
				return true;
			}

			// FUNCTION: ENGINE 0x10206B50
			bool DelayedSequenceAction::Slot7(int arg, float value)
			{
				if (link.object == 0)
				{
					return false;
				}
				if (!target.IsValid())
				{
					return false;
				}
				fight::Branch* branch = link.Get()->branch.GetBranch();
				if (branch == 0)
				{
					return false;
				}
				delay = delay - value;
				if (link.Get()->forceSequenceWhenNotBusy || delay < 0.0f)
				{
					int currentListener = (int)listener.track;
					int currentOwner = (int)owner;
					if (link.Get()->conditions.Evaluate(currentListener, effect, currentOwner, 0))
					{
						fight::Branch* started = branch->Slot10((fight::Sequencer*)effect, owner, 0, false);
						if (started != 0)
						{
							started->Slot11((fight::Sequencer*)effect, owner, link.Get()->priority);
						}
					}
				}
				return true;
			}

			// FUNCTION: ENGINE 0x10206D00
			fight::Action* DelayedSequenceTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new DelayedSequenceAction(this, handle, (int)effect, listener, owner);
			}

			// ---- actions end
			template class fight::PropertyFloatConstRange<PeriodicOpportunityTrack>;
			template class fight::PropertyBranch<PeriodicOpportunityTrack>;
			template class fight::PropertyIntConstRange<PeriodicOpportunityTrack>;
			template class fight::PropertyConditionGroup<PeriodicOpportunityTrack>;
			template class fight::TrackFactoryTemplate<PeriodicOpportunityTrack>;
			template class fight::TrackFactoryCasterTemplate<PeriodicOpportunityTrack>;
			template class fight::PropertyFloatConstRange<DelayedSequenceTrack>;
			template class fight::PropertyBool<DelayedSequenceTrack>;
			template class fight::PropertyBranch<DelayedSequenceTrack>;
			template class fight::PropertyIntConstRange<DelayedSequenceTrack>;
			template class fight::PropertyConditionGroup<DelayedSequenceTrack>;
			template class fight::TrackFactoryTemplate<DelayedSequenceTrack>;
			template class fight::TrackFactoryCasterTemplate<DelayedSequenceTrack>;

			// FUNCTION: ENGINE 0x102063F0
			int PeriodicOpportunityAction::Unknown102063F0()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x10206450
			int PeriodicOpportunityAction::Unknown10206450()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x102064B0
			int PeriodicOpportunityAction::Unknown102064B0()
			{
				return *(int*)((char*)this + 0x8);
			}
		}

	// FUNCTION: ENGINE 0x102061F0
	void RegisterAt102061F0Factories(fight::TrackRegistry* a0)
	{}
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10206AE0
// FUNCTION: ENGINE 0x102067F0
// FUNCTION: ENGINE 0x102444B0
// FUNCTION: ENGINE 0x102444E0
// FUNCTION: ENGINE 0x10244510
// FUNCTION: ENGINE 0x10244520
// FUNCTION: ENGINE 0x10244550
// FUNCTION: ENGINE 0x10244560
// FUNCTION: ENGINE 0x10244590
// FUNCTION: ENGINE 0x102445C0
// FUNCTION: ENGINE 0x102445F0
// FUNCTION: ENGINE 0x10244600
// FUNCTION: ENGINE 0x10244630
// FUNCTION: ENGINE 0x10244650
// FUNCTION: ENGINE 0x10244680
// FUNCTION: ENGINE 0x102446A0
// FUNCTION: ENGINE 0x102446B0
// FUNCTION: ENGINE 0x102446E0
// FUNCTION: ENGINE 0x10244700
// FUNCTION: ENGINE 0x10244730
// FUNCTION: ENGINE 0x10244760
// FUNCTION: ENGINE 0x10244770
// FUNCTION: ENGINE 0x102447A0
// FUNCTION: ENGINE 0x102447C0
// FUNCTION: ENGINE 0x102447D0
// FUNCTION: ENGINE 0x10244800
// FUNCTION: ENGINE 0x10244820
// FUNCTION: ENGINE 0x10244850
// FUNCTION: ENGINE 0x10244870
// FUNCTION: ENGINE 0x10244880
// FUNCTION: ENGINE 0x102448B0
// FUNCTION: ENGINE 0x10244DF0
// FUNCTION: ENGINE 0x10244E20
// FUNCTION: ENGINE 0x10244E40
// FUNCTION: ENGINE 0x10244E70
// FUNCTION: ENGINE 0x10244E90
// FUNCTION: ENGINE 0x10244EE0
// FUNCTION: ENGINE 0x10201450
// FUNCTION: ENGINE 0x10205140
// FUNCTION: ENGINE 0x10206340
