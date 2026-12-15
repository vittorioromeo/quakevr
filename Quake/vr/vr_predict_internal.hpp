#pragma once
#include "vr_predict.hpp"
#include "mathlib.h"
#include "bspfile.h"
namespace qvr::predict
{
inline constexpr int maxMovers = 6; // movers in motion sent with a state at most (the nearest by edict order)

enum StateBits
{
    bitWalked          = 1, // this frame's walk ran move by move (else: not predicted)
    bitOnGround        = 2,
    bitWaterJump       = 4,
    bitSlopeWalk       = 8,
    bitNoStep          = 16,
    bitWaterDrag       = 32, // QC WaterMove's drag in the moves (B8e: the water's level is each move's own)
    bitRoomscale       = 128,
    bitHullBrushModels = 256,  // the narrowed box meets brush models too (vr_hull_brushmodels)
    bitEdgeProbe       = 512,  // the ledge test from the narrowed box's edge (vr_hull_edge_probe)
    bitJumpReleased    = 1024, // FL_JUMPRELEASED (the jump key let go since his last jump)
    bitWaterJumpOut    = 2048, // Quake's jump out of the water in the moves (B8f: QC's .vr_movewaterjump)
    bitCrawl           = 4096, // lying down, crawling with his arms: the stick's share of the crawl in the moves (B8g)
    bitLying           = 8192, // the lying box (hull::hasLyingBox: its height is the rules' box)
    bitMantle          = 64,   // mantling: the mantle's way and time follow (B8h: his moves carry him along it)
    bitHang = 16384, // hanging: the holds, the hands' last places, the owed follow (B8i: his moves' hands pull)
    bitTake = 32768, // climbing on: the take's rules and press memory follow (B8j part 2: his moves take holds)
};

// The water's type in the state record's two bits (B11b part 2): none, water (a current too), slime, lava.
[[nodiscard]] constexpr int waterCode(int type)
{
    return type == CONTENTS_SLIME ? 2 : type == CONTENTS_LAVA ? 3 : type <= CONTENTS_WATER ? 1 : 0;
}
[[nodiscard]] constexpr int waterOfCode(int code)
{
    return code == 1 ? CONTENTS_WATER : code == 2 ? CONTENTS_SLIME : code == 3 ? CONTENTS_LAVA : CONTENTS_EMPTY;
}
[[nodiscard]] inline float dist(const float* a, const float* b)
{
    vec3_t d;
    VectorSubtract(a, b, d);
    return VectorLength(d);
}

// The selected move number is a process-wide diagnostic setting. Each body
// tracks whether its own simulation is currently tracing that move.
struct MoveTrace
{
    const char* side;
    bool        now{};
    void        select(za::U32 seq);
    void        logTrace(const char* what, const float* start, const float* end, const trace_t& t) const;
};
void initMoveTrace();

} // namespace qvr::predict
