#include "code/proto/behaviours/squadblackboardbehaviour.h"

namespace proto
{
	// The messages of type 0x27 the blackboard answers (names unknown)
	struct UnknownBlackboardQueryMessage : public engine::IntrusiveMessage
	{
		float first;  // +0xC
		float second;  // +0x10
		unsigned char third[0x20 - 0x14];  // +0x14
		unsigned char fourth[0x2c - 0x20];  // +0x20
		unsigned char fifth[0x38 - 0x2c];  // +0x2C
		bool result;  // +0x38
	};
	struct UnknownBlackboardHandleMessage : public engine::IntrusiveMessage
	{
		engine::GameObjectHandle object;  // +0xC
	};

	// FUNCTION: ENGINE 0x103F83B0
	content::ClassInfo* SquadBlackboardBehaviour::GetClassInfo()
	{
		static content::ClassInfo sInfo;
		sInfo.version = 1;
		sInfo.name = "SquadBlackboardBehaviour";
		sInfo.code = "pn";
		return &sInfo;
	}

	// FUNCTION: ENGINE 0x103F86E0
	SquadBlackboardBehaviour::SquadBlackboardBehaviour(engine::GameObject* newOwner) : engine::Behaviour(newOwner),
		unknown13C(math::kZeroVector), unknown14C(0.0f), unknown150(0)
	{
		Listen(0x27, true);
		Listen(2, true);
	}

	// FUNCTION: ENGINE 0x103F8790
	SquadBlackboardBehaviour::~SquadBlackboardBehaviour()
	{
	}

	// FUNCTION: ENGINE 0x103F85D0
	void SquadBlackboardBehaviour::Reset()
	{
		points.Clear();
		unknown148.index = 0xFFFF;
		unknown148.serial = 0;
	}

	// FUNCTION: ENGINE 0x103F87B0
	void SquadBlackboardBehaviour::Slot1()
	{
		Reset();
	}

	// FUNCTION: ENGINE 0x103F83F0
	void SquadBlackboardBehaviour::Update(float dt, unsigned short mask)
	{
	}

	// FUNCTION: ENGINE 0x103F8550
	content::MemberList* SquadBlackboardBehaviour::GetMembers()
	{
		static content::MemberList sList;
		sList.baseType = content::GetClassMetaType<engine::Behaviour>();
		static content::BaseClassCasterImpl<engine::Behaviour, SquadBlackboardBehaviour> sCaster;
		sList.baseCaster = &sCaster;
		return &sList;
	}

	// FUNCTION: ENGINE 0x103F8410
	int Unknown103F8410()
	{
		return 25;
	}

	// FUNCTION: ENGINE 0x103F8950
	void SquadBlackboardBehaviour::OnMessage(engine::Message* message)
	{
		switch (message->type)
		{
		case 2:
			Reset();
			break;
		case 0x27:
			switch ((unsigned short)message->id)
			{
			case 0xe:
			{
				UnknownBlackboardQueryMessage* query = (UnknownBlackboardQueryMessage*)message;
				query->result = Unknown103F87C0(query->third, query->fourth, query->first, query->second, query->fifth);
				break;
			}
			case 0xf:
				((UnknownBlackboardHandleMessage*)message)->object = unknown148;
				break;
			case 0x10:
				unknown148 = ((UnknownBlackboardHandleMessage*)message)->object;
				break;
			}
			break;
		}
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103F8400
// FUNCTION: ENGINE 0x103F8460
// FUNCTION: ENGINE 0x103F8470
// FUNCTION: ENGINE 0x103F8540
// FUNCTION: ENGINE 0x103F8920

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x103F86D0
