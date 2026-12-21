#include <algorithm>

#include "code/ravenphysics/broadphase/broadphasedetector.h"

// The sorts of the detector's lists are the toolchain's <algorithm> for SortEntry; the unit keeps the instances it
// needs as COMDAT functions of its own, and the compiler reproduces every one of them
// FUNCTION: ENGINE 0x106B6CE0
template void std::_Med3<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B6D50
template void std::_Adjust_heap<ravenphysics::SortEntry*, int, ravenphysics::SortEntry>(ravenphysics::SortEntry*, int, int, ravenphysics::SortEntry);

// FUNCTION: ENGINE 0x106B6E90
template ravenphysics::Endpoint* std::_Copy_backward_opt<ravenphysics::Endpoint*, ravenphysics::Endpoint*>(ravenphysics::Endpoint*, ravenphysics::Endpoint*, ravenphysics::Endpoint*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

// FUNCTION: ENGINE 0x106B6EF0
template ravenphysics::SortEntry* stdext::unchecked_copy_backward<ravenphysics::SortEntry*, ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B6F70
template void std::_Pop_heap<ravenphysics::Endpoint*, int, ravenphysics::Endpoint>(ravenphysics::Endpoint*, ravenphysics::Endpoint*, ravenphysics::Endpoint*, ravenphysics::Endpoint, int*);

// FUNCTION: ENGINE 0x106B6FD0
template void std::_Pop_heap<ravenphysics::SortEntry*, int, ravenphysics::SortEntry>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry, int*);

// FUNCTION: ENGINE 0x106B6EF0
template ravenphysics::SortEntry* stdext::unchecked_copy_backward<ravenphysics::SortEntry*, ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B6FD0
template void std::_Pop_heap<ravenphysics::SortEntry*, int, ravenphysics::SortEntry>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry, int*);

// FUNCTION: ENGINE 0x106B7590
template void std::_Median<ravenphysics::Endpoint*>(ravenphysics::Endpoint*, ravenphysics::Endpoint*, ravenphysics::Endpoint*);

// FUNCTION: ENGINE 0x106B7640
template void std::_Make_heap<ravenphysics::Endpoint*, int, ravenphysics::Endpoint>(ravenphysics::Endpoint*, ravenphysics::Endpoint*, int*, ravenphysics::Endpoint*);

// FUNCTION: ENGINE 0x106B76B0
template void std::_Median<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B7740
template void std::_Make_heap<ravenphysics::SortEntry*, int, ravenphysics::SortEntry>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, int*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B80E0
template void std::make_heap<ravenphysics::Endpoint*>(ravenphysics::Endpoint*, ravenphysics::Endpoint*);

// FUNCTION: ENGINE 0x106B8120
template std::pair<ravenphysics::SortEntry*, ravenphysics::SortEntry*> std::_Unguarded_partition<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B82E0
template void std::make_heap<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B82E0
template void std::make_heap<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B86C0
template void std::_Insertion_sort1<ravenphysics::SortEntry*, ravenphysics::SortEntry>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B87B0
template void std::pop_heap<ravenphysics::Endpoint*>(ravenphysics::Endpoint*, ravenphysics::Endpoint*);

// FUNCTION: ENGINE 0x106B87F0
template void std::pop_heap<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B87F0
template void std::pop_heap<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106B9130
template void std::_Sort_heap<ravenphysics::Endpoint*>(ravenphysics::Endpoint*, ravenphysics::Endpoint*);

// FUNCTION: ENGINE 0x106B91C0
template void std::_Sort_heap<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// FUNCTION: ENGINE 0x106BA130
template void std::_Sort<ravenphysics::Endpoint*, int>(ravenphysics::Endpoint*, ravenphysics::Endpoint*, int);

// FUNCTION: ENGINE 0x106BA260
template void std::_Sort<ravenphysics::SortEntry*, int>(ravenphysics::SortEntry*, ravenphysics::SortEntry*, int);

// FUNCTION: ENGINE 0x106BA470
template void std::sort<ravenphysics::Endpoint*>(ravenphysics::Endpoint*, ravenphysics::Endpoint*);

// FUNCTION: ENGINE 0x106BA4A0
template void std::sort<ravenphysics::SortEntry*>(ravenphysics::SortEntry*, ravenphysics::SortEntry*);

// Kept copies of inline functions, template members and compiler-generated destructors this unit emits
// FUNCTION: ENGINE 0x106B56A0
// FUNCTION: ENGINE 0x106B6050
// FUNCTION: ENGINE 0x106B60E0
// FUNCTION: ENGINE 0x106B61E0
// FUNCTION: ENGINE 0x106B6210
// FUNCTION: ENGINE 0x106B6BA0
// FUNCTION: ENGINE 0x106B6C30
// FUNCTION: ENGINE 0x106B7940
// FUNCTION: ENGINE 0x106B7970
// FUNCTION: ENGINE 0x106B79F0
// FUNCTION: ENGINE 0x106B7A50
// FUNCTION: ENGINE 0x106B8600
// FUNCTION: ENGINE 0x106B90D0
// FUNCTION: ENGINE 0x106B90F0
