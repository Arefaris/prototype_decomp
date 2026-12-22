#include "code/proto/reflectedstubs.h"
#include "code/engine/gameobject/gameobject.h"

// The base of the movement behaviours (RTTI proto::MovementBehaviour), declared in proto/reflectedstubs.h until its
// layout is recovered. No assert path; the file name is a guess.
namespace proto
{
	// FUNCTION: ENGINE 0x103D80E0
	void MovementBehaviour::Slot14()
	{
	}

	// FUNCTION: ENGINE 0x103EC5C0
	void MovementBehaviour::Slot12(int value)
	{
	}

	// FUNCTION: ENGINE 0x103EC700
	void MovementBehaviour::Slot1()
	{
		Listen2(4, true);
		Unknown103EC5D0();
		started = true;
	}

	// FUNCTION: ENGINE 0x103ED260
	void MovementBehaviour::Slot9(float dt)
	{
	}

	// FUNCTION: ENGINE 0x103EDE60
	void MovementBehaviour::Update(float dt, unsigned short mask)
	{
		if (dt != 0.0f && !stopped && !suspended)
		{
			if (following)
			{
				engine::GameObjectHandle target = followTarget;
				if (!target.Exists())
				{
					Unknown103ED370();
				}
			}
			if (moveState == 3 && !unknownFC)
			{
				moveState = 1;
			}
			switch (moveState)
			{
			case 1:
			case 4:
			case 5:
			case 6:
				Slot9(dt);
				break;
			case 2:
			case 3:
				Slot8(dt);
				break;
			}
			unknown106 = false;
		}
	}
}
