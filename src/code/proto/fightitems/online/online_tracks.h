// Fight items of the online group: OnlineFlagPlayerDeathTrack, OnlineSetPairingVolumeStateTrack, OnlineSetRespawnStateTrack, OnlineSyncLocalWorldCellStreamingTrack (unit 0x10267A90 - 0x102689E0; no assert path, the file name is a guess).
#ifndef PROTO_FIGHTITEMS_ONLINE_ONLINE_TRACKS_H
#define PROTO_FIGHTITEMS_ONLINE_ONLINE_TRACKS_H

#include "code/engine/fight/bitfieldproperty.h"
#include "code/proto/fightitems/ai/aiaction.h"
#include "code/proto/fightitems/motion/motiondata.h"
#include "code/proto/fightitems/scenario/scenariodata.h"
#include "code/proto/fightitems/ai/aidata.h"
#include "code/proto/fightitems/online/onlinedata.h"
#include "code/proto/fightitems/motion/motionaction.h"

namespace proto
{
	namespace fightitems
	{
		namespace online
		{
			// RTTI: proto::fightitems::online::OnlineFlagPlayerDeathTrack (16 vftable slots, 0x18 bytes)
			class OnlineFlagPlayerDeathTrack : public fight::Track
			{
			public:
				// 0x10267B60
				OnlineFlagPlayerDeathTrack();
				virtual ~OnlineFlagPlayerDeathTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x10266340, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetPlayerToTell(int newValue);
				bool SetPlayerThatDied(int newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					int playerThatDied;  // +0x10
					int playerToTell;  // +0x14
			};

			extern fight::Property** gOnlineFlagPlayerDeathTrackProperties;
			fight::TrackFactory* CreateOnlineFlagPlayerDeathTrackFactory(const char* name);
			void RegisterOnlineFlagPlayerDeathTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::online::OnlineSetPairingVolumeStateTrack (16 vftable slots, 0x18 bytes)
			class OnlineSetPairingVolumeStateTrack : public fight::Track
			{
			public:
				// 0x10267BF0
				OnlineSetPairingVolumeStateTrack();
				virtual ~OnlineSetPairingVolumeStateTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x102663E0, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetVolumeType(int newValue);
				bool SetInVolume(bool newValue);

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					int volumeType;  // +0x10
					bool inVolume;  // +0x14
					unsigned char unknown15[0x3];
			};

			extern fight::Property** gOnlineSetPairingVolumeStateTrackProperties;
			fight::TrackFactory* CreateOnlineSetPairingVolumeStateTrackFactory(const char* name);
			void RegisterOnlineSetPairingVolumeStateTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::online::OnlineSetRespawnStateTrack (16 vftable slots, 0x18 bytes)
			class OnlineSetRespawnStateTrack : public fight::Track
			{
			public:
				// 0x10267C80
				OnlineSetRespawnStateTrack();
				virtual ~OnlineSetRespawnStateTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x10266390, another unit)
				virtual fight::Action* CreateAction(fight::Track* listener, core::IRefCount* effect, core::IRefCount* owner);

				// The members the properties write
				bool SetPlayer(int newValue);
				bool SetState(int newValue);
				int GetPlayer() const
				{
					return player;
				}

				// The property list, built once and freed again
				static void RegisterProperties();
				static void ClearProperties();

					int player;  // +0x10
					int state;  // +0x14
			};

			extern fight::Property** gOnlineSetRespawnStateTrackProperties;
			fight::TrackFactory* CreateOnlineSetRespawnStateTrackFactory(const char* name);
			void RegisterOnlineSetRespawnStateTrackFactory(fight::TrackRegistry* registry, const char* name);

			// RTTI: proto::fightitems::online::OnlineSyncLocalWorldCellStreamingTrack (16 vftable slots, 0x18 bytes)
			class OnlineSyncLocalWorldCellStreamingTrack : public fight::Track
			{
			public:
				// 0x10267D10
				OnlineSyncLocalWorldCellStreamingTrack();
				virtual ~OnlineSyncLocalWorldCellStreamingTrack();

				// vftable slot 0
				virtual fight::Property* GetProperty(int index);
				// vftable slot 9
				virtual float GetTimeBegin() const;
				// vftable slot 10
				virtual float Slot10() const;
				// vftable slot 15 (0x102662F0, another unit)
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

			extern fight::Property** gOnlineSyncLocalWorldCellStreamingTrackProperties;
			fight::TrackFactory* CreateOnlineSyncLocalWorldCellStreamingTrackFactory(const char* name);
			void RegisterOnlineSyncLocalWorldCellStreamingTrackFactory(fight::TrackRegistry* registry, const char* name);

			// ---- actions begin
			// RTTI: proto::fightitems::online::OnlineFlagPlayerDeathAction (9 vftable slots, 0x2C bytes)
			class OnlineFlagPlayerDeathAction : public fight::Action
			{
			public:
				// 0x10265E30
				OnlineFlagPlayerDeathAction(OnlineFlagPlayerDeathTrack* newTrack, engine::GameObjectHandle newTarget);
				// 0x10265AF0
				virtual ~OnlineFlagPlayerDeathAction();

				// vftable slot 5 (0x10265ED0)
				virtual bool Slot5(int arg, float value);

				core::Link<OnlineFlagPlayerDeathTrack> link;  // +0x1C
				engine::GameObjectHandle target;  // +0x28
			};

			// RTTI: proto::fightitems::online::OnlineSetRespawnStateAction (0x2C bytes; base fight::Action)
			class OnlineSetRespawnStateAction : public fight::Action
			{
			public:
				// 0x10265FA0
				OnlineSetRespawnStateAction(OnlineSetRespawnStateTrack* newTrack, engine::GameObjectHandle newTarget);
				// 0x10265B40
				virtual ~OnlineSetRespawnStateAction();
				virtual bool Slot5(int arg, float value);  // 0x10266060

				core::Link<OnlineSetRespawnStateTrack> link;  // +0x1C
				engine::GameObjectHandle target;  // +0x28
			};

			// RTTI: proto::fightitems::online::OnlineSyncLocalWorldCellStreamingAction (0x2C bytes; base fight::Action)
			class OnlineSyncLocalWorldCellStreamingAction : public fight::Action
			{
			public:
				// 0x10265BC0
				explicit OnlineSyncLocalWorldCellStreamingAction(engine::GameObjectHandle newTarget);
				// 0x10265760
				virtual ~OnlineSyncLocalWorldCellStreamingAction();
				virtual bool Slot5(int arg, float value);  // 0x10265770
				virtual void Slot6();  // 0x10265790
				virtual bool Slot7(int arg, float value);  // 0x102666D0

				engine::GameObjectHandle target;  // +0x1C
				unsigned int unknown20;  // +0x20
				unsigned int unknown24;  // +0x24
				bool unknown28;  // +0x28
				unsigned char unknown29[0x3];
			};

			// RTTI: proto::fightitems::online::OnlineSetPairingVolumeStateAction (9 vftable slots, 0x30 bytes)
			class OnlineSetPairingVolumeStateAction : public fight::Action
			{
			public:
				// 0x102660F0
				OnlineSetPairingVolumeStateAction(OnlineSetPairingVolumeStateTrack* newTrack, engine::GameObjectHandle newTouch, engine::GameObjectHandle newTrigger);
				// 0x10265B90
				virtual ~OnlineSetPairingVolumeStateAction();

				// vftable slot 5 (0x102661B0)
				virtual bool Slot5(int arg, float value);

				core::Link<OnlineSetPairingVolumeStateTrack> link;  // +0x1C
				engine::GameObjectHandle touch;                     // +0x28
				engine::GameObjectHandle trigger;                   // +0x2C
			};


			// ---- actions end
		}
	}
}

#endif
