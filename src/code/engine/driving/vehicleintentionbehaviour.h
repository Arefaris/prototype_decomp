// engine::driving::VehicleIntentionBehaviour (RTTI name, vftable 0x10E8A7C0, 9 slots, base engine::Behaviour): what a
// vehicle's driver wants. It listens to the player-control message (0xE), keeps which player drives, and hands that
// player's input to the derived behaviour (slot 8) on every update. Unit 0x109379C0 - 0x10937C80 (no assert path;
// the file name is a guess); the car and helicopter behaviours derive from it.
#ifndef ENGINE_DRIVING_VEHICLEINTENTIONBEHAVIOUR_H
#define ENGINE_DRIVING_VEHICLEINTENTIONBEHAVIOUR_H

#include "code/content/metatype.h"
#include "code/engine/gameobject/behaviour.h"

namespace engine
{
	// Which player controls an object (8 bytes): the slot of the player's input, -1 for none
	struct PlayerControlInfo
	{
		// 0x10862340
		PlayerControlInfo();

		// 0x108622E0
		void Reset();
		// 0x108622F0: the input of the player (null for no player or no input)
		void* Get() const;
		// 0x10862310: the id of the player's slot (-1 for no player; name guessed)
		void GetPlayerId(unsigned int* id) const;

		int slot;  // +0x0
		int unknown4;  // +0x4
	};

	namespace driving
	{
		// What the controls ask of a car: two axes from -1 to 1 and one from 0 to 1 (names guessed)
		struct CarIntention
		{
			// 0x10937870
			CarIntention();
			// 0x10937890
			void Reset();
			// 0x109378C0 / 0x10937920 / 0x10937980
			void SetSteering(float value);
			void SetThrottle(float value);
			void SetBrake(float value);

			float steering;  // +0x0
			float throttle;  // +0x4
			float brake;  // +0x8
		};

		// What the controls ask of a helicopter: three axes from -1 to 1 (names guessed)
		struct HelicopterIntention
		{
			// 0x1093ACD0
			HelicopterIntention();
			// 0x1093ACF0
			void Reset();
			// 0x1093AD20 / 0x1093AD80 / 0x1093ADE0
			void SetPitch(float value);
			void SetRoll(float value);
			void SetTurn(float value);

			float pitch;  // +0x0
			float roll;  // +0x4
			float turn;  // +0x8
		};

		class VehicleIntentionBehaviour : public Behaviour
		{
		public:
			// 0x10937A00
			explicit VehicleIntentionBehaviour(GameObject* newOwner);

			// 0x109379C0 / 0x10937BD0
			static content::ClassInfo* GetClassInfo();
			static content::MemberList* GetMembers();

			// vftable slot 4 (0x10937A40): hands the player's input on
			virtual void Update(float dt, unsigned short mask);
			// vftable slot 6 (0x10937A70): takes the player-control message's player
			virtual void OnMessage(Message* message);
			// vftable slot 7 (0x10937AF0): the compiler's scalar deleting destructor
			// vftable slot 8: what the vehicle does with the player's input
			virtual void ApplyInput(void* input) = 0;

			// 0x10937A90 / 0x10937AA0: the reflected "playerSlot"
			int GetPlayerSlot() const;
			void SetPlayerSlot(int newSlot);

			PlayerControlInfo control;  // +0xC
		};
	}
}

#endif
