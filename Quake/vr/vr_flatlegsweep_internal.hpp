#pragma once
#include "vr_flatlegsweep.hpp"
#include <glm/vec3.hpp>
namespace qvr::flatlegsweep
{
// The sweep's parts' times (seconds), vr_flat_legsweep_anim_speed times faster: out to the arc's start, across it,
// held, back under the body. The game's sweep runs the same clock from its start (the drawn one's end of `out`).
struct Times
{
    float               out, sweep, hold, back;
    [[nodiscard]] float sweepEnd() const
    {
        return out + sweep;
    }
    [[nodiscard]] float backStart() const
    {
        return sweepEnd() + hold;
    }
    [[nodiscard]] float total() const
    {
        return backStart() + back;
    }
};

Times     times();
float     easeOut(float u, float p);
float     easeInOut(float u, float p);
void      arc(int side, float& from, float& to);
float     across(float t, const Times& w);
glm::vec3 levelDir(float yawDeg);
// A seat's sweep (seat::Part::FlatLegSweep).
struct Sweep
{
    bool   running{false};
    bool   sent{false};
    double at{-1e9};
    double ready{-1e9};
    int    side{1};
    int    sweeps{0};
    int    refused{0}; // presses a state stopped (lying down, sliding, swimming, ...)
    // The sweeping leg as drawn through this sweep (legPosed):
    float footLow{1e9f}; // the foot's lowest and highest over his feet through the sweep (units)
    float footHigh{-1e9f};
    float angMin{1e9f}; // the foot's angles from his facing through the sweep (degrees, left positive)
    float angMax{-1e9f};
    float reach{0.f}; // the foot's farthest from his middle (level, units): the game's Hit Radius should match it
    float stretchMax{0.f};
    bool  footSeen{false}; // the foot on his view halfway through the sweep, -1..1 (y up)
    float footX{0.f}, footY{0.f};
    float viewPitch{0.f}, fovY{0.f}, eyeUp{0.f}; // (that frame's view: its pitch, its vertical fov, the eye over the foot)
};

struct TestView
{
    Sweep sweep;
    bool  kick;
    float crouch;
};
bool       testing(int seat);
void       testFrame(bool signedOn, const TestView& state);
void       testShots(const Sweep& s);
void       startTest(int seat);
GameReport reportFor(int seat);
struct Host
{
    bool (&testing)(int seat);
    void (&testFrame)(bool signedOn, const TestView&);
    void (&testShots)(const Sweep&);
    void (&startTest)(int seat);
    GameReport (&reportFor)(int seat);
};
} // namespace qvr::flatlegsweep
