// proto::AirGunnerCamera (RTTI name): vftable slots (no assert path, the file name is a guess).
#include "code/proto/camera/aircamera.h"

namespace proto
{
	// FUNCTION: ENGINE 0x10327740
	bool AirGunnerCamera::Slot4()
	{
		return unknownC8;
	}

	// FUNCTION: ENGINE 0x1032A270
	void AirGunnerCamera::OnEvent(int param)
	{
		engine::GameObjectHandle object = *(const engine::GameObjectHandle*)&param;
		if (object.Get() != 0)
		{
			Camera::OnEvent(param);
			Unknown1032A150();
		}
	}

	// FUNCTION: ENGINE 0x1032A2C0
	bool AirGunnerCamera::Slot14(int value)
	{
		engine::GameObjectHandle avatar = *(const engine::GameObjectHandle*)&unknown20;
		if (*(const engine::GameObjectHandle*)&value == avatar && avatar.Get() != 0)
		{
			Unknown1032A150();
			return true;
		}
		return false;
	}
}
