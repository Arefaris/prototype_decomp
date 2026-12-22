// The single functions of ravenphysics::BroadPhaseDetector that take objects in and out (file name guessed).
#include "code/ravenphysics/broadphase/broadphasedetector.h"
#include "code/ravenphysics/chaintable.h"
#include "code/ravenphysics/physicsobject.h"

namespace ravenphysics
{
	// FUNCTION: ENGINE 0x10683510
	void BroadPhaseDetector::UpdateCollisionObject(CollisionObject* object)
	{
		SlotHashTable* hashes = reinterpret_cast<SlotHashTable*>(reinterpret_cast<unsigned char*>(this) + 0xC8);
		Unknown10682600(hashes->Find<0x10682FD0>(reinterpret_cast<unsigned int>(object)), object);
	}

	// FUNCTION: ENGINE 0x106846F0
	void BroadPhaseDetector::RemoveSecond(PhysicsObject* object)
	{
		unsigned short slot = Unknown10684390(object);
		ChainLinks* links = reinterpret_cast<ChainLinks*>(&unknown150);
		unsigned char* slotBuckets = *reinterpret_cast<unsigned char**>(reinterpret_cast<unsigned char*>(links) + 0x10);
		unsigned char bucket = slotBuckets[slot];
		links->Unlink(bucket, slot);
		(*reinterpret_cast<unsigned char**>(reinterpret_cast<unsigned char*>(links) + 0x10))[slot] = 0xff;
		(*reinterpret_cast<unsigned short**>(reinterpret_cast<unsigned char*>(links) + 0x18))[bucket]--;
	}

	// FUNCTION: ENGINE 0x10684840
	void BroadPhaseDetector::Remove(PhysicsObject* object)
	{
		ObjectTable& table = Table();
		unsigned short index = object->detectorIndex;
		if (index < table.staticCount)
		{
			Unknown10682520(table.staticCount - 1, index);
			Unknown10682520(table.movableCount + table.staticCount - 1, table.staticCount - 1);
			table.staticCount--;
		}
		else
		{
			Unknown10682520(table.movableCount + table.staticCount - 1, index);
			table.movableCount--;
		}
		Unknown10684580(object);
		object->detector = 0;
		object->detectorIndex = 0xffff;
	}
}
