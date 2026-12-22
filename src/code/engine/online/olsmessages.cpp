// The constructors of the online services' messages the engine kept as functions of their own (the callers build the
// messages inline). The file name is a guess.
#include "code/engine/online/ols.h"
#include "code/engine/online/olsgame.h"

namespace engine
{
	// The engine's out-of-line copies of the inline constructor and destructor of the user message (0x10886A30 and
	// 0x10886A60) come from a call that is not expanded
#pragma inline_depth(0)
	void KeepUserMessageCopies()
	{
		OLSUserMessage message(0);
	}
#pragma inline_depth()

	// The same for the game message (0x10887D20)
#pragma inline_depth(0)
	void KeepGameMessageCopies()
	{
		OLSGameMessage message(0);
	}
#pragma inline_depth()

	// The same for the profile storage message (0x1088ACA0)
#pragma inline_depth(0)
	void KeepProfileStorageMessageCopies()
	{
		OLSProfileStorageMessage message(0);
	}
#pragma inline_depth()

	// FUNCTION: ENGINE 0x1088AD10
	void Unknown1088AD10()
	{
	}

	// FUNCTION: ENGINE 0x1088ACD0
	int OLSProfileStorageMessage::Unknown1088ACD0()
	{
		return *(unsigned short*)((char*)this + 0x8);
	}

	// FUNCTION: ENGINE 0x1088A990
	void Unknown1088A990()
	{
	}

	// 0x1088A690 (another part of this unit, not reconstructed)
	void Unknown1088A690();
	// What the pause state sets after the messages are cleared (name unknown)
	extern int gUnknown11316E5C;

	// FUNCTION: ENGINE 0x1088A9D0
	void Unknown1088A9D0(int value)
	{
		Unknown1088A690();
		gUnknown11316E5C = value;
	}

	// FUNCTION: ENGINE 0x1088AA30
	void Unknown1088AA30()
	{
	}

	// FUNCTION: ENGINE 0x10886A70
	int OLSUserMessage::Unknown10886A70()
	{
		return *(int*)((char*)this + 0x0);
	}

	// FUNCTION: ENGINE 0x10886A80
	void OLSUserMessage::Unknown10886A80(int a0)
	{
		*(int*)((char*)this + 0x0) = a0;
	}

	// FUNCTION: ENGINE 0x10886A90
	void* OLSUserMessage::Unknown10886A90()
	{
		return (void*)((char*)this + 0x4);
	}

	// FUNCTION: ENGINE 0x10886AA0
	void OLSUserMessage::Unknown10886AA0(int a0)
	{
		*(int*)((char*)this + 0xC) = a0;
	}

	// FUNCTION: ENGINE 0x10886AB0
	void OLSUserMessage::Unknown10886AB0(int a0)
	{
		*(int*)((char*)this + 0x10) = a0;
	}

	// FUNCTION: ENGINE 0x10886AC0
	int OLSUserMessage::Unknown10886AC0()
	{
		return *(int*)((char*)this + 0x10);
	}

	// FUNCTION: ENGINE 0x10886AD0
	int OLSUserMessage::Unknown10886AD0()
	{
		return *(int*)((char*)this + 0x14);
	}

	// FUNCTION: ENGINE 0x10886AE0
	int OLSUserMessage::Unknown10886AE0()
	{
		return *(int*)((char*)this + 0x18);
	}

	// FUNCTION: ENGINE 0x10886AF0
	int OLSUserMessage::Unknown10886AF0()
	{
		return *(int*)((char*)this + 0x1C);
	}

	// FUNCTION: ENGINE 0x10887D60
	void OLSGameMessage::Unknown10887D60(unsigned char a0)
	{
		*(unsigned char*)((char*)this + 0x38) = a0;
	}
}

namespace engine
{
	// FUNCTION: ENGINE 0x108881B0
	OLSGame::OLSGame(int newState) : settingCount(0), settings(0), unknown14(0), flags(0), unknown1C(false), state(newState)
	{
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10886A30
// FUNCTION: ENGINE 0x10886A60
// FUNCTION: ENGINE 0x10887320
// FUNCTION: ENGINE 0x10887D20
// FUNCTION: ENGINE 0x10887D50
// FUNCTION: ENGINE 0x10888190
// FUNCTION: ENGINE 0x1088ACE0
// FUNCTION: ENGINE 0x1088AF20

// Kept copy of the inline constructor of the profile storage message:
// FUNCTION: ENGINE 0x1088ACA0
