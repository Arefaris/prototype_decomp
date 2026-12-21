// The om library's comparisons of numbers (names guessed).
#include "code/om/allocator.h"

namespace om
{
	// FUNCTION: ENGINE 0x105B75B0
	unsigned int Max(const unsigned int& first, const unsigned int& second)
	{
		unsigned int result = first;
		if (first <= second)
		{
			result = second;
		}
		return result;
	}

	// FUNCTION: ENGINE 0x105BC9B0
	unsigned int Min(const unsigned int& first, const unsigned int& second)
	{
		return first < second ? first : second;
	}
	// FUNCTION: ENGINE 0x105BC900
	const char* Unknown105BC900()
	{
		return "";
	}

	// FUNCTION: ENGINE 0x105BC990
	const char* Unknown105BC990()
	{
		return "";
	}

}
