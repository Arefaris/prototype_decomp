#include "code/engine/driving/vehiclebehaviours.h"
#include "code/engine/controller/inputsystem.h"

namespace engine
{
	namespace driving
	{
		// 1.0f in the pooled constants (name guess)
		extern const float gOne;
	}
}

namespace choreo
{
	// -1.0f in the pooled constants (name guess)
	extern const float gMinusOne;
}

namespace engine
{
	namespace driving
	{
#define ENGINE_OFFSET(type, member) \
	content::MemberOffset(&((type*)0)->member, (int)&((type*)0)->member)

		// FUNCTION: ENGINE 0x1091CEA0
		CarIntentionBehaviour::CarIntentionBehaviour(GameObject* newOwner) : VehicleIntentionBehaviour(newOwner)
		{
			Listen(2, true);
			Listen(0x13, true);
		}

		// FUNCTION: ENGINE 0x1091DAC0
		HelicopterIntentionBehaviour::HelicopterIntentionBehaviour(GameObject* newOwner) : VehicleIntentionBehaviour(newOwner)
		{
			Listen(2, true);
			Listen(0x13, true);
		}

		// FUNCTION: ENGINE 0x1091CD80
		void CarIntentionBehaviour::OnMessage(Message* message)
		{
			VehicleIntentionBehaviour::OnMessage(message);
			switch (message->type)
			{
			case 2:
				input.Reset();
				break;
			case 0x13:
				if (message->id == 0)
				{
					((VehicleQueryMessage*)message)->intention = &input;
				}
				break;
			}
		}

		// FUNCTION: ENGINE 0x1091CDC0
		void CarIntentionBehaviour::ApplyInput(void* controls)
		{
			controller::PlayerInput* player = (controller::PlayerInput*)controls;
			input.SetThrottle(player->GetButtonValue(2, 1));
			input.SetSteering(player->GetStickValue(0, 1));
			input.SetBrake(player->GetButtonValue(1, 1));
		}

		// FUNCTION: ENGINE 0x1091CFF0
		VehicleQueryCarIntentionMessage::VehicleQueryCarIntentionMessage() : VehicleQueryMessage(0)
		{
			intention = 0;
		}

		VehicleQueryHelicopterIntentionMessage::VehicleQueryHelicopterIntentionMessage() : VehicleQueryMessage(1)
		{
			intention = 0;
		}

		// FUNCTION: ENGINE 0x1091CD30
		content::ClassInfo* CarIntentionBehaviour::GetClassInfo()
		{
			static content::ClassInfo sInfo;
			sInfo.version = 1;
			sInfo.name = "CarIntentionBehaviour";
			sInfo.code = "pn";
			return &sInfo;
		}

		// FUNCTION: ENGINE 0x1091CF50
		content::MemberList* CarIntentionBehaviour::GetMembers()
		{
			static content::MemberList sList;
			sList.baseType = content::GetClassMetaType<VehicleIntentionBehaviour>();
			static content::BaseClassCasterImpl<VehicleIntentionBehaviour, CarIntentionBehaviour> sCaster;
			sList.baseCaster = &sCaster;
			return &sList;
		}

		// FUNCTION: ENGINE 0x1091D020
		content::ClassInfo* CarPhysicsBehaviour::GetClassInfo()
		{
			static content::ClassInfo sInfo;
			sInfo.version = 1;
			sInfo.name = "CarPhysicsBehaviour";
			sInfo.code = "p";
			return &sInfo;
		}

		// FUNCTION: ENGINE 0x1091D7B0
		content::MemberList* CarPhysicsBehaviour::GetMembers()
		{
			static content::MemberList sList;
			sList.baseType = content::GetClassMetaType<VehiclePhysicsBehaviour>();
			static content::BaseClassCasterImpl<VehiclePhysicsBehaviour, CarPhysicsBehaviour> sCaster;
			sList.baseCaster = &sCaster;
			static content::MemberInfo sMembers[] =
			{
				{ content::GetReferenceMetaType<CarPhysicsBehaviour, WheelCollectionData>("p"),
					ENGINE_OFFSET(CarPhysicsBehaviour, wheelsData), "wheelsData" },
				{ content::GetReferenceMetaType<CarPhysicsBehaviour, CarPhysicsAttributes>("p"),
					ENGINE_OFFSET(CarPhysicsBehaviour, carPhysics), "carPhysics" }
			};
			sList.members = sMembers;
			sList.count = 2;
			return &sList;
		}

		// FUNCTION: ENGINE 0x1091D9C0
		void HelicopterIntentionBehaviour::OnMessage(Message* message)
		{
			VehicleIntentionBehaviour::OnMessage(message);
			switch (message->type)
			{
			case 2:
				input.Reset();
				break;
			case 0x13:
				switch ((unsigned short)message->id)
				{
				case 1:
					((VehicleQueryMessage*)message)->intention = &input;
					break;
				}
				break;
			}
		}

		// FUNCTION: ENGINE 0x1091DA00
		void HelicopterIntentionBehaviour::ApplyInput(void* controls)
		{
			controller::PlayerInput* player = (controller::PlayerInput*)controls;
			input.SetRoll(player->GetStickValue(1, 1));
			input.SetPitch(player->GetStickValue(0, 1));
			float turn = 0.0f;
			if (player->GetControlState(2, 1) == 2)
			{
				turn = gOne;
			}
			else if (player->GetControlState(3, 1) == 2)
			{
				turn = choreo::gMinusOne;
			}
			input.SetTurn(turn);
		}

		// FUNCTION: ENGINE 0x1091D980
		content::ClassInfo* HelicopterIntentionBehaviour::GetClassInfo()
		{
			static content::ClassInfo sInfo;
			sInfo.version = 1;
			sInfo.name = "HelicopterIntentionBehaviour";
			sInfo.code = "pn";
			return &sInfo;
		}

		// FUNCTION: ENGINE 0x1091DB70
		content::MemberList* HelicopterIntentionBehaviour::GetMembers()
		{
			static content::MemberList sList;
			sList.baseType = content::GetClassMetaType<VehicleIntentionBehaviour>();
			static content::BaseClassCasterImpl<VehicleIntentionBehaviour, HelicopterIntentionBehaviour> sCaster;
			sList.baseCaster = &sCaster;
			return &sList;
		}

		// FUNCTION: ENGINE 0x1091DC00
		content::ClassInfo* HelicopterPhysicsBehaviour::GetClassInfo()
		{
			static content::ClassInfo sInfo;
			sInfo.version = 1;
			sInfo.name = "HelicopterPhysicsBehaviour";
			sInfo.code = "p";
			return &sInfo;
		}

		// FUNCTION: ENGINE 0x1091DEA0
		content::MemberList* HelicopterPhysicsBehaviour::GetMembers()
		{
			static content::MemberList sList;
			sList.baseType = content::GetClassMetaType<VehiclePhysicsBehaviour>();
			static content::BaseClassCasterImpl<VehiclePhysicsBehaviour, HelicopterPhysicsBehaviour> sCaster;
			sList.baseCaster = &sCaster;
			static content::MemberInfo sMembers[] =
			{
				{ content::GetReferenceMetaType<HelicopterPhysicsBehaviour, HelicopterPhysicsAttributes>("p"),
					ENGINE_OFFSET(HelicopterPhysicsBehaviour, helicopterPhysics), "helicopterPhysics" }
			};
			sList.members = sMembers;
			sList.count = 1;
			return &sList;
		}

		// FUNCTION: ENGINE 0x1091D0E0
		void Unknown1091D0E0()
		{
		}

		// FUNCTION: ENGINE 0x1091D150
		void Unknown1091D150()
		{
		}
	}

	// FUNCTION: ENGINE 0x1091D680
	void Unknown1091D680()
	{
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
// FUNCTION: ENGINE 0x1091CEF0
// FUNCTION: ENGINE 0x1091CF00
// FUNCTION: ENGINE 0x1091CE50
// FUNCTION: ENGINE 0x1091D090
// FUNCTION: ENGINE 0x1091D0F0
// FUNCTION: ENGINE 0x1091D100
// FUNCTION: ENGINE 0x1091D1A0
// FUNCTION: ENGINE 0x1091D1B0
// FUNCTION: ENGINE 0x1091D6A0
// FUNCTION: ENGINE 0x1091D6C0
// FUNCTION: ENGINE 0x1091D6D0
// FUNCTION: ENGINE 0x1091D710
// FUNCTION: ENGINE 0x1091D760
// FUNCTION: ENGINE 0x1091DB10
// FUNCTION: ENGINE 0x1091DB20
// FUNCTION: ENGINE 0x1091DC80
// FUNCTION: ENGINE 0x1091DCD0
// FUNCTION: ENGINE 0x1091DCE0
// FUNCTION: ENGINE 0x1091DE00
// FUNCTION: ENGINE 0x1091DE10
// FUNCTION: ENGINE 0x1091DE50
// FUNCTION: ENGINE 0x1091D690
// FUNCTION: ENGINE 0x1091CFE0
// FUNCTION: ENGINE 0x1091D010
// FUNCTION: ENGINE 0x1091D160
// FUNCTION: ENGINE 0x1091D180
// FUNCTION: ENGINE 0x1091DBF0
// FUNCTION: ENGINE 0x1091DCB0
