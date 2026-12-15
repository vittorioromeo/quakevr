// vr_magholster_test.hpp -- vr_magholster_test: a weapon chained to a magnetic holster, dropped on land, into deep and
// shallow water, lava and slime, through a save and a load and a level change, comes home (GitHub #87; ROUND28
// "issue87").
#pragma once

namespace qvr::magholstertest
{
void                 init();   // the commands
inline constexpr int SLOT = 3; // Right hip, the starting shotgun
struct HolsterView
{
    bool ready;
    int  bind, weapon, holster;
};
void stepFrame(HolsterView stats);
void testFrame(); // its steps, once a host frame
} // namespace qvr::magholstertest
