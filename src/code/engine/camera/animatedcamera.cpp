// engine::camera::AnimatedCamera (no assert path, the file name is a guess). Of the unit only what is listed here is
// reconstructed.
#include "code/engine/camera/animatedcamera.h"
#include "code/core/refptr.h"
#include "code/math/matrix.h"
#include "code/pure3d/camera.h"
#include "code/pure3d/cameraanimationcontroller.h"

namespace engine
{
	namespace camera
	{
		// FUNCTION: ENGINE 0x108D53A0
		AnimatedCamera::AnimatedCamera() : controller(0), view(0), unknown94(0.0f), unknown9D(false), unknown9E(false),
			unknown9F(true)
		{
			core::RefAssign(controller, new pure3d::CameraAnimationController());
			core::RefAssign(view, new pure3d::Camera());
			view->SetAspect(16.0f / 9.0f, 0);
			view->SetMatrix(math::Matrix::IDENTITY);
			controller->SetCamera(view);
			transform.Identity();
			unknown9C = false;
		}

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
			handle.index = 0xFFFF;
			handle.serial = 0;
			unknown9C = true;
		}
	}
}
