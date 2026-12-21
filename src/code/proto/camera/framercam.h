// proto::FramerCam (RTTI name; 4 vftable slots in the camera range): the framer, which frames the fight around the player.
// Only what the other units call is declared; the names are guesses.
#ifndef PROTO_CAMERA_FRAMERCAM_H
#define PROTO_CAMERA_FRAMERCAM_H

#include "code/engine/camera/camera.h"

namespace proto
{
	// proto::FramerCam (RTTI name): the camera of the framer
	class FramerCam : public engine::camera::Camera
	{
	public:
		// vftable slot 4: the flag at 0x7C (name guessed)
		virtual bool Slot4();

		// 0x10347A90 / 0x10347AA0: counts the blocks that keep the framer from moving the camera
		void AddBlock();
		void RemoveBlock();

		unsigned char unknown48[0x74 - 0x48];
		int blockCount;  // +0x74
		unsigned char unknown78[4];
		bool unknown7C;
	};
}

#endif
