// engine::StreamTriggerHull (RTTI: a reflected struct, no virtuals): a convex hull of planes. Only a few functions of
// the unit (0x108C6xxx - 0x108C7xxx) is reconstructed here; the rest is not done yet. Names are guesses.
#include "code/engine/system/streamtrigger.h"
#include "code/engine/gamestate.h"
#include "code/engine/audio/audiomessage.h"
#include "code/engine/nismessages.h"
#include "code/engine/gameobject/gameobjectsystem.h"

void* operator new(unsigned int size, int heap);

namespace engine
{
	// The names of the sounds a sequence still has to play
	struct NISNameQueue
	{
		void Clear()
		{
			end = names;
		}

		AudioName names[2];
		AudioName* end;  // +0x10
	};

	// RTTI: engine::NISGameState (0xB0 bytes): the game state a non-interactive sequence runs in
	class NISGameState : public GameState
	{
	public:
		// 0x108C7610 (not reconstructed)
		explicit NISGameState(int newId);
		virtual void Enter();
		virtual void Leave();
		virtual ~NISGameState();

		AudioSoundList sounds;  // +0x58
		NISNameQueue queue;  // +0x80: the sounds waiting to play
		int unknown94;
		AudioName sequence;  // +0x98
		unsigned char unknownA0[0x10];
	};

	class OnlineClock;
	extern OnlineClock* gOnlineClock;  // 0x11318894: the sequence's state (the symbol's name is older than this)
	// 0x10836B40 / 0x10837B10 (the game state table, another unit)
	void AddGameState(void* stateObject, int id, int priority, int flag, int mode, int parent);
	void FreeGameState(int id);

	extern MessageListeners gNISListeners;

	// The hull pool the unit works through (0x113188C8; name guessed)
	void* gStreamHullPool;

	// FUNCTION: ENGINE 0x108C7100
	void DestroyNISGameState()
	{
		FreeGameState(((NISGameState*)gOnlineClock)->id);
		delete (NISGameState*)gOnlineClock;
		gOnlineClock = 0;
	}

	// FUNCTION: ENGINE 0x108C7530
	void NISGameState::Leave()
	{
		NISMessage message(9, sequence);
		SendMessage(&message, &gNISListeners);
		sounds.RemoveAll(0);
		queue.Clear();
		sequence = AudioName();
	}

	// FUNCTION: ENGINE 0x108C76B0
	void CreateNISGameState(int id, int priority)
	{
		NISGameState* state = new (7) NISGameState(id);
		gOnlineClock = (OnlineClock*)state;
		AddGameState(state, id, priority, 0, 0, 0);
	}

	// FUNCTION: ENGINE 0x108C7750
	void* GetStreamHullPool()
	{
		return gStreamHullPool;
	}

	// FUNCTION: ENGINE 0x108C7A00
	void Unknown108C7A00()
	{
	}

	// FUNCTION: ENGINE 0x108C7A10
	void Unknown108C7A10()
	{
	}

	// A point is in the hull when it is behind all of the planes
	// FUNCTION: ENGINE 0x108C6A10
	bool StreamTriggerHull::Contains(const math::Vector& point) const
	{
		unsigned int i = planes.Size();
		while (i != 0)
		{
			const math::Plane& plane = planes.begin[--i];
			if (!(plane.normal.x * point.x + plane.normal.y * point.y + plane.normal.z * point.z <= -plane.d))
			{
				return false;
			}
		}
		return true;
	}
}
