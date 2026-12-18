// engine::GameDBStorage (RTTI name): the profile storage of the game database. The unit is 0x108A56C0 - 0x108A5F30 (no
// assert path names it; the file name is a guess). Names are guesses.
#include "code/engine/database/gamedatabase.h"

namespace engine
{
	namespace StorageManager
	{
		void Request4(int a, int b);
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

	// FUNCTION: ENGINE 0x108A5870
	bool GameDBStorage::IsOperationInProgress()
	{
		return state != 0;
	}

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

	// FUNCTION: ENGINE 0x108A5A10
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

	// FUNCTION: ENGINE 0x108A5AD0
	void GameDBStorage::Slot12(int a, bool b)
	{
		player = -1;
		state = 0;
		if (callback != 0)
		{
			callback->OnSlot4((int&)b);
		}
	}
}
