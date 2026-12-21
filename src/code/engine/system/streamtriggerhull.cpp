// engine::StreamTriggerHull (RTTI: a reflected struct, no virtuals): a convex hull of planes. Only a few functions of
// the unit (0x108C6xxx - 0x108C7xxx) is reconstructed here; the rest is not done yet. Names are guesses.
#include "code/engine/system/streamtrigger.h"

namespace engine
{
	// The hull pool the unit works through (0x113188C8; name guessed)
	void* gStreamHullPool;

	// FUNCTION: ENGINE 0x108C7750
	void* GetStreamHullPool()
	{
		return gStreamHullPool;
	}

	// FUNCTION: ENGINE 0x108C7A00
	void Unknown108C7A00()
	{
	}

	// FUNCTION: ENGINE 0x108C7A10
	void Unknown108C7A10()
	{
	}

	// A point is in the hull when it is behind all of the planes
	// FUNCTION: ENGINE 0x108C6A10
	bool StreamTriggerHull::Contains(const math::Vector& point) const
	{
		unsigned int i = planes.Size();
		while (i != 0)
		{
			const math::Plane& plane = planes.begin[--i];
			if (!(plane.normal.x * point.x + plane.normal.y * point.y + plane.normal.z * point.z <= -plane.d))
			{
				return false;
			}
		}
		return true;
	}
}
