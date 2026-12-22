#include "code/engine/characterintentionbehaviour.h"
#include "code/engine/gameobject/gameobjectsystem.h"
#include "code/engine/gameobject/gameobjectmessages.h"

namespace engine
{
	extern core::Name<core::CaseSensitiveKey> gPlayer;
	extern core::Name<core::CaseSensitiveKey> gNpc;

	// What the control message and the answered queries look like to this behaviour (member names guessed)
	struct PlayerControlMessageView : public IntrusiveMessage
	{
		int slot;  // +0xC
		unsigned int inputMap;  // +0x10
	};

	struct CharacterIntentionQueryAnswer : public CharacterQueryMessage
	{
		void* result;  // +0xC
	};

	// FUNCTION: ENGINE 0x1091C500
	content::ClassInfo* CharacterIntentionBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "CharacterIntentionBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x1091C580
	void CharacterIntentionBehaviour::OnMessage(Message* message)
	{
		switch (message->type)
		{
		case 0x10:
			switch ((unsigned short)message->id)
			{
			case 0:
				((CharacterIntentionQueryAnswer*)message)->result = unknown10;
				break;
			case 1:
				((CharacterIntentionQueryAnswer*)message)->result = &control;
				break;
			case 4:
				((CharacterIntention*)unknown10)->Reset();
				break;
			case 3:
				unknown70 = ((CharacterIntentionLockMessage*)message)->locked;
				break;
			}
			break;
		case 0xE:
			control.slot = ((PlayerControlMessageView*)message)->slot;
			control.unknown4 = ((PlayerControlMessageView*)message)->inputMap;
			if (control.slot != -1)
			{
				break;
			}
		case 2:
			((CharacterIntention*)unknown10)->Reset();
			break;
		}
	}

	// FUNCTION: ENGINE 0x1091C600
	int CharacterIntentionBehaviour::GetPlayerSlot() const
	{
		return control.slot;
	}

	// FUNCTION: ENGINE 0x1091C610
	void CharacterIntentionBehaviour::SetPlayerSlot(int newSlot)
	{
		control.slot = newSlot;
	}

	// FUNCTION: ENGINE 0x1091C620
	void CharacterIntentionBehaviour::Slot1()
	{
		int slot = GetPlayerSlot();
		GameObjectHandle handle = GetHandle(owner);
		if (slot >= 0)
		{
			handle.RouterRemove(*(const MessageListeners*)&gPlayer);
		}
		else
		{
			handle.RouterRemove(*(const MessageListeners*)&gNpc);
		}
	}

	// FUNCTION: ENGINE 0x1091C660
	unsigned int CharacterIntentionBehaviour::GetInputMapIndex() const
	{
		return control.unknown4;
	}

	// FUNCTION: ENGINE 0x1091C670
	void CharacterIntentionBehaviour::SetInputMapIndex(unsigned int index)
	{
		control.unknown4 = index;
	}

	// FUNCTION: ENGINE 0x1091CA80
	content::MemberList* CharacterIntentionBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<Behaviour>();
		static content::BaseClassCasterImpl<Behaviour, CharacterIntentionBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		static content::MemberInfo sMembers[] =
		{
			{ content::GetMemberMetaType<CharacterIntentionBehaviour, int>(&CharacterIntentionBehaviour::GetPlayerSlot,
				&CharacterIntentionBehaviour::SetPlayerSlot, "n"), 0, "playerSlot" },
			{ content::GetMemberMetaType<CharacterIntentionBehaviour, unsigned int>(
				&CharacterIntentionBehaviour::GetInputMapIndex, &CharacterIntentionBehaviour::SetInputMapIndex, "n"), 0,
				"inputMapIndex" }
		};
		sList.members = sMembers;
		sList.count = 2;
		return &sList;
	}

	// FUNCTION: ENGINE 0x1091C700
	void Unknown1091C700()
	{
	}

	// FUNCTION: ENGINE 0x1091C850
	void Unknown1091C850()
	{
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1091C730
// FUNCTION: ENGINE 0x1091C740
// FUNCTION: ENGINE 0x1091C890
// FUNCTION: ENGINE 0x1091C8B0
// FUNCTION: ENGINE 0x1091C8C0
// FUNCTION: ENGINE 0x1091C8E0
// FUNCTION: ENGINE 0x1091C900
// FUNCTION: ENGINE 0x1091C910
// FUNCTION: ENGINE 0x1091C9A0
// FUNCTION: ENGINE 0x1091CA10
