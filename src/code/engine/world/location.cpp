// engine::world::Location (RTTI name): only what is listed here is reconstructed. No assert path, the file name is a
// guess. The method and member names are guesses.
#include "code/engine/world/location.h"

namespace engine
{
	namespace world
	{
		// FUNCTION: ENGINE 0x108D5FC0
		void Location::Slot3(int unused)
		{
			if (unknown10 != 0)
			{
				unknown14 = render::Drawable::CreateInstance(unknown10, true, false);
				unknown14.SetUnknownCC(0);
			}
			if (unknown8 != 0)
			{
				unknownC = render::Drawable::CreateInstance(unknown8, true, false);
				unknownC.SetUnknownCC(8);
			}
		}
	}
}
