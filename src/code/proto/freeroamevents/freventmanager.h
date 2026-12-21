// proto::FREventManager (RTTI name; derives engine::DBObserver and has two virtual functions of its own), the free
// roam event system: the events the player finds in the open world (locomotion, kill, glide, war, opportunity and
// collectible events), their medals, the front end lists of them and the Lua natives (the `fre_` functions) that
// control them. The members here are the ones eventscripting.cpp (path from its asserts) uses; the manager's
// remaining members, the classes of the event and of its list record and every name except the manager's own and
// the Lua function names are guesses.
#ifndef PROTO_FREEROAMEVENTS_FREVENTMANAGER_H
#define PROTO_FREEROAMEVENTS_FREVENTMANAGER_H

#include "code/core/name.h"
#include "code/engine/dbobserver.h"
#include "code/engine/gameobject/gameobjectsystem.h"
#include "code/engine/scenariomessage.h"
#include "code/math/vector.h"
#include "code/proto/freeroamevents/frobjects.h"

struct lua_State;

namespace proto
{
	class GameDatabaseBitRecord;

	// The scenario message the scripts post for a free roam event (event 0x4F): a number and three names (their
	// meaning is unknown). Its virtual members are in another unit.
	struct FreeRoamEventScenarioMessage : public engine::ScenarioMessage
	{
		// 0x10585590
		FreeRoamEventScenarioMessage(int newNumber, const core::Name<core::CaseSensitiveKey>& newFirst,
			const core::Name<core::CaseSensitiveKey>& newSecond, const core::Name<core::CaseSensitiveKey>& newThird) :
			engine::ScenarioMessage(0x4f), first((unknown1C = newNumber, newFirst)), second(newSecond), third(newThird)
		{
		}
		virtual ScenarioMessage* Clone(void* memory, int unused);
		// vftable slot 2 (0x1048D7B0)
		virtual bool WriteEvent();
		virtual void WriteFields(engine::LuaScriptManager* context);

		int unknown1C;  // +0x1C: the number
		core::Name<core::CaseSensitiveKey> first;  // +0x20
		core::Name<core::CaseSensitiveKey> second;  // +0x28
		core::Name<core::CaseSensitiveKey> third;  // +0x30
	};

	// 0x10585C10: a number the game database keeps for the event with the name (the index selects the best medal,
	// the last medal, the experience of the award or the experience earned; name guess)
	int GetEventStatistic(const char* eventName, int index);

	// The object an event shows the player (a marker, a locator, a trigger volume; frobjects.h)
	typedef FREventObjectBase FREventObject;

	// One event (0x9D bytes at least): the list node (next at +4), the thresholds of the medals at +0x10, the name at
	// +0x28 and the flag at +0x9C that the unlock all call sets
	class FREvent
	{
	public:
		// 0x10584EC0: hands the event the game object that runs its state machine
		void SetStateMachine(engine::GameObjectHandle handle);
		// 0x10584FE0 / 0x10584FF0 / 0x10585030: the three ways the scripts drive an event from outside
		void Activate();
		void Deactivate(float time);
		void Complete(bool success, float time);
		// 0x10585A90: switches the object of the event that goes by name (the special names "_all" and
		// "_all_locators" switch every one)
		void ActivateObject(const char* name, bool active);
		// 0x105859D0: the object of the event with the name
		FREventObject* FindObject(const char* name);
		// 0x105850E0 / 0x10585100 / 0x105851A0: the numbers the game database keeps for the event (how often it was
		// completed, the medal reached, the experience of the award; name guesses)
		int GetCompletionCount();
		int GetAchievement();
		int GetEPAward();
		// 0x105862F0: lets the event's state machine know about a message (a number, a name and a flag; name guess)
		void PostMessage(int number, core::Name<core::CaseSensitiveKey> name, int flag);
		// 0x10585120: turns the event's stored platinum reward into its award (answers it, 0 when there is none)
		int UpgradeToPlatinum();
		// 0x10587300: sets the event's active state (called for every event when the manager switches)
		void Unknown10587300(bool active);
		// 0x10587140: takes the event back to its start (name unknown)
		void Unknown10587140();
		// 0x105865D0: (name unknown)
		bool Unknown105865D0(int a);
		// 0x10586660: whether the event is open for the player (name guess)
		unsigned char IsAvailable();
		// 0x105869C0 (349 bytes): the step the manager makes for an event that is open (name unknown)
		void Unknown105869C0(int value, bool flag);
		// 0x105859A0: unlocks the event when the key is the one it waits for
		bool Unlock(const core::Name<core::CaseSensitiveKey>& key);
		// 0x105860F0: makes the marker of the event (not reconstructed)
		void MakeLocator();
		// 0x105862C0: the game object the event is attached to
		const engine::GameObjectHandle& GetHandle(engine::GameObjectHandle* result);

		unsigned char unknown0;
		bool unknown1;  // +1: the flag the manager's step checks (name guess)
		unsigned char unknown2[2];
		FREvent* next;
		unsigned char unknown8[0x10 - 8];
		float medalThresholds[3];
		unsigned char unknown1C[0x28 - 0x1c];
		core::Name<core::CaseSensitiveKey> name;
		unsigned char unknown30[0x40 - 0x30];
		core::Name<core::CaseSensitiveKey> unlockKey;  // +0x40: the key that unlocks the event
		core::Name<core::CaseSensitiveKey> requiredEvent;  // +0x48: the event that has to be done first, if any
		unsigned char unknown50[0x58 - 0x50];
		core::Name<core::CaseSensitiveKey> stateKey;  // +0x58: the game database entry of the event's progress
		unsigned char unknown60[0x90 - 0x60];
		int state;  // +0x90
		int targetState;  // +0x94
		float timer;  // +0x98
		bool unlocked;  // +0x9C
		unsigned char unknown9D[0xa4 - 0x9d];
		FREventObjectBase* locator;  // +0xA4: the marker of the event on the map, made when first asked for
		engine::GameObjectHandle stateMachine;  // +0xA8: the game object that runs the event's state machine
	};

	// The front end record of an event (next at +0, the name at +4, the category and the index in it): the strings
	// and numbers the event selection screens show
	class FREventInfo
	{
	public:
		// 0x10585CF0: one of the texts of the record ("%s_%s" of the name and a suffix, looked up in the game
		// database)
		const char* GetString(int index);
		// 0x10585C70 / 0x10585C90 / 0x10585CB0 / 0x10585CD0: the numbers stored per event name (the medal reached,
		// the best medal, the experience of the award, the experience earned)
		int GetAchievement();
		int GetLastMedal();
		int GetEPAward();
		int GetCurrentEPAward();
		// 0x10586800: the event can be chosen on the selection screen
		bool CanSelect();
		// 0x105852E0: whether the category is one with medals (all but the two collectible categories; name guess)
		int HasMedals();
		// 0x1058EE50: the name of the event as a key
		core::Name<core::CaseSensitiveKey> GetNameKey();

		FREventInfo* next;
		char name[8];
		int category;
		int index;
		int subType;
		core::Name<core::CaseSensitiveKey> nameKey;
	};

	// The pool of dynamic package slots the manager reserves for its events (0xA0 bytes at +0x40 of the manager)
	class PackageSlotPool
	{
	public:
		// 0x105910F0: the slots that are still free
		int GetNumFree();
		// 0x10592DC0
		void Unknown10592DC0();

		unsigned char unknown0[0xc];
		int begin;  // +0xC: the pool's first slot entry (name guess)
		int end;  // +0x10: the pool's end (name guess)
		unsigned char unknown14[0xa0 - 0x14];
	};

	// The part of the manager at +0x120 (0x40 bytes) that is told to reset when free roam ends
	class FREventTimers
	{
	public:
		// 0x10587920
		void Unknown10587920();

		unsigned char unknown0[0x40];
	};

	// A list of the collectibles of one kind that were picked up (24 bytes; two of them follow the slot pool)
	class CollectibleLog
	{
	public:
		// 0x1058D0D0: notes the collectible with the name
		void Add(const core::Name<core::CaseSensitiveKey>* name);
		// 0x105878D0: forgets all of them
		void Clear();
		// 0x1058C150: the index of the collectible in the sorted list of known ones, -1 when it is not there
		int FindIndex(const core::Name<core::CaseSensitiveKey>* name);

		int unknown0;
		GameDatabaseBitRecord* log;  // +4: the flags of the collectibles that were noted
		unsigned char unknown8[0x18 - 8];
	};

	class FREventManager : public engine::DBObserver
	{
	public:
		virtual void OnDBSlot0(int a, int b);
		virtual void OnDBSlot1(int a, int b);

		// The Lua natives and helpers that run on the manager. A closure of the script context calls them with the
		// manager as this.
		void ActivateObject(const char* name);
		void DeactivateObject(const char* name);
		math::Vector GetObjectPosition(const char* name);
		void SetDebugString(const char* text);
		void SetDebugEventState(const char* name, const char* state);
		bool IsPlatinumEventsAvailable();
		void TriggerSave();
		int GetNumFreeDynamicPackageSlots();
		void UnlockAllEvents();
		void RemoveUnlockKey(const char* key);
		bool HasUnlockKeyBeenReceived(const char* key);
		int GetNumCategories();
		int GetCategoryEventAchievementByGOH(unsigned int high, unsigned int low);
		int GetEventAwardedEPByGOH(unsigned int high, unsigned int low);
		int GetEventTotalEPByGOH(unsigned int high, unsigned int low);
		int GetEventAchievement(engine::GameObjectHandle handle);
		bool GetCategoryEventCanSelectByGOH(unsigned int high, unsigned int low);
		void ShowEventEndPopup();
		float GetLuaFloat(const char* table, const char* key);
		int GetLuaInt(const char* table, const char* key);
		const char* GetLuaString(const char* table, const char* key);
		void AssociateStateMachine(const char* name, engine::LuaGOH handle);
		void SetFreeRoamState(bool active);
		// 0x10588520: called when the pause menu is entered (name unknown)
		void Unknown10588520();
		void SetManagerActiveState(bool active);
		void ActivateEvent(const char* name);
		void DeactivateEvent(const char* name, float time);
		void CompleteEvent(const char* name, bool success, float time);
		float GetMedalThreshold(const char* name, int index);
		// 0x10587FC0: the Lua native fre_UpgradeMedalsToPlatinum's work
		int UpgradeMedalsToPlatinum(lua_State* L);

		bool IsFreeRoamActive();
		// 0x1058F440: lets every event that waits for the key know it arrived, true when one did
		bool UnlockEventsByKey(core::Name<core::CaseSensitiveKey> key);
		// 0x1058F650: remembers the event with the name as the last one (or forgets it; name guess)
		void SetLastEvent(const char* name, bool remember);
		// 0x1058AE60 / 0x1058AEE0: leaves / enters the free roam mode
		void LeaveFreeRoam();
		void EnterFreeRoam();
		// 0x1058C1C0: the manager's active flag
		void SetActive(bool active);
		// 0x10588770: the event the front end selected, else the cached one (name guess)
		FREvent* GetSelectedEvent();
		// 0x105884E0: the name of the running event, the empty name without one (name guess)
		core::Name<core::CaseSensitiveKey> GetCurrentEventName();
		// 0x1058F610: the name of the selected event, the empty name without one (fre_GetSelectedEventName)
		core::Name<core::CaseSensitiveKey> GetSelectedEventName();
		// 0x10587FA0: sets one of the two switches at +0x110
		void SetFlag(int index, bool value);
		// 0x10587BB0: empties the logs, calls the script's reset and forgets the received unlock keys
		void ResetFreeRoamEvents();
		// The members these call (not reconstructed)
		void Unknown10587B70();
		void Unknown10587AF0();
		void Unknown10587B90();
		void Unknown1058A290();
		// 0x10588570: the event with the name, null when there is none
		FREvent* FindEvent(core::Name<core::CaseSensitiveKey> name);
		// 0x1058AE10: the same for a name as text (cut to seven characters, the length of the event names)
		FREvent* FindEventByText(const char* name);
		// 0x105885E0 / 0x105886B0: the record of the event that a saved / a live game object handle belongs to
		FREventInfo* FindInfoBySavedHandle(engine::SerializedHandle handle);
		FREventInfo* FindInfoByHandle(engine::GameObjectHandle handle);
		// 0x10587C80: the record of the event of a category with an index
		FREventInfo* FindInfo(int category, int index);
		// The lua arguments of a call select a record: (category, index) or the index into the list
		FREventInfo* GetInfoFromArguments(lua_State* L);

		unsigned char unknown4;
		bool unknown5;
		unsigned char unknown6[2];
		FREvent* events;
		FREventInfo* infos;
		unsigned char unknown10[4];
		int unknown14;
		FREvent* lastEvent;
		FREvent** openBegin;  // +0x1C: the events the manager's step goes through (name guess)
		FREvent** openEnd;  // +0x20
		unsigned char unknown24[0x3c - 0x24];
		bool active;
		bool unlockedAll;
		unsigned char unknown3E[2];
		PackageSlotPool slotPool;
		CollectibleLog hintLog;  // +0xE0
		CollectibleLog locationLog;  // +0xF8
		bool flags[2];  // +0x110: switches the script sets by index (SetFlag)
		unsigned char unknown112[0x118 - 0x112];
		core::Name<core::CaseSensitiveKey> selectedName;  // +0x118: the event the front end selected, if any
		FREventTimers timers;  // +0x120
		FREvent* currentEvent;  // +0x160: the event that is running, if any
	};

	// The manager (0x11274F08)
	extern FREventManager* gFREventManager;
}

#endif
