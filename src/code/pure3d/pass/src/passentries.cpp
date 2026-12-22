// pure3d::PassEntries (the part filter of a pass): the destructor the passes call, out of line in a unit near the
// container helpers (0x1060F080 - 0x10610F00; file name guessed).
#include "code/pure3d/pass.h"

namespace pure3d
{
	// FUNCTION: ENGINE 0x1060FDB0
	void PassEntries::AddEntry(int id, bool flag)
	{
		PassEntry entry;
		entry.unknown0 = id;
		entry.unknown4 = flag;
		list.PushBack(entry);
	}

	// FUNCTION: ENGINE 0x10610220
	PassEntries::PassEntries() : unknown0(0)
	{
	}

	// FUNCTION: ENGINE 0x10610240
	PassEntries::~PassEntries()
	{
	}

	// FUNCTION: ENGINE 0x1060FCD0 @ public: bool __thiscall container::ArrayFixed<struct pure3d::PassEntry,16>::PushBack(struct pure3d::PassEntry const &)
}
