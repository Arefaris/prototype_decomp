#include "code/engine/scenario/scriptowner.h"

namespace engine
{
	// GLOBAL: ENGINE 0x1130D3A8
	int ScriptOwner::sCurrentId;

	// 0x1130D3AC: the last id given to a node (name guessed)
	extern int gLastScriptOwnerId;

	// FUNCTION: ENGINE 0x1082EAF0
	// Keeps a copy of the message inside itself and takes the next node id
	ScriptOwner::ScriptOwner(ScenarioMessage* message, int newKind) : fight::Params(newKind)
	{
		message->Clone(unknown10, sizeof(unknown10));
		id = ++gLastScriptOwnerId;
	}

	// FUNCTION: ENGINE 0x1082EB70
	ScriptOwner* ScriptOwner::Clone()
	{
		return new ScriptOwner(GetPart(), 2);
	}

	// FUNCTION: ENGINE 0x1082EB60
	ScenarioMessage* ScriptOwner::GetPart()
	{
		return (ScenarioMessage*)unknown10;
	}

	// FUNCTION: ENGINE 0x1082EBB0
	int ScriptOwner::GetCurrentId()
	{
		return sCurrentId;
	}

	// FUNCTION: ENGINE 0x1082EBA0
	void ScriptOwner::SetCurrentId(int id)
	{
		sCurrentId = id;
	}
}
