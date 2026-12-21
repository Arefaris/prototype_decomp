// Fight items of the motion group: DeathOnEndTrack, DeathTrack (unit 0x10151930 - 0x101521B0; no assert path, the file name is a guess).
#ifndef PROTO_FIGHTITEMS_MOTION_DEATH_H
#define PROTO_FIGHTITEMS_MOTION_DEATH_H

#include "code/engine/fight/bitfieldproperty.h"
#include "code/proto/fightitems/motion/motiondata.h"
#include "code/proto/fightitems/motion/motionaction.h"

namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// RTTI: proto::fightitems::motion::DeathOnEndTrack (16 vftable slots, 0x18 bytes)
			class DeathOnEndTrack : public fight::Track
			{
			public:
				// 0x101519E0
				DeathOnEndTrack();
				virtual ~DeathOnEndTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x100B0630, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetTimeEnd(float newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					float timeBegin;  // +0x10
					float timeEnd;  // +0x14
			};

			extern fight::Property** gDeathOnEndTrackProperties;
			fight::TrackFactory* CreateDeathOnEndTrackFactory(const char* name);
			void RegisterDeathOnEndTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::motion::DeathTrack (16 vftable slots, 0x20 bytes)
			class DeathTrack : public fight::Track
			{
			public:
				// 0x10151AD0
				DeathTrack();
				virtual ~DeathTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x100B0670, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetTimeBegin(float newValue);
				bool SetDeadTemplate(const fight::Name& newValue);
				bool SetCopyDrawable(bool newValue);
				bool SetGrabberIsOriginator(bool newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

				// Getters of the members (the engine keeps their copies)
				const fight::Name& GetDeadTemplate() const;
				bool GetCopyDrawable() const;
				bool GetGrabberIsOriginator() const;

					fight::Name deadTemplate;  // +0x10
					float timeBegin;  // +0x18
					bool copyDrawable;  // +0x1C
					bool grabberIsOriginator;  // +0x1D
					unsigned char unknown1E[0x2];
			};

			extern fight::Property** gDeathTrackProperties;
			fight::TrackFactory* CreateDeathTrackFactory(const char* name);
			void RegisterDeathTrackFactory(fight::TrackRegistry* registry, const char* name);

			// ---- actions begin

			// RTTI: proto::fightitems::motion::DeathOnEndAction (9 vftable slots, 0x24 bytes)
			class DeathOnEndAction : public fight::Action
			{
			public:
				// 0x100B0050
				explicit DeathOnEndAction(engine::GameObjectHandle newTarget);
				// 0x100AFE70
				virtual ~DeathOnEndAction();

				// vftable slot 6 (0x100B00E0)
				virtual void Slot6();

				engine::GameObjectHandle target;      // +0x1C
				engine::GameObjectHandle originator;  // +0x20
			};

			// 0x100AFD50: the object that dealt the damage to another one (name guess)
			void GetDamageOriginator(engine::GameObject* object, engine::GameObjectHandle& originator);


			// ---- actions end

			// RTTI: proto::fightitems::motion::DeathAction (9 vftable slots, 0x34 bytes)
			class DeathAction : public fight::Action
			{
			public:
				// 0x100B01A0 (not reconstructed)
				DeathAction(DeathTrack* newTrack, engine::GameObjectHandle newTarget, core::IRefCount* newOwner);
				// 0x100B0020
				virtual ~DeathAction();

				// vftable slot 7 (0x100B0400)
				virtual bool Slot7(int arg, float value);

				engine::GameObjectHandle target;  // +0x1C
				core::Link<DeathTrack> link;  // +0x20
				engine::GameObjectHandle originator;  // +0x2C
				int unknown30;  // +0x30
			};
		}
	}
}

#endif
