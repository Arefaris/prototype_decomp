// The manager of the physical controllers (engine::controller::PhysicalControllerManager, code/engine/controller/
// physicalcontrollermanager.cpp; the file name is a guess, the unit starts at 0x108A0970 and has no assert path) and the
// snapshot of packed player state it keeps (0x108A2790 - 0x108A2860). Names are guesses unless the RTTI gives them.
#include "code/engine/controller/inputsystem.h"
#include "code/engine/controller/physicalcontroller.h"
#include "code/engine/audio/audiomanager.h"
#include "code/engine/frontend/privatedialogstate.h"
#include "code/engine/gamestate.h"
#include "code/engine/system/enginememory.h"
#include <new>

namespace engine
{
	namespace controller
	{
		// FUNCTION: ENGINE 0x108A0970
		PhysicalControllerManager::~PhysicalControllerManager()
		{
			delete[] controllers;
		}

		// FUNCTION: ENGINE 0x108A0990
		void PhysicalControllerManager::SetController(unsigned int id, PhysicalController* controller)
		{
			controllers[(unsigned char)id] = controller;
			if (callback != 0)
			{
				InputSystem::Get()->SetPlayerFlags(id, controller->GetBoundCount() | 1);
			}
		}

		// FUNCTION: ENGINE 0x108A09D0
		void PhysicalControllerManager::RemoveController(unsigned int id)
		{
			if (callback != 0)
			{
				InputSystem::Get()->ClearPlayerFlags(id, controllers[(unsigned char)id]->GetBoundCount() | 1);
			}
			controllers[(unsigned char)id] = 0;
		}

		// FUNCTION: ENGINE 0x108A0A20
		// NONMATCHING: the arguments stay on the x87 stack across the first test and the engine reaches the controller table through one address (28.1 %)
#ifdef NONMATCHING
		void PhysicalControllerManager::SetVibration(unsigned int id, int motor, float a, float b, float c, float d)
		{
			if (controllers[(unsigned char)id] != 0)
			{
				controllers[(unsigned char)id]->SetRumble(motor, a, b, c, d);
			}
			if (selected != 0xffffffff)
			{
				if (selected != id)
				{
					return;
				}
				unsigned int other = secondary;
				if (other != 0xffffffff)
				{
					if (other != 0xfe00 && other != 0xfe01 && other != id)
					{
						if (controllers[(unsigned char)other] == 0)
						{
							return;
						}
						controllers[(unsigned char)other]->SetRumble(motor, a, b, c, d);
						return;
					}
					if (other != 0xffffffff)
					{
						return;
					}
				}
				if ((unsigned char)selected != 2 && controllers[2] != 0)
				{
					controllers[2]->SetRumble(motor, a, b, c, d);
				}
			}
		}
#endif

		// FUNCTION: ENGINE 0x108A0B40
		void PhysicalControllerManager::Select(int newSecondary, unsigned int primary)
		{
			secondary = newSecondary;
			selected = primary;
		}

		// FUNCTION: ENGINE 0x108A0B60
		void PhysicalControllerManager::SetFlags(unsigned int id, unsigned int flags, bool set)
		{
			callback->OnFlags(id, flags, set, 0);
		}

		// FUNCTION: ENGINE 0x108A0B80
		void PhysicalControllerManager::SetValue(unsigned int id, int value)
		{
			callback->OnValue(id, value);
		}

		// FUNCTION: ENGINE 0x108A0B90
		void PhysicalControllerManager::Release(unsigned int id, int slot)
		{
			callback->OnRelease(id, slot);
		}

		// FUNCTION: ENGINE 0x108A0BB0
		PhysicalControllerManager::PhysicalControllerManager(int count)
			: controllerCount(count), snapshot(0), selected(0xffffffff), secondary(0xffffffff), unknown34(false)
		{
			controllers = new PhysicalController*[controllerCount];
			for (int index = 0; index < controllerCount; index++)
			{
				controllers[index] = 0;
			}
		}

		// FUNCTION: ENGINE 0x108A0C20
		// NONMATCHING: the engine takes the list head of the received list in ecx / edx (93.8 %)
#ifdef NONMATCHING
		void PhysicalControllerManager::Collect(container::SListBase* players)
		{
			PlayerInput* active = (PlayerInput*)InputSystem::Get()->active.head;
			snapshot.Capture(active, 2);
			snapshot.Restore((PlayerInput*)players->head);
			unknown34 = true;
		}
#endif

		// FUNCTION: ENGINE 0x108A2790
		ControllerSnapshot::ControllerSnapshot(ControllerPacker* newPacker)
			: unknown0(0), unknown4(true), time(0, 0), packer(newPacker)
		{
			if (packer == 0)
			{
				packer = InputSystem::Get()->config.helperB;
			}
			int size = packer->bufferSize;
			data = new unsigned char[size];
		}

		// FUNCTION: ENGINE 0x108A27E0
		ControllerSnapshot::~ControllerSnapshot()
		{
			delete[] data;
		}

		// FUNCTION: ENGINE 0x108A27F0
		int ControllerSnapshot::Capture(PlayerInput* players, unsigned int flags)
		{
			return packer->PackAll(players, data, packer->bufferSize, true, 2);
		}

		// FUNCTION: ENGINE 0x108A2820
		void ControllerSnapshot::Restore(PlayerInput* players)
		{
			packer->UnpackAll(players, data, packer->bufferSize);
		}

		// FUNCTION: ENGINE 0x108A2840
		bool ControllerSnapshot::Check(PlayerInput* players)
		{
			int size = packer->bufferSize;
			return packer->VerifyAll(players, data, size);
		}

		// FUNCTION: ENGINE 0x108A0BA0
		int PhysicalControllerManager::Unknown108A0BA0()
		{
			return *(int*)((char*)this + 0x2C);
		}
	}
}

namespace engine
{
	// The audio library's names (0x11284150: ""; 0x11284170: "duck")
	extern core::Name<core::CaseSensitiveKey> gEmpty37;
	extern core::Name<core::CaseSensitiveKey> gDuckName;

	// The state table's and the movie player's functions (other units)
	void AddGameState(void* stateObject, int id, int priority, int flag, int mode, int parent);
	void FreeGameState(int id);
	void YieldFiber();
	unsigned int* RemoveStateFlags(unsigned int flags);
	void AddRealTimeTask(IRealTimeTask* task, unsigned int mask, int priority, unsigned int data);
	void RemoveRealTimeTask(IRealTimeTask* task);
	void RequestGameStateOverlay(int id, int mode, GameFlowManager::StateRequestCallback* callback);
	bool Unknown1082C7B0();
	bool Unknown1082C800();
	void Unknown1085FC10(int value);
	bool Unknown1088C370();
	void Unknown1082F010(const char* movie, bool first, bool second, int third);
	void PlayMovie(const char* path, bool unknown12, int id, float unused, bool unknown13, bool unknown11, int unknown14,
		bool unknown15);
	bool IsMovieDone();
	void StopMovie();
	bool SkipMovie();
	bool IsMoviePlaying();
	bool IsMovieUnknown();

	// The byte of the clock the movie's end sets (name unknown)
	class OnlineClock
	{
	public:
		unsigned char unknown0[0xAA];
		bool unknownAA;
	};
	extern OnlineClock* gOnlineClock;

	// engine::FMVState (RTTI): the game state that plays a movie over the fiber of its own, stepped by a real time task
	class FMVState : public GameState, public IRealTimeTask
	{
	public:
		// 0x108A0620 / 0x108A0690
		explicit FMVState(int newId);
		~FMVState();

		virtual void Enter();
		virtual void Leave();
		virtual void Update(UpdateContext context);

		const char* movie;  // +0x58
		int movieId;  // +0x5C
		float unknown60;
		bool stopped;  // +0x64: the movie was stopped before its end
		bool unknown65;
		bool unknown66;
		bool volumeOnly;  // +0x67: the movie only has its volume changed
		bool hasVolume;  // +0x68: whether volume is used when the music comes back
		float volume;  // +0x6C
		core::Name<core::CaseSensitiveKey> mixEvent;  // +0x70: the mix event while the movie plays, "" for none
	};

	// 0x11318048: the movie state
	extern FMVState* gFMVState;

	// FUNCTION: ENGINE 0x108A05E0
	void FMVState::Update(UpdateContext context)
	{
		if (Unknown1088C370())
		{
			SkipMovie();
		}
		if (!IsMoviePlaying() && !stopped && !IsMovieUnknown())
		{
			RequestGameStateOverlay(0xB, 0, 0);
		}
	}

	// FUNCTION: ENGINE 0x108A0620
	FMVState::FMVState(int newId) : GameState(newId, 0x10000), movie(0), movieId(-1), unknown60(-1.0f), stopped(false),
		unknown65(false), unknown66(true), volumeOnly(false), hasVolume(false), volume(-1.0f), mixEvent(gEmpty37)
	{
	}

	// FUNCTION: ENGINE 0x108A0690
	FMVState::~FMVState()
	{
	}

	// FUNCTION: ENGINE 0x108A06A0
	void FMVState::Enter()
	{
		stopped = false;
		while (Unknown1082C7B0() || Unknown1082C800())
		{
			YieldFiber();
		}
		controller::InputSystem::Get()->StopVibration();
		RemoveStateFlags(4);
		RemoveStateFlags(8);
		AddRealTimeTask(this, 1, 1, (unsigned int)"Engine FMV Task");
		Unknown1085FC10(1);
		if (mixEvent != gEmpty37)
		{
			gAudioEmitterSystem->MixEvent(mixEvent, gDuckName, true, 1, -1.0f, -1.0f);
		}
		if (volumeOnly)
		{
			Unknown1082F010(movie, unknown66, unknown65, 0);
		}
		else
		{
			PlayMovie(movie, false, movieId, unknown60, unknown66, unknown65, 0, false);
		}
	}

	// FUNCTION: ENGINE 0x108A0770
	void FMVState::Leave()
	{
		while (!IsMovieDone())
		{
			stopped = true;
			StopMovie();
			YieldFiber();
		}
		volumeOnly = false;
		Unknown1085FC10(0);
		if (mixEvent != gEmpty37)
		{
			float back = -1.0f;
			if (hasVolume)
			{
				back = volume;
			}
			gAudioEmitterSystem->MixEvent(mixEvent, gDuckName, false, 1, -1.0f, back);
			mixEvent = gEmpty37;
		}
		gOnlineClock->unknownAA = true;
		RemoveRealTimeTask(this);
	}

	// FUNCTION: ENGINE 0x108A0830
	void Unknown108A0830(int id, int priority)
	{
		gFMVState = new(7) FMVState(id);
		AddGameState(gFMVState, id, priority, 0, 0, 0);
	}

	// FUNCTION: ENGINE 0x108A0890
	void Unknown108A0890()
	{
		FreeGameState(gFMVState->id);
		delete gFMVState;
		gFMVState = 0;
	}
}
