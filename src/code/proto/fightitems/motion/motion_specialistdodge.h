// Fight items of the motion group: SpecialistDodgeTrack (unit 0x101B5700 - 0x101B5FB0; no assert path, the file name is a guess).
#ifndef PROTO_FIGHTITEMS_MOTION_MOTION_SPECIALISTDODGE_H
#define PROTO_FIGHTITEMS_MOTION_MOTION_SPECIALISTDODGE_H

#include "code/engine/fight/bitfieldproperty.h"
#include "code/proto/fightitems/motion/motiondata.h"
#include "code/proto/fightitems/motion/motionaction.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// RTTI: proto::fightitems::motion::SpecialistDodgeTrack (16 vftable slots, 0x44 bytes)
			class SpecialistDodgeTrack : public fight::Track
			{
			public:
				// 0x101B5890
				SpecialistDodgeTrack();
				virtual ~SpecialistDodgeTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x10119380, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);
				bool SetMoveBegin(float newValue);
				bool SetMoveEnd(float newValue);
				bool SetMoveDistance(float newValue);
				bool SetPriority(int newValue);
				bool SetBlendInTime(float newValue);
				bool SetBlendOutTime(float newValue);
				bool SetDistanceToAttractorWeight(float newValue);
				bool SetMaxDistanceToAttractor(float newValue);
				fight::TrackGroup* GetLeftAnim();
				fight::TrackGroup* GetRightAnim();
				fight::TrackGroup* GetBackAnim();

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

				// Accessors the engine keeps as unreferenced copies in the action half (names guessed)
				float GetMoveBegin() const;
				float GetMoveEnd() const;
				float GetMoveDistance() const;
				int GetPriority() const;
				float GetBlendInTime() const;
				float GetBlendOutTime() const;
				float GetDistanceToAttractorWeight() const;
				float GetMaxDistanceToAttractor() const;

					fight::TrackGroup backAnim;  // +0x10
					fight::TrackGroup leftAnim;  // +0x14
					fight::TrackGroup rightAnim;  // +0x18
					float blendInTime;  // +0x1C
					float blendOutTime;  // +0x20
					float distanceToAttractorWeight;  // +0x24
					float maxDistanceToAttractor;  // +0x28
					float moveBegin;  // +0x2C
					float moveDistance;  // +0x30
					float moveEnd;  // +0x34
					float timeBegin;  // +0x38
					float timeEnd;  // +0x3C
					int priority;  // +0x40

			public:
				void* Unknown10118A40();
				void* Unknown10118A50();
				void* Unknown10118A60();
				float Unknown10118A80();
				int Unknown10118AD0();
				int Unknown10118AE0();
				void* Unknown10118B10();
				int Unknown10118B50();
				int Unknown10118E60();
				int Unknown10118E70();
			};

			extern fight::Property** gSpecialistDodgeTrackProperties;
			fight::TrackFactory* CreateSpecialistDodgeTrackFactory(const char* name);
			void RegisterSpecialistDodgeTrackFactory(fight::TrackRegistry* registry, const char* name);

			// ---- actions begin

			// RTTI: proto::fightitems::motion::SpecialistDodgeAction (fight::Action; size 0xB0)
			class SpecialistDodgeAction : public fight::Action
			{
			public:
				// 0x10118E80
				SpecialistDodgeAction(SpecialistDodgeTrack* newTrack, engine::GameObjectHandle newTarget, fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);
				virtual ~SpecialistDodgeAction();
				virtual fight::Sequencer* GetChild();
				virtual bool Slot5(int arg, float value);
				virtual void Slot6();
				virtual bool Slot7(int arg, float value);

				// 0x10119290: the update inside the dodge's window (name unknown)
				void Unknown10119290(float value);

				core::Link<SpecialistDodgeTrack> link;  // +0x1C
				unsigned char unknown28[0x3C - 0x28];
				float time;  // +0x3C
				unsigned char unknown40[0x68 - 0x40];
				fight::Sequencer sequencer;  // +0x68
				unsigned char unknownAfterSequencer[0xB0 - 0x68 - sizeof(fight::Sequencer)];
			};

			// ---- actions end
		}
	}
}

#endif
