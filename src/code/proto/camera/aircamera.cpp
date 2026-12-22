// proto::AirCamera (RTTI name): vftable slots and their helpers (no assert path, the file name is a guess).
#include "code/proto/camera/aircamera.h"
#include "code/engine/gameobject/gameobject.h"
#include "code/proto/fightitems/motion/motionattachmentmessage.h"

namespace proto
{
	// FUNCTION: ENGINE 0x10325000
	bool AirCamera::Slot4()
	{
		return unknownC8;
	}

	// FUNCTION: ENGINE 0x103251D0
	void AirCamera::SetUnknownD0(int value)
	{
		unknownD0 = value;
	}

	// FUNCTION: ENGINE 0x10327310
	void AirCamera::OnEvent(int param)
	{
		engine::GameObjectHandle object = *(const engine::GameObjectHandle*)&param;
		if (object.Get() != 0)
		{
			Camera::OnEvent(param);
			Unknown103271C0();
		}
	}

	// FUNCTION: ENGINE 0x10327360
	bool AirCamera::Slot14(int value)
	{
		engine::GameObjectHandle target = Unknown10326520();
		if (target.Get() != 0 && *(const engine::GameObjectHandle*)&value == target)
		{
			Unknown103271C0();
			return true;
		}
		return false;
	}

	// FUNCTION: ENGINE 0x10326600
	void AirCamera::Slot15(engine::GameObjectHandle object, int hint)
	{
		engine::GameObjectHandle avatar = *(const engine::GameObjectHandle*)&unknown20;
		if (avatar.Get() != 0 && object == avatar)
		{
			hints |= 1 << hint;
			if ((hint == 0 || hint == 6) && unknownD0 != 1)
			{
				SetUnknownD0(1);
			}
		}
	}

	// FUNCTION: ENGINE 0x10326520
	engine::GameObjectHandle AirCamera::Unknown10326520()
	{
		engine::GameObjectHandle avatar = *(const engine::GameObjectHandle*)&unknown20;
		engine::GameObject* object = avatar.Get();
		if (object == 0)
		{
			return engine::GameObjectHandle();
		}
		engine::AttachmentGetAttachmentStateMessage message;
		object->PostMessage(&message);
		if (message.parent != 0)
		{
			engine::GameObjectHandle parent = *message.parent;
			if (parent.Get() != 0)
			{
				return parent;
			}
		}
		return *(const engine::GameObjectHandle*)&unknown20;
	}
}
