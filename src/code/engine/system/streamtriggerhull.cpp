// engine::StreamTriggerHull (RTTI: a reflected struct, no virtuals): a convex hull of planes. Only a few functions of
// the unit (0x108C6xxx - 0x108C7xxx) is reconstructed here; the rest is not done yet. Names are guesses.
#include "code/engine/system/streamtrigger.h"
#include "code/engine/gamestate.h"

void* operator new(unsigned int size, int heap);

namespace engine
{
	// RTTI: engine::NISGameState (0xB0 bytes): the game state a non-interactive sequence runs in
	class NISGameState : public GameState
	{
	public:
		// 0x108C7610 (not reconstructed)
		explicit NISGameState(int newId);
		virtual void Enter();
		virtual void Leave();
		virtual ~NISGameState();

		unsigned char unknown54[0x5C];
	};

	class OnlineClock;
	extern OnlineClock* gOnlineClock;  // 0x11318894: the sequence's state (the symbol's name is older than this)
	// 0x10836B40 / 0x10837B10 (the game state table, another unit)
	void AddGameState(void* stateObject, int id, int priority, int flag, int mode, int parent);
	void FreeGameState(int id);

	// The hull pool the unit works through (0x113188C8; name guessed)
	void* gStreamHullPool;

	// FUNCTION: ENGINE 0x108C7100
	void DestroyNISGameState()
	{
		FreeGameState(((NISGameState*)gOnlineClock)->id);
		delete (NISGameState*)gOnlineClock;
		gOnlineClock = 0;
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
