#pragma once
// vr_splitjoin_internal.hpp -- what vr_splitjoin.cpp (Multiplayer > Splitscreen, the join screen) shares with its
// tests, vr_splitjoin_test.cpp (gemrev2: moved out of it as they were). Internal: included by those two alone. The
// screen's state, its layout and its helpers are defined in vr_splitjoin.cpp.
#include "q_limits.h"
#include "vr_seat.hpp"

namespace qvr::seat::splitjoin
{

enum Row
{
    RowMode,
    RowMap,
    RowSkill,
    RowLayout,
    RowCoop,
    RowStart,
    RowBack, // (a local multiplayer game running: back to it)
};

// The buttons the screen reads from each pad (its d-pad and left stick as arrows).
enum PadKey
{
    PadA,
    PadB,
    PadStart,
    PadUp,
    PadDown,
    PadLeft,
    PadRight,
    PadY, // split11: the controller layout shown (or the rows again)
    PadX, // menufix1205: in the map list, the on-screen keyboard for its filter (as the other filter panels' X)
    PadKeys
};

// seat-shared: the join screen (one screen: seat 1's menu) and its pads' last presses
struct JoinScreen
{
    int   cursor              = RowMode;
    bool  dm                  = false;
    char  map[MAX_QPATH]      = {}; // splitmenu3: the map chosen ("": the mode's first of the game's own levels)
    int   skill               = 1;
    bool  padHeld[4][PadKeys] = {};
    bool  showButtons = false; // split11: the controller layout in the rows' place (a pad's Y, the keyboard's Tab)
    bool  picking     = false; // splitmenu3: its Map's picker (Play Custom Map's list) open: every pad drives it
    float mouseX = -1.f, mouseY = -1.f; // the mouse as last moved (menu units)
};
extern JoinScreen screen; // (vr_splitjoin.cpp)

struct SplitBox
{
    float x0 = 0.f, y0 = 0.f, x1 = 0.f, y1 = 0.f;

    [[nodiscard]] bool has(const float x, const float y) const
    {
        return x >= x0 && x < x1 && y >= y0 && y < y1;
    }
    [[nodiscard]] bool meets(const SplitBox& o) const
    {
        return x0 < o.x1 && o.x0 < x1 && y0 < o.y1 && o.y0 < y1;
    }
};

constexpr int splitChoicesMax = 5;

struct SplitLayout
{
    float    top = 0.f, bottom = 200.f;
    bool     compact  = false;
    int      hdr      = 8; // the section headers' letters
    int      playersY = 0; // a header's top
    int      gameY    = 0;
    SplitBox card[maxSeats];
    SplitBox picture; // the tiles' frame (its label under it)
    int      pictureLabelY = 0;
    SplitBox row[RowBack + 1]; // each row's band (label to value); Start's and Back's: their buttons
    SplitBox choice[RowBack + 1][splitChoicesMax];
    int      choices[RowBack + 1] = {};
    int      footY = 0, footLines = 0, footStep = 9;
};
extern SplitLayout splitLay; // seat-shared: as last laid out (drawn, or the test's check)

[[nodiscard]] bool        localMpGame();
[[nodiscard]] int         rows();
[[nodiscard]] bool        isDmLevel(const char* name);
[[nodiscard]] const char* splitMapName();
void                      splitLayOut();
int                       splitLayoutProblems(char* what, int size);
void                      splitjoinStart();
void                      backToGame();
void                      activate();

} // namespace qvr::seat::splitjoin
