// proto::FrontEndHud and proto::MarkerList: the head-up display of the front end and its list of markers. Only the
// members the reconstructed code calls are declared.
#ifndef PROTO_FRONTEND_FRONTENDHUD_H
#define PROTO_FRONTEND_FRONTENDHUD_H

#include "code/engine/gameobject/gameobjectsystem.h"

namespace proto
{
	class MarkerList
	{
	public:
		// 0x104B94D0 (name unknown): takes the marker of the object (the handle in its saved form) out, giving it an icon type
		void Unknown104B94D0(engine::LuaGOH handle, int iconType);

		// 0x104B57D0: the look of the marker of an object (name guess)
		void Unknown104B57D0(engine::LuaGOH handle, int kind);
		// 0x104B5790: its size (name guess)
		void Unknown104B5790(engine::LuaGOH handle, float width, float height);

		unsigned char unknown0[0x24];
		float width;  // +0x24
		float height;  // +0x28
		unsigned char unknown2C[4];
		int kind;  // +0x30
	};

	class FrontEndHud
	{
	public:
		// 0x104B0CC0
		MarkerList* GetMarkers();
		// 0x104B1150 / 0x104B1170 (names guessed): the button hint widget shows a hint for a button with a text
		void SetButtonHint(int button, int pressType, const char* text);
		void ShowButtonHint(int button, int pressType, const char* text);
	};

	// 0x104B0A00
	FrontEndHud* GetFrontEndHud();
}

#endif
