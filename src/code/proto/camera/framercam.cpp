// proto::FramerCam: see framercam.h.
#include "code/proto/camera/framercam.h"

namespace proto
{
	// FUNCTION: ENGINE 0x10347A90
	void FramerCam::AddBlock()
	{
		blockCount++;
	}

	// FUNCTION: ENGINE 0x10347AA0
	void FramerCam::RemoveBlock()
	{
		blockCount--;
	}
}
