// The AI system the ai fight items talk to: the singleton at 0x11263AB0 (created at 0x10364D70, 0x1060 bytes, constructor
// 0x103649D0) and the parts of it the items read. Class and member names are guesses; only what the items use is declared.
#ifndef PROTO_FIGHTITEMS_AI_AIHELPERS_H
#define PROTO_FIGHTITEMS_AI_AIHELPERS_H

#include "code/core/name.h"
#include "code/engine/fight/sequencer.h"
#include "code/engine/fight/trackfactory.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/gameobject/gameobjecthandle.h"
#include "code/proto/combatbudgetmanager.h"
#include "code/proto/soldierbudgets.h"
#include "code/math/vector.h"

namespace proto
{
	class Heightmap;

	// 0x103C4A00: how many objects of a tag are around (name guess)
	int Unknown103C4A00(const fight::Name* tag, int limit, ByteFlag tryDespawnIfFull, float minDespawnDistance, float objRadius);

	// The request of a player's character for an action of the ai (0x1C bytes; names are guesses)
	struct PlayerRequest
	{
		engine::GameObjectHandle requester;  // +0x0
		bool active;  // +0x4
		unsigned char unknown5[0x3];
		float age;  // +0x8
		math::Vector position;  // +0xC
		engine::GameObjectHandle unknown18;  // +0x18
	};

	// The strafe run tokens (gAISystem +0x1C; name guess)
	class StrafeRunTokens
	{
	public:
		// 0x10383730: the number of a player's object among the players (name guess)
		int Unknown10383730(engine::GameObject* player);
		// 0x103846E0: makes a request for a player (name guess)
		void Unknown103846E0(int kind, engine::GameObject* player, const math::Vector* position, const engine::GameObjectHandle* requester, int flag, int flag2);
		// 0x10384D30 / 0x10384D50: whether the object's request for the radio headquarters / the strike team is the one in force (name guesses)
		bool Unknown10384D30(engine::GameObjectHandle requester, engine::GameObject* target);
		bool Unknown10384D50(engine::GameObjectHandle requester, engine::GameObject* target);
		// 0x10384BA0: makes the request of a kind for a player (name guess)
		void Unknown10384BA0(int kind, engine::GameObject* player, engine::GameObjectHandle requester);

		// 0x10383FF0: gives the object a token for a time (name guess)
		bool Unknown10383FF0(engine::GameObjectHandle handle, float time);
		// 0x10381DB0: (name unknown)
		void Unknown10381DB0();
		// 0x10381E10 / 0x10381E20: counts a commander in or out of combat (name guess)
		void Unknown10381E10();
		void Unknown10381E20();
		// 0x10384160: holds a gun butt for the object for a time (name guess)
		void Unknown10384160(engine::GameObjectHandle handle, float time);
		// 0x10384090: whether the object holds a token, asking for one first when the flag is set
		bool Unknown10384090(engine::GameObjectHandle handle, ByteFlag requestIt);
		// 0x103840E0: whether the object may gun butt (name guess)
		bool Unknown103840E0(engine::GameObjectHandle handle);
		// 0x103833C0 / 0x10383520: releases a reserved position (name guesses); the flag tells the targets' kind from the others
		void Unknown103833C0(const math::Vector* position, bool targets);
		void Unknown10383520(const math::Vector* position);
		// 0x103827E0: whether the place lies inside one of the blast areas (name guess)
		bool Unknown103827E0(const math::Vector* place);
		// 0x103826D0: whether the place lies outside every reserved area (name guess)
		bool Unknown103826D0(const math::Vector* place);
		// 0x10382880: whether the place with a radius is free of the volumes of other objects than the given one (name guess)
		bool Unknown10382880(const math::Vector* place, float radius, engine::GameObjectHandle handle);
		// 0x10381F60: looks a value up in the table of four ranges (name guess)
		float Unknown10381F60(float value);
		// 0x10385420: releases the volume the object reserved (name guess)
		void Unknown10385420(engine::GameObjectHandle handle);
		// 0x103850B0: reserves the volume of a radius around a place for the object (name guess)
		void ReserveVolume(const math::Vector* position, float radius, engine::GameObjectHandle handle);
		// 0x10384300: whether the token list has an entry of the kind it is asked for (name guess)
		bool Unknown10384300();
		// 0x10382990: the other release PredefinedPatrolAction asks for (not reconstructed)
		void Unknown10382990(engine::GameObjectHandle handle);
		// 0x10384460 / 0x103844F0: reserves a position for a time (name guesses)
		void Unknown10384460(const math::Vector* position, float time, bool targets);
		void Unknown103844F0(const math::Vector* position, float time);

		// 0x10384C30: whether the request of a kind is the one in force for the target (name guess)
		bool Unknown10384C30(engine::GameObjectHandle requester, engine::GameObject* target, int kind, float time);

		// A token held by an object for a time
		struct Token
		{
			engine::GameObjectHandle holder;
			float time;
		};

		unsigned char unknown0[4];
		PlayerRequest requests[45];  // +0x4; the kinds of requests follow one another from the number of the player
		unsigned char unknown4F0[0x504 - 0x4F0];
		Token tokens[1];  // +0x504
		unsigned char unknown50C[0x18F4 - 0x50C];
		engine::GameObjectHandle releaseHandles[30];  // +0x18F4
		engine::GameObjectHandle* releaseEnd;  // +0x196C
		unsigned char unknown1970[0x19B0 - 0x1970];
		float playerTimes[2];  // +0x19B0: a time for each player (two assumed)
		unsigned char unknown19B8[0x19F4 - 0x19B8];
		bool unknown19F4;
	};

	// The base alert (gAISystem +0x20; name guess)
	class BaseAlert
	{
	public:
		// 0x1037E0F0: whether the object should call the radio headquarters (name guess)
		bool Unknown1037E0F0(engine::GameObject* object);
		// 0x10381390: the alert's report of being back at idle (name guess)
		void Unknown10381390(bool evade);
		// 0x10380440: the alert's report of a character beginning combat (name guess)
		void Unknown10380440();
		// 0x1037C5C0: the alert's report of an object for a time (name guess)
		void Unknown1037C5C0(engine::GameObject* object, float time);
		// 0x1037CA50: turns the police off or on for a time (name guess)
		void Unknown1037CA50(bool disable, float delay);
		// 0x1037C7B0: whether the position is inside an alerted area, of the player's only when asked (name guess)
		bool InsideAlertedArea(const math::Vector* position, bool playerOnly);
		// 0x1037C860: whether the object should call a strike team on the target (name guess)
		bool ShouldCallStrikeTeam(engine::GameObject* object, engine::GameObject* target);
		// 0x1037EB70: calls the strike team on the object (name guess)
		void CallStrikeTeam(engine::GameObject* object, engine::GameObject* caller, bool player);
	};

	class AISystem
	{
	public:
		// 0x10360BF0: the height map of the world
		Heightmap* GetHeightmap();
		// 0x10364760 / 0x10362E30: registers a targetable prop with the AI system, takes it out again (name guesses)
		void AddTargetable(engine::GameObject* object);
		void RemoveTargetable(engine::GameObject* object);

		unsigned char unknown0[0x10];
		SoldierBudgets* soldierBudgets;  // +0x10
		CombatBudgetManager* budgets;  // +0x14
		unsigned char unknown18[4];
		StrafeRunTokens* strafeRunTokens;  // +0x1C
		BaseAlert* baseAlert;  // +0x20
		unsigned char unknown24[4];
		Heightmap* heightmap;  // +0x28
		unsigned char unknown2C[0x1054 - 0x2C];
		engine::GameObjectHandle unknown1054;  // +0x1054: an object the scenario messages fall back to (name guess)

		// 0x10360C80: looks a point up for a position through the object at +0x30 (false when there is none; name guess)
		bool Unknown10360C80(const math::Vector* position, math::Vector* result);
		// 0x10360C20: where a helicopter's place lies relative to the boundaries (name guess)
		int HeliBoundaryStatus(const math::Vector* position);
	};

	// 0x11263AB0
	extern AISystem* gAISystem;

	// 0x10099560: the game object of a player, null when there is none
	engine::GameObject* GetPlayerObject(int index);

	// 0x103B81A0: the object forgets what its ai tree started (name guess)
	void Unknown103B81A0(engine::GameObject* object);
	// 0x103B9940: a debug output the release build leaves empty (name guess)
	void Unknown103B9940(engine::GameObject* object, int channel, const char* text);
	// 0x103BE5F0: the object that holds the given one, null when none does (name guess)
	engine::GameObject* Unknown103BE5F0(engine::GameObject* object);
	// 0x103B85A0: drives the object with a strength along a direction (name guess)
	void Unknown103B85A0(engine::GameObject* object, float strength, const math::Vector* direction, bool flag);
	// 0x103C0690: works out where an object follows another to (name guess)
	math::Vector Unknown103C0690(engine::GameObject* followed, const math::Vector* position);
	// 0x103B92B0: the name of an object (name guess)
	const fight::Name* Unknown103B92B0(engine::GameObject* object);
	// 0x103B8440: whether the object has arrived at its destination (name guess)
	bool Unknown103B8440(engine::GameObject* object);
	// 0x103B82F0: makes the object stop (name guess)
	void Unknown103B82F0(engine::GameObject* object);
	// 0x103BA7F0: whether the target is hostile to the object (name guess)
	bool Unknown103BA7F0(engine::GameObject* object, engine::GameObjectHandle target);
	// 0x103BB590: forces the emotional state of the object (name guess)
	void Unknown103BB590(engine::GameObject* object, core::Name<core::CaseSensitiveKey> state);
	// 0x103B84B0: whether the movement of the object is in state 5 or 6 (name guess)
	bool Unknown103B84B0(engine::GameObject* object);
	// 0x103B8630: sets how an object moves (the sprint and the maximum speed flags; name guess)
	void Unknown103B8630(engine::GameObject* object, bool sprint, bool useMaxSpeed);
	// 0x10078F70: whether the object is the player's
	bool IsPlayerObject(engine::GameObject* object);
	// 0x103C0360 / 0x103C02D0: whether the object is a tank / a helicopter (name guesses; each asks the object for its vehicle kind)
	bool Unknown103C0360(engine::GameObject* object);
	bool Unknown103C02D0(engine::GameObject* object);
	// 0x103BB8A0: turns a direction of the object's frame into the world's (name guess)
	void Unknown103BB8A0(engine::GameObject* object, math::Vector* direction);
	// 0x103B8DC0: the level of detail state of an object (name guess)
	int Unknown103B8DC0(engine::GameObject* object);
	// 0x103B9ED0: whether a point is in the view of the first player's camera, with a margin (name guess)
	bool IsPointVisibleToCamera(const math::Vector* point, float radius);
	// 0x103B8C10: makes the object press its button 6, the crouch button (name guess)
	void SendButton6(engine::GameObject* object);
	// 0x103BDB60: aims the object at a target with the weapon of a grab slot (name guess)
	void Unknown103BDB60(engine::GameObject* object, engine::GameObjectHandle target, const fight::Name* weaponGrabSlot);
	// 0x103B8B80: the handle of the object's target (name guess)
	engine::GameObjectHandle Unknown103B8B80(engine::GameObject* object);
}

#endif
