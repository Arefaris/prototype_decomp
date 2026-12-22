// proto::VehicleCamera (unit unknown, directory guessed from the class name; see code/proto/camera/vehiclecamera.h).
#include "code/proto/camera/vehiclecamera.h"

namespace proto
{
	// FUNCTION: ENGINE 0x10354B60
	bool VehicleCamera::GetUnknownCC()
	{
		return unknownCC;
	}

	// FUNCTION: ENGINE 0x103584B0
	void VehicleCamera::OnEvent(int param)
	{
		engine::GameObjectHandle object = *(const engine::GameObjectHandle*)&param;
		if (object.Get() != 0)
		{
			Camera::OnEvent(param);
			Unknown10358350();
		}
	}

	// FUNCTION: ENGINE 0x10358500
	bool VehicleCamera::Slot14(int value)
	{
		engine::GameObjectHandle target = Unknown10356240();
		if (target.Get() != 0 && *(const engine::GameObjectHandle*)&value == target)
		{
			Unknown10358350();
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10356330
	void VehicleCamera::Slot15(engine::GameObjectHandle object, int hint)
	{
		engine::GameObjectHandle avatar = *(const engine::GameObjectHandle*)&unknown20;
		if (avatar.Get() != 0 && object == avatar)
		{
			hints |= 1 << hint;
			if (unknownD4 != 2 && (hint == 0 || hint == 6) && unknownD4 != 1)
			{
				Unknown10354D70(1);
			}
		}
	}

	// FUNCTION: ENGINE 0x10354D70
	void VehicleCamera::Unknown10354D70(int value)
	{
		unknownD4 = value;
	}

}
