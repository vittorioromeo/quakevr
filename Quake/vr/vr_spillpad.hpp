// Each physical pad carries its own station index as its networked skin.
// Progress belongs to the viewer and survives full map retakes.
#pragma once

namespace qvr::spillpad
{
inline constexpr int rows = 4;
struct Page
{
    const char*   title;
    const char*   items[rows];
    constexpr int size() const
    {
        return *items[3] ? 4 : *items[2] ? 3 : 2;
    }
};
inline constexpr Page pages[] = {
#define SPILL(n, title, a, b, c, d, ...) {title, {a, b, c, d}},
#include "vr_spill_stations.inc"
#undef SPILL
};
inline constexpr int count = sizeof(pages) / sizeof(pages[0]);
static_assert(count == 32);
struct Pointer
{
    int       entity{}, station{}, target{-1};
    glm::vec3 spot{};
    float     x{}, y{};
    bool      pressed{};
};
struct List
{
    bool    done[count][rows]{};
    int     held{}, visible{}, last{};
    Pointer pointer[2]{};

    constexpr int checked(int station) const
    {
        int total = 0;
        for (const bool tick : done[station])
            total += tick;
        return total;
    }
    static constexpr int target(int station, float x, float y)
    {
        if (x < -6.f || x > 6.f || y > 3.f || y <= 3.f - pages[station].size() * 1.5f)
            return -1;
        return static_cast<int>((3.f - y) / 1.5f);
    }
    constexpr bool select(int station, int item)
    {
        if (item < 0 || item >= pages[station].size())
            return false;
        done[station][item] = !done[station][item];
        last                = station;
        return true;
    }
};
inline List lists[MAX_SPLITSEATS];

static_assert([]
{
    List l;
    return l.select(0, List::target(0, 0, 2.25f)) && l.checked(0) == 1 && !l.checked(1) && !l.select(0, 2) &&
           l.select(3, 3) && l.checked(3) == 1 && List::target(3, 4, -3.75f) == -1;
}());
} // namespace qvr::spillpad
