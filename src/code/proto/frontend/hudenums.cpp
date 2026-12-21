#include "code/proto/frontend/hudenums.h"

namespace content
{
	static const EnumValue sHUDTransformationSlotValues[] =
	{
		{ "Attack", 0 },
		{ "Defense", 1 },
		{ "Senses", 2 },
		{ "Disguise", 3 }
	};

	// FUNCTION: ENGINE 0x104B0950
	template<> void EnumInfo<proto::HUDTransformationSlot>::Get(const char** name, const EnumValue** values, int* count,
		const char** code)
	{
		*name = "proto::HUDTransformationSlot";
		*code = "p";
		*values = sHUDTransformationSlotValues;
		*count = 4;
	}

	static const EnumValue sHUDPowerValues[] =
	{
		{ "None", 0 },
		{ "Claws", 1 },
		{ "Blades", 2 },
		{ "HammerFist", 3 },
		{ "WhipFist", 4 },
		{ "MuscleMass", 5 },
		{ "Armour", 6 },
		{ "Spines", 7 },
		{ "Shield", 8 },
		{ "ChameleonicSkin", 9 },
		{ "ThermalVision", 10 },
		{ "MotherVision", 11 },
		{ "Disguise", 12 },
		{ "Alex", 13 }
	};

	// FUNCTION: ENGINE 0x104B0990
	template<> void EnumInfo<proto::HUDPower>::Get(const char** name, const EnumValue** values, int* count,
		const char** code)
	{
		*name = "proto::HUDPower";
		*code = "p";
		*values = sHUDPowerValues;
		*count = 14;
	}
}

namespace scaleformp3d
{
	// 0x1095C7C0: clears the flash files of a heap (declared in flashfilecache.h)
	void ClearFlashFiles(int heap);
}

namespace proto
{
	// The object at 0x1126CAF0 (name unknown): the HUD's flash-file clear steps its first virtual on it; the
	// stand-in names only what the unit's call needs (the unit never makes the object)
	class HudFlashTarget
	{
	public:
		// vftable slot 0: the step the flash-file clear runs on the object (the unit calls it with 1; name guess)
		virtual void Slot0(int value);
	};

	// 0x1126CAF0 (name guess): the object above, null until the front end makes it
	HudFlashTarget* gHudFlashTarget = 0;

	// FUNCTION: ENGINE 0x104B09D0
	void Unknown104B09D0()
	{
		HudFlashTarget* object = gHudFlashTarget;
		if (object != 0)
		{
			object->Slot0(1);
		}
		scaleformp3d::ClearFlashFiles(0x72);
	}
	// FUNCTION: ENGINE 0x104B0930
	const char* Unknown104B0930()
	{
		return "RAD_FINAL";
	}

}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
