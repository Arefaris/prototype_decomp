#include "code/proto/behaviours/buttonhintbehaviour.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/engine/gameobject/gameobjectmessages.h"
#include "code/engine/gameobject/gameobjectsystem.h"
#include "code/engine/scenariomessage.h"
#include "code/proto/fightitems/motion/motiondata.h"
#include "code/proto/frontend/frontendhud.h"

namespace engine
{
	CharacterIntention* GetCharacterIntention(GameObject* object);
	extern MessageListeners gScenario26;
}

namespace proto
{
	using proto::fightitems::motion::gNoButtonHint;

#define PROTO_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)
#define PROTO_NAME_OFFSET(type, member) \
	content::MemberOffset((core::Name<core::CaseSensitiveKey>*)&((type*)0)->member, (int)&((type*)0)->member)

	// FUNCTION: ENGINE 0x10061C80
	content::ClassInfo* ButtonHintBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "proto::ButtonHintBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x10062C20
	ButtonHintBehaviour::ButtonHintBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner), hints(), hintCapacity(4), showing(gNoButtonHint), pending(gNoButtonHint), unknown30(0), enableCount(0)
	{
		Listen(2, true);
		Listen(0x37, true);
		Listen2(4, true);
	}

	// FUNCTION: ENGINE 0x10062CB0
	ButtonHintBehaviour::~ButtonHintBehaviour()
	{
	}

	// FUNCTION: ENGINE 0x10062670
	void ButtonHintBehaviour::Slot1()
	{
		hints.Allocate(hintCapacity);
	}

	// FUNCTION: ENGINE 0x10062160
	void ButtonHintBehaviour::IsHintShowing(IsButtonHintShowingMessasge* message)
	{
		if (showing != gNoButtonHint)
		{
			message->showing = true;
			message->name = showing;
		}
	}

	// FUNCTION: ENGINE 0x100621A0
	bool ButtonHintBehaviour::ShowNextHint()
	{
		if (enableCount == 0)
		{
			return false;
		}
		if (unknown30 > 0)
		{
			unknown30--;
			return false;
		}
		ButtonHintParams* best = 0;
		for (ButtonHintParams* hint = hints.begin; hint != hints.end; hint++)
		{
			if (best == 0 || hint->priority < best->priority)
			{
				best = hint;
			}
		}
		if (best != 0)
		{
			showing = best->scenarioMessage;
			GetFrontEndHud()->SetButtonHint(best->button, best->pressType, best->text.buffer);
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10062230
	void ButtonHintBehaviour::StopHint()
	{
		if (showing != gNoButtonHint)
		{
			showing = gNoButtonHint;
			unknown30 = 1;
			GetFrontEndHud()->SetButtonHint(-1, -1, "");
		}
	}

	// FUNCTION: ENGINE 0x10062290
	void ButtonHintBehaviour::SendScenarioMessage(const core::Name<core::CaseSensitiveKey>& scenarioMessage)
	{
		if (!scenarioMessage.IsEmpty())
		{
			engine::StringMessage message(scenarioMessage);
			message.handles[0] = engine::GetHandle(owner);
			engine::SendMessage(&message, &engine::gScenario26);
		}
	}

	// FUNCTION: ENGINE 0x10062300
	ButtonHintParams* ButtonHintBehaviour::FindHint(const core::Name<core::CaseSensitiveKey>& scenarioMessage)
	{
		ButtonHintParams* last = hints.end;
		for (ButtonHintParams* hint = hints.begin; hint != last; hint++)
		{
			if (hint->scenarioMessage == scenarioMessage)
			{
				return hint;
			}
		}
		return 0;
	}

	// FUNCTION: ENGINE 0x10062AA0
	void ButtonHintBehaviour::RemoveEntry(ButtonHintParams* hint)
	{
		if (hint != 0)
		{
			if (!(hint->scenarioMessage == pending))
			{
				if (hint->scenarioMessage == showing)
				{
					StopHint();
				}
				hints.end--;
				if (hint < hints.end)
				{
					*hint = *hints.end;
				}
				hints.end->~ButtonHintParams();
			}
		}
	}

	// FUNCTION: ENGINE 0x100628E0
	// NONMATCHING: the engine stores the enable count before it loads the hint list, ours after the comparison (80.8 %)
#ifdef NONMATCHING
	void ButtonHintBehaviour::Reset()
	{
		StopHint();
		pending = gNoButtonHint;
		enableCount = 0;
		ButtonHintParams* hint = hints.begin;
		ButtonHintParams* last = hints.end;
		for (; hint != last; hint++)
		{
			hint->~ButtonHintParams();
		}
		hints.end = hints.begin;
	}
#endif

	// FUNCTION: ENGINE 0x100626D0
	void ButtonHintBehaviour::EnableHints(bool enable)
	{
		if (enable)
		{
			enableCount++;
			if (enableCount == 1)
			{
				showing = gNoButtonHint;
			}
		}
		else
		{
			if (enableCount > 0)
			{
				enableCount--;
			}
			if (enableCount == 0)
			{
				StopHint();
			}
		}
	}

	// FUNCTION: ENGINE 0x10062FB0
	void ButtonHintBehaviour::RemoveHint(const core::Name<core::CaseSensitiveKey>& scenarioMessage)
	{
		RemoveEntry(FindHint(scenarioMessage));
	}

	// FUNCTION: ENGINE 0x10062940
	// NONMATCHING: shrink-wrap: the engine saves ebp in the entry block, ours after the first test (34.7 %)
#ifdef NONMATCHING
	void ButtonHintBehaviour::AddHint(AddButtonHintMessage* message)
	{
		ButtonHintParams* params = &message->params;
		if (hints.Size() < hints.Capacity())
		{
			if (message->params.button == 5)
			{
				message->params.unknown4 = 0x13;
			}
			if (message->params.persistent)
			{
				if (!FindHint(message->params.scenarioMessage) && !message->params.scenarioMessage.IsEmpty())
				{
					hints.PushBack(*params);
					showing = gNoButtonHint;
				}
			}
			else if (enableCount != 0 && pending == gNoButtonHint)
			{
				ButtonHintParams* current = FindHint(showing);
				if (current == 0)
				{
					GetFrontEndHud()->ShowButtonHint(params->button, message->params.pressType, message->params.text.buffer);
				}
				else if (message->params.priority < current->priority)
				{
					GetFrontEndHud()->ShowButtonHint(params->button, message->params.pressType, message->params.text.buffer);
					showing = gNoButtonHint;
				}
			}
		}
	}
#endif

	// FUNCTION: ENGINE 0x10062D00
	void ButtonHintBehaviour::Update(float dt, unsigned short mask)
	{
		if (dt < 0.00001f)
		{
			return;
		}
		if (pending != gNoButtonHint)
		{
			ButtonHintParams* hint = FindHint(pending);
			engine::CharacterIntention* intention = engine::GetCharacterIntention(owner);
			if (intention != 0)
			{
				engine::CharacterIntentionButton* first = intention->GetButtonOther(hint->button);
				engine::CharacterIntentionButton second = *first;
				if (hint->unknown4 != 0x1f)
				{
					second = *intention->GetButtonOther(hint->unknown4);
				}
				if (first->state == 0 || second.state == 0)
				{
					if (hint->unknown68 != gNoButtonHint)
					{
						SendScenarioMessage(hint->unknown68);
					}
					pending = gNoButtonHint;
					RemoveEntry(hint);
				}
				if (first->state == 1)
				{
					first->state = 0;
				}
			}
		}
		else if (enableCount != 0 && hints.Size() != 0)
		{
			if (showing != gNoButtonHint)
			{
				ButtonHintParams* hint = FindHint(showing);
				engine::CharacterIntention* intention = engine::GetCharacterIntention(owner);
				if (intention != 0)
				{
					engine::CharacterIntentionButton* first = intention->GetButtonOther(hint->button);
					engine::CharacterIntentionButton second = *first;
					if (hint->unknown4 != 0x1f)
					{
						second = *intention->GetButtonOther(hint->unknown4);
					}
					if (first->state == 1 || second.state == 1)
					{
						if (!hint->unknown60)
						{
							SendScenarioMessage(hint->scenarioMessage);
							hint->unknown60 = true;
						}
						if (hint->unknown5F)
						{
							RemoveEntry(hint);
							first->state = 2;
						}
						else if (hint->unknown5E)
						{
							if (hint->unknown5D)
							{
								pending = hint->scenarioMessage;
								if (hint->unknown68 == gNoButtonHint)
								{
									StopHint();
								}
								first->state = 0;
							}
							else
							{
								RemoveEntry(hint);
							}
						}
					}
				}
			}
			else
			{
				ShowNextHint();
			}
		}
	}

	// FUNCTION: ENGINE 0x10063020
	void ButtonHintBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 2:
			Reset();
			break;
		case 0x37:
			switch ((unsigned short)message->id)
			{
			case 0:
				AddHint(static_cast<AddButtonHintMessage*>(message));
				break;
			case 1:
				RemoveHint(static_cast<RemoveButtonHintMessage*>(message)->scenarioMessage);
				break;
			case 2:
				EnableHints(static_cast<EnableButtonHintsMessage*>(message)->enable);
				break;
			case 3:
				IsHintShowing(static_cast<IsButtonHintShowingMessasge*>(message));
				break;
			}
			break;
		}
	}

	// FUNCTION: ENGINE 0x100625F0
	content::MemberList* ButtonHintBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, ButtonHintBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		return &sList;
	}

}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x10062120
// FUNCTION: ENGINE 0x10062130

// Kept copies (inline members and template instances of this unit):
// FUNCTION: ENGINE 0x10061D20
// FUNCTION: ENGINE 0x10061DB0
// FUNCTION: ENGINE 0x10062080
// FUNCTION: ENGINE 0x10062350
// FUNCTION: ENGINE 0x10062360
// FUNCTION: ENGINE 0x100625C0
// FUNCTION: ENGINE 0x10062B10
// FUNCTION: ENGINE 0x10062FF0
