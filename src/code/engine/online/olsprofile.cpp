// engine::OLSProfile: see olsprofile.h. Unit 0x10888D20 - 0x10889D80 (no assert path; the file name is a guess).
#include "code/engine/online/olsfriend.h"
#include "code/engine/online/ols.h"
#include "code/core/strings.h"
#include "code/engine/database/gamedatabase.h"
#include "code/engine/luascriptmanager.h"

namespace engine
{
	// Set while a profile is being picked (0x11316E4D; name guessed)
	extern bool gSelectingProfile;

	// FUNCTION: ENGINE 0x10888D20
	void OLSProfile::Slot4(int a, int b, int c, int d, int e)
	{
	}

	// FUNCTION: ENGINE 0x10888DF0
	void OLSProfile::Slot5(int a, int b, int c, int d, int e)
	{
	}

	// FUNCTION: ENGINE 0x10888E00
	void OLSProfile::Slot6(int a, int b)
	{
	}

	// FUNCTION: ENGINE 0x10888E10
	// EQUIVALENT: scheduling (the engine reads the user back from the message after the call that gets the services, ours
	// passes the register; 65 %)
	void OLSProfile::SelectProfile(int index)
	{
		gSelectingProfile = true;
		OLSProfileMessage message(6);
		int user;
		if (index < 0)
		{
			user = -1;
			currentProfile = -1;
		}
		else
		{
			user = entries[index].user;
			currentProfile = index;
		}
		message.unknown10 = user;
		message.user = currentProfile;
		message.unknownC = 0;
		OLS::Get()->userList->SetCurrentUser(message.unknown10);
		if (OLS::Get()->friends != 0)
		{
			OLS::Get()->friends->OnProfileSelected(index);
		}
		OLS::Get()->SendMessage(&message);
		gSelectingProfile = false;
	}

	// FUNCTION: ENGINE 0x10888EC0
	OLSUser* OLSProfile::GetUser(unsigned int index)
	{
		int user = entries[index].user;
		if (user != -1)
		{
			return (OLSUser*)&OLS::Get()->userList->records[user];
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10888F00
	bool OLSProfile::Slot12()
	{
		return true;
	}

	// FUNCTION: ENGINE 0x10889260
	void OLSProfileEntry::Clear()
	{
		if (values != 0)
		{
			delete[] values;
			values = 0;
			delete[] valueIds;
			valueIds = 0;
			valueCount = 0;
		}
	}

	// FUNCTION: ENGINE 0x10889C40
	OLSProfileEntry::~OLSProfileEntry()
	{
		Clear();
	}

	// FUNCTION: ENGINE 0x10889DE0
	OLSProfile::~OLSProfile()
	{
		GameDatabase* database = gGameDatabase;
		for (int i = 0; i < slotCount; i++)
		{
			if (slots[i].unknown0 == 1 && slots[i].unknown10 != 2)
			{
				database->ReleaseSubject(core::Name<core::CaseSensitiveKey>(
					reinterpret_cast<const char*>(slots[i].unknownC), 0));
			}
		}
		LuaScriptManager* scripts = GetScriptManager();
		scripts->Unregister(this);
		delete[] slots;
		delete[] entries;
	}

	// FUNCTION: ENGINE 0x10889D50
	void OLSProfile::Slot14(int a)
	{
	}

	// FUNCTION: ENGINE 0x10889D60
	void OLSProfile::Slot15(int a, int b)
	{
	}

	// FUNCTION: ENGINE 0x10889D70
	void OLSProfile::Slot16(int a)
	{
	}

	// FUNCTION: ENGINE 0x104DC940
	const char* OLSProfile::Slot17()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x104DC950
	void OLSProfile::Slot18(int a)
	{
	}

	// FUNCTION: ENGINE 0x104DC960
	void OLSProfile::Slot19(int a)
	{
	}

	// FUNCTION: ENGINE 0x10888CD0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void OLSProfile::SetSlot(int index, const OLSProfileSlot* slot)
	{
		slots[index] = *slot;
		slotKeys.Set(index, slot->unknownC, slot->unknown8);
		unknown20[0] = 1;
	}
#endif
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x104DCC20
