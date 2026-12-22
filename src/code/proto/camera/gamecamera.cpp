// proto::GameCamera (RTTI name; base engine::camera::Camera): the base of the game's cameras. Its own vftable slots are
// small (0x10351120 - 0x10351790; no assert path, the file name is a guess).
#include "code/proto/camera/chasecamera.h"
#include "code/proto/camera/framercam.h"
#include "code/proto/camera/vehiclecamera.h"
#include "code/pure3d/camera.h"

namespace proto
{
	// FUNCTION: ENGINE 0x10351220
	void GameCamera::Unknown10351220(float value)
	{
		if (value != unknown4C)
		{
			unknown4C = value;
			float vertical;
			float horizontal;
			pure3d::ConvertFov(value, 16.0f / 9.0f, camera->unknown1C, &vertical, &horizontal);
			camera->SetFovHorizontal(horizontal);
		}
	}

	// FUNCTION: ENGINE 0x103512A0
	void GameCamera::OnKindEvent(float param)
	{
		Camera::OnKindEvent(param);
		float value = unknown4C;
		unknown4C = 0.0f;
		Unknown10351220(value);
	}

	// FUNCTION: ENGINE 0x10351130
	void GameCamera::Slot15(engine::GameObjectHandle object, int hint)
	{
	}

	// FUNCTION: ENGINE 0x10351140
	int GameCamera::GetType()
	{
		return 7;
	}

	// FUNCTION: ENGINE 0x10351150
	void GameCamera::Slot11()
	{
		unknown48 = true;
	}

	// FUNCTION: ENGINE 0x10351160
	void GameCamera::Slot12()
	{
		unknown48 = false;
	}

	// FUNCTION: ENGINE 0x10324C30
	void GameCamera::Slot13(int first, int second)
	{
	}

	// FUNCTION: ENGINE 0x10351190
	bool GameCamera::Slot14(int value)
	{
		return false;
	}

	// FUNCTION: ENGINE 0x10351170
	void GameCamera::Unknown10351170(int a0)
	{
	}

	// FUNCTION: ENGINE 0x10351180
	void GameCamera::Unknown10351180(int a0)
	{
	}

	// FUNCTION: ENGINE 0x103537E0
	void GameCamera::Update(float delta, float time, int flags)
	{
	}

	// FUNCTION: ENGINE 0x1034ED20
	bool FramerCam::Slot4()
	{
		return unknown7C;
	}

	// FUNCTION: ENGINE 0x103512E0
	void Unknown103512E0()
	{
	}

	// FUNCTION: ENGINE 0x10338FB0
	bool ChaseCamera::Slot4()
	{
		return unknownD1;
	}
}
