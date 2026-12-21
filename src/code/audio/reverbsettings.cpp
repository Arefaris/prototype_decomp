// The audio library's reverb settings (0x105BCDF0; the class is another unit's, see engine/audio/audioglobalsettings.h).
#include "code/audio/effect.h"
#include "code/engine/audio/audioglobalsettings.h"

namespace engine
{
	// FUNCTION: ENGINE 0x105BCDF0
	void ReverbSettings::SetDistanceFactor(float factor)
	{
		float lowest = 1.0f;
		float highest = 1.5f;
		float value = factor + 1.0f;
		distanceFactor = audio::Clamp(value, lowest, highest);
	}

	// FUNCTION: ENGINE 0x105BC990
	const char* Unknown105BC990()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105BCC60
	void* Unknown105BCC60()
	{
		return om::Allocate(Unknown105BC990(), 0x44, 4);
	}

	// FUNCTION: ENGINE 0x105BD1A0
	bool Unknown105BD1A0(const unsigned int* first, const unsigned int* second)
	{
		return *second == *first;
	}
}
