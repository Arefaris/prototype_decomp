// engine::camera::DebugCamera, the free camera of the Cinematographer (no assert path, the file name is a guess).
#include "code/engine/camera/debugcamera.h"

namespace engine
{
	namespace camera
	{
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
