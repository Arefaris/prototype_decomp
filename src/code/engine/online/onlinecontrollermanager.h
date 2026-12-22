// engine::OnlineControllerManager (RTTI name): the controller manager of an online session. It stands in for the input
// system's own manager, sends what the local controllers do to the other players and hands what theirs send to the
// input system. Unit 0x108C8250 - 0x108C8E00 (no assert path; the directory and file name are guesses). Names other
// than the RTTI ones are guesses.
#ifndef ENGINE_ONLINE_ONLINECONTROLLERMANAGER_H
#define ENGINE_ONLINE_ONLINECONTROLLERMANAGER_H

#include "code/engine/controller/inputsystem.h"
#include "code/engine/online/consolemanagercallback.h"

namespace engine
{
	class NetConnection;
	class OnlineManager;

	class TimeSync
	{
	public:
		// RTTI: engine::TimeSync::Callback (1 slot)
		class Callback
		{
		public:
			virtual void OnTimeSync(unsigned int time, unsigned int rate) = 0;
		};
	};

	class OnlineControllerManager : public controller::ControllerManagerInterface,
		public controller::ControllerManagerInterface::Callback, public controller::SlotManager,
		public TimeSync::Callback, public ConsoleManager::Callback
	{
	public:
		// 0x108C8D20 (deleting destructor 0x108C8DC0)
		virtual ~OnlineControllerManager();

		// ControllerManagerInterface (0x108C85C0, 0x108C89D0, 0x108C8440, 0x108C8920, 0x108C8250)
		virtual void SetFlags(unsigned int id, unsigned int flags, bool set);
		virtual void SetValue(unsigned int id, int value);
		virtual void Release(unsigned int id, int slot);
		virtual void Collect(container::SListBase* players);
		virtual void CollectActive(container::SListBase* players, float time);

		// ControllerManagerInterface::Callback (0x108C8270, 0x108C8520, 0x108C8530)
		virtual void OnFlags(unsigned int id, unsigned int flags, bool set, int which);
		virtual void OnValue(unsigned int id, int value);
		virtual void OnRelease(unsigned int id, int value);

		// SlotManager (0x108C8540)
		virtual void Notify(int a, int b);

		// TimeSync::Callback (0x108C8930)
		virtual void OnTimeSync(unsigned int time, unsigned int rate);

		// ConsoleManager::Callback (0x108C8A80, 0x108C89F0, 0x108C8B20)
		virtual void Slot2(int a);
		virtual void Slot3(int a, int b);
		virtual void Slot4(int a);

		// 0x108C81C0: keeps the list of the ids that send their flags
		void TrackId(unsigned int id, unsigned int flags, bool set);
		// 0x108C82D0 / 0x108C83B0 / 0x108C84B0: the messages
		void SendFlags(const unsigned int* target, unsigned int id, unsigned int flags, bool set);
		void SendValue(const unsigned int* target, unsigned int id, int value);
		void SendSlot(const unsigned int* target, unsigned int id, int slot);
		// 0x108C85F0: takes in what has come
		void Receive(container::SListBase* players, bool apply);

		controller::ControllerManagerInterface* inner;  // +0x30
		int unknown34;
		int idCount;  // +0x38
		unsigned int* ids;  // +0x3C
		NetConnection* connection;  // +0x40
		OnlineManager* manager;  // +0x44
		int unknown48;
		int unknown4C;
		unsigned int peers;  // +0x50
		int pending;  // +0x54
	};
}

#endif
