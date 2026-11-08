// pure3d::RenderScheme (unit around 0x1074D860 - 0x1074DD00; the file name is guessed from the class). Names are guesses.
#include "code/pure3d/renderscheme.h"

namespace pure3d
{
	extern core::Name<core::CaseSensitiveKey> gRootPass;

	// FUNCTION: ENGINE 0x1074DC20
	// NONMATCHING: the engine stores the flag byte between the pass and the three words, ours after them (86 %)
#ifdef NONMATCHING
	RenderScheme::RenderScheme(const ContextKey& newKey, bool newFlag) : key(newKey)
	{
		pass = 0;
		unknown40 = 0;
		flag = newFlag;
		unknown44 = 0;
		unknown48 = 0;
	}
#endif

	// FUNCTION: ENGINE 0x1074D860
	void RenderScheme::Begin()
	{
		if (pass != 0)
		{
			pass->BeginOnce();
		}
	}

	// FUNCTION: ENGINE 0x1074D870
	void RenderScheme::End()
	{
		if (pass != 0)
		{
			pass->EndOnce();
		}
	}

	// FUNCTION: ENGINE 0x1074DC60
	void RenderScheme::Unknown4(int a)
	{
	}

	// FUNCTION: ENGINE 0x1074DC70
	void RenderScheme::Unknown5(int a, int b, int c, int d)
	{
	}

	// FUNCTION: ENGINE 0x1074D960
	core::Name<core::CaseSensitiveKey> RenderScheme::Unknown3()
	{
		return gRootPass;
	}
}
