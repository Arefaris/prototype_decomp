// Fight items of the motion group: AutoTargetTrack, AutoTargetClearTrack, AutoTargetPositionTrack, FlyingAutoTargetTrack, PedestrianAutoTargetTrack, AutoTargetPlayerTrack (unit 0x10140FC0 - 0x10143E60; no assert path, the file name is a guess).
#ifndef PROTO_FIGHTITEMS_MOTION_AUTOTARGET_H
#define PROTO_FIGHTITEMS_MOTION_AUTOTARGET_H

#include "code/engine/fight/bitfieldproperty.h"
#include "code/proto/fightitems/motion/motiondata.h"
#include "code/proto/fightitems/ai/aicodemessages.h"
#include "code/proto/fightitems/motion/motionaction.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// RTTI: proto::fightitems::motion::AutoTargetTrack (16 vftable slots, 0x54 bytes)
			class AutoTargetTrack : public fight::Track
			{
			public:
				// 0x10141600
				AutoTargetTrack();
				virtual ~AutoTargetTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x1009C940, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float value);
				bool SetTimeEnd(float value);
				bool SetTurningVelocity(float value);
				bool SetUseInput(bool value);
				bool SetUseCamera(bool value);
				bool SetDirection(const math::Vector& value);
				bool SetArc(float value);
				bool SetMaxDistance(float value);
				bool SetCheckArc(bool value);
				bool SetCheckDistance(bool value);
				bool SetOrientOffsetFromTarget(float value);
				bool SetTargetFilter(int value);
				bool SetTargetOverrides(int value);
				bool SetMinPriorityTargetClass(int value);
				bool SetMaxPriorityTargetClass(int value);
				bool SetPriority(int value);
				bool SetBlendInTime(float value);
				bool SetBlendOutTime(float value);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					math::Vector direction;  // +0x10
					float arc;  // +0x1C
					float blendInTime;  // +0x20
					float blendOutTime;  // +0x24
					float maxDistance;  // +0x28
					float orientOffsetFromTarget;  // +0x2C
					float timeBegin;  // +0x30
					float timeEnd;  // +0x34
					float turningVelocity;  // +0x38
					int maxPriorityTargetClass;  // +0x3C
					int minPriorityTargetClass;  // +0x40
					int priority;  // +0x44
					int targetFilter;  // +0x48
					int targetOverrides;  // +0x4C
					bool checkArc;  // +0x50
					bool checkDistance;  // +0x51
					bool useCamera;  // +0x52
					bool useInput;  // +0x53
			};

			extern fight::Property** gAutoTargetTrackProperties;
			fight::TrackFactory* CreateAutoTargetTrackFactory(const char* name);
			void RegisterAutoTargetTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::AutoTargetClearTrack (16 vftable slots, 0x14 bytes)
			class AutoTargetClearTrack : public fight::Track
			{
			public:
				// 0x10141720
				AutoTargetClearTrack();
				virtual ~AutoTargetClearTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x10099130, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float value);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float timeBegin;  // +0x10
			};

			extern fight::Property** gAutoTargetClearTrackProperties;
			fight::TrackFactory* CreateAutoTargetClearTrackFactory(const char* name);
			void RegisterAutoTargetClearTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::AutoTargetPositionTrack (16 vftable slots, 0x34 bytes)
			class AutoTargetPositionTrack : public fight::Track
			{
			public:
				// 0x101417B0
				AutoTargetPositionTrack();
				virtual ~AutoTargetPositionTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x1009C990, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float value);
				bool SetTimeEnd(float value);
				bool SetOffset(const math::Vector& value);
				bool SetVelocity(float value);
				bool SetPriority(int value);
				bool SetBlendInTime(float value);
				bool SetBlendOutTime(float value);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					math::Vector offset;  // +0x10
					float blendInTime;  // +0x1C
					float blendOutTime;  // +0x20
					float timeBegin;  // +0x24
					float timeEnd;  // +0x28
					float velocity;  // +0x2C
					int priority;  // +0x30
			};

			extern fight::Property** gAutoTargetPositionTrackProperties;
			fight::TrackFactory* CreateAutoTargetPositionTrackFactory(const char* name);
			void RegisterAutoTargetPositionTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::FlyingAutoTargetTrack (16 vftable slots, 0x5C bytes)
			class FlyingAutoTargetTrack : public fight::Track
			{
			public:
				// 0x10141890
				FlyingAutoTargetTrack();
				virtual ~FlyingAutoTargetTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x1009CBF0, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float value);
				bool SetTimeEnd(float value);
				bool SetVelocity(float value);
				bool SetTurningVelocity(float value);
				bool SetOffset(const math::Vector& value);
				bool SetArc(float value);
				bool SetMaxDistance(float value);
				bool SetCheckArc(bool value);
				bool SetCheckDistance(bool value);
				bool SetTargetFilter(int value);
				bool SetStickToTarget(bool value);
				bool SetUseExistingAutoTarget(bool value);
				bool SetUseReactionHitEvent(bool value);
				bool SetCharacterHeight(float value);
				bool SetCharacterWidth(float value);
				bool SetMinPriorityTargetClass(int value);
				bool SetMaxPriorityTargetClass(int value);
				bool SetPriority(int value);
				bool SetBlendInTime(float value);
				bool SetBlendOutTime(float value);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					math::Vector offset;  // +0x10
					float arc;  // +0x1C
					float blendInTime;  // +0x20
					float blendOutTime;  // +0x24
					float characterHeight;  // +0x28
					float characterWidth;  // +0x2C
					float maxDistance;  // +0x30
					float timeBegin;  // +0x34
					float timeEnd;  // +0x38
					float turningVelocity;  // +0x3C
					float velocity;  // +0x40
					int maxPriorityTargetClass;  // +0x44
					int minPriorityTargetClass;  // +0x48
					int priority;  // +0x4C
					int targetFilter;  // +0x50
					bool checkArc;  // +0x54
					bool checkDistance;  // +0x55
					bool stickToTarget;  // +0x56
					bool useExistingAutoTarget;  // +0x57
					bool useReactionHitEvent;  // +0x58
					unsigned char unknown59[0x3];
			};

			extern fight::Property** gFlyingAutoTargetTrackProperties;
			fight::TrackFactory* CreateFlyingAutoTargetTrackFactory(const char* name);
			void RegisterFlyingAutoTargetTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::PedestrianAutoTargetTrack (16 vftable slots, 0x2C bytes)
			class PedestrianAutoTargetTrack : public fight::Track
			{
			public:
				// 0x101419D0
				PedestrianAutoTargetTrack();
				virtual ~PedestrianAutoTargetTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x1009CC30, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float value);
				bool SetTimeEnd(float value);
				bool SetTurningVelocity(float value);
				bool SetOrientOffsetFromTarget(float value);
				bool SetPriority(int value);
				bool SetBlendInTime(float value);
				bool SetBlendOutTime(float value);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float blendInTime;  // +0x10
					float blendOutTime;  // +0x14
					float orientOffsetFromTarget;  // +0x18
					float timeBegin;  // +0x1C
					float timeEnd;  // +0x20
					float turningVelocity;  // +0x24
					int priority;  // +0x28
			};

			extern fight::Property** gPedestrianAutoTargetTrackProperties;
			fight::TrackFactory* CreatePedestrianAutoTargetTrackFactory(const char* name);
			void RegisterPedestrianAutoTargetTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::AutoTargetPlayerTrack (16 vftable slots, 0x24 bytes)
			class AutoTargetPlayerTrack : public fight::Track
			{
			public:
				// 0x10141A90
				AutoTargetPlayerTrack();
				virtual ~AutoTargetPlayerTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x1009C9E0, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float value);
				bool SetTimeEnd(float value);
				bool SetSetTarget(bool value);
				bool SetArc(float value);
				bool SetMaxDistance(float value);
				bool SetKeepChecking(bool value);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float arc;  // +0x10
					float maxDistance;  // +0x14
					float timeBegin;  // +0x18
					float timeEnd;  // +0x1C
					bool keepChecking;  // +0x20
					bool setTarget;  // +0x21
					unsigned char unknown22[0x2];
			};

			extern fight::Property** gAutoTargetPlayerTrackProperties;
			fight::TrackFactory* CreateAutoTargetPlayerTrackFactory(const char* name);
			void RegisterAutoTargetPlayerTrackFactory(fight::TrackRegistry* registry, const char* name);

			// ---- actions begin
			// RTTI: proto::fightitems::motion::AutoTargetClearAction (9 vftable slots, 0x20 bytes)
			class AutoTargetClearAction : public fight::Action
			{
			public:
				// 0x10098EA0
				explicit AutoTargetClearAction(engine::GameObjectHandle newTarget);
				// 0x10098ED0
				virtual ~AutoTargetClearAction();

				// vftable slot 5 (0x10099C00)
				virtual bool Slot5(int arg, float value);

				engine::GameObjectHandle target;  // +0x1C
			};

			// RTTI: proto::fightitems::motion::AutoTargetPositionAction (9 vftable slots, 0x30 bytes)
			class AutoTargetPositionAction : public fight::Action
			{
			public:
				// 0x1009AC20
				AutoTargetPositionAction(AutoTargetPositionTrack* newTrack, engine::GameObjectHandle newTarget);
				// 0x10099B40
				virtual ~AutoTargetPositionAction();

				// vftable slot 5 (0x1009ACC0)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x10099B80)
				virtual void Slot6();
				// vftable slot 7 (0x1009AD90)
				virtual bool Slot7(int arg, float value);

				core::Link<AutoTargetPositionTrack> link;  // +0x1C
				engine::GameObjectHandle target;  // +0x28
				choreo::RootDriver* driver;  // +0x2C
			};

			// RTTI: proto::fightitems::motion::AutoTargetPlayerAction (9 vftable slots, 0x30 bytes)
			class AutoTargetPlayerAction : public fight::Action
			{
			public:
				// 0x1009B110
				AutoTargetPlayerAction(AutoTargetPlayerTrack* newTrack, engine::GameObjectHandle newTarget);
				// 0x10099CB0
				virtual ~AutoTargetPlayerAction();

				// vftable slot 5 (0x1009CA30)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x10099CE0)
				virtual void Slot6();
				// vftable slot 7 (0x1009CC80)
				virtual bool Slot7(int arg, float value);

				core::Link<AutoTargetPlayerTrack> link;  // +0x1C
				engine::GameObjectHandle target;  // +0x28
				engine::HandleBase unknown2C;  // +0x2C
			};

			// RTTI: proto::fightitems::motion::FlyingAutoTargetAction (9 vftable slots, 0x44 bytes)
			class FlyingAutoTargetAction : public fight::Action
			{
			public:
				// 0x1009B320
				FlyingAutoTargetAction(FlyingAutoTargetTrack* newTrack, core::IRefCount* newOwner);
				virtual ~FlyingAutoTargetAction();

				// vftable slot 5 (0x1009B430): begin
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x10099DE0): end
				virtual void Slot6();
				// vftable slot 7 (0x1009B6D0): update
				virtual bool Slot7(int arg, float value);

				core::Link<FlyingAutoTargetTrack> link;  // +0x1C
				core::IRefCount* reactionRecord;          // +0x28 (the branch's hit reaction record; receiver at +0x1C of it)
				engine::GameObjectHandle target;          // +0x2C (the owning character)
				choreo::RootDriver* driver;               // +0x30
				engine::GameObjectHandle currentTarget;   // +0x34 (stored target handle)
				math::Vector stickPoint;                  // +0x38 (his position in the target's frame, stickToTarget)
			};

			// RTTI: proto::fightitems::motion::AutoTargetAction (9 vftable slots, 0x48 bytes)
			class AutoTargetAction : public fight::Action
			{
			public:
				// 0x1009A180
				AutoTargetAction(AutoTargetTrack* newTrack, engine::GameObjectHandle newTarget, core::IRefCount* newOwner);
				// 0x10099A50
				virtual ~AutoTargetAction();

				// vftable slot 5 (0x1009A260)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x10099AA0)
				virtual void Slot6();
				// vftable slot 7 (0x1009A530)
				virtual bool Slot7(int arg, float value);

				core::Link<AutoTargetTrack> link;  // +0x1C
				engine::GameObjectHandle target;   // +0x28
				core::IRefCount* reactionRecord;   // +0x2C
				choreo::RootDriver* driver;        // +0x30
				math::Vector unknown34;                 // +0x34
				bool unknown40;                    // +0x40
				engine::GameObjectHandle currentTarget;  // +0x42
				bool unknown46;                    // +0x46
			};

			// RTTI: proto::fightitems::motion::PedestrianAutoTargetAction (9 vftable slots, 0x44 bytes)
			class PedestrianAutoTargetAction : public fight::Action
			{
			public:
				// 0x1009C330
				PedestrianAutoTargetAction(PedestrianAutoTargetTrack* newTrack, engine::GameObjectHandle newTarget, core::IRefCount* newOwner);
				// 0x10099E80
				virtual ~PedestrianAutoTargetAction();

				// vftable slot 5 (0x1009C400)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x10099ED0)
				virtual void Slot6();
				// vftable slot 7 (0x1009C500)
				virtual bool Slot7(int arg, float value);

				core::Link<PedestrianAutoTargetTrack> link;  // +0x1C
				engine::GameObjectHandle target;             // +0x28
				core::IRefCount* reactionRecord;             // +0x2C
				choreo::RootDriver* driver;                  // +0x30
				math::Vector unknown34;                 // +0x34
				engine::GameObjectHandle currentTarget;      // +0x40
			};

			// ---- actions end
		}
	}
}

#endif
