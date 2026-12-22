// Fight items of the motion group: HitReactionTrack, ReactionTimeExecuteTrack, ReactionHitExecuteTrack (unit 0x1017A690 - 0x1017C270; no assert path, the file name is a guess).
#include "code/proto/fightitems/motion/motion_hitreaction.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			fight::Property** gHitReactionTrackProperties;  // 0x112546EC

			// FUNCTION: ENGINE 0x1017A690
			bool HitReactionTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A6B0
			bool HitReactionTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A6D0
			bool HitReactionTrack::SetReactionTimeMin(float newValue)
			{
				reactionTimeMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A6F0
			bool HitReactionTrack::SetReactionTimeMax(float newValue)
			{
				reactionTimeMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A710
			bool HitReactionTrack::SetReactionDistanceMin(float newValue)
			{
				reactionDistanceMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A730
			bool HitReactionTrack::SetReactionDistanceMax(float newValue)
			{
				reactionDistanceMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A750
			bool HitReactionTrack::SetReactionHeightMin(float newValue)
			{
				reactionHeightMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A770
			bool HitReactionTrack::SetReactionHeightMax(float newValue)
			{
				reactionHeightMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A790
			bool HitReactionTrack::SetReactionDirection(const math::Vector& newValue)
			{
				reactionDirection.x = newValue.x;
				reactionDirection.y = newValue.y;
				reactionDirection.z = newValue.z;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A7B0
			bool HitReactionTrack::SetAttackType(int newValue)
			{
				attackType = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017AB30
			bool HitReactionTrack::SetHitType(const fight::Name& newValue)
			{
				hitType = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A7C0
			bool HitReactionTrack::SetDamageType(int newValue)
			{
				damageType = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017AB50
			bool HitReactionTrack::SetCollisionFlag(const fight::Name& newValue)
			{
				collisionFlag = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017AA00
			fight::Property* HitReactionTrack::GetProperty(int index)
			{
				return gHitReactionTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x1017AA20
			void HitReactionTrack::ClearProperties()
			{
				fight::FreePropertyList(&gHitReactionTrackProperties);
			}

			// FUNCTION: ENGINE 0x1017ABB0
			HitReactionTrack::HitReactionTrack() : reactionDirection(0.0f, 0.0f, -1.0f), reactionDistanceMax(1.0f), reactionDistanceMin(1.0f), reactionHeightMax(0.0f), reactionHeightMin(0.0f), reactionTimeMax(1.0f), reactionTimeMin(1.0f), timeBegin(0.0f), timeEnd(-1.0f), attackType(0), damageType(0)
			{
			}

			// FUNCTION: ENGINE 0x1017AC50
			float HitReactionTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x1017AC60
			float HitReactionTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x1017AC70
			HitReactionTrack::~HitReactionTrack()
			{
			}

			// FUNCTION: ENGINE 0x1017B850
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void HitReactionTrack::RegisterProperties()
			{
				if (gHitReactionTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<HitReactionTrack>("timeBegin", &HitReactionTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<HitReactionTrack>("timeEnd", &HitReactionTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<HitReactionTrack>("reactionTimeMin", &HitReactionTrack::SetReactionTimeMin);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<HitReactionTrack>("reactionTimeMax", &HitReactionTrack::SetReactionTimeMax);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<HitReactionTrack>("reactionDistanceMin", &HitReactionTrack::SetReactionDistanceMin);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<HitReactionTrack>("reactionDistanceMax", &HitReactionTrack::SetReactionDistanceMax);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<HitReactionTrack>("reactionHeightMin", &HitReactionTrack::SetReactionHeightMin);
					properties[6] = property;
					property = new fight::PropertyFloatConstRange<HitReactionTrack>("reactionHeightMax", &HitReactionTrack::SetReactionHeightMax);
					properties[7] = property;
					property = new fight::PropertyVector<HitReactionTrack>("reactionDirection", &HitReactionTrack::SetReactionDirection);
					properties[8] = property;
					property = new fight::PropertyEnumConstList<HitReactionTrack>("attackType", gTendrilDevastatorTrackAttackTypeTable, gTendrilDevastatorTrackAttackTypeCount, &HitReactionTrack::SetAttackType);
					properties[9] = property;
					property = new fight::PropertyNameList<HitReactionTrack>("hitType", &HitReactionTrack::SetHitType);
					properties[10] = property;
					property = new fight::PropertyEnumConstList<HitReactionTrack>("damageType", gDevastatorTargetHitTrackDamageTypeTable, gDevastatorTargetHitTrackDamageTypeCount, &HitReactionTrack::SetDamageType);
					properties[11] = property;
					property = new fight::PropertyName<HitReactionTrack>("collisionFlag", &HitReactionTrack::SetCollisionFlag);
					properties[12] = property;
					fight::RegisterPropertyList(properties, &gHitReactionTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x1017B430
			fight::TrackFactory* CreateHitReactionTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<HitReactionTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x1017B610
			void RegisterHitReactionTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<HitReactionTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gReactionTimeExecuteTrackProperties;  // 0x112546F0

			// FUNCTION: ENGINE 0x1017A7D0
			bool ReactionTimeExecuteTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A7F0
			bool ReactionTimeExecuteTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A810
			fight::ConditionList* ReactionTimeExecuteTrack::SetConditions()
			{
				return &conditions;
			}

			// FUNCTION: ENGINE 0x1017A820
			fight::TrackGroup* ReactionTimeExecuteTrack::GetTracks()
			{
				return &tracks;
			}

			// FUNCTION: ENGINE 0x1017AA30
			fight::Property* ReactionTimeExecuteTrack::GetProperty(int index)
			{
				return gReactionTimeExecuteTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x1017AA50
			void ReactionTimeExecuteTrack::ClearProperties()
			{
				fight::FreePropertyList(&gReactionTimeExecuteTrackProperties);
			}

			// FUNCTION: ENGINE 0x1017AA60
			ReactionTimeExecuteTrack::ReactionTimeExecuteTrack() : timeBegin(0.0f), timeEnd(-1.0f)
			{
			}

			// FUNCTION: ENGINE 0x1017AAB0
			float ReactionTimeExecuteTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x1017AAC0
			float ReactionTimeExecuteTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x1017AAD0
			ReactionTimeExecuteTrack::~ReactionTimeExecuteTrack()
			{
			}

			// FUNCTION: ENGINE 0x1017B4C0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void ReactionTimeExecuteTrack::RegisterProperties()
			{
				if (gReactionTimeExecuteTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<ReactionTimeExecuteTrack>("timeBegin", &ReactionTimeExecuteTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<ReactionTimeExecuteTrack>("timeEnd", &ReactionTimeExecuteTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyConditionGroup<ReactionTimeExecuteTrack>("conditions", &ReactionTimeExecuteTrack::SetConditions);
					properties[2] = property;
					property = new fight::PropertyTrackGroup<ReactionTimeExecuteTrack>("tracks", &ReactionTimeExecuteTrack::GetTracks);
					properties[3] = property;
					fight::RegisterPropertyList(properties, &gReactionTimeExecuteTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x1017B460
			fight::TrackFactory* CreateReactionTimeExecuteTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<ReactionTimeExecuteTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x1017B640
			void RegisterReactionTimeExecuteTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<ReactionTimeExecuteTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			fight::Property** gReactionHitExecuteTrackProperties;  // 0x112546F4

			// FUNCTION: ENGINE 0x1017A830
			bool ReactionHitExecuteTrack::SetTimeBegin(float newValue)
			{
				timeBegin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A850
			bool ReactionHitExecuteTrack::SetTimeEnd(float newValue)
			{
				timeEnd = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A870
			bool ReactionHitExecuteTrack::SetReactionTimeMin(float newValue)
			{
				reactionTimeMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A890
			bool ReactionHitExecuteTrack::SetReactionTimeMax(float newValue)
			{
				reactionTimeMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A8B0
			bool ReactionHitExecuteTrack::SetReactionDistanceMin(float newValue)
			{
				reactionDistanceMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A8D0
			bool ReactionHitExecuteTrack::SetReactionDistanceMax(float newValue)
			{
				reactionDistanceMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A8F0
			bool ReactionHitExecuteTrack::SetReactionHeightMin(float newValue)
			{
				reactionHeightMin = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A910
			bool ReactionHitExecuteTrack::SetReactionHeightMax(float newValue)
			{
				reactionHeightMax = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A930
			bool ReactionHitExecuteTrack::SetReactionDirection(const math::Vector& newValue)
			{
				reactionDirection.x = newValue.x;
				reactionDirection.y = newValue.y;
				reactionDirection.z = newValue.z;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A950
			bool ReactionHitExecuteTrack::SetExtraDamage(float newValue)
			{
				extraDamage = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A970
			bool ReactionHitExecuteTrack::SetUseOriginator(bool newValue)
			{
				useOriginator = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A990
			bool ReactionHitExecuteTrack::SetSendAlert(bool newValue)
			{
				sendAlert = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A9B0
			bool ReactionHitExecuteTrack::SetAttackType(int newValue)
			{
				attackType = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017AB70
			bool ReactionHitExecuteTrack::SetHitType(const fight::Name& newValue)
			{
				hitType = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A9C0
			bool ReactionHitExecuteTrack::SetDamageType(int newValue)
			{
				damageType = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017AB90
			bool ReactionHitExecuteTrack::SetCollisionFlag(const fight::Name& newValue)
			{
				collisionFlag = newValue;
				return true;
			}

			// FUNCTION: ENGINE 0x1017A9E0
			fight::BranchHolder* ReactionHitExecuteTrack::SetBranch()
			{
				return &branch;
			}

			// FUNCTION: ENGINE 0x1017A9F0
			fight::ConditionList* ReactionHitExecuteTrack::SetConditions()
			{
				return &conditions;
			}

			// FUNCTION: ENGINE 0x1017AB00
			fight::Property* ReactionHitExecuteTrack::GetProperty(int index)
			{
				return gReactionHitExecuteTrackProperties[index];
			}

			// FUNCTION: ENGINE 0x1017AB20
			void ReactionHitExecuteTrack::ClearProperties()
			{
				fight::FreePropertyList(&gReactionHitExecuteTrackProperties);
			}

			// FUNCTION: ENGINE 0x1017ACB0
			ReactionHitExecuteTrack::ReactionHitExecuteTrack() : branch(0), reactionDirection(0.0f, 0.0f, -1.0f), extraDamage(0.0f), reactionDistanceMax(1.0f), reactionDistanceMin(1.0f), reactionHeightMax(0.0f), reactionHeightMin(0.0f), reactionTimeMax(1.0f), reactionTimeMin(1.0f), timeBegin(0.0f), timeEnd(-1.0f), attackType(0), damageType(0), sendAlert(true), useOriginator(false)
			{
			}

			// FUNCTION: ENGINE 0x1017AD90
			float ReactionHitExecuteTrack::GetTimeBegin() const
			{
				return timeBegin;
			}

			// FUNCTION: ENGINE 0x1017ADA0
			float ReactionHitExecuteTrack::Slot10() const
			{
				return timeEnd - timeBegin;
			}

			// FUNCTION: ENGINE 0x1017ADB0
			ReactionHitExecuteTrack::~ReactionHitExecuteTrack()
			{
			}

			// FUNCTION: ENGINE 0x1017BBF0
			// EQUIVALENT: shrink-wrap; the engine saves esi in the entry block before the guard's branch, ours after it; every other instruction is the engine's
			void ReactionHitExecuteTrack::RegisterProperties()
			{
				if (gReactionHitExecuteTrackProperties == 0)
				{
					fight::Property* properties[256] = { 0 };
					fight::Property* property = 0;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("timeBegin", &ReactionHitExecuteTrack::SetTimeBegin);
					properties[0] = property;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("timeEnd", &ReactionHitExecuteTrack::SetTimeEnd);
					properties[1] = property;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("reactionTimeMin", &ReactionHitExecuteTrack::SetReactionTimeMin);
					properties[2] = property;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("reactionTimeMax", &ReactionHitExecuteTrack::SetReactionTimeMax);
					properties[3] = property;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("reactionDistanceMin", &ReactionHitExecuteTrack::SetReactionDistanceMin);
					properties[4] = property;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("reactionDistanceMax", &ReactionHitExecuteTrack::SetReactionDistanceMax);
					properties[5] = property;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("reactionHeightMin", &ReactionHitExecuteTrack::SetReactionHeightMin);
					properties[6] = property;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("reactionHeightMax", &ReactionHitExecuteTrack::SetReactionHeightMax);
					properties[7] = property;
					property = new fight::PropertyVector<ReactionHitExecuteTrack>("reactionDirection", &ReactionHitExecuteTrack::SetReactionDirection);
					properties[8] = property;
					property = new fight::PropertyFloatConstRange<ReactionHitExecuteTrack>("extraDamage", &ReactionHitExecuteTrack::SetExtraDamage);
					properties[9] = property;
					property = new fight::PropertyBool<ReactionHitExecuteTrack>("useOriginator", &ReactionHitExecuteTrack::SetUseOriginator);
					properties[10] = property;
					property = new fight::PropertyBool<ReactionHitExecuteTrack>("sendAlert", &ReactionHitExecuteTrack::SetSendAlert);
					properties[11] = property;
					property = new fight::PropertyEnumConstList<ReactionHitExecuteTrack>("attackType", gTendrilDevastatorTrackAttackTypeTable, gTendrilDevastatorTrackAttackTypeCount, &ReactionHitExecuteTrack::SetAttackType);
					properties[12] = property;
					property = new fight::PropertyNameList<ReactionHitExecuteTrack>("hitType", &ReactionHitExecuteTrack::SetHitType);
					properties[13] = property;
					property = new fight::PropertyEnumConstList<ReactionHitExecuteTrack>("damageType", gDevastatorTargetHitTrackDamageTypeTable, gDevastatorTargetHitTrackDamageTypeCount, &ReactionHitExecuteTrack::SetDamageType);
					properties[14] = property;
					property = new fight::PropertyName<ReactionHitExecuteTrack>("collisionFlag", &ReactionHitExecuteTrack::SetCollisionFlag);
					properties[15] = property;
					property = new fight::PropertyBranch<ReactionHitExecuteTrack>("branch", &ReactionHitExecuteTrack::SetBranch);
					properties[16] = property;
					property = new fight::PropertyConditionGroup<ReactionHitExecuteTrack>("conditions", &ReactionHitExecuteTrack::SetConditions);
					properties[17] = property;
					fight::RegisterPropertyList(properties, &gReactionHitExecuteTrackProperties);
				}
			}

			// FUNCTION: ENGINE 0x1017B490
			fight::TrackFactory* CreateReactionHitExecuteTrackFactory(const char* name)
			{
				fight::TrackFactoryCasterTemplate<ReactionHitExecuteTrack> caster;
				return fight::FindTrackFactory(name, &caster);
			}

			// FUNCTION: ENGINE 0x1017B670
			void RegisterReactionHitExecuteTrackFactory(fight::TrackRegistry* registry, const char* name)
			{
				fight::TrackFactoryCasterTemplate<ReactionHitExecuteTrack> caster;
				registry->AddFactory(fight::FindTrackFactory(name, &caster));
			}

			template class fight::PropertyFloatConstRange<HitReactionTrack>;
			template class fight::PropertyVector<HitReactionTrack>;
			template class fight::PropertyEnumConstList<HitReactionTrack>;
			template class fight::PropertyNameList<HitReactionTrack>;
			template class fight::PropertyName<HitReactionTrack>;
			template class fight::TrackFactoryTemplate<HitReactionTrack>;
			template class fight::TrackFactoryCasterTemplate<HitReactionTrack>;
			template class fight::PropertyFloatConstRange<ReactionTimeExecuteTrack>;
			template class fight::PropertyConditionGroup<ReactionTimeExecuteTrack>;
			template class fight::PropertyTrackGroup<ReactionTimeExecuteTrack>;
			template class fight::TrackFactoryTemplate<ReactionTimeExecuteTrack>;
			template class fight::TrackFactoryCasterTemplate<ReactionTimeExecuteTrack>;
			template class fight::PropertyFloatConstRange<ReactionHitExecuteTrack>;
			template class fight::PropertyVector<ReactionHitExecuteTrack>;
			template class fight::PropertyBool<ReactionHitExecuteTrack>;
			template class fight::PropertyEnumConstList<ReactionHitExecuteTrack>;
			template class fight::PropertyNameList<ReactionHitExecuteTrack>;
			template class fight::PropertyName<ReactionHitExecuteTrack>;
			template class fight::PropertyBranch<ReactionHitExecuteTrack>;
			template class fight::PropertyConditionGroup<ReactionHitExecuteTrack>;
			template class fight::TrackFactoryTemplate<ReactionHitExecuteTrack>;
			template class fight::TrackFactoryCasterTemplate<ReactionHitExecuteTrack>;
			// FUNCTION: ENGINE 0x100D3DC0
			float HitReactionTrack::GetReactionTimeMin() const
			{
				return reactionTimeMin;
			}

			// FUNCTION: ENGINE 0x100D3DD0
			float HitReactionTrack::GetReactionTimeMax() const
			{
				return reactionTimeMax;
			}

			// FUNCTION: ENGINE 0x100D3DE0
			float HitReactionTrack::GetReactionDistanceMin() const
			{
				return reactionDistanceMin;
			}

			// FUNCTION: ENGINE 0x100D3DF0
			float HitReactionTrack::GetReactionDistanceMax() const
			{
				return reactionDistanceMax;
			}

			// FUNCTION: ENGINE 0x100D3E00
			float HitReactionTrack::GetReactionHeightMin() const
			{
				return reactionHeightMin;
			}

			// FUNCTION: ENGINE 0x100D3E10
			float HitReactionTrack::GetReactionHeightMax() const
			{
				return reactionHeightMax;
			}

			// FUNCTION: ENGINE 0x100D3E20
			math::Vector HitReactionTrack::GetReactionDirection() const
			{
				return reactionDirection;
			}

			// FUNCTION: ENGINE 0x100D3E40
			int HitReactionTrack::GetAttackType() const
			{
				return attackType;
			}

			// FUNCTION: ENGINE 0x100D3E50
			const fight::Name& HitReactionTrack::GetHitType() const
			{
				return hitType;
			}

			// FUNCTION: ENGINE 0x100D3E60
			int HitReactionTrack::GetDamageType() const
			{
				return damageType;
			}

			// FUNCTION: ENGINE 0x100D3EA0
			float ReactionHitExecuteTrack::GetReactionTimeMin() const
			{
				return reactionTimeMin;
			}

			// FUNCTION: ENGINE 0x100D3EB0
			float ReactionHitExecuteTrack::GetReactionTimeMax() const
			{
				return reactionTimeMax;
			}

			// FUNCTION: ENGINE 0x100D3EC0
			float ReactionHitExecuteTrack::GetReactionDistanceMin() const
			{
				return reactionDistanceMin;
			}

			// FUNCTION: ENGINE 0x100D3ED0
			float ReactionHitExecuteTrack::GetReactionDistanceMax() const
			{
				return reactionDistanceMax;
			}

			// FUNCTION: ENGINE 0x100D3EE0
			float ReactionHitExecuteTrack::GetReactionHeightMin() const
			{
				return reactionHeightMin;
			}

			// FUNCTION: ENGINE 0x100D3EF0
			float ReactionHitExecuteTrack::GetReactionHeightMax() const
			{
				return reactionHeightMax;
			}

			// FUNCTION: ENGINE 0x100D3F00
			math::Vector ReactionHitExecuteTrack::GetReactionDirection() const
			{
				return reactionDirection;
			}

			// FUNCTION: ENGINE 0x100D3F20
			float ReactionHitExecuteTrack::GetExtraDamage() const
			{
				return extraDamage;
			}

			// FUNCTION: ENGINE 0x100D3F30
			bool ReactionHitExecuteTrack::GetUseOriginator() const
			{
				return useOriginator;
			}

			// FUNCTION: ENGINE 0x100D3F40
			bool ReactionHitExecuteTrack::GetSendAlert() const
			{
				return sendAlert;
			}

			// FUNCTION: ENGINE 0x100D3F50
			int ReactionHitExecuteTrack::GetAttackType() const
			{
				return attackType;
			}

			// FUNCTION: ENGINE 0x100D3F60
			const fight::Name& ReactionHitExecuteTrack::GetHitType() const
			{
				return hitType;
			}

			// FUNCTION: ENGINE 0x100D3F70
			int ReactionHitExecuteTrack::GetDamageType() const
			{
				return damageType;
			}

			// FUNCTION: ENGINE 0x100D3F80
			const fight::Name& ReactionHitExecuteTrack::GetCollisionFlag() const
			{
				return collisionFlag;
			}

			// ---- actions begin
			// FUNCTION: ENGINE 0x100D4090
			fight::Sequencer* HitReactionAction::GetChild()
			{
				return reinterpret_cast<fight::Sequencer*>(unknown1C + 0x14);
			}

			// FUNCTION: ENGINE 0x100D40A0
			fight::Sequencer* ReactionHitExecuteAction::GetChild()
			{
				return reinterpret_cast<fight::Sequencer*>(unknown1C + 0x24);
			}

			// FUNCTION: ENGINE 0x100D40B0
			fight::Sequencer* ReactionTimeExecuteAction::GetChild()
			{
				return &sequencer;
			}

			// FUNCTION: ENGINE 0x100D40C0
			void ReactionTimeExecuteAction::Slot6()
			{
				sequencer.Reset();
			}

			// FUNCTION: ENGINE 0x100D58F0
			bool ReactionTimeExecuteAction::Slot5(int arg, float value)
			{
				if (link.object == 0)
				{
					return false;
				}
				if (!link.object->conditions.Evaluate((int)listenerLink.Get(), (int)effectObject, (int)ownerObject, 0))
				{
					return false;
				}
				link.object->tracks.Unknown105A80A0((int)listenerLink.Get(), (int)effectObject, (int)ownerObject, &sequencer);
				return sequencer.Unknown105A45A0(true);
			}

			// FUNCTION: ENGINE 0x100D5960
			fight::Action* HitReactionTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				return new HitReactionAction(this, owner, effect);
			}

			// FUNCTION: ENGINE 0x100D59A0
			fight::Action* ReactionHitExecuteTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				return new ReactionHitExecuteAction(listener, this, owner, effect);
			}

			// FUNCTION: ENGINE 0x100D59F0
			fight::Action* ReactionTimeExecuteTrack::CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner)
			{
				return new ReactionTimeExecuteAction(listener, this, effect, owner);
			}

			// ---- actions end

			// FUNCTION: ENGINE 0x1017ADE0
			void Unknown1017ADE0()
			{
			}

			// FUNCTION: ENGINE 0x100D3F90
			void* ReactionHitExecuteTrack::Unknown100D3F90()
			{
				return (void*)((char*)this + 0x10);
			}

			// FUNCTION: ENGINE 0x100D3FA0
			void* ReactionHitExecuteTrack::Unknown100D3FA0()
			{
				return (void*)((char*)this + 0x54);
			}

			// FUNCTION: ENGINE 0x100D3FB0
			float ReactionHitExecuteTrack::Unknown100D3FB0()
			{
				return *(float*)((char*)this + 0x20);
			}

			// FUNCTION: ENGINE 0x100D3FC0
			void* ReactionHitExecuteTrack::Unknown100D3FC0()
			{
				return (void*)((char*)this + 0x28);
			}

			// FUNCTION: ENGINE 0x100D3FD0
			float ReactionHitExecuteTrack::Unknown100D3FD0()
			{
				return *(float*)((char*)this + 0x4C);
			}

			// FUNCTION: ENGINE 0x100D3FE0
			float ReactionHitExecuteTrack::Unknown100D3FE0()
			{
				return *(float*)((char*)this + 0x50);
			}

			// FUNCTION: ENGINE 0x100D3FF0
			int ReactionHitExecuteTrack::Unknown100D3FF0()
			{
				return *(int*)((char*)this + 0x60);
			}

			// FUNCTION: ENGINE 0x100D4000
			void* ReactionHitExecuteTrack::Unknown100D4000()
			{
				return (void*)((char*)this + 0x58);
			}

			// FUNCTION: ENGINE 0x100D4010
			void* ReactionHitExecuteTrack::Unknown100D4010()
			{
				return (void*)((char*)this + 0x70);
			}

			// FUNCTION: ENGINE 0x100D4020
			float ReactionHitExecuteTrack::Unknown100D4020()
			{
				return *(float*)((char*)this + 0x7C);
			}

			// FUNCTION: ENGINE 0x100D4030
			void* ReactionHitExecuteTrack::Unknown100D4030()
			{
				return (void*)((char*)this + 0x80);
			}

			// FUNCTION: ENGINE 0x100D4040
			unsigned char ReactionHitExecuteTrack::Unknown100D4040()
			{
				return *(unsigned char*)((char*)this + 0x84);
			}

			// FUNCTION: ENGINE 0x100D4110
			int ReactionHitExecuteTrack::Unknown100D4110()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4120
			int ReactionHitExecuteTrack::Unknown100D4120()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4130
			int ReactionHitExecuteTrack::Unknown100D4130()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4140
			int ReactionHitExecuteTrack::Unknown100D4140()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4220
			int ReactionHitExecuteTrack::Unknown100D4220()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4280
			int ReactionHitExecuteTrack::Unknown100D4280()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D42E0
			int ReactionHitExecuteTrack::Unknown100D42E0()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4500
			int ReactionHitExecuteTrack::Unknown100D4500()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4510
			int ReactionHitExecuteTrack::Unknown100D4510()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4570
			int ReactionHitExecuteTrack::Unknown100D4570()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D4580
			int ReactionHitExecuteTrack::Unknown100D4580()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D45E0
			int ReactionHitExecuteTrack::Unknown100D45E0()
			{
				return *(int*)((char*)this + 0x0);
			}

			// FUNCTION: ENGINE 0x100D45F0
			int ReactionHitExecuteTrack::Unknown100D45F0()
			{
				return *(int*)((char*)this + 0x0);
			}
		}
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1017AC80
// FUNCTION: ENGINE 0x1017ADF0
// FUNCTION: ENGINE 0x1017AE00
// FUNCTION: ENGINE 0x1017AE30
// FUNCTION: ENGINE 0x1017AE40
// FUNCTION: ENGINE 0x1017AE70
// FUNCTION: ENGINE 0x1017AE80
// FUNCTION: ENGINE 0x1017AEB0
// FUNCTION: ENGINE 0x1017AEE0
// FUNCTION: ENGINE 0x1017AF10
// FUNCTION: ENGINE 0x1017AF40
// FUNCTION: ENGINE 0x1017AF70
// FUNCTION: ENGINE 0x1017AF80
// FUNCTION: ENGINE 0x1017AFB0
// FUNCTION: ENGINE 0x1017AFD0
// FUNCTION: ENGINE 0x1017AFE0
// FUNCTION: ENGINE 0x1017B020
// FUNCTION: ENGINE 0x1017B030
// FUNCTION: ENGINE 0x1017B060
// FUNCTION: ENGINE 0x1017B080
// FUNCTION: ENGINE 0x1017B090
// FUNCTION: ENGINE 0x1017B0C0
// FUNCTION: ENGINE 0x1017B0F0
// FUNCTION: ENGINE 0x1017B100
// FUNCTION: ENGINE 0x1017B130
// FUNCTION: ENGINE 0x1017B150
// FUNCTION: ENGINE 0x1017B190
// FUNCTION: ENGINE 0x1017B1B0
// FUNCTION: ENGINE 0x1017B1E0
// FUNCTION: ENGINE 0x1017B210
// FUNCTION: ENGINE 0x1017B220
// FUNCTION: ENGINE 0x1017B250
// FUNCTION: ENGINE 0x1017B270
// FUNCTION: ENGINE 0x1017B280
// FUNCTION: ENGINE 0x1017B2B0
// FUNCTION: ENGINE 0x1017B2D0
// FUNCTION: ENGINE 0x1017B2E0
// FUNCTION: ENGINE 0x1017B320
// FUNCTION: ENGINE 0x1017B330
// FUNCTION: ENGINE 0x1017B360
// FUNCTION: ENGINE 0x1017B380
// FUNCTION: ENGINE 0x1017B390
// FUNCTION: ENGINE 0x1017B3C0
// FUNCTION: ENGINE 0x1017B3E0
// FUNCTION: ENGINE 0x1017B410
// FUNCTION: ENGINE 0x1017B6A0
// FUNCTION: ENGINE 0x1017B6D0
// FUNCTION: ENGINE 0x1017B6F0
// FUNCTION: ENGINE 0x1017B700
// FUNCTION: ENGINE 0x1017B730
// FUNCTION: ENGINE 0x1017B750
// FUNCTION: ENGINE 0x1017B780
// FUNCTION: ENGINE 0x1017B7A0
// FUNCTION: ENGINE 0x1017B7B0
// FUNCTION: ENGINE 0x1017B7E0
// FUNCTION: ENGINE 0x1017B800
// FUNCTION: ENGINE 0x1017B830
// FUNCTION: ENGINE 0x1017C0D0
// FUNCTION: ENGINE 0x1017C120
// FUNCTION: ENGINE 0x1017C150
// FUNCTION: ENGINE 0x1017C170
// FUNCTION: ENGINE 0x1017C1A0
// FUNCTION: ENGINE 0x1017C1D0
// FUNCTION: ENGINE 0x1017C220
