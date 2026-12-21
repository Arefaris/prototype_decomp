#include "code/proto/frontend/hudenums.h"
#include "code/proto/frontend/fehudscreen.h"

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

	class HudSettings;
	class HudLayer;
	class HudScreen;
	class PopupController;

	// The markers of the head-up display (the rest of the class belongs to the marker unit)
	class MarkerList
	{
	public:
		// 0x104B5760: stores the flag (name unknown)
		void Unknown104B5760(bool value);
	};

	// The head-up display object GetFrontEndHud returns (only the offsets of the members it hands out are known)
	class FrontEndHud
	{
	public:
		MarkerList* GetMarkers();
		HudSettings* Unknown104B0CB0();
		PopupController* GetPopups();
		HudLayer* Unknown104B0CF0();
		HudScreen* Unknown104B0D00();
		void SetVisible(bool visible);
		void HideElements(int mask);
		void ShowElements(int mask);

		char unknown00[0x08];
		char markers[0x98];		// +0x08
		char settings[0x18];	// +0xA0
		char screen[0xC8];		// +0xB8
		char popups[0x50];		// +0x180
		char layer[4];			// +0x1D0
	};

	// FUNCTION: ENGINE 0x104B0A00
	FrontEndHud* GetFrontEndHud()
	{
		return reinterpret_cast<FrontEndHud*>(gHudFlashTarget);
	}

	// FUNCTION: ENGINE 0x104B0CB0
	HudSettings* FrontEndHud::Unknown104B0CB0()
	{
		return reinterpret_cast<HudSettings*>(settings);
	}

	// FUNCTION: ENGINE 0x104B0CC0
	MarkerList* FrontEndHud::GetMarkers()
	{
		return reinterpret_cast<MarkerList*>(markers);
	}

	// FUNCTION: ENGINE 0x104B0CE0
	PopupController* FrontEndHud::GetPopups()
	{
		return reinterpret_cast<PopupController*>(popups);
	}

	// FUNCTION: ENGINE 0x104B0CF0
	HudLayer* FrontEndHud::Unknown104B0CF0()
	{
		return reinterpret_cast<HudLayer*>(layer);
	}

	// FUNCTION: ENGINE 0x104B0D00
	HudScreen* FrontEndHud::Unknown104B0D00()
	{
		return reinterpret_cast<HudScreen*>(screen);
	}

	// FUNCTION: ENGINE 0x104B1090
	void FrontEndHud::SetVisible(bool visible)
	{
		reinterpret_cast<FEHudScreen*>(popups)->ShowAll(visible);
		reinterpret_cast<FEHudElement*>(GetMarkers())->Show(visible);
	}

	// FUNCTION: ENGINE 0x104B10D0
	void FrontEndHud::ShowElements(int mask)
	{
		if (mask & 0x800)
		{
			GetMarkers()->Unknown104B5760(false);
		}
		reinterpret_cast<FEHudScreen*>(popups)->Show(true, mask);
	}

	// FUNCTION: ENGINE 0x104B1110
	void FrontEndHud::HideElements(int mask)
	{
		if (mask & 0x800)
		{
			GetMarkers()->Unknown104B5760(true);
		}
		reinterpret_cast<FEHudScreen*>(popups)->Show(false, mask);
	}
}

// Kept copies (inline members, template instances and compiler-generated functions of this unit):
