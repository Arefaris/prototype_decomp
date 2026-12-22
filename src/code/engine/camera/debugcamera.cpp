// engine::camera::DebugCamera, the free camera of the Cinematographer (no assert path, the file name is a guess).
#include "code/engine/camera/debugcamera.h"

namespace engine
{
	namespace camera
	{
		// FUNCTION: ENGINE 0x10896460
		void DebugCamera::Reset()
		{
			unknown94 = 0;
			unknown98 = 0;
			transform.Identity();
			unknownA8[0] = 0.0f;
			unknownA8[1] = 0.0f;
			unknownA8[2] = 0.0f;
			unknownB4 = -1.0e12f;
			unknownB8 = 0.0f;
			unknownBC = 1.0f;
			unknownC9 = false;
			unknownCD = false;
			Camera::Reset();
		}

		// FUNCTION: ENGINE 0x10896900
		void DebugCamera::SetEnabled(bool value)
		{
			if (enabled != value)
			{
				Unknown10896860(value != 0);
			}
			Camera::SetEnabled(value);
		}
	}
}
