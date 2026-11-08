// Fight items of the motion group: ObstacleDistanceCondition, ObstacleTimeToObstacleCondition, ObstacleSlopeCondition, ObstacleFaceHeightSlopeCondition, ObstacleFaceHeightCondition, ObstacleColliderTypeCondition, ObstacleVelocityCondition, ObstacleLengthCondition, ObstacleWidthCondition, ObstacleHeightCondition, ObstacleAvoidExitTrack, ObstacleAvoidTrack, PushFromObstacleTrack, ObstacleTestTrack (unit 0x10193D60 - 0x10198800; no assert path, the file name is a guess).
#ifndef PROTO_FIGHTITEMS_MOTION_MOTION_OBSTACLE_H
#define PROTO_FIGHTITEMS_MOTION_MOTION_OBSTACLE_H

#include "code/engine/fight/bitfieldproperty.h"
#include "code/proto/fightitems/motion/motiondata.h"
#include "code/proto/fightitems/motion/motionaction.h"
#include "code/choreo/rootdriver.h"
#include "code/math/matrix3.h"
#include "code/engine/fight/effecttrack.h"
#include "code/math/plane.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// The obstacle event (owner kind 0x21007) the obstacle conditions and actions read: the engine's class is not named. The
			// game object handle is at +0xC like in every track owner; the fields below are the ones the conditions use.
			struct ObstacleEvent : TrackOwner
			{
				int unknown10[5];
				math::Plane plane;  // +0x24
				math::Vector position;  // +0x34
				math::Matrix3 axes;  // +0x40
				float unknown64;
				float unknown68;
				float unknown6C;
				math::Vector unknown70;
				float unknown7C;
				float unknown80;
				float unknown84;
				unsigned int colliderMask;  // +0x88
				float unknown8C;
				int unknown90;
				float unknown94;
				int unknown98;
				float unknown9C;

				// The velocity in the axes of the obstacle (name guess)
				void GetLocalVelocity(math::Vector& out) const
				{
					axes.TransformTransposed(unknown70, out);
				}
			};

			// The obstacle event a condition's owner argument is (null when the owner is none or another kind of event); the kind test is an
			// inline function in the engine, which decides where the compiler lays the failure return
			inline bool IsObstacleEvent(const ObstacleEvent* event)
			{
				return event != 0 && event->kind == 0x21007;
			}

			// RTTI: proto::fightitems::motion::ObstacleDistanceCondition (10 vftable slots, 0x14 bytes)
			class ObstacleDistanceCondition : public fight::Condition
			{
			public:
				// 0x101944A0
				ObstacleDistanceCondition();
				virtual ~ObstacleDistanceCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F8D30, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetCompare(int newValue);
				bool SetDistance(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float distance;  // +0xC
					int compare;  // +0x10
			};

			extern fight::Property** gObstacleDistanceConditionProperties;
			fight::ConditionFactory* CreateObstacleDistanceConditionFactory(const char* name);
			void RegisterObstacleDistanceConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleTimeToObstacleCondition (10 vftable slots, 0x14 bytes)
			class ObstacleTimeToObstacleCondition : public fight::Condition
			{
			public:
				// 0x10194510
				ObstacleTimeToObstacleCondition();
				virtual ~ObstacleTimeToObstacleCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F8F50, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetCompare(int newValue);
				bool SetTime(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float time;  // +0xC
					int compare;  // +0x10
			};

			extern fight::Property** gObstacleTimeToObstacleConditionProperties;
			fight::ConditionFactory* CreateObstacleTimeToObstacleConditionFactory(const char* name);
			void RegisterObstacleTimeToObstacleConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleSlopeCondition (10 vftable slots, 0x14 bytes)
			class ObstacleSlopeCondition : public fight::Condition
			{
			public:
				// 0x10194580
				ObstacleSlopeCondition();
				virtual ~ObstacleSlopeCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F9500, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetCompare(int newValue);
				bool SetSlope(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float slope;  // +0xC
					int compare;  // +0x10
			};

			extern fight::Property** gObstacleSlopeConditionProperties;
			fight::ConditionFactory* CreateObstacleSlopeConditionFactory(const char* name);
			void RegisterObstacleSlopeConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleFaceHeightSlopeCondition (10 vftable slots, 0x18 bytes)
			class ObstacleFaceHeightSlopeCondition : public fight::Condition
			{
			public:
				// 0x101945F0
				ObstacleFaceHeightSlopeCondition();
				virtual ~ObstacleFaceHeightSlopeCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F95A0, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetFaceHeightMin(float newValue);
				bool SetHeightMax(float newValue);
				bool SetSlopeMax(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float faceHeightMin;  // +0xC
					float heightMax;  // +0x10
					float slopeMax;  // +0x14
			};

			extern fight::Property** gObstacleFaceHeightSlopeConditionProperties;
			fight::ConditionFactory* CreateObstacleFaceHeightSlopeConditionFactory(const char* name);
			void RegisterObstacleFaceHeightSlopeConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleFaceHeightCondition (10 vftable slots, 0x14 bytes)
			class ObstacleFaceHeightCondition : public fight::Condition
			{
			public:
				// 0x10194680
				ObstacleFaceHeightCondition();
				virtual ~ObstacleFaceHeightCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F93C0, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetCompare(int newValue);
				bool SetHeight(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float height;  // +0xC
					int compare;  // +0x10
			};

			extern fight::Property** gObstacleFaceHeightConditionProperties;
			fight::ConditionFactory* CreateObstacleFaceHeightConditionFactory(const char* name);
			void RegisterObstacleFaceHeightConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleColliderTypeCondition (10 vftable slots, 0x14 bytes)
			class ObstacleColliderTypeCondition : public fight::Condition
			{
			public:
				// 0x101946F0
				ObstacleColliderTypeCondition();
				virtual ~ObstacleColliderTypeCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F97B0, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetCompare(int newValue);
				bool SetColliderType(int newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					int compare;  // +0xC
					int colliderType;  // +0x10
			};

			extern fight::Property** gObstacleColliderTypeConditionProperties;
			fight::ConditionFactory* CreateObstacleColliderTypeConditionFactory(const char* name);
			void RegisterObstacleColliderTypeConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleVelocityCondition (10 vftable slots, 0x18 bytes)
			class ObstacleVelocityCondition : public fight::Condition
			{
			public:
				// 0x10194760
				ObstacleVelocityCondition();
				virtual ~ObstacleVelocityCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F8EB0, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetDirection(int newValue);
				bool SetCompare(int newValue);
				bool SetVelocity(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float velocity;  // +0xC
					int compare;  // +0x10
					int direction;  // +0x14
			};

			extern fight::Property** gObstacleVelocityConditionProperties;
			fight::ConditionFactory* CreateObstacleVelocityConditionFactory(const char* name);
			void RegisterObstacleVelocityConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleLengthCondition (10 vftable slots, 0x14 bytes)
			class ObstacleLengthCondition : public fight::Condition
			{
			public:
				// 0x101947E0
				ObstacleLengthCondition();
				virtual ~ObstacleLengthCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F9280, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetCompare(int newValue);
				bool SetLength(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float length;  // +0xC
					int compare;  // +0x10
			};

			extern fight::Property** gObstacleLengthConditionProperties;
			fight::ConditionFactory* CreateObstacleLengthConditionFactory(const char* name);
			void RegisterObstacleLengthConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleWidthCondition (10 vftable slots, 0x14 bytes)
			class ObstacleWidthCondition : public fight::Condition
			{
			public:
				// 0x10194850
				ObstacleWidthCondition();
				virtual ~ObstacleWidthCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F9320, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetCompare(int newValue);
				bool SetWidth(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float width;  // +0xC
					int compare;  // +0x10
			};

			extern fight::Property** gObstacleWidthConditionProperties;
			fight::ConditionFactory* CreateObstacleWidthConditionFactory(const char* name);
			void RegisterObstacleWidthConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleHeightCondition (10 vftable slots, 0x14 bytes)
			class ObstacleHeightCondition : public fight::Condition
			{
			public:
				// 0x101948C0
				ObstacleHeightCondition();
				virtual ~ObstacleHeightCondition();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9 (0x100F9140, another unit)
				virtual bool Evaluate(int a, int b, int c, int d);

				// The members the properties write
				bool SetCompare(int newValue);
				bool SetHeight(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float height;  // +0xC
					int compare;  // +0x10
			};

			extern fight::Property** gObstacleHeightConditionProperties;
			fight::ConditionFactory* CreateObstacleHeightConditionFactory(const char* name);
			void RegisterObstacleHeightConditionFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleAvoidExitTrack (16 vftable slots, 0x30 bytes)
			class ObstacleAvoidExitTrack : public fight::Track
			{
			public:
				// 0x10194930
				ObstacleAvoidExitTrack();
				virtual ~ObstacleAvoidExitTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x100FCDF0, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);
				bool SetTangentDistance(float newValue);
				bool SetNormalDistance(float newValue);
				bool SetTurningRate(float newValue);
				bool SetPriority(int newValue);
				bool SetBlendInTime(float newValue);
				bool SetBlendOutTime(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float blendInTime;  // +0x10
					float blendOutTime;  // +0x14
					float normalDistance;  // +0x18
					float tangentDistance;  // +0x1C
					float timeBegin;  // +0x20
					float timeEnd;  // +0x24
					float turningRate;  // +0x28
					int priority;  // +0x2C
			};

			extern fight::Property** gObstacleAvoidExitTrackProperties;
			fight::TrackFactory* CreateObstacleAvoidExitTrackFactory(const char* name);
			void RegisterObstacleAvoidExitTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleAvoidTrack (16 vftable slots, 0x48 bytes)
			class ObstacleAvoidTrack : public fight::Track
			{
			public:
				// 0x10194A00
				ObstacleAvoidTrack();
				virtual ~ObstacleAvoidTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x100FD5C0, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);
				bool SetHeightMin(float newValue);
				bool SetUpVelocityMax(float newValue);
				bool SetForwardVelocityMin(float newValue);
				bool SetForwardVelocityMax(float newValue);
				bool SetTurnVelocityMin(float newValue);
				bool SetTurnVelocityMax(float newValue);
				bool SetTurnAccelerationMin(float newValue);
				bool SetTurnAccelerationMax(float newValue);
				bool SetPoleAvoidVelocity(float newValue);
				bool SetPriority(int newValue);
				bool SetBlendInTime(float newValue);
				bool SetBlendOutTime(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float blendInTime;  // +0x10
					float blendOutTime;  // +0x14
					float forwardVelocityMax;  // +0x18
					float forwardVelocityMin;  // +0x1C
					float heightMin;  // +0x20
					float poleAvoidVelocity;  // +0x24
					float timeBegin;  // +0x28
					float timeEnd;  // +0x2C
					float turnAccelerationMax;  // +0x30
					float turnAccelerationMin;  // +0x34
					float turnVelocityMax;  // +0x38
					float turnVelocityMin;  // +0x3C
					float upVelocityMax;  // +0x40
					int priority;  // +0x44
			};

			extern fight::Property** gObstacleAvoidTrackProperties;
			fight::TrackFactory* CreateObstacleAvoidTrackFactory(const char* name);
			void RegisterObstacleAvoidTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::PushFromObstacleTrack (16 vftable slots, 0x40 bytes)
			class PushFromObstacleTrack : public fight::Track
			{
			public:
				// 0x10194EE0
				PushFromObstacleTrack();
				virtual ~PushFromObstacleTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x100FCE60, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);
				bool SetJoint(const fight::Name& newValue);
				bool SetOffset(const math::Vector& newValue);
				bool SetRayVector(const math::Vector& newValue);
				bool SetCollideWith(int newValue);
				bool SetVelocity(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					fight::Name joint;  // +0x10
					math::Vector offset;  // +0x18
					math::Vector rayVector;  // +0x24
					float timeBegin;  // +0x30
					float timeEnd;  // +0x34
					float velocity;  // +0x38
					int collideWith;  // +0x3C
			};

			extern fight::Property** gPushFromObstacleTrackProperties;
			fight::TrackFactory* CreatePushFromObstacleTrackFactory(const char* name);
			void RegisterPushFromObstacleTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::ObstacleTestTrack (16 vftable slots, 0x74 bytes)
			class ObstacleTestTrack : public fight::Track
			{
			public:
				// 0x10194B40
				ObstacleTestTrack();
				virtual ~ObstacleTestTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x100FD530, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);
				bool SetLookaheadDistance(float newValue);
				bool SetCharacterHeight(float newValue);
				bool SetCharacterWidth(float newValue);
				bool SetCharacterDepth(float newValue);
				bool SetCharacterSurfaceClearance(float newValue);
				bool SetObstacleHeightMin(float newValue);
				bool SetObstacleHeightMax(float newValue);
				bool SetObstacleLengthMax(float newValue);
				bool SetSurfaceNormalOverride(const math::Vector& newValue);
				bool SetPoleAvoidVelocity(float newValue);
				fight::BranchHolder* SetBranch();
				bool SetPriority(int newValue);
				fight::ConditionList* SetConditions();

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					fight::BranchHolder branch;  // +0x10
					math::Vector surfaceNormalOverride;  // +0x34
					fight::ConditionList conditions;  // +0x40
					float characterDepth;  // +0x44
					float characterHeight;  // +0x48
					float characterSurfaceClearance;  // +0x4C
					float characterWidth;  // +0x50
					float lookaheadDistance;  // +0x54
					float obstacleHeightMax;  // +0x58
					float obstacleHeightMin;  // +0x5C
					float obstacleLengthMax;  // +0x60
					float poleAvoidVelocity;  // +0x64
					float timeBegin;  // +0x68
					float timeEnd;  // +0x6C
					int priority;  // +0x70
			};

			extern fight::Property** gObstacleTestTrackProperties;
			fight::TrackFactory* CreateObstacleTestTrackFactory(const char* name);
			void RegisterObstacleTestTrackFactory(fight::TrackRegistry* registry, const char* name);

			// 0x100F70C0: asks the object for its intersection properties and answers the result (name guess)
			int GetObstacleIntersection(engine::GameObject* object);

			// ---- actions begin
			// A buffer of 0x7000 bytes with a pointer behind it that the constructor points at the start of the buffer and the destructor
			// resets (the engine's class is not named; the obstacle actions embed one)
			struct ObstacleBuffer
			{
				ObstacleBuffer() : cursor(data)
				{
				}
				~ObstacleBuffer()
				{
					cursor = data;
				}

				unsigned char data[0x7000];
				unsigned char* cursor;
			};

			// RTTI: proto::fightitems::motion::ObstacleTestAction (9 vftable slots, 0x7044 bytes)
			class ObstacleTestAction : public fight::Action
			{
			public:
				// 0x100FCBC0
				ObstacleTestAction(ObstacleTestTrack* newTrack, fight::Track* listener, core::IRefCount* newEffect, engine::GameObjectHandle newTarget);
				// 0x100FCC60
				virtual ~ObstacleTestAction();

				// vftable slot 5 (0x100F9850)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x100F7600)
				virtual void Slot6();
				// vftable slot 7 (0x100FDD70, not reconstructed)
				virtual bool Slot7(int arg, float value);

				core::Link<ObstacleTestTrack> link;  // +0x1C
				engine::TrackWatch watch;  // +0x28
				core::IRefCount* effect;  // +0x34
				engine::GameObjectHandle target;  // +0x38
				int intersection;  // +0x3C
				ObstacleBuffer table;  // +0x40
			};

			// RTTI: proto::fightitems::motion::ObstacleAvoidAction (9 vftable slots, 0x709C bytes)
			class ObstacleAvoidAction : public fight::Action
			{
			public:
				// 0x100FCCB0
				ObstacleAvoidAction(ObstacleAvoidTrack* newTrack, engine::GameObjectHandle newTarget, core::IRefCount* newEvent);
				// 0x100FCD90
				virtual ~ObstacleAvoidAction();

				// vftable slot 5 (0x100FB810, not reconstructed)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x100F98D0)
				virtual void Slot6();
				// vftable slot 7 (0x100FE370, not reconstructed)
				virtual bool Slot7(int arg, float value);

				core::Link<ObstacleAvoidTrack> link;  // +0x1C
				engine::GameObjectHandle target;  // +0x28
				core::IRefCount* event;  // +0x2C
				choreo::RootDriver* driver;  // +0x30
				math::Vector direction;  // +0x34
				float speed;  // +0x40
				int unknown44;  // +0x44
				float unknown48;  // +0x48
				unsigned char unknown4C[0x88 - 0x4C];
				float unknown88;  // +0x88
				float unknown8C;  // +0x8C
				float unknown90;  // +0x90
				float unknown94;  // +0x94
				ObstacleBuffer table;  // +0x98
			};

			// RTTI: proto::fightitems::motion::ObstacleAvoidExitAction (9 vftable slots, 0x40 bytes)
			class ObstacleAvoidExitAction : public fight::Action
			{
			public:
				// 0x100FBAE0
				ObstacleAvoidExitAction(ObstacleAvoidExitTrack* newTrack, engine::GameObjectHandle newTarget, core::IRefCount* newEvent);
				// 0x100F99E0
				virtual ~ObstacleAvoidExitAction();

				// vftable slot 5 (0x100FBBB0, not reconstructed)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x100F9A30)
				virtual void Slot6();
				// vftable slot 7 (0x100FBE00, not reconstructed)
				virtual bool Slot7(int arg, float value);

				core::Link<ObstacleAvoidExitTrack> link;  // +0x1C
				engine::GameObjectHandle target;  // +0x28
				core::IRefCount* event;  // +0x2C
				choreo::Driver* driver;  // +0x30
				math::Vector unknown34;  // +0x34
			};

			// RTTI: proto::fightitems::motion::PushFromObstacleAction (9 vftable slots, 0x2C bytes)
			class PushFromObstacleAction : public fight::Action
			{
			public:
				// 0x100FC430
				PushFromObstacleAction(PushFromObstacleTrack* newTrack, engine::GameObjectHandle newTarget);
				// 0x100F9AC0
				virtual ~PushFromObstacleAction();

				// vftable slot 7 (0x100FC4E0)
				virtual bool Slot7(int arg, float value);

				core::Link<PushFromObstacleTrack> link;  // +0x1C
				engine::GameObjectHandle target;  // +0x28
			};

			// ---- actions end
		}
	}
}

#endif
