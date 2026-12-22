// engine::camera::AnimatedCamera (RTTI name; base engine::camera::Camera): the camera that plays animations. Only
// what the Cinematographer calls is declared; its unit is reconstructed elsewhere. Member names are guesses.
#ifndef ENGINE_CAMERA_ANIMATEDCAMERA_H
#define ENGINE_CAMERA_ANIMATEDCAMERA_H

#include "code/engine/gameobject/gameobjecthandle.h"
#include "code/engine/camera/camera.h"
#include "code/math/matrix.h"

namespace pure3d
{
	class Animation;
	class Camera;
	class CameraAnimationController;
}

namespace engine
{
	namespace camera
	{
		class AnimatedCamera : public Camera
		{
		public:
			// 0x108D53A0 (0xA0 bytes)
			AnimatedCamera();

			// 0x108D5230: starts the animation at a frame within a range with a cycle mode and answers the controller that plays
			// it (names and the meaning of the floats guessed)
			pure3d::CameraAnimationController* Play(pure3d::Animation* animation, float frame, float first, float last, int mode);
			// 0x108D5310: puts the camera where the matrix says (name guessed)
			void SetTransform(const math::Matrix& matrix);

			// vftable slot 3 (0x108D5580, not reconstructed)
			virtual void Update(float delta, float time, int flags);
			// vftable slot 4: the flag at 0x9D
			virtual bool Slot4();
			// vftable slot 5: the kind of camera (3 here)
			virtual int GetType();
			// Camera::Reset: stops the animation as well
			virtual void Reset();

			pure3d::CameraAnimationController* controller;  // +0x48
			pure3d::Camera* view;  // +0x4C
			math::Matrix transform;  // +0x50
			// The animation's handle (an object handle: index and tag; name guessed)
			HandleBase handle;  // +0x90
			float unknown94;
			float unknown98;
			bool unknown9C;
			bool unknown9D;
			bool unknown9E;
			// Read and cleared by the camera clipping plane action (name guessed)
			bool unknown9F;
		};
	}
}

#endif
