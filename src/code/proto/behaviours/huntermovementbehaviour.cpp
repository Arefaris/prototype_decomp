#include "code/proto/reflectedstubs.h"

// proto::HunterMovementBehaviour's virtual functions, declared in proto/reflectedstubs.h until its layout is
// recovered. No assert path; the file name is a guess.
namespace proto
{
	// FUNCTION: ENGINE 0x103E6C90
	void HunterMovementBehaviour::Slot8(float dt)
	{
		Unknown103E4F50();
		if (unknownFC)
		{
			Unknown103E4B80();
			return;
		}
		if (useShortRangePathfinder)
		{
			Unknown103E6250(dt);
		}
		else
		{
			Unknown103E69A0(dt);
		}
	}
}
