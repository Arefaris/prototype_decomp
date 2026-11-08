// proto::ButtonHintBehaviour (RTTI and reflection names; base engine::Behaviour): shows the button hints of its object
// through the interface (a flash image). It reflects no members. Unit 0x10061AA0 - 0x10063270 (no assert path; the file
// name is a guess). Only the reflection is reconstructed.
#ifndef PROTO_BUTTONHINTBEHAVIOUR_H
#define PROTO_BUTTONHINTBEHAVIOUR_H

#include "code/container/arraydynamicnew.h"
#include "code/content/metatype.h"
#include "code/core/name.h"
#include "code/engine/gameobject/behaviour.h"
#include "code/engine/message.h"
#include "code/math/vector.h"
#include "code/proto/fightitems/motion/motionactionmessages.h"
#include "code/proto/fightitems/motion/motionmessages.h"

namespace proto
{
	class ButtonHintBehaviour : public engine::Behaviour
	{
	public:
		// 0x10062C20 (deleting destructor 0x10062FF0)
		explicit ButtonHintBehaviour(engine::GameObject* newOwner);
		virtual ~ButtonHintBehaviour();
		static content::ClassInfo* GetClassInfo();
		static content::MemberList* GetMembers();

		// vftable slots 1 (0x10062670: room for the first hints), 4 (0x10062D00) and 6 (0x10063020)
		virtual void Slot1();
		virtual void Update(float dt, unsigned short mask);
		virtual void OnMessage(engine::Message* message);

		// The handlers of the messages (names guessed): 0x100628E0 forgets the hints, 0x10062940 adds one, 0x10062FB0
		// removes the hint of a scenario message, 0x100626D0 turns the hints on or off, 0x10062160 answers whether a hint
		// is showing
		void Reset();
		void AddHint(AddButtonHintMessage* message);
		void RemoveHint(const core::Name<core::CaseSensitiveKey>& scenarioMessage);
		void EnableHints(bool enable);
		void IsHintShowing(IsButtonHintShowingMessasge* message);

		// Names guessed: 0x10062230 takes the hint that is showing off the screen, 0x100621A0 shows the hint of the
		// highest priority (answers whether it did), 0x10062290 tells the scenario a hint was answered, 0x10062300
		// finds the hint of a scenario message, 0x10062AA0 takes a hint out of the list
		void StopHint();
		bool ShowNextHint();
		void SendScenarioMessage(const core::Name<core::CaseSensitiveKey>& scenarioMessage);
		ButtonHintParams* FindHint(const core::Name<core::CaseSensitiveKey>& scenarioMessage);
		void RemoveEntry(ButtonHintParams* hint);

		container::ArrayDynamicNew<ButtonHintParams> hints;  // +0xC
		int unknown18;
		int hintCapacity;  // +0x1C
		core::Name<core::CaseSensitiveKey> showing;  // +0x20: the scenario message of the hint on the screen
		core::Name<core::CaseSensitiveKey> pending;  // +0x28: the hint that waits for its button
		int unknown30;
		int enableCount;  // +0x34
	};

}

#endif
