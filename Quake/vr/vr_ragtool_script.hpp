#pragma once

namespace qvr::ragtool::script
{
// ---- The behaviours ----

enum class Op : unsigned char
{
    End,
    Cmd,     // a console command (text: %d the subject's entity)
    Place,   // the player put where the push comes from (vr_ragtool_dir plus arg degrees), placeGap units off
    Hold,    // the virtual hand takes the part of vr_ragtool_hold (arg >= 0: that kind instead)
    Lift,    // the hand's goal raised arg units
    Drag,    // the hand's goal carried arg units away from the player's side
    Flail,   // the held one flails (box3d::ragdollFlail)
    Release, // the hand lets go
    Parry,   // QC's parry stagger (VR_Parry_Ragdoll) from the player's side
};

struct Step
{
    float       at; // s from the run's start
    Op          op;
    float       arg;
    const char* text;
};

constexpr int mostSteps = 6;

struct Behaviour
{
    const char* name;
    const char* label;
    const char* help;
    float       length; // s watched (0: vr_ragtool_length)
    Step        steps[mostSteps];
};


extern const Behaviour behaviours[];
} // namespace qvr::ragtool::script
