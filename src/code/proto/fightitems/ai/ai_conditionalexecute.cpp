// Fight items of the ai group: ConditionalExecuteTrack (unit 0x10226DB0 - 0x102272B0; no assert path, the file name is a guess).
#include "code/proto/fightitems/ai/ai_conditionalexecute.h"

namespace proto
{
	namespace fightitems
	{
		namespace ai
		{
			fight::Property** gConditionalExecuteTrackProperties;  // 0x112558F0

			// FUNCTION: ENGINE 0x10226DB0
			bool ConditionalExecuteTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10226DD0
			bool ConditionalExecuteTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10226DF0
			fight::BranchHolder* ConditionalExecuteTrack::SetBranch()
			{
				return &branch;
			}

			// FUNCTION: ENGINE 0x10226E00
			fight::ConditionList* ConditionalExecuteTrack::SetConditions()
			{
				return &conditions;
			}

			// FUNCTION: ENGINE 0x10226E10
			fight::Property* ConditionalExecuteTrack::GetProperty(int index)
			{
				return gConditionalExecuteTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10226E30
			void ConditionalExecuteTrack::ClearProperties()
			{
				fight::FreePropertyList(&gConditionalExecuteTrackProperties);
			}

			// FUNCTION: ENGINE 0x10226E40
			ConditionalExecuteTrack::ConditionalExecuteTrack() : branch(0), timeBegin(0.0f), timeEnd(-1.0f)
			{
			}

			// FUNCTION: ENGINE 0x10226E90
			float ConditionalExecuteTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10226EA0
			float ConditionalExecuteTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10226EB0
			ConditionalExecuteTrack::~ConditionalExecuteTrack()
			{
			}

			// FUNCTION: ENGINE 0x10227090
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void ConditionalExecuteTrack::RegisterProperties()
			{
				if (gConditionalExecuteTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<ConditionalExecuteTrack>("timeBegin", &ConditionalExecuteTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<ConditionalExecuteTrack>("timeEnd", &ConditionalExecuteTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyBranch<ConditionalExecuteTrack>("branch", &ConditionalExecuteTrack::SetBranch);
					properties[2] = property;
					property = new fight::PropertyConditionGroup<ConditionalExecuteTrack>("conditions", &ConditionalExecuteTrack::SetConditions);
					properties[3] = property;
					fight::RegisterPropertyList(properties, &gConditionalExecuteTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10227060
			fight::TrackFactory* CreateConditionalExecuteTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<ConditionalExecuteTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x102271E0
			void RegisterConditionalExecuteTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<ConditionalExecuteTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			// ---- actions begin

			// FUNCTION: ENGINE 0x101E8700
			ConditionalExecuteAction::ConditionalExecuteAction(fight::Track* newListener, ConditionalExecuteTrack* newTrack, int newEffect, core::IRefCount* newOwner) : fight::Action(0xFFFFFF20), watch(newListener), link(newTrack), effect(newEffect), owner(0), active(false)
			{
				engine::AssignRefCounted(&owner, newOwner);
			}

			// FUNCTION: ENGINE 0x101E8630
			ConditionalExecuteAction::~ConditionalExecuteAction()
			{
				core::SafeReleaseRef(owner);
				sequencer.End();
			}

			// FUNCTION: ENGINE 0x101E8560
			fight::Sequencer* ConditionalExecuteAction::GetChild()
			{
				return &sequencer;
			}

			// FUNCTION: ENGINE 0x101E8570
			void ConditionalExecuteAction::Slot6()
			{
				sequencer.Reset();
			}

			// FUNCTION: ENGINE 0x101E87E0
			bool ConditionalExecuteAction::Slot5(int arg, float value)
			{
				if (link.object == 0)
				{
					return false;
				}
				if (link.object->branch.GetBranch() == 0)
				{
					return false;
				}
				active = false;
				return true;
			}

			// FUNCTION: ENGINE 0x101E8810
			// EQUIVALENT: scheduling of the argument loads and the register of the branch holder address, and the block order of the inactive exit; the same calls with the same arguments (44.6 %)
			bool ConditionalExecuteAction::Slot7(int arg, float value)
			{
				if (link.object == 0)
				{
					return false;
				}
				fight::ConditionList* conditions = &link.object->conditions;
				if (conditions == 0 || conditions->Evaluate((int)watch.track, effect, (int)owner, 0))
				{
					if (!active)
					{
						fight::Branch* branch = link.object->branch.GetBranch();
						fight::Branch* started = branch->Slot10((fight::Sequencer*)effect, owner, 0, false);
						if (started != 0)
						{
							active = sequencer.SetPending(started, effect, owner, 0);
							return true;
						}
					}
					return true;
				}
				if (!active)
				{
					return true;
				}
				sequencer.Reset();
				active = false;
				return true;
			}

			// FUNCTION: ENGINE 0x101E88C0
			fight::Action* ConditionalExecuteTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				return new ConditionalExecuteAction(listener, this, (int)effect, owner);
			}

			// ---- actions end
			template class fight::PropertyFloatConstRange<ConditionalExecuteTrack>;
			template class fight::PropertyBranch<ConditionalExecuteTrack>;
			template class fight::PropertyConditionGroup<ConditionalExecuteTrack>;
			template class fight::TrackFactoryTemplate<ConditionalExecuteTrack>;
			template class fight::TrackFactoryCasterTemplate<ConditionalExecuteTrack>;

			// FUNCTION: ENGINE 0x101E86E0
			int ConditionalExecuteAction::Unknown101E86E0()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x101E86F0
			int ConditionalExecuteAction::Unknown101E86F0()
			{
				return *(int*)((char*)this + 0x0);
			}
		}
	}
}

template core::Link<proto::fightitems::ai::ConditionalExecuteTrack>::~Link();
template proto::fightitems::ai::ConditionalExecuteTrack* core::Link<proto::fightitems::ai::ConditionalExecuteTrack>::Get() const;
template core::Link<proto::fightitems::ai::ConditionalExecuteTrack>::Link(proto::fightitems::ai::ConditionalExecuteTrack*);

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10226EE0
// FUNCTION: ENGINE 0x10226F10
// FUNCTION: ENGINE 0x10226F20
// FUNCTION: ENGINE 0x10226F50
// FUNCTION: ENGINE 0x10226F80
// FUNCTION: ENGINE 0x10226FB0
// FUNCTION: ENGINE 0x10226FC0
// FUNCTION: ENGINE 0x10226FF0
// FUNCTION: ENGINE 0x10227010
// FUNCTION: ENGINE 0x10227040
// FUNCTION: ENGINE 0x10227210
// FUNCTION: ENGINE 0x10227240
// FUNCTION: ENGINE 0x10227260
// FUNCTION: ENGINE 0x101E85C0
// FUNCTION: ENGINE 0x101E8610
// FUNCTION: ENGINE 0x101E8580
// FUNCTION: ENGINE 0x101E87B0
