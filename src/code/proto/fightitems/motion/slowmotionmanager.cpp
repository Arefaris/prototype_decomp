#include "code/proto/fightitems/motion/motion_slowmotion.h"

// The slot table of the slow motion requests (unit 0x102A68E0 - 0x102A6A0A; no assert path names it, the file
// name is a guess)
namespace proto
{
	namespace fightitems
	{
		namespace motion
		{
			// FUNCTION: ENGINE 0x102A68E0
			int SlowMotionManager::Request(const SlowMotionRequest* request)
			{
				SlowMotionSlot* slot = slots;
				int result = -1;
				for (int i = 0; i < 64; i++, slot++)
				{
					if (!slot->active)
					{
						slot->unknown8 = 1.0f;
						slot->active = true;
						slot->unknown4 = 0.0f;
						slot->request = *request;
						result = i;
						break;
					}
				}
				return result;
			}

			// FUNCTION: ENGINE 0x102A69B0
			void SlowMotionManager::End(int slot, bool abort)
			{
				if (slot < 64)
				{
					if (abort)
					{
						slots[slot].request.holdTime = 0.0f;
					}
					else
					{
						slots[slot].active = false;
					}
				}
			}

			// FUNCTION: ENGINE 0x102A69E0
			bool SlowMotionManager::Advance(int slot, float time)
			{
				bool result = false;
				if ((unsigned int)slot <= 63 && slots[slot].active)
				{
					slots[slot].request.holdTime += time;
					result = true;
				}
				return result;
			}
		}
	}
}
