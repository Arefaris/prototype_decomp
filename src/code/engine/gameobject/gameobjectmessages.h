// The messages the game object script functions send (RTTI names; the member names are guesses). Message type 0x14
// is the health family, 0x10 the character queries, 0xb the playback ones.
#ifndef ENGINE_GAMEOBJECT_GAMEOBJECTMESSAGES_H
#define ENGINE_GAMEOBJECT_GAMEOBJECTMESSAGES_H

#include "code/core/name.h"
#include "code/engine/message.h"
#include "code/engine/gameobject/setproplogicstatemessage.h"
#include "code/engine/fight/branch.h"
#include "code/math/vector.h"

namespace engine
{
	// Sets the health of the object
	struct SetHealthMessage : public IntrusiveMessage
	{
		explicit SetHealthMessage(float newHealth) : IntrusiveMessage(0x14, 0)
		{
			health = newHealth;
		}

		float health;
	};

	// Asks for the health (answered in the message): the current one and the maximum
	struct GetHealthMessage : public NonintrusiveMessage
	{
		GetHealthMessage() : NonintrusiveMessage(0x14, 1)
		{
			health = 0.0f;
			maxHealth = 0.0f;
		}
		// The caller's own start value for the answer
		explicit GetHealthMessage(float newHealth) : NonintrusiveMessage(0x14, 1)
		{
			health = newHealth;
			maxHealth = 0.0f;
		}

		float health;
		float maxHealth;
	};

	struct SetMaxHealthMessage : public IntrusiveMessage
	{
		explicit SetMaxHealthMessage(float newMaxHealth) : IntrusiveMessage(0x14, 2)
		{
			maxHealth = newMaxHealth;
		}

		float maxHealth;
	};

	struct SetMinHealthMessage : public IntrusiveMessage
	{
		explicit SetMinHealthMessage(float newMinHealth) : IntrusiveMessage(0x14, 3)
		{
			minHealth = newMinHealth;
		}

		float minHealth;
	};

	struct SetDamageScaleMessage : public IntrusiveMessage
	{
		explicit SetDamageScaleMessage(float newScale) : IntrusiveMessage(0x14, 5)
		{
			scale = newScale;
		}

		float scale;
	};

	// Asks for the damage scale (starts at one)
	struct GetDamageScaleMessage : public NonintrusiveMessage
	{
		GetDamageScaleMessage() : NonintrusiveMessage(0x14, 6)
		{
			scale = 1.0f;
		}

		float scale;
	};

	struct SetUndamageableMessage : public IntrusiveMessage
	{
		explicit SetUndamageableMessage(bool newUndamageable) : IntrusiveMessage(0x14, 7)
		{
			undamageable = newUndamageable;
		}

		bool undamageable;
	};

	// The reset message (type 2)
	struct ResetMessage : public IntrusiveMessage
	{
		ResetMessage() : IntrusiveMessage(2, 0)
		{
		}
	};

	struct SetBroadcastStateChangesMessage : public IntrusiveMessage
	{
		explicit SetBroadcastStateChangesMessage(bool newBroadcast) : IntrusiveMessage(0xb, 7)
		{
			broadcast = newBroadcast;
		}

		bool broadcast;
	};

	// The physics messages (type 3)
	struct PhysicsSetEnabledMessage : public IntrusiveMessage
	{
		explicit PhysicsSetEnabledMessage(bool newEnabled) : IntrusiveMessage(3, 0x11)
		{
			enabled = newEnabled;
		}

		bool enabled;
	};

	struct PhysicsWakeUpMessage : public IntrusiveMessage
	{
		PhysicsWakeUpMessage() : IntrusiveMessage(3, 0x14)
		{
			unknownC = false;
		}

		bool unknownC;
	};

	struct PhysicsSetLinearVelocityMessage : public IntrusiveMessage
	{
		PhysicsSetLinearVelocityMessage(const math::Vector& newVelocity, int newMode) :
			IntrusiveMessage(3, 5),
			mode(newMode),
			velocity(newVelocity)
		{
		}

		int mode;
		math::Vector velocity;
	};

	struct PhysicsSetAngularVelocityMessage : public IntrusiveMessage
	{
		PhysicsSetAngularVelocityMessage(const math::Vector& newVelocity, int newMode) :
			IntrusiveMessage(3, 7),
			mode(newMode),
			velocity(newVelocity)
		{
		}

		int mode;
		math::Vector velocity;
	};

	// engine::CharacterQueryMessage (RTTI): the questions a character's behaviours answer (message type 0x10)
	struct CharacterQueryMessage : public IntrusiveMessage
	{
		explicit CharacterQueryMessage(short newId) : IntrusiveMessage(0x10, newId)
		{
		}
	};

	struct CharacterIntentionLockMessage : public CharacterQueryMessage
	{
		explicit CharacterIntentionLockMessage(bool newLocked) : CharacterQueryMessage(3)
		{
			locked = newLocked;
		}

		bool locked;
	};

	struct CharacterIntentionClearMessage : public CharacterQueryMessage
	{
		CharacterIntentionClearMessage() : CharacterQueryMessage(4)
		{
		}
	};

	// One button of a character's intention (name and members are guesses): its state (0 - 3), the value and for how
	// long it has been in that state
	struct CharacterIntentionButton
	{
		// 0x107E2580 (another unit; name guess): presses the button (state 1) or releases it (state 3) with a value
		void Press(float newValue);
		// 0x107E2490 (name guess): back to not pressed
		void Reset();

		int state;
		float value;
		float time;
	};

	// One axis of a character's intention
	struct CharacterIntentionAxis
	{
		// 0x107E25D0 (another unit; name guess): sets the value; the second member counts the time it stays within
		// 0.05 of the old one (else it restarts with the given time)
		void Set(float elapsed, float newValue);
		// 0x107E25C0 (name guess)
		void Reset();

		float x;
		float y;
	};

	// An entry of the third table of the intention (four floats; what they are is unknown)
	struct CharacterIntentionUnknown28
	{
		// 0x107E2620 (name guess)
		void Reset();

		float values[4];
	};

	// What a character's intention query answers with (the layout beyond the two tables is unknown)
	class CharacterIntention
	{
	public:
		// 0x107E3090 / 0x107E30B0 (another unit): the entries of the button and of the axis table
		CharacterIntentionButton* GetButton(int index);
		CharacterIntentionAxis* GetAxis(int index);
		// 0x107E30A0: the engine's second out-of-line copy of GetButton, the one the ai fight items call
		CharacterIntentionButton* GetButtonOther(int index);
		// 0x107E30C0: another copy of GetAxis (a unit that holds its own)
		CharacterIntentionAxis* GetAxisCopy(int index);
		// 0x107E31F0 (another unit; name guess): puts every button, axis and the state name back to their start
		void Reset();
		// 0x107E2920 / 0x107E30F0 (another unit): the name of the state the character is in (at +8) and its setter
		core::Name<core::CaseSensitiveKey>* GetStateName();
		void SetStateName(const core::Name<core::CaseSensitiveKey>& newName);

		unsigned char unknown0[8];
		core::Name<core::CaseSensitiveKey> stateName;  // +8
		CharacterIntentionButton* buttons;  // +0x10
		CharacterIntentionButton* buttonsEnd;  // +0x14
		unsigned char unknown18[4];
		CharacterIntentionAxis* axes;  // +0x1C
		CharacterIntentionAxis* axesEnd;  // +0x20
		unsigned char unknown24[4];
		CharacterIntentionUnknown28* unknown28;  // +0x28
		CharacterIntentionUnknown28* unknown2C;  // +0x2C
		unsigned char unknown30[4];
		CharacterIntentionButton unknown34;  // +0x34
	};

	// Asks for the character's intention (answered through a pointer in the message)
	struct CharacterQueryIntentionMessage : public CharacterQueryMessage
	{
		CharacterQueryIntentionMessage() : CharacterQueryMessage(0)
		{
			intention = 0;
		}

		CharacterIntention* intention;
	};

	// Plays a branch of the fight tree (type 0xb); the members are guesses
	struct PlayBranchMessage : public IntrusiveMessage
	{
		// 0x100A6B20: also sets the word after the branch (name guess)
		PlayBranchMessage(fight::Branch* newBranch, int newUnknown10, int newMode, bool newFlag);

		PlayBranchMessage(fight::Branch* newBranch, int newMode, bool newFlag) : IntrusiveMessage(0xb, 2)
		{
			branch = newBranch;
			unknown10 = 0;
			mode = newMode;
			unknown18 = true;
			unknown1C = 0;
			flag = newFlag;
		}

		fight::Branch* branch;
		int unknown10;
		int mode;
		bool unknown18;
		int unknown1C;
		bool flag;
	};

	// Asks whether a branch is being played (answered in the message)
	struct IsPlayingBranchMessage : public NonintrusiveMessage
	{
		IsPlayingBranchMessage(fight::Branch* newBranch, bool newExact) :
			NonintrusiveMessage(0xb, 8),
			branch(newBranch)
		{
			exact = newExact;
			playing = false;
		}

		fight::Branch* branch;
		bool exact;
		bool playing;
	};

	// A supporting limb of a character (0x11 / 3 asks for the active one); the layout is a guess
	struct SupportingLimbInfo
	{
		int unknown0;
		int unknown4;
		core::Name<core::CaseSensitiveKey> name;
	};

	// Asks which supporting limb is active (answered through a pointer in the message)
	struct SupportingLimbGetActiveMessage : public IntrusiveMessage
	{
		SupportingLimbGetActiveMessage() : IntrusiveMessage(0x11, 3)
		{
			limb = 0;
		}

		SupportingLimbInfo** limb;
	};

	// Asks whether the character stands on a supporting surface (answered through a pointer in the message)
	struct CharacterQueryCollisionStateMessage : public CharacterQueryMessage
	{
		CharacterQueryCollisionStateMessage() : CharacterQueryMessage(2)
		{
			state = 0;
		}

		bool* state;
	};

	// Asks for the name of the playback state of a fight branch (type 0xb): two names go in, the third comes out
	struct GetPlaybackStateMessage : public NonintrusiveMessage
	{
		GetPlaybackStateMessage(const core::Name<core::CaseSensitiveKey>& newFirst,
			const core::Name<core::CaseSensitiveKey>& newSecond) :
			NonintrusiveMessage(0xb, 4),
			first(newFirst),
			second(newSecond)
		{
		}

		int unknownC;
		core::Name<core::CaseSensitiveKey> first;
		core::Name<core::CaseSensitiveKey> second;
		core::Name<core::CaseSensitiveKey> state;
	};

	// Asks the fight tree to print its diagnostics (type 0xb)
	struct FightPrintDiagnosticsMessage : public IntrusiveMessage
	{
		FightPrintDiagnosticsMessage() : IntrusiveMessage(0xb, 0xe)
		{
			enabled = true;
		}

		bool enabled;
	};

}

#endif
