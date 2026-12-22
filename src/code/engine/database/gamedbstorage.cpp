// engine::GameDBStorage (RTTI name): the profile storage of the game database. The unit is 0x108A56C0 - 0x108A5F30 (no
// assert path names it; the file name is a guess). Names are guesses.
#include <string.h>
#include "code/engine/database/gamedatabase.h"
#include "code/engine/online/ols.h"
#include "code/core/strings.h"
#include "code/core/time.h"

// The engine's allocator with a heap kind (the kind is passed as 0x80 for the profile buffers)
void* operator new[](unsigned int size, int heap);

namespace engine
{
	namespace StorageManager
	{
		void Request1(int a, int b, int c, int d);
		void Request4(int a, int b);
		void Request5(int a, int b);
		void Request6(int a, int b, int c);
		void Request2(int a, int b, const unsigned short* text, int c, int d, const bool* e, bool f);
	}

	// FUNCTION: ENGINE 0x108A5BB0
	GameDBStorage::GameDBStorage() : callback(0), timestampSubject(0), timestampObserved(false), state(0), unknown14(0), data(0), player(-1), profileSize(0)
	{
	}

	// FUNCTION: ENGINE 0x108A56C0
	GameDBStorage::~GameDBStorage()
	{
	}

	// FUNCTION: ENGINE 0x108A5890
	int GameDBStorage::ReadRecord(unsigned int player, const ProfileRecord* record)
	{
		int size = record->size;
		if (callback != 0)
		{
			callback->OnLoadValues(record->key, player, record->count, record + 1);
		}
		return size + sizeof(ProfileRecord);
	}

	// FUNCTION: ENGINE 0x108A58D0
	void GameDBStorage::Slot8(int a, bool b)
	{
		if (unknown14 != 0)
		{
			operator delete[](unknown14);
			unknown14 = 0;
		}
		OLSProfileStorageMessage message(2);
		message.unknown10 = player;
		*(bool*)&message.user = b;
		OLS::Get()->SendMessage(&message);
		player = -1;
		state = 0;
		if (callback != 0)
		{
			callback->OnSlot5((int&)b);
		}
	}

	// FUNCTION: ENGINE 0x108A5E10
	// NONMATCHING: the engine loads both halves of the first hash before it forms the second name's, and keeps this in
	// ebx (29 %)
#ifdef NONMATCHING
	void GameDBStorage::OnDBSlot1(int a, int b)
	{
		if (timestampSubject != 0)
		{
			core::Name<core::CaseSensitiveKey> name(timestampSubject->name);
			const unsigned int* first = (const unsigned int*)&((core::Name<core::CaseSensitiveKey>*)a)->GetHash();
			unsigned int low = first[0];
			unsigned int high = first[1];
			const unsigned int* second = (const unsigned int*)&name.GetHash();
			if (second[0] == low && second[1] == high)
			{
				timestampSubject = 0;
				timestampObserved = true;
			}
		}
	}
#endif

	struct OnlineManagerView
	{
		// 0x108BF410: name unknown
		bool Unknown108BF410();
	};
	extern OnlineManagerView* gOnlineManager;

	// FUNCTION: ENGINE 0x108A5B00
	// Writes the time stamp of the day into a 32 byte buffer (both ways of the test write the same)
	void __stdcall FormatTimeStamp(char* buffer)
	{
		memset(buffer, 0, 0x20);
		if (gOnlineManager->Unknown108BF410())
		{
			core::Date date;
			core::GetDate(&date);
			core::SNPrintf(buffer, 0x20, "%i%02i%02i%02i%02i%02i", date.year, date.month, date.day, date.hour,
				date.minute, date.second);
		}
		else
		{
			core::Date date;
			core::GetDate(&date);
			core::SNPrintf(buffer, 0x20, "%i%02i%02i%02i%02i%02i", date.year, date.month, date.day, date.hour,
				date.minute, date.second);
		}
	}

	// FUNCTION: ENGINE 0x108A5E70
	bool GameDBStorage::SlotA(int a)
	{
		if (timestampSubject != 0)
		{
			char buffer[0x20] = {};
			FormatTimeStamp(buffer);
			core::Name<core::CaseSensitiveKey> name("OLS_Profile_TimeStamp", true);
			gGameDatabase->SetString(name, a, buffer, 0);
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x108A5EF0
	void GameDBStorage::ObserveTimestamp()
	{
		if (timestampSubject == 0 && !timestampObserved)
		{
			core::Name<core::CaseSensitiveKey> name("OLS_Profile_TimeStamp", true);
			timestampSubject = gGameDatabase->AddObserver(name, this, 0, 0);
		}
	}

	// FUNCTION: ENGINE 0x108A5880
	void GameDBStorage::SetCallback(GameDBStorageCallback* newCallback)
	{
		callback = newCallback;
	}

	// FUNCTION: ENGINE 0x108A5770
	// NONMATCHING: the engine pushes the int e unchanged for the bool argument of StorageManager::Request2; a conversion
	// to bool adds a setne (25.9 %)
#ifdef NONMATCHING
	bool GameDBStorage::Save(unsigned int player, void* buffer, int a, int b, int c, int d, int e)
	{
		if (state != 0)
		{
			return false;
		}
		StorageManager::Request2((int)buffer, (int)player, (const unsigned short*)a, b, c, (const bool*)d, e != 0);
		unknown14 = buffer;
		this->player = player;
		state = 4;
		return true;
	}
#endif

	// FUNCTION: ENGINE 0x108A56D0
	bool GameDBStorage::Slot3(int a, int b)
	{
		if (state != 0 || callback == 0)
		{
			return false;
		}
		void* profile = callback->BuildProfile(a);
		StorageManager::Request6((int)profile, a, b);
		player = a;
		unknown14 = profile;
		state = 2;
		return true;
	}

	// FUNCTION: ENGINE 0x108A5720
	bool GameDBStorage::Slot4(int a)
	{
		if (state != 0)
		{
			return false;
		}
		unsigned int size = profileSize;
		player = a;
		data = operator new[](size, 0x80);
		memset(data, 0, size);
		StorageManager::Request5((int)data, player);
		state = 3;
		return true;
	}

	// FUNCTION: ENGINE 0x108A57D0
	bool GameDBStorage::Slot6(int a, int b, int c)
	{
		if (state != 0)
		{
			return false;
		}
		unsigned int size = bufferSize;
		player = a;
		data = operator new[](size, 0x80);
		memset(data, 0, size);
		StorageManager::Request1((int)data, player, b, c);
		state = 5;
		return true;
	}

	// FUNCTION: ENGINE 0x108A5870
	bool GameDBStorage::IsOperationInProgress()
	{
		return state != 0;
	}

	// FUNCTION: ENGINE 0x108A5830
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	bool GameDBStorage::Slot7(int a, int b)
	{
		if (state != 0)
		{
			return false;
		}
		player = a;
		StorageManager::Request4(a, b);
		state = 6;
		return true;
	}
#endif

	// FUNCTION: ENGINE 0x108A5A10
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void GameDBStorage::Slot10(int a, bool b)
	{
		if (unknown14 != 0)
		{
			operator delete[](unknown14);
			unknown14 = 0;
		}
		player = -1;
		state = 0;
		if (callback != 0)
		{
			callback->OnSlot2((int&)b);
		}
	}
#endif

	// FUNCTION: ENGINE 0x108A5AD0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	void GameDBStorage::Slot12(int a, bool b)
	{
		player = -1;
		state = 0;
		if (callback != 0)
		{
			callback->OnSlot4((int&)b);
		}
	}
#endif
}
