// engine::OLSGame: see olsgame.h.
#include "code/engine/online/olsgame.h"
#include "code/engine/online/olsfriend.h"
#include "code/engine/database/gamedatabase.h"
#include "code/engine/gamelink.h"
#include "code/engine/luascriptmanager.h"
#include "code/engine/system/engineflags.h"

namespace engine
{
	class StateCallback;
	// 0x10838B40 (the game state table, another unit; the callback is its SyncCommands::SyncCallback)
	void RequestGameState(int id, int mode, GameFlowManager::StateRequestCallback* callback);
	// 0x10836C30 / 0x108382B0 (the game state table, another unit)
	void RequestTransition(unsigned int id, StateCallback* callback);
	void CancelStateRequest(int state);

	// FUNCTION: ENGINE 0x10887DA0
	void OLSGame::TryRequestState()
	{
		if ((flags & 1) != 0 && OLS::Get()->userTable->Unknown108E7F60())
		{
			int mode = unknown1C == 0;
			RequestGameState(state, mode, this);
			flags = 0;
		}
	}

	// FUNCTION: ENGINE 0x10887DE0
	void OLSGame::Slot2()
	{
		CancelStateRequest(state);
	}

	// FUNCTION: ENGINE 0x10887DF0
	void OLSGame::Slot3()
	{
		RequestTransition(state, 0);
	}

	// FUNCTION: ENGINE 0x10888080
	void OLSGame::SetSetting(int key, int value)
	{
		for (int i = 0; i < settingCount; i++)
		{
			if (settings[i].key == key)
			{
				settings[i].value = value;
				return;
			}
		}
	}

	// FUNCTION: ENGINE 0x10887F60
	void OLSGame::Slot9()
	{
		flags = 2;
		for (int i = 0; i < settingCount; i++)
		{
			if (settings[i].unknownC != -1 && settings[i].value == 0)
			{
				settings[i].value = 3;
			}
		}
		OLS::Get()->userTable->unknown38 = true;
	}

	// FUNCTION: ENGINE 0x10888210
	void OLSGame::Slot8()
	{
		GameDatabase* database = gGameDatabase;
		database->inputMode = false;
		database->onlineHelper.Unknown10893CD0();
		OLS::Get()->RemoveCallback(this);
		delete[] settings;
		settings = 0;
		settingCount = 0;
		LuaScriptManager* scripts = GetScriptManager();
		scripts->Unregister(this);
		if (GetGameLinkManager() != 0)
		{
			GetGameLinkManager()->Disconnect();
		}
	}

	// FUNCTION: ENGINE 0x10888280
	void OLSGame::Slot6()
	{
		if ((flags & 1) != 0)
		{
			TryRequestState();
		}
	}

	// FUNCTION: ENGINE 0x10888290
	void OLSGame::RequestState(bool flag)
	{
		flags = 1;
		unknown1C = flag;
		OLS::Get()->userTable->unknown38 = false;
		TryRequestState();
	}

	// FUNCTION: ENGINE 0x10887EF0
	bool OLSGame::Unknown10887EF0()
	{
		if (flags == 0)
		{
			ClearEngineFlags(0x80);
			flags = 2;
			Slot9();
			return false;
		}
		if (flags == 0xE)
		{
			OLSGameMessage message(2);
			message.unknownC = 0;
			OLS::Get()->SendMessage(&message);
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x108882C0
	bool OLSGame::Unknown108882C0()
	{
		if (Unknown10887EF0())
		{
			OLSUserList* list = OLS::Get()->userList;
			for (int i = 0; i < settingCount; i++)
			{
				int user = settings[i].key;
				if (user != -1)
				{
					list->SetFlag(user, 8, false);
					settings[i].key = -1;
					settings[i].unknownC = -1;
				}
			}
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10887FB0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void OLSGame::Slot10()
	{
	}
#endif

	// FUNCTION: ENGINE 0x10887FC0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void OLSGame::OnMessage(OLSMessage* message)
	{
		if (message->type == 4 && message->id == 0 && unknown14 > 0)
		{
			if (message->unknownC == 0)
			{
				unknown14--;
				if (unknown14 == 0)
				{
					if (flags & 2)
					{
						flags |= 4;
					}
					OLSGameMessage msg(3);
					msg.unknownC = 0;
					OLS::Get()->SendMessage(&msg);
				}
			}
			else
			{
				unknown14 = 0;
				if (flags & 2)
				{
					flags |= 4;
				}
				OLSGameMessage msg(3);
				msg.unknownC = -1;
				OLS::Get()->SendMessage(&msg);
			}
		}
	}
#endif

	// FUNCTION: ENGINE 0x108880C0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void OLSGame::OnFinished(int state, bool aborted)
	{
		if (!aborted)
		{
			flags = 0;
			OLS::Get()->userTable->unknown38 = 1;
			OLSGameMessage message(1);
			message.unknownC = 0;
			OLS::Get()->SendMessage(&message);
		}
	}
#endif

// FUNCTION: ENGINE 0x10887D80
OLSGame::~OLSGame()
{}

// FUNCTION: ENGINE 0x10888960
OLSGameSystemLink::OLSGameSystemLink(int newState) : OLSGame(newState)
{
	unknown24 = 0;
}

// FUNCTION: ENGINE 0x10888990
OLSGameSystemLink::~OLSGameSystemLink()
{
}

// FUNCTION: ENGINE 0x108889B0
void OLSGameSystemLink::Slot11(bool a)
{
	RequestState(a);
	unknown24 = 1;
}

// FUNCTION: ENGINE 0x108889D0
void OLSGameSystemLink::OnFinished(int state, bool aborted)
{
	if (!aborted)
	{
		unknown24 = 0;
	}
	OLSGame::OnFinished(state, aborted);
}

// FUNCTION: ENGINE 0x10888A20
void OLSGameSystemLink::Slot9()
{
	OLSGame::Slot9();
	unknown24 = 4;
}

// FUNCTION: ENGINE 0x10888A50
void OLSGameSystemLink::Slot7()
{
	OLSGame::Slot7();
	unknown24 = 0;
}

// FUNCTION: ENGINE 0x10888A70
void OLSGameSystemLink::Slot8()
{
	OLSGame::Slot8();
	unknown24 = 0;
}
}

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x104DCBF0
// Kept copies of inline, template and compiler-generated functions of this unit:
// FUNCTION: ENGINE 0x10888A90
// FUNCTION: ENGINE 0x108881F0
