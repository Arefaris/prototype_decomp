// Fight items of the ai group: InFormationCondition, FormationReformingCondition, FollowFormationTrack, FollowTargetTrack, ReformTrack (unit 0x10232390 - 0x102338F0; no assert path, the file name is a guess).
#include "code/proto/fightitems/ai/ai_formation.h"
#include "code/proto/fightitems/ai/aimessages.h"
#include "code/proto/fightitems/ai/aiactionmessages.h"
#include "code/proto/fightitems/ai/aiflyingmessages.h"
#include <math.h>

namespace proto
{
	namespace fightitems
	{
		namespace ai
		{
			fight::Property** gInFormationConditionProperties;  // 0x112559E4

			// FUNCTION: ENGINE 0x10232390
			bool InFormationCondition::SetIn(bool newValue)
			{
				in = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102325C0
			fight::Property* InFormationCondition::GetProperty(int index)
			{
				return gInFormationConditionProperties[index];
			}

			// FUNCTION: ENGINE 0x102325E0
			void InFormationCondition::ClearProperties()
			{
				fight::FreePropertyList(&gInFormationConditionProperties);
			}

			// FUNCTION: ENGINE 0x102325F0
			InFormationCondition::InFormationCondition() : fight::Condition(0), in(true)
			{
			}

			// FUNCTION: ENGINE 0x10232610
			InFormationCondition::~InFormationCondition()
			{
			}

			// FUNCTION: ENGINE 0x10232E70
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void InFormationCondition::RegisterProperties()
			{
				if (gInFormationConditionProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyBool<InFormationCondition>("in", &InFormationCondition::SetIn);
					properties[0] = property;
					fight::RegisterPropertyList(properties, &gInFormationConditionProperties);
				}
			}

			// FUNCTION: ENGINE 0x10232D80
			fight::ConditionFactory* CreateInFormationConditionFactory(const char* name)
			{
				fight::ConditionFactoryCasterTemplate<InFormationCondition> caster;
				return fight::FindConditionFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x102334E0
			void RegisterInFormationConditionFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::ConditionFactoryCasterTemplate<InFormationCondition> caster;
				registry->AddFactory(fight::FindConditionFactory(name, &caster));
			}

			fight::Property** gFormationReformingConditionProperties;  // 0x112559E8

			// FUNCTION: ENGINE 0x102323A0
			bool FormationReformingCondition::SetReforming(bool newValue)
			{
				reforming = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232620
			fight::Property* FormationReformingCondition::GetProperty(int index)
			{
				return gFormationReformingConditionProperties[index];
			}

			// FUNCTION: ENGINE 0x10232640
			void FormationReformingCondition::ClearProperties()
			{
				fight::FreePropertyList(&gFormationReformingConditionProperties);
			}

			// FUNCTION: ENGINE 0x10232650
			FormationReformingCondition::FormationReformingCondition() : fight::Condition(0), reforming(true)
			{
			}

			// FUNCTION: ENGINE 0x10232670
			FormationReformingCondition::~FormationReformingCondition()
			{
			}

			// FUNCTION: ENGINE 0x10232F10
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void FormationReformingCondition::RegisterProperties()
			{
				if (gFormationReformingConditionProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyBool<FormationReformingCondition>("reforming", &FormationReformingCondition::SetReforming);
					properties[0] = property;
					fight::RegisterPropertyList(properties, &gFormationReformingConditionProperties);
				}
			}

			// FUNCTION: ENGINE 0x10232DB0
			fight::ConditionFactory* CreateFormationReformingConditionFactory(const char* name)
			{
				fight::ConditionFactoryCasterTemplate<FormationReformingCondition> caster;
				return fight::FindConditionFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10233510
			void RegisterFormationReformingConditionFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::ConditionFactoryCasterTemplate<FormationReformingCondition> caster;
				registry->AddFactory(fight::FindConditionFactory(name, &caster));
			}

			fight::Property** gFollowFormationTrackProperties;  // 0x112559EC

			// FUNCTION: ENGINE 0x102323B0
			bool FollowFormationTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102323D0
			bool FollowFormationTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102323F0
			bool FollowFormationTrack::SetTurningVelocity(float newValue)
			{
				turningVelocity = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10232410
			bool FollowFormationTrack::SetAcceleration(float newValue)
			{
				acceleration = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232430
			bool FollowFormationTrack::SetBrakingDeceleration(float newValue)
			{
				brakingDeceleration = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232450
			bool FollowFormationTrack::SetExtraBrakingDistance(float newValue)
			{
				extraBrakingDistance = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232470
			bool FollowFormationTrack::SetLookAhead(float newValue)
			{
				lookAhead = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232490
			bool FollowFormationTrack::SetMaxVelocity(float newValue)
			{
				maxVelocity = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232680
			fight::Property* FollowFormationTrack::GetProperty(int index)
			{
				return gFollowFormationTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x102326A0
			void FollowFormationTrack::ClearProperties()
			{
				fight::FreePropertyList(&gFollowFormationTrackProperties);
			}

			// FUNCTION: ENGINE 0x102326B0
			FollowFormationTrack::FollowFormationTrack() : acceleration(5.0f), brakingDeceleration(1.0f), extraBrakingDistance(5.0f), lookAhead(2.0f), maxVelocity(1.0f), timeBegin(0.0f), timeEnd(-1.0f), turningVelocity(6.2831855f)
			{
			}

			// FUNCTION: ENGINE 0x10232730
			float FollowFormationTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10232740
			float FollowFormationTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10232750
			FollowFormationTrack::~FollowFormationTrack()
			{
			}

			// FUNCTION: ENGINE 0x10232FB0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void FollowFormationTrack::RegisterProperties()
			{
				if (gFollowFormationTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<FollowFormationTrack>("timeBegin", &FollowFormationTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<FollowFormationTrack>("timeEnd", &FollowFormationTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<FollowFormationTrack>("turningVelocity", &FollowFormationTrack::SetTurningVelocity);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<FollowFormationTrack>("acceleration", &FollowFormationTrack::SetAcceleration);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<FollowFormationTrack>("brakingDeceleration", &FollowFormationTrack::SetBrakingDeceleration);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<FollowFormationTrack>("extraBrakingDistance", &FollowFormationTrack::SetExtraBrakingDistance);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<FollowFormationTrack>("lookAhead", &FollowFormationTrack::SetLookAhead);
					properties[6] = property;
					property = new fight::PropertyFloatConstRange<FollowFormationTrack>("maxVelocity", &FollowFormationTrack::SetMaxVelocity);
					properties[7] = property;
					fight::RegisterPropertyList(properties, &gFollowFormationTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10232DE0
			fight::TrackFactory* CreateFollowFormationTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<FollowFormationTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10233540
			void RegisterFollowFormationTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<FollowFormationTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gFollowTargetTrackProperties;  // 0x112559F0

			// FUNCTION: ENGINE 0x102324B0
			bool FollowTargetTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102324D0
			bool FollowTargetTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102324F0
			bool FollowTargetTrack::SetMaxAngleFromTargetFacing(float newValue)
			{
				maxAngleFromTargetFacing = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10232510
			bool FollowTargetTrack::SetMaxMotionLengthDelta(float newValue)
			{
				maxMotionLengthDelta = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232530
			bool FollowTargetTrack::SetMaxRotationDelta(float newValue)
			{
				maxRotationDelta = newValue * 0.017453292f;
				return true;
			}

			// FUNCTION: ENGINE 0x10232550
			bool FollowTargetTrack::SetSmoothWithLast(bool newValue)
			{
				smoothWithLast = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232760
			fight::Property* FollowTargetTrack::GetProperty(int index)
			{
				return gFollowTargetTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10232780
			void FollowTargetTrack::ClearProperties()
			{
				fight::FreePropertyList(&gFollowTargetTrackProperties);
			}

			// FUNCTION: ENGINE 0x10232790
			FollowTargetTrack::FollowTargetTrack() : maxAngleFromTargetFacing(0.5235988f), maxMotionLengthDelta(1.0f), maxRotationDelta(0.17453294f), timeBegin(0.0f), timeEnd(-1.0f), smoothWithLast(true)
			{
			}

			// FUNCTION: ENGINE 0x10232800
			float FollowTargetTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x10232810
			float FollowTargetTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x10232820
			FollowTargetTrack::~FollowTargetTrack()
			{
			}

			// FUNCTION: ENGINE 0x10233200
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void FollowTargetTrack::RegisterProperties()
			{
				if (gFollowTargetTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<FollowTargetTrack>("timeBegin", &FollowTargetTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<FollowTargetTrack>("timeEnd", &FollowTargetTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<FollowTargetTrack>("maxAngleFromTargetFacing", &FollowTargetTrack::SetMaxAngleFromTargetFacing);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<FollowTargetTrack>("maxMotionLengthDelta", &FollowTargetTrack::SetMaxMotionLengthDelta);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<FollowTargetTrack>("maxRotationDelta", &FollowTargetTrack::SetMaxRotationDelta);
					properties[4] = property;
					property = new fight::PropertyBool<FollowTargetTrack>("smoothWithLast", &FollowTargetTrack::SetSmoothWithLast);
					properties[5] = property;
					fight::RegisterPropertyList(properties, &gFollowTargetTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10232E10
			fight::TrackFactory* CreateFollowTargetTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<FollowTargetTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x10233570
			void RegisterFollowTargetTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<FollowTargetTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gReformTrackProperties;  // 0x112559F4

			// FUNCTION: ENGINE 0x10232560
			bool ReformTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232580
			bool ReformTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x102325A0
			bool ReformTrack::SetTolerance(float newValue)
			{
				tolerance = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x10232830
			fight::Property* ReformTrack::GetProperty(int index)
			{
				return gReformTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x10232850
			void ReformTrack::ClearProperties()
			{
				fight::FreePropertyList(&gReformTrackProperties);
			}

			// FUNCTION: ENGINE 0x10232860
			ReformTrack::ReformTrack() : timeBegin(0.0f), timeEnd(-1.0f), tolerance(5.0f)
			{
			}

			// FUNCTION: ENGINE 0x102328B0
			float ReformTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x102328C0
			float ReformTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x102328D0
			ReformTrack::~ReformTrack()
			{
			}

			// FUNCTION: ENGINE 0x102333D0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void ReformTrack::RegisterProperties()
			{
				if (gReformTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<ReformTrack>("timeBegin", &ReformTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<ReformTrack>("timeEnd", &ReformTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<ReformTrack>("tolerance", &ReformTrack::SetTolerance);
					properties[2] = property;
					fight::RegisterPropertyList(properties, &gReformTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x10232E40
			fight::TrackFactory* CreateReformTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<ReformTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x102335A0
			void RegisterReformTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<ReformTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			// ---- actions begin

			// FUNCTION: ENGINE 0x101F45C0
			FollowTargetAction::FollowTargetAction(FollowTargetTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), link(newTrack), target(newTarget), unknown2C(math::kZeroVector), unknown3C(0.0f), unknown40(0.0f), unknown44(0.0f), unknown48(0.0f)
			{
			}

			// FUNCTION: ENGINE 0x101F3FA0
			FollowTargetAction::~FollowTargetAction()
			{
			}

			// FUNCTION: ENGINE 0x101F3B20
			void FollowTargetAction::Slot6()
			{
			}

			// FUNCTION: ENGINE 0x101F5B60
			fight::Action* FollowTargetTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new FollowTargetAction(this, handle);
			}
			// FUNCTION: ENGINE 0x101F4850
			FollowFormationAction::FollowFormationAction(FollowFormationTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), link(newTrack), target(newTarget), unknown38(math::kZeroVector), unknown44(math::kZeroVector), unknown5C(0), unknown68(0), unknown6C(false), unknown6D(false)
			{
			}

			// FUNCTION: ENGINE 0x101F3FF0
			FollowFormationAction::~FollowFormationAction()
			{
			}

			// FUNCTION: ENGINE 0x101F3C70
			void FollowFormationAction::Slot6()
			{
			}

			// FUNCTION: ENGINE 0x101F5BB0
			fight::Action* FollowFormationTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new FollowFormationAction(this, handle);
			}
			// FUNCTION: ENGINE 0x101F5690
			ReformAction::ReformAction(ReformTrack* newTrack, engine::GameObjectHandle newTarget) : fight::Action(0xE00), link(newTrack), target(newTarget), unknown2C(math::kZeroVector), unknown3C(false)
			{
			}

			// FUNCTION: ENGINE 0x101F41F0
			ReformAction::~ReformAction()
			{
			}

			// FUNCTION: ENGINE 0x101F5C00
			fight::Action* ReformTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				engine::GameObjectHandle handle = engine::GetObjectHandle(owner);
				return new ReformAction(this, handle);
			}
			// FUNCTION: ENGINE 0x101F4220
			// NONMATCHING: the engine joins the two flag tests behind one tail and keeps the zero in ebx, best 21 %
#ifdef NONMATCHING
			bool InFormationCondition::Evaluate(int a, int b, int c, int d)
			{
				bool result = false;
				engine::GameObject* object = engine::GetObjectHandle(AsOwner(c)).Get();
				if (object == 0)
				{
					return false;
				}
				GetCommanderSquadMessage message;
				object->SendMessage(&message);
				engine::GameObject* commander = message.commander.Get();
				if (commander != 0)
				{
					IsFormationSquadMessage formationMessage;
					commander->SendMessage(&formationMessage);
					result = formationMessage.inFormation;
				}
				return result == in;
			}
#endif

			// FUNCTION: ENGINE 0x101F4360
			bool FormationReformingCondition::Evaluate(int a, int b, int c, int d)
			{
				engine::GameObject* object = engine::GetObjectHandle(AsOwner(c)).Get();
				if (object == 0)
				{
					return false;
				}
				GetCommanderSquadMessage message;
				object->SendMessage(&message);
				bool result = false;
				engine::GameObject* commander = message.commander.Get();
				if (commander != 0)
				{
					FormationReformingSquadMessage reformingMessage;
					commander->SendMessage(&reformingMessage);
					result = reformingMessage.reforming == reforming;
				}
				return result;
			}

			// FUNCTION: ENGINE 0x101F4020
			// NONMATCHING: the engine places the end of the matrix pointer and the constant loads between other stores, 86.6 %
#ifdef NONMATCHING
			bool FollowFormationAction::Slot5(int arg, float value)
			{
				engine::GameObject* object = target.Get();
				if (object == 0)
				{
					return false;
				}
				GetFollowInformationMessage message;
				object->SendMessage(&message);
				bool found = message.information != 0;
				if (found)
				{
					unknown44.x = message.information->position.x;
					unknown44.y = message.information->position.y;
					unknown44.z = message.information->position.z;
					unknown50 = message.information->target;
				}
				math::Matrix& world = object->transform->value;
				math::Vector position(world.m[3][0], world.m[3][1], world.m[3][2]);
				unknown2C.x = position.x;
				unknown2C.y = position.y;
				unknown2C.z = position.z;
				unknown68 = 0;
				unknown60 = 0.0f;
				unknown64 = 0.0f;
				unknown5C = 0;
				float one = engine::driving::gOne;
				unknown54 = one;
				unknown58 = one;
				SupportsAbsoluteMotionMovementMessage absolute;
				object->SendMessage(&absolute);
				unknown6C = absolute.supported;
				GetTypeOfMovementMovementMessage movement;
				object->SendMessage(&movement);
				unknown6D = movement.type == 3;
				return found;
			}
#endif

			// FUNCTION: ENGINE 0x101F46C0
			// NONMATCHING: the engine loads the track pointer and sets the result before the cosine, ours the other way round, 87.9 %
#ifdef NONMATCHING
			bool FollowTargetAction::Slot5(int arg, float value)
			{
				if (target.Get() != 0)
				{
					GetFollowInformationMessage message;
					target.Get()->SendMessage(&message);
					if (message.information != 0)
					{
						unknown2C.x = message.information->position.x;
						unknown2C.y = message.information->position.y;
						unknown2C.z = message.information->position.z;
						unknown38 = message.information->target;
						float angle = link.object->maxAngleFromTargetFacing;
						unknown3C = (float)cos(angle);
						return true;
					}
				}
				return false;
			}
#endif

			// FUNCTION: ENGINE 0x101F47C0
			bool FollowTargetAction::Slot7(int arg, float value)
			{
				if (target.Get() == 0)
				{
					return false;
				}
				engine::GameObjectHandle followedHandle = unknown38;
				engine::GameObject* followed = followedHandle.Get();
				if (followed == 0)
				{
					return false;
				}
				Unknown103C0690(followed, &unknown2C);
				return true;
			}

			// FUNCTION: ENGINE 0x101F5C50
			// NONMATCHING: the stores of the constraints' two flags come after the array ends in the engine, 95.7 %
#ifdef NONMATCHING
			bool ReformAction::Slot5(int arg, float value)
			{
				engine::GameObject* object = target.Get();
				if (object == 0)
				{
					return false;
				}
				GetFollowInformationMessage message;
				object->SendMessage(&message);
				bool found = message.information != 0;
				if (found)
				{
					unknown2C.x = message.information->position.x;
					unknown2C.y = message.information->position.y;
					unknown2C.z = message.information->position.z;
					unknown38 = message.information->target;
				}
				FlyingConstraintsRequest request;
				SetFlyingContraintsMessage flying(request);
				object->SendMessage(&flying);
				unknown3C = false;
				return found;
			}
#endif

			// FUNCTION: ENGINE 0x101F5E30
			void ReformAction::Slot6()
			{
				engine::GameObject* object = target.Get();
				if (object != 0)
				{
					FlyingConstraintsRequest request;
					SetFlyingContraintsMessage message(request);
					object->SendMessage(&message);
				}
			}

// ---- actions end
			template class fight::PropertyBool<InFormationCondition>;
			template class fight::ConditionFactoryTemplate<InFormationCondition>;
			template class fight::ConditionFactoryCasterTemplate<InFormationCondition>;
			template class fight::PropertyBool<FormationReformingCondition>;
			template class fight::ConditionFactoryTemplate<FormationReformingCondition>;
			template class fight::ConditionFactoryCasterTemplate<FormationReformingCondition>;
			template class fight::PropertyFloatConstRange<FollowFormationTrack>;
			template class fight::TrackFactoryTemplate<FollowFormationTrack>;
			template class fight::TrackFactoryCasterTemplate<FollowFormationTrack>;
			template class fight::PropertyFloatConstRange<FollowTargetTrack>;
			template class fight::PropertyBool<FollowTargetTrack>;
			template class fight::TrackFactoryTemplate<FollowTargetTrack>;
			template class fight::TrackFactoryCasterTemplate<FollowTargetTrack>;
			template class fight::PropertyFloatConstRange<ReformTrack>;
			template class fight::TrackFactoryTemplate<ReformTrack>;
			template class fight::TrackFactoryCasterTemplate<ReformTrack>;
		}
	}
}

template core::Link<proto::fightitems::ai::FollowTargetTrack>::~Link();
template core::Link<proto::fightitems::ai::FollowFormationTrack>::~Link();
template core::Link<proto::fightitems::ai::ReformTrack>::~Link();
template proto::fightitems::ai::FollowTargetTrack* core::Link<proto::fightitems::ai::FollowTargetTrack>::Get() const;
template core::Link<proto::fightitems::ai::FollowTargetTrack>::Link(proto::fightitems::ai::FollowTargetTrack*);
template proto::fightitems::ai::FollowFormationTrack* core::Link<proto::fightitems::ai::FollowFormationTrack>::Get() const;
template core::Link<proto::fightitems::ai::FollowFormationTrack>::Link(proto::fightitems::ai::FollowFormationTrack*);
template proto::fightitems::ai::ReformTrack* core::Link<proto::fightitems::ai::ReformTrack>::Get() const;
template core::Link<proto::fightitems::ai::ReformTrack>::Link(proto::fightitems::ai::ReformTrack*);

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x102328E0
// FUNCTION: ENGINE 0x10232910
// FUNCTION: ENGINE 0x10232940
// FUNCTION: ENGINE 0x10232970
// FUNCTION: ENGINE 0x102329A0
// FUNCTION: ENGINE 0x102329D0
// FUNCTION: ENGINE 0x102329E0
// FUNCTION: ENGINE 0x10232A10
// FUNCTION: ENGINE 0x10232A20
// FUNCTION: ENGINE 0x10232A50
// FUNCTION: ENGINE 0x10232A60
// FUNCTION: ENGINE 0x10232A90
// FUNCTION: ENGINE 0x10232AA0
// FUNCTION: ENGINE 0x10232AD0
// FUNCTION: ENGINE 0x10232AE0
// FUNCTION: ENGINE 0x10232B10
// FUNCTION: ENGINE 0x10232B40
// FUNCTION: ENGINE 0x10232B60
// FUNCTION: ENGINE 0x10232B70
// FUNCTION: ENGINE 0x10232BA0
// FUNCTION: ENGINE 0x10232BC0
// FUNCTION: ENGINE 0x10232BD0
// FUNCTION: ENGINE 0x10232C00
// FUNCTION: ENGINE 0x10232C30
// FUNCTION: ENGINE 0x10232C40
// FUNCTION: ENGINE 0x10232C70
// FUNCTION: ENGINE 0x10232CA0
// FUNCTION: ENGINE 0x10232CB0
// FUNCTION: ENGINE 0x10232CE0
// FUNCTION: ENGINE 0x10232D00
// FUNCTION: ENGINE 0x10232D10
// FUNCTION: ENGINE 0x10232D40
// FUNCTION: ENGINE 0x10232D70
// FUNCTION: ENGINE 0x102335D0
// FUNCTION: ENGINE 0x10233600
// FUNCTION: ENGINE 0x10233620
// FUNCTION: ENGINE 0x10233650
// FUNCTION: ENGINE 0x10233670
// FUNCTION: ENGINE 0x102336A0
// FUNCTION: ENGINE 0x102336C0
// FUNCTION: ENGINE 0x102336F0
// FUNCTION: ENGINE 0x10233710
// FUNCTION: ENGINE 0x10233740
// FUNCTION: ENGINE 0x10233760
// FUNCTION: ENGINE 0x102337B0
// FUNCTION: ENGINE 0x10233800
// FUNCTION: ENGINE 0x10233850
// FUNCTION: ENGINE 0x102338A0
// FUNCTION: ENGINE 0x101F3E00
// FUNCTION: ENGINE 0x101F3E60
// FUNCTION: ENGINE 0x101F3E70
// FUNCTION: ENGINE 0x101F3ED0
// FUNCTION: ENGINE 0x101F3F80
// FUNCTION: ENGINE 0x101F3FD0
// FUNCTION: ENGINE 0x101F44D0
// FUNCTION: ENGINE 0x101F44E0
// FUNCTION: ENGINE 0x101F4530
// FUNCTION: ENGINE 0x101F3890
// FUNCTION: ENGINE 0x101F3A20
// FUNCTION: ENGINE 0x101F3A60
// FUNCTION: ENGINE 0x101F3AB0
// FUNCTION: ENGINE 0x101F3AE0
// FUNCTION: ENGINE 0x101ED5C0

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x101F3D70
// FUNCTION: ENGINE 0x101F3DD0
// FUNCTION: ENGINE 0x101F4690
// FUNCTION: ENGINE 0x101F4930
// FUNCTION: ENGINE 0x101F5730
