// vr_entlists.hpp -- a client's entities by kind for a range-for (the lists: vr/iw/cl_entlists.c, which says what they
// promise): an effect that looks at every entity each frame walks these, and tests what it needs of each as before.
//
//     for (const int num : entlists::here(ENTLIST_FIRE)) { const entity_t& e = cl_entities[num]; ... }
//
// Not for a loop whose body reads a server message (the list would be made again under it): none does.
#pragma once
#include "client.h"

namespace qvr::entlists
{

struct List
{
    const int* first;
    int        count;

    [[nodiscard]] const int* begin() const
    {
        return first;
    }
    [[nodiscard]] const int* end() const
    {
        return first + count;
    }
};

[[nodiscard]] inline List of(const clentlists_t& lists, clentlist_t kind)
{
    return {lists.nums[kind], lists.count[kind]};
}

// The current client's.
[[nodiscard]] inline List here(clentlist_t kind)
{
    return of(*CL_EntLists(), kind);
}

} // namespace qvr::entlists
