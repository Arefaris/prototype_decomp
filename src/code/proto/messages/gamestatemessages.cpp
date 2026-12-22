#include "code/proto/messages/gamestatemessages.h"
#include "code/proto/savegamemanager.h"
#include "code/engine/luaenvironmentmessage.h"
#include "code/proto/scenariomessages.h"

// A function that constructs each message with the expansion of inline functions off: the compiler keeps the out-of-line
// copy of the constructor and of the destructor the engine has too
#pragma inline_depth(0)
namespace
{
	void EmitGetLuaEnvironmentMessage()
	{
		engine::GetLuaEnvironmentMessage message;
	}

	void EmitScenarioBlockMessagesMessage()
	{
		engine::ScenarioBlockMessagesMessage message(false, false);
	}

	void EmitAboutToSaveGameScenarioMessage()
	{
		proto::AboutToSaveGameScenarioMessage message;
	}

	void EmitAboutToSaveCheckpointScenarioMessage()
	{
		proto::AboutToSaveCheckpointScenarioMessage message;
	}

	void EmitJustLoadedCheckpointScenarioMessage()
	{
		proto::JustLoadedCheckpointScenarioMessage message;
	}

	void EmitAboutToLoadCheckpointScenarioMessage()
	{
		proto::AboutToLoadCheckpointScenarioMessage message;
	}

	void EmitStateMachineGetFirstChildMessage()
	{
		proto::StateMachineGetFirstChildMessage message;
	}

	void EmitStateMachineGetFirstSiblingMessage()
	{
		proto::StateMachineGetFirstSiblingMessage message;
	}

	void EmitStateMachineGetParentMessage()
	{
		proto::StateMachineGetParentMessage message;
	}

	void EmitStateMachineSerializeMessage()
	{
		proto::StateMachineSerializeMessage message(0);
	}

	void EmitStateMachineUnserializeMessage()
	{
		proto::StateMachineUnserializeMessage message(0);
	}

	void EmitGetNameSpawnMessage()
	{
		proto::GetNameSpawnMessage message;
	}

	void EmitEncounterFinishedSpawnMessage()
	{
		proto::EncounterFinishedSpawnMessage message;
	}

	void EmitGetTypeSpawnMessage()
	{
		proto::GetTypeSpawnMessage message;
	}

	void EmitGetSpawnRadiusSpawnMessage()
	{
		proto::GetSpawnRadiusSpawnMessage message;
	}

	void EmitSetBlockUpdatesSpawnerMessage()
	{
		proto::SetBlockUpdatesSpawnerMessage message(false);
	}

	void EmitCheckpointMessage()
	{
		proto::CheckpointMessage message(0);
	}

	void EmitSerializeCharacterCheckpointMessage()
	{
		proto::SerializeCharacterCheckpointMessage message(0);
	}

	void EmitUnserializeCharacterCheckpointMessage()
	{
		proto::UnserializeCharacterCheckpointMessage message(0);
	}

	void EmitInfoForCheckpointAIMsg()
	{
		proto::InfoForCheckpointAIMsg message;
	}

	void EmitBlockStreamerMessage()
	{
		engine::BlockStreamerMessage message(false);
	}
}
#pragma inline_depth()

namespace proto
{
	class SaveManager;

	// 0x1126B474: the save manager
	extern SaveManager* gSaveManager;

	// FUNCTION: ENGINE 0x1047F920
	SaveManager* GetSaveManager()
	{
		return gSaveManager;
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1047F030
// FUNCTION: ENGINE 0x1047F060
// FUNCTION: ENGINE 0x1047F070
// FUNCTION: ENGINE 0x1047F0B0
// FUNCTION: ENGINE 0x1047F150
// FUNCTION: ENGINE 0x1047F170
// FUNCTION: ENGINE 0x1047F180
// FUNCTION: ENGINE 0x1047F1A0
// FUNCTION: ENGINE 0x1047F1B0
// FUNCTION: ENGINE 0x1047F1D0
// FUNCTION: ENGINE 0x1047F1E0
// FUNCTION: ENGINE 0x1047F200
// FUNCTION: ENGINE 0x1047F210
// FUNCTION: ENGINE 0x1047F250
// FUNCTION: ENGINE 0x1047F260
// FUNCTION: ENGINE 0x1047F2A0
// FUNCTION: ENGINE 0x1047F2B0
// FUNCTION: ENGINE 0x1047F2F0
// FUNCTION: ENGINE 0x1047F300
// FUNCTION: ENGINE 0x1047F330
// FUNCTION: ENGINE 0x1047F340
// FUNCTION: ENGINE 0x1047F370
// FUNCTION: ENGINE 0x1047F380
// FUNCTION: ENGINE 0x1047F3B0
// FUNCTION: ENGINE 0x1047F3C0
// FUNCTION: ENGINE 0x1047F3F0
// FUNCTION: ENGINE 0x1047F400
// FUNCTION: ENGINE 0x1047F430
// FUNCTION: ENGINE 0x1047F440
// FUNCTION: ENGINE 0x1047F470
// FUNCTION: ENGINE 0x1047F480
// FUNCTION: ENGINE 0x1047F4B0
// FUNCTION: ENGINE 0x1047F4C0
// FUNCTION: ENGINE 0x1047F4F0
// FUNCTION: ENGINE 0x1047F500
// FUNCTION: ENGINE 0x1047F530
// FUNCTION: ENGINE 0x1047F540
// FUNCTION: ENGINE 0x1047F570
// FUNCTION: ENGINE 0x1047F580
// FUNCTION: ENGINE 0x1047F5B0
// FUNCTION: ENGINE 0x1047F5F0
// FUNCTION: ENGINE 0x1047F620
// FUNCTION: ENGINE 0x101D6880
// FUNCTION: ENGINE 0x101D6A60
// FUNCTION: ENGINE 0x104808A0
// FUNCTION: ENGINE 0x104809E0
// FUNCTION: ENGINE 0x10480A10
// FUNCTION: ENGINE 0x10480A40
// FUNCTION: ENGINE 0x10480A70
// FUNCTION: ENGINE 0x10480AA0
// FUNCTION: ENGINE 0x10480AD0
// FUNCTION: ENGINE 0x10480B00
// FUNCTION: ENGINE 0x10480B30
// FUNCTION: ENGINE 0x10480B60
// FUNCTION: ENGINE 0x10480B90
// FUNCTION: ENGINE 0x10480BC0
// FUNCTION: ENGINE 0x10480BF0
// FUNCTION: ENGINE 0x10480C20
// FUNCTION: ENGINE 0x10480C50
// FUNCTION: ENGINE 0x10480C80


// FUNCTION: ENGINE 0x1047F630
void Unknown1047F630()
{
}


// FUNCTION: ENGINE 0x1047F640
void Unknown1047F640()
{
}


// FUNCTION: ENGINE 0x1047F650
void Unknown1047F650()
{
}


// FUNCTION: ENGINE 0x1047F660
bool Unknown1047F660()
{
	return false;
}


// FUNCTION: ENGINE 0x1047F670
int Unknown1047F670()
{
	return 0;
}


// FUNCTION: ENGINE 0x1047F680
void Unknown1047F680()
{
}


// FUNCTION: ENGINE 0x1047F690
void Unknown1047F690()
{
}


// FUNCTION: ENGINE 0x1047F6A0
void Unknown1047F6A0()
{
}


// FUNCTION: ENGINE 0x1047F6B0
void Unknown1047F6B0()
{
}


// FUNCTION: ENGINE 0x1047F6C0
void Unknown1047F6C0()
{
}


// FUNCTION: ENGINE 0x1047F6D0
bool Unknown1047F6D0()
{
	return false;
}


// FUNCTION: ENGINE 0x1047F6E0
bool Unknown1047F6E0()
{
	return false;
}


// FUNCTION: ENGINE 0x1047F6F0
bool Unknown1047F6F0()
{
	return false;
}


// FUNCTION: ENGINE 0x1047F700
bool Unknown1047F700()
{
	return false;
}


// FUNCTION: ENGINE 0x1047F710
bool Unknown1047F710()
{
	return false;
}


// FUNCTION: ENGINE 0x1047F720
void Unknown1047F720()
{
}


// FUNCTION: ENGINE 0x1047F730
int Unknown1047F730()
{
	return 0;
}


// FUNCTION: ENGINE 0x1047F740
bool Unknown1047F740()
{
	return false;
}


// FUNCTION: ENGINE 0x1047F750
void Unknown1047F750()
{
}


// FUNCTION: ENGINE 0x1047F780
void Unknown1047F780()
{
}


// FUNCTION: ENGINE 0x1047F8F0
void Unknown1047F8F0()
{
}

namespace engine
{
	// FUNCTION: ENGINE 0x1047F940
	bool GameDataBaseClient::Slot0(int argument0, int argument1, int argument2)
	{
		return false;
	}

	// FUNCTION: ENGINE 0x1047F950
	bool GameDataBaseClient::Slot1(int argument)
	{
		return false;
	}

	// FUNCTION: ENGINE 0x1047F960
	void GameDataBaseClient::Slot2(int argument)
	{
	}

	// FUNCTION: ENGINE 0x1047F970
	void GameDataBaseClient::Slot3(bool result)
	{
	}

	// FUNCTION: ENGINE 0x1047F980
	void GameDataBaseClient::Slot4(bool result)
	{
	}
}
