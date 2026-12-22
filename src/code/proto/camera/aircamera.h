// proto::AirCamera and proto::AirGunnerCamera (RTTI names; base proto::GameCamera). Only what the reconstructed slots
// read is declared; the names are guesses.
#ifndef PROTO_CAMERA_AIRCAMERA_H
#define PROTO_CAMERA_AIRCAMERA_H

#include "code/proto/camera/vehiclecamera.h"

namespace proto
{
	class AirCamera : public GameCamera
	{
	public:
		// vftable slots 4, 7, 14 and 15
		virtual bool Slot4();
		virtual void OnEvent(int param);
		virtual bool Slot14(int value);
		virtual void Slot15(engine::GameObjectHandle object, int hint);
		// 0x103271C0, 0x10326520 (the object the camera follows) and 0x103251D0
		void Unknown103271C0();
		engine::GameObjectHandle Unknown10326520();
		void SetUnknownD0(int value);

		int unknownD0;  // +0xD0
		unsigned char unknownD4[0x1e0 - 0xd4];
		unsigned int hints;  // +0x1E0: a bit per camera hint
	};

	class AirGunnerCamera : public GameCamera
	{
	public:
		// vftable slots 4, 7 and 14
		virtual bool Slot4();
		virtual void OnEvent(int param);
		virtual bool Slot14(int value);
		// 0x1032A150
		void Unknown1032A150();
	};
}

#endif
