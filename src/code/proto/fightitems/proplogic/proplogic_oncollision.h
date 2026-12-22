// Fight items of the proplogic group: OnCollisionTrack, WaitOnCollisionTrack (unit 0x1025EFA0 - 0x1025FC60; no assert path, the file name is a guess).
#ifndef PROTO_FIGHTITEMS_PROPLOGIC_PROPLOGIC_ONCOLLISION_H
#define PROTO_FIGHTITEMS_PROPLOGIC_PROPLOGIC_ONCOLLISION_H

#include "code/engine/fight/bitfieldproperty.h"
#include "code/engine/physics/collisioncallback.h"
#include "code/proto/fightitems/ai/aiaction.h"
#include "code/proto/fightitems/motion/motiondata.h"
#include "code/proto/fightitems/scenario/scenariodata.h"
#include "code/proto/fightitems/ai/aidata.h"
#include "code/proto/fightitems/proplogic/proplogicdata.h"

namespace proto
{
	namespace fightitems
	{
		namespace proplogic
		{
			// RTTI: proto::fightitems::proplogic::OnCollisionTrack (16 vftable slots, 0x4C bytes)
			class OnCollisionTrack : public fight::Track
			{
			public:
				// 0x1025F0E0
				OnCollisionTrack();
				virtual ~OnCollisionTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x1025EBA0, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);
				bool SetCollideWith(int newValue);
				bool SetImpulseThreshold(float newValue);
				fight::BranchHolder* SetBranch();
				bool SetPriority(int newValue);
				fight::ConditionList* SetConditions();

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					fight::BranchHolder branch;  // +0x10
					fight::ConditionList conditions;  // +0x34
					float impulseThreshold;  // +0x38
					float timeBegin;  // +0x3C
					float timeEnd;  // +0x40
					int priority;  // +0x44
					int collideWith;  // +0x48
			};

			extern fight::Property** gOnCollisionTrackProperties;
			fight::TrackFactory* CreateOnCollisionTrackFactory(const char* name);
			void RegisterOnCollisionTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::proplogic::WaitOnCollisionTrack (16 vftable slots, 0x20 bytes)
			class WaitOnCollisionTrack : public fight::Track
			{
			public:
				// 0x1025F1D0
				WaitOnCollisionTrack();
				virtual ~WaitOnCollisionTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x1025EB00, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);
				bool SetCollideWith(int newValue);
				bool SetImpulseThreshold(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float impulseThreshold;  // +0x10
					float timeBegin;  // +0x14
					float timeEnd;  // +0x18
					int collideWith;  // +0x1C
			};

			extern fight::Property** gWaitOnCollisionTrackProperties;
			fight::TrackFactory* CreateWaitOnCollisionTrackFactory(const char* name);
			void RegisterWaitOnCollisionTrackFactory(fight::TrackRegistry* registry, const char* name);

			// ---- actions begin

			// RTTI: none (the actions of the two collision tracks; the names are guesses)
			class WaitOnCollisionAction : public fight::Action
			{
			public:
				// RTTI: proto::fightitems::proplogic::WaitOnCollisionAction::WaitOnCollisionCallback: tells the action that the object collided
				class WaitOnCollisionCallback : public engine::CollisionResponseCallback
				{
				public:
					WaitOnCollisionCallback() : owner(0)
					{
					}
					// vftable slot 0 (0x1025E350): the compiler's destructor
					// vftable slot 1 (0x1025EB50)
					virtual void OnCollision(int first, int second, int third);

					WaitOnCollisionAction* owner;  // +0x14
				};

				// 0x1025E660
				WaitOnCollisionAction(WaitOnCollisionTrack* newTrack, engine::GameObjectHandle newTarget);
				// 0x1025E4D0
				virtual ~WaitOnCollisionAction();

				// vftable slot 5 (0x1025E2C0)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x1025E2F0)
				virtual void Slot6();
				// vftable slot 7 (0x1025E2E0)
				virtual bool Slot7(int arg, float value);

				// 0x1025E750 (not reconstructed): a collision of the object (the arguments are not known)
				void OnCollision(int first, int second, int third);

				WaitOnCollisionCallback callback;  // +0x1C
				float unknown34;  // +0x34
				bool collided;  // +0x38
				engine::GameObjectHandle target;  // +0x3A
				core::Link<WaitOnCollisionTrack> link;  // +0x40
			};

			class OnCollisionAction : public fight::Action
			{
			public:
				// 0x1025E830
				OnCollisionAction(fight::Track* listener, OnCollisionTrack* newTrack, core::IRefCount* effect, core::IRefCount* owner, engine::GameObjectHandle target);
				// RTTI: proto::fightitems::proplogic::OnCollisionAction::OnCollisionCallback
				class OnCollisionCallback : public engine::CollisionResponseCallback
				{
				public:
					virtual void OnCollision(int first, int second, int third);

					OnCollisionAction* owner;  // +0x14
				};

				virtual ~OnCollisionAction();
				virtual bool Slot5(int arg, float value);
				virtual void Slot6();

				unsigned char unknown1C[0x40 - 0x1C];
				OnCollisionCallback callback;  // +0x40
				int runArgument;  // +0x58
				unsigned char unknown5C[0x60 - 0x5C];
			};

			// ---- actions end
		}
	}
}

#endif
