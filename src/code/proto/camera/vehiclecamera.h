// proto::GameCamera and proto::VehicleCamera (RTTI names: VehicleCamera : GameCamera : engine::camera::Camera). The
// original's vftables (VehicleCamera's is 0x10DF42C4, 16 slots) are not reconstructed, so the slot functions are
// declared as ordinary members here; only what the reconstructed ones read is declared. Names are guesses.
#ifndef PROTO_CAMERA_VEHICLECAMERA_H
#define PROTO_CAMERA_VEHICLECAMERA_H

#include "code/engine/camera/camera.h"
#include "code/engine/gameobject/gameobjecthandle.h"
#include "code/math/vector.h"

namespace proto
{
	// The engine's game cameras (RTTI name; AirCamera, AirGunnerCamera, ChaseCamera and VehicleCamera derive from it)
	class GameCamera : public engine::camera::Camera
	{
	public:
		// vftable slot 3: nothing (0x103537E0)
		virtual void Update(float delta, float time, int flags);
		// vftable slot 5 (0x10351140; the subclasses share it)
		virtual int GetType();
		// vftable slots 11 - 15 (this class's own; the subclasses override them)
		virtual void Slot11();
		virtual void Slot12();
		virtual void Slot13(int first, int second);
		virtual bool Slot14(int value);
		// vftable slot 9 (0x103512A0): the base's, then 0x10351220 with the time gathered at +0x4C
		virtual void OnKindEvent(float param);
		void Unknown10351220(float value);
		// The camera hint of an object (GameCamera's own slot is empty)
		virtual void Slot15(engine::GameObjectHandle object, int hint);

		bool unknown48;
		unsigned char unknown49[3];
		float unknown4C;
		// How far the camera aims off its avatar (cm_GetCameraAvatarOffset)
		math::Vector avatarOffset;  // +0x50
		float baseDistance;  // +0x5C
		float maxHeight;  // +0x60
		float minHeight;  // +0x64
		unsigned char unknown68[0xc8 - 0x68];
		bool unknownC8;  // +0xC8: read by slot 4 of AirCamera and AirGunnerCamera
		unsigned char unknownC9[0xcc - 0xc9];
		// Read by VehicleCamera's vftable slot 4 (0x10354B60); meaning unknown, name is a guess
		bool unknownCC;

	public:
		void Unknown10351170(int a0);
		void Unknown10351180(int a0);
	};

	class VehicleCamera : public GameCamera
	{
	public:
		// 0x10354B60: the vftable's slot 4 in the original
		bool GetUnknownCC();
		// vftable slots 7, 14 and 15
		virtual void OnEvent(int param);
		virtual bool Slot14(int value);
		virtual void Slot15(engine::GameObjectHandle object, int hint);
		// 0x10358350, 0x10356240 (the object the camera follows) and 0x10354D70 (names unknown)
		void Unknown10358350();
		engine::GameObjectHandle Unknown10356240();
		void Unknown10354D70(int value);

		unsigned char unknownD0[0xd4 - 0xd0];
		int unknownD4;  // +0xD4
		unsigned char unknownD8[0x204 - 0xd8];
		bool unknown204;  // +0x204: the avatar's parent is not looked at
		unsigned int hints;  // +0x208: a bit per camera hint

		// 0x103563B0: turns the camera behind its avatar over the time
		void ResetBehind(float time);
	};
}

#endif
