// Fight items of the motion group: JointAnchorToAnimationTrack (unit 0x10182180 - 0x101827B0; no assert path, the file name is a guess).
#ifndef PROTO_FIGHTITEMS_MOTION_MOTION_JOINTANCHORTOANIMATION_H
#define PROTO_FIGHTITEMS_MOTION_MOTION_JOINTANCHORTOANIMATION_H

#include "code/engine/fight/bitfieldproperty.h"
#include "code/proto/fightitems/motion/motiondata.h"
#include "code/proto/fightitems/motion/motionaction.h"
#include "code/proto/fightitems/motion/motionhelpers.h"
#include "code/math/matrix.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// RTTI: proto::fightitems::motion::JointAnchorToAnimationTrack (16 vftable slots, 0x30 bytes)
			class JointAnchorToAnimationTrack : public fight::Track
			{
			public:
				// 0x10182260
				JointAnchorToAnimationTrack();
				virtual ~JointAnchorToAnimationTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x100DD100, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);
				bool SetJoint(const fight::Name& newValue);
				bool SetAnimation(const fight::Name& newValue);
				bool SetFrame(float newValue);
				bool SetPriority(int newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

				// Getters of the members (the engine keeps their copies)
				const fight::Name& GetJoint() const;
				const fight::Name& GetAnimation() const;
				float GetFrame() const;
				int GetPriority() const;

					fight::Name animation;  // +0x10
					fight::Name joint;  // +0x18
					float frame;  // +0x20
					float timeBegin;  // +0x24
					float timeEnd;  // +0x28
					int priority;  // +0x2C
			};

			extern fight::Property** gJointAnchorToAnimationTrackProperties;
			fight::TrackFactory* CreateJointAnchorToAnimationTrackFactory(const char* name);
			void RegisterJointAnchorToAnimationTrackFactory(fight::TrackRegistry* registry, const char* name);

			// ---- actions begin
			// RTTI: proto::fightitems::motion::JointAnchorToAnimationAction (9 vftable slots, 0x74 bytes)
			class JointAnchorToAnimationAction : public fight::Action
			{
			public:
				// 0x100DC8C0
				JointAnchorToAnimationAction(JointAnchorToAnimationTrack* newTrack, core::IRefCount* owner);
				// 0x100DC700
				virtual ~JointAnchorToAnimationAction();

				// vftable slot 5 (0x100DC990)
				virtual bool Slot5(int arg, float value);
				// vftable slot 6 (0x100DC7B0)
				virtual void Slot6();
				// vftable slot 7 (0x100DC750)
				virtual bool Slot7(int arg, float value);

				core::Link<JointAnchorToAnimationTrack> link;  // +0x1C
				engine::GameObjectHandle target;  // +0x28
				choreo::Driver* driver;  // +0x2C
				choreo::Driver* secondDriver;  // +0x30
				math::Matrix matrix;  // +0x34

			public:
				int Unknown100DC870();
				int Unknown100DC880();
			};

			// ---- actions end
		}
	}
}

#endif
