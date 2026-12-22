#include "code/proto/reflectedstubs.h"

// proto::TankMovementBehaviour's virtual functions, declared in proto/reflectedstubs.h until its layout is recovered.
// No assert path; the file name is a guess.
namespace proto
{
	// FUNCTION: ENGINE 0x103FD6C0
	void TankMovementBehaviour::Slot14()
	{
		for (int index = 0; index < 61; index++)
		{
			positionSamples[index].x = positionSamples[index].y = positionSamples[index].z = 0.0f;
			velocitySamples[index].x = velocitySamples[index].y = velocitySamples[index].z = 0.0f;
		}
	}
}
