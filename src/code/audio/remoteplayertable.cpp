// The remote players of the audio library (0x105BA920 - 0x105BB0F0): the table that names them and the events that free
// them.
#include "code/audio/remoteplayerevent.h"
#include "code/core/time.h"

namespace audio
{
	// FUNCTION: ENGINE 0x105BA960
	RemotePlayerEvent_FreePlayer::RemotePlayerEvent_FreePlayer(const RemotePlayerHandle& newPlayer) :
		RemotePlayerEvent(newPlayer)
	{
	}

	// FUNCTION: ENGINE 0x105BB0A0
	void RemotePlayerEvent_FreePlayer::Execute()
	{
		RemotePlayer* remote = gRemotePlayers->entries[player.index].player;
		if (remote != 0)
		{
			delete remote;
		}
		gRemotePlayers->entries[player.index].player = 0;
	}

	// FUNCTION: ENGINE 0x105BAF90
	// NONMATCHING: the engine builds the event inline (its constructor is inline in the original), ours calls the constructor (43.3 %)
#ifdef NONMATCHING
	void RemotePlayerTable::Destroy(RemotePlayerHandle handle)
	{
		unsigned int value = reinterpret_cast<unsigned int&>(handle);
		if (value != 0xFFFFFFFF)
		{
			entries[handle.index].nextFree = firstFree;
			firstFree = value;
			new RemotePlayerEvent_FreePlayer(handle);
		}
	}
#endif

	// FUNCTION: ENGINE 0x105BAA80
	unsigned short RemotePlayerEvent_FreePlayer::Unknown105BAA80()
	{
		return *(unsigned short*)((char*)this + 0x4);
	}

	// FUNCTION: ENGINE 0x105BA8B0
	void Unknown105BA8B0(void* memory)
	{
		om::Release(memory, 0x24, 4);
	}

	// FUNCTION: ENGINE 0x105BA920
	void* Unknown105BA920(unsigned int size)
	{
		return gEventQueue->Allocate(size);
	}

	// FUNCTION: ENGINE 0x105BA940
	void* Unknown105BA940(unsigned int size)
	{
		return gEventQueue->Allocate(size);
	}

	// FUNCTION: ENGINE 0x105BA980
	void Unknown105BA980(void* memory)
	{
		gEventQueue->Free(memory, 8);
	}

	// FUNCTION: ENGINE 0x105BAA40
	void Unknown105BAA40(void* memory)
	{
		gEventQueue->Free(memory, 0xA0);
	}

	// FUNCTION: ENGINE 0x105BAA90
	const char* Unknown105BAA90()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105BABD0
	void* Unknown105BABD0()
	{
		return om::Allocate(Unknown105BAA90(), 0x24, 4);
	}

	struct Unknown105BABF0
	{
		Unknown105BABF0();

		unsigned char flag;  // 0
		char unknown1[3];
		unsigned int unknown4;  // 4
		float unknown8;  // 8
		unsigned int time;  // 0xC
		float unknown10;  // 0x10
	};

	// FUNCTION: ENGINE 0x105BABF0
	Unknown105BABF0::Unknown105BABF0()
	{
		flag = 0;
		unknown4 = 0;
		unknown8 = 0.0f;
		time = core::GetMilliseconds();
		unknown10 = 0.0f;
	}
	// FUNCTION: ENGINE 0x105BABC0
	const char* Unknown105BABC0()
	{
		return "";
	}

}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x105BAC20
