#include "code/engine/gameobject/gameobjectparams.h"
#include "code/engine/gameobject/details/mastertable.h"
#include "code/engine/gameobject/gameobjecthandle.h"
#include "code/engine/gameobject/messagerouter.h"

namespace engine
{
	// 0x107EF710 (gameobjectsystem.cpp)
	void DeferUpdate(GameObjectHandle handle, bool force);

	// FUNCTION: ENGINE 0x107EE330
	HandleBase::HandleBase()
	{
		index = 0xffff;
		serial = 0;
	}

	// FUNCTION: ENGINE 0x107EE340
	HandleBase::HandleBase(unsigned short newIndex, unsigned short newSerial)
	{
		index = newIndex;
		serial = newSerial;
	}

	// FUNCTION: ENGINE 0x107EE360
	void GameObjectHandle::DeferUpdate(bool force) const
	{
		engine::DeferUpdate(*this, force);
	}

	// FUNCTION: ENGINE 0x107FC6D0
	bool GameObjectHandle::Unknown107FC6D0() const
	{
		return Get() != 0;
	}

	// FUNCTION: ENGINE 0x107FC710
	GameObjectParams::GameObjectParams(int value) : fight::Params(value), unknown10(0), unknown14(0)
	{
	}

	// FUNCTION: ENGINE 0x10885E10
	// NONMATCHING: the engine reads the handle's words and the Flash table in another order (30.6 % so far); the table is the Flash movie table
#ifdef NONMATCHING
	bool GameObjectHandle::SetUnknown9C(bool value) const
	{
		render::FlashMovie** slot = render::gFlashMovieTable->Find(*reinterpret_cast<const render::FlashMovieHandler*>(this));
		if (slot != 0)
		{
			render::FlashMovie* movie = *slot;
			if (movie != 0)
			{
				return reinterpret_cast<GameObject*>(movie)->SetUnknown9C(value);
			}
		}
		return false;
	}
#endif

	// FUNCTION: ENGINE 0x107EE380
	bool GameObjectHandle::RouterAdd(const MessageListeners& listeners) const
	{
		return gMessageRouter->Add(*this, listeners);
	}

	// FUNCTION: ENGINE 0x107EE3A0
	void GameObjectHandle::ClearFlags(int mask) const
	{
		gMasterTable->ClearFlags(*this, mask);
	}

	// FUNCTION: ENGINE 0x107EE3C0
	void GameObjectHandle::SetFlags(unsigned short mask) const
	{
		gMasterTable->SetFlags(*this, mask);
	}

	// FUNCTION: ENGINE 0x107EE3E0
	void GameObjectHandle::RouterRemove(const MessageListeners& listeners) const
	{
		gMessageRouter->Remove(*this, listeners);
	}

	// FUNCTION: ENGINE 0x107EE400
	void GameObjectHandle::RouterQuery(const MessageListeners& listeners) const
	{
		gMessageRouter->Query(*this, listeners);
	}

	// MasterTable::GetSerial is inline (mastertable.h); this is its kept copy
	// FUNCTION: ENGINE 0x107EE420

	// FUNCTION: ENGINE 0x107EE430
	HandleBase::HandleBase(unsigned short newIndex)
	{
		index = newIndex;
		serial = gMasterTable->GetSerial(newIndex);
	}

	// FUNCTION: ENGINE 0x1006B210
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	bool GameObjectHandle::Exists() const
	{
		return Get() != 0;
	}
#endif
}
