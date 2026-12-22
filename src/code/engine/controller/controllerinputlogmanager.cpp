// engine::controller::ControllerInputLogManager (RTTI name; a ControllerManagerInterface and an engine::ReplayObject):
// the controller manager that records the input for replays on top of another manager. No assert path, the file name is
// a guess. The member names are guesses.
#include "code/engine/controller/inputsystem.h"

namespace engine
{
	// What the replay system drives (RTTI: ReplayObject, 3 slots)
	class ReplayObject
	{
	public:
		virtual bool Slot0(void* reader) = 0;
		virtual void Slot1(void* writer) = 0;
		virtual void Slot2() = 0;
	};

	namespace controller
	{
		class ControllerInputLogManager : public ControllerManagerInterface, public ReplayObject
		{
		public:
			virtual void SetFlags(unsigned int id, unsigned int flags, bool set);
			virtual void SetValue(unsigned int id, int value);
			virtual void Release(unsigned int id, int slot);
			virtual void Collect(container::SListBase* players);
			virtual void CollectActive(container::SListBase* players, float time);
			virtual void Slot2();

			// The manager that does the work
			ControllerManagerInterface* inner;  // +0xC
			int unknown10;
			// Whether the collected input has been recorded
			bool recorded;  // +0x14
		};

		// FUNCTION: ENGINE 0x10933810
		void ControllerInputLogManager::SetFlags(unsigned int id, unsigned int flags, bool set)
		{
			inner->SetFlags(id, flags, set);
		}

		// FUNCTION: ENGINE 0x10933820
		void ControllerInputLogManager::SetValue(unsigned int id, int value)
		{
			inner->SetValue(id, value);
		}

		// FUNCTION: ENGINE 0x10933830
		void ControllerInputLogManager::Release(unsigned int id, int slot)
		{
			inner->Release(id, slot);
		}

		// FUNCTION: ENGINE 0x10933900
		void ControllerInputLogManager::Collect(container::SListBase* players)
		{
			inner->Collect(players);
			if (recorded)
			{
				InputSystem* input = InputSystem::Get();
				input->config.helperB->UnpackAll((PlayerInput*)players->head, (unsigned char*)unknown10,
					input->config.helperB->bufferSize);
				recorded = false;
			}
		}

		// FUNCTION: ENGINE 0x109337F0
		void ControllerInputLogManager::CollectActive(container::SListBase* players, float time)
		{
			inner->CollectActive(players, time);
		}

		// FUNCTION: ENGINE 0x10933880
		void ControllerInputLogManager::Slot2()
		{
			recorded = false;
		}
	}
}
