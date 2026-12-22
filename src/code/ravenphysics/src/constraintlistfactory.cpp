// The list of constraints a physics object factory makes for its body (unit 0x106A56B0 - 0x106A6E00, no assert path,
// so the file name is a guess): the entries, the pair mask they clear and the set of joints made from them.
#include "code/ravenphysics/constraintlistfactory.h"
#include "code/ravenphysics/constraints/constraint.h"
#include "code/ravenphysics/physicsobject.h"

namespace ravenphysics
{
	// Works on one pair of collision objects of two bodies (0x106A5240, another unit; name unknown)
	void Unknown106A5240(PhysicsObject* firstBody, PhysicsObject* secondBody, CollisionObject* first,
		CollisionObject* second, int a, int b, int d, int c);

	// The bit of a pair of objects in a mask (another unit, 0x1065FC30 / 0x1065FB20)
	int GetPairIndex(int count, unsigned int first, unsigned int second);
	void SetBit(unsigned char* bits, unsigned int index, bool value);

	// FUNCTION: ENGINE 0x106A5590
	void ProcessObjectPair(PhysicsObject* body, CollisionObject* first, CollisionObject* second, int a, int b, int c,
		int d)
	{
		if ((first->state & 0x80000000) != 0 && (second->state & 0x80000000) != 0)
		{
			Unknown106A5240(body, body, first, second, a, b, d, c);
		}
	}

	// FUNCTION: ENGINE 0x106A5730
	ConstraintListFactory::ConstraintSpec::ConstraintSpec()
	{
		objectAIndex = 0;
		objectBIndex = 1;
		constraint = 0;
	}

	// FUNCTION: ENGINE 0x106A5750
	ConstraintListFactory::ConstraintSpec::~ConstraintSpec()
	{
		if (constraint != 0)
		{
			delete constraint;
			constraint = 0;
		}
	}

	// FUNCTION: ENGINE 0x106A5770
	void ConstraintListFactory::ConstraintSpec::ClearPair(unsigned char* mask, int count)
	{
		unsigned int index = GetPairIndex(count, objectAIndex, objectBIndex);
		SetBit(mask, index, false);
	}

	// FUNCTION: ENGINE 0x106A5F90
	int JointSet::Count()
	{
		return end - begin;
	}

	// FUNCTION: ENGINE 0x106A5FB0
	// NONMATCHING: 16.7 %: the engine keeps the factory in edi, loads the end of the list again for the count and counts down in ebx; ours allocates other registers and orders the loads differently
#ifdef NONMATCHING
	void ConstraintListFactory::ApplyPairMask(unsigned char* mask, int count)
	{
		if (specsBegin != specsEnd && mask != 0)
		{
			int total = specsEnd - specsBegin;
			if (total != 0)
			{
				for (int i = 0; i != total; i++)
				{
					specsBegin[i].ClearPair(mask, count);
				}
			}
		}
	}
#endif

	// FUNCTION: ENGINE 0x106A56F0
	// NONMATCHING: identical in objcmp, but left to the engine until it is checked in the game
#ifdef NONMATCHING
	content::ClassInfo* ConstraintListFactory::GetClassInfo()
	{
		static content::ClassInfo sClassInfo;
		sClassInfo.name = "ConstraintListFactory";
		sClassInfo.version = 1;
		sClassInfo.code = "";
		return &sClassInfo;
	}
#endif
}
