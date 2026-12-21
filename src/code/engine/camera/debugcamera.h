// engine::camera::DebugCamera (RTTI name; base engine::camera::Camera): the free camera the Cinematographer switches
// to as its default camera. Only what the Cinematographer uses is declared; its unit (0x10896450 - 0x10897800) is
// another one. Member and method names are guesses.
#ifndef ENGINE_CAMERA_DEBUGCAMERA_H
#define ENGINE_CAMERA_DEBUGCAMERA_H

#include "code/engine/camera/camera.h"

namespace engine
{
	namespace camera
	{
		class DebugCamera : public Camera
		{
		public:
			// vftable slot 5: the kind of camera (1 here)
			virtual int GetType();
			virtual void SetEnabled(bool value);
			// 0x10896860 (not reconstructed): takes or gives back the input of the camera (name guessed)
			void Unknown10896860(int enabled);

			// 0x10897780: reads the input of the camera's player
			void ReadInput();
			// 0x1084DE30: the value at 0x94 (3: the camera follows no object)
			int GetUnknown94() const;

			unsigned char unknown48[0x94 - 0x48];
			int unknown94;
		};
	}
}

#endif
