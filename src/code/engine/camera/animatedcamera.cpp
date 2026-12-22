// engine::camera::AnimatedCamera (no assert path, the file name is a guess). Of the unit only what is listed here is
// reconstructed.
#include "code/engine/camera/animatedcamera.h"
#include "code/pure3d/cameraanimationcontroller.h"

namespace engine
{
	namespace camera
	{
		// FUNCTION: ENGINE 0x108D5340
		void AnimatedCamera::Reset()
		{
			controller->Stop();
			view->SetMatrix(math::Matrix::IDENTITY);
			unknown98 = -1.0f;
			unknown94 = 0.0f;
			unknown9D = false;
			unknown9E = false;
			Camera::Reset();
		}

		// FUNCTION: ENGINE 0x108D5310
		void AnimatedCamera::SetTransform(const math::Matrix& matrix)
		{
			transform = matrix;
			handleIndex = 0xFFFF;
			handleTag = 0;
			unknown9C = true;
		}
	}
}
