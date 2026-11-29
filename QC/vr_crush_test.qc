#ifdef QVR_TESTS
// vr_crush_test.qc -- ragdolls crushed by doors (vr_ragdoll_crush; vr_crush.qc, the engine's vr_box3d_crush.cpp;
// ROUND26.md, "doorcrush"). `vr_crush_test 1` on map vrcrush (make_vrcrush_map.py; god, notarget): six cases, each a
// grunt spawned on its own spot of the open floor, killed whole and let settle as a ragdoll, then the map's parked
// func_walls moved onto it as doors (SUB_CalcMove, 100 units/s):
//   1 a 16-unit block coming down on its hand (the one lying farther from its pelvis) to a unit off the floor: that
//     arm cut (its elbow or wrist), nothing else, no gib;
//   2 the block on its head: beheaded, no gib;
//   3 a 112-unit slab on the whole body: gibbed;
//   4 the slab coming down 24 units beside its box (a door that doesn't reach it): nothing crushed;
//   5 the body lying on a 128-unit lift raised 96 units (no ceiling near): carried up, nothing crushed, then resting on
//     the stopped lift 0.5 s: still nothing;
//   6 two 16-unit slabs closing across that hand from either side to a unit apart (a double door): that arm cut.
// `vr_crush_test 2..7`: case 1..6 alone. Ends on `crushtest: <p> passed, <f> failed`.

float vr_cst_state;   // 0 idle, 1 spawned, 2 settling, 3 doors moving, 4 resting after (the lift)
float vr_cst_case;    // 1..6
float vr_cst_last;    // the last case to run
float vr_cst_frames;  // frames in this state
float vr_cst_still;
vector vr_cst_mid;
entity vr_cst_g;
float vr_cst_joint;   // the forearm aimed at (cases 1, 6)
float vr_cst_arm;     // ... its whole arm's bones (from the shoulder) before the doors
float vr_cst_tries;   // grunts killed for this case (one lying with the piece clear of the rest: VR_CST_Clear)
float vr_cst_cut0, vr_cst_calls0, vr_cst_gibs0, vr_cst_z0;

float VR_CST_GIVEUP = 900; // frames in one state: past it the case fails "timed out"

entity(string xName) VR_CST_Mover =
{
    return find(world, targetname, xName);
};

// Mover `m` put with its bottom's middle at `xAt` (its brush's box: its origin 0 as the map has it).
void(entity m, vector xAt) VR_CST_Put =
{
    vector c = (m.mins + m.maxs) * 0.5;
    c_z = m.mins_z;
    m.velocity = '0 0 0';
    m.think = SUB_Null;
    m.nextthink = 0;
    setorigin(m, xAt - c);
};

// ... and moved so its bottom's middle goes to `xTo` (a door's move).
void(entity m, vector xTo) VR_CST_Move =
{
    vector c = (m.mins + m.maxs) * 0.5;
    c_z = m.mins_z;
    entity oldSelf = self;
    self = m;
    SUB_CalcMove(xTo - c, 100, SUB_Null);
    self = oldSelf;
};

void(entity m) VR_CST_Park =
{
    m.velocity = '0 0 0';
    m.think = SUB_Null;
    m.nextthink = 0;
    setorigin(m, '0 0 0');
};

void() VR_CST_ParkAll =
{
    VR_CST_Park(VR_CST_Mover("crush_small"));
    VR_CST_Park(VR_CST_Mover("crush_big"));
    VR_CST_Park(VR_CST_Mover("crush_pair_a"));
    VR_CST_Park(VR_CST_Mover("crush_pair_b"));
    VR_CST_Park(VR_CST_Mover("crush_lift"));
};

string(float xCase) VR_CST_Name =
{
    if(xCase == 1) { return "arm"; }
    if(xCase == 2) { return "head"; }
    if(xCase == 3) { return "whole body"; }
    if(xCase == 4) { return "near miss"; }
    if(xCase == 5) { return "lift"; }
    return "double door";
};

// The case's spot on the floor.
vector(float xCase) VR_CST_Spot =
{
    return '1 0 0' * (-640 + 256 * (xCase - 1));
};

// Whether no part of grunt `g`'s ragdoll but `xAllowed` (bits; the soldier rig's 20) lies in the level box xLo..xHi the
// case's doors sweep: neither its middle (ragdollpoint 2) nor its joint's end (ragdollcut 4: a thigh's hip, a shin's
// knee), each grown by VR_CST_GIRTH. The piece aimed at clear of the rest of it.
float VR_CST_GIRTH = 3; // units: a grunt's limb's half thickness

float(vector xAt, vector xLo, vector xHi) VR_CST_InBox =
{
    return (xAt_x >= xLo_x - VR_CST_GIRTH) && (xAt_x <= xHi_x + VR_CST_GIRTH) && (xAt_y >= xLo_y - VR_CST_GIRTH) &&
           (xAt_y <= xHi_y + VR_CST_GIRTH);
};

float(entity g, vector xLo, vector xHi, float xAllowed) VR_CST_Clear =
{
    for(float b = 0; b < 20; b++)
    {
        if(xAllowed & VR_Limb_Bit(b))
        {
            continue;
        }
        if(VR_CST_InBox(ragdollpoint(g, b, '0 0 0', 2), xLo, xHi) || (b > 0 && VR_CST_InBox(ragdollcut(g, 4, b), xLo, xHi)))
        {
            VR_Test_Print(sprintf("crushtest: part %g lies under the doors\n", b));
            return FALSE;
        }
    }
    return TRUE;
};

float VR_CST_WEAPON = 19; // the soldier rig's loose weapon bone (its shotgun: never crushed itself)

// The level axis more square to grunt `g`'s forearm `j` (from its elbow to its hand's middle): the double door's sweep.
vector(entity g, float j) VR_CST_Across =
{
    vector along = ragdollpoint(g, j + 1, '0 0 0', 2) - ragdollpoint(g, j, '0 0 0', 2);
    return (fabs(along_x) < fabs(along_y)) ? '1 0 0' : '0 1 0';
};

// The grunt's forearm (the soldier rig's forearm_l 7, forearm_r 11) whose hand lies clear of the rest of it under the
// case's doors (case 1: the 16-unit block's square round its hand; 6: the two slabs' sweep across it); -1 neither.
float(entity g) VR_CST_Forearm =
{
    for(float j = 7; j <= 11; j = j + 4)
    {
        if(ragdolllimbs(g, 5, j) != j - 1)
        {
            continue;
        }
        vector at = ragdollpoint(g, j + 1, '0 0 0', 2);
        vector half = '8 8 0';
        if(vr_cst_case == 6)
        {
            vector side = VR_CST_Across(g, j);
            half = side * 10 + ('1 1 0' - side) * 8; // (between the two slabs' inner faces as they start)
        }
        at_z = 0;
        if(VR_CST_Clear(g, at - half - '0 0 2', at + half + '0 0 48', VR_Limb_Bit(j) | VR_Limb_Bit(j + 1) | VR_Limb_Bit(VR_CST_WEAPON)))
        {
            return j;
        }
    }
    return -1;
};

void() VR_CST_Finish =
{
    VR_CST_ParkAll();
    vr_cst_state = 0;
    VR_Test_Verdict();
};

// The case's grunt spawned (again: `xAgain`, the last one lay with the piece under the rest of it).
void(float xAgain) VR_CST_Spawn;

void() VR_CST_Next =
{
    vr_cst_case = vr_cst_case + 1;
    if(vr_cst_case > vr_cst_last)
    {
        VR_CST_Finish();
        return;
    }
    vr_cst_tries = 0;
    VR_CST_Spawn(FALSE);
};

void(float xAgain) VR_CST_Spawn =
{
    if(xAgain && vr_cst_g)
    {
        remove(vr_cst_g);
    }
    vr_cst_tries = vr_cst_tries + 1;
    VR_CST_ParkAll();
    entity p = VR_Player();
    vector spot = VR_CST_Spot(vr_cst_case);
    if(vr_cst_case == 5)
    {
        VR_CST_Put(VR_CST_Mover("crush_lift"), spot);
        spot_z = 16;
    }
    vr_cst_g = VR_Test_Spawn(p, 0, spot + '0 0 24', 90);
    vr_cst_state = 1;
    vr_cst_frames = 0;
    vr_cst_still = 0;
    if(vr_cst_g == world)
    {
        VR_Test_Check(FALSE, sprintf("%s: a grunt spawned", VR_CST_Name(vr_cst_case)));
        VR_CST_Next();
    }
};

void(entity p, float xFirst, float xLast) VR_CST_Begin =
{
    VR_Test_Begin("crushtest");
    if(!VR_CST_Mover("crush_small") || !VR_CST_Mover("crush_lift"))
    {
        VR_Test_Check(FALSE, "the map's movers (map vrcrush)");
        VR_Test_Verdict();
        return;
    }
    vr_cst_case = xFirst - 1;
    vr_cst_last = xLast;
    VR_CST_Next();
};

// The settled body lies with the case's piece under the rest of it: another grunt, at most 12.
void() VR_CST_Again =
{
    VR_Test_Print(sprintf("crushtest: %s: grunt %g lies with the piece too near the rest of it: another\n", VR_CST_Name(vr_cst_case),
        vr_cst_tries));
    if(vr_cst_tries >= 12)
    {
        VR_Test_Check(FALSE, sprintf("%s: a grunt lying with the piece clear of the rest of it (12 tries)", VR_CST_Name(vr_cst_case)));
        VR_CST_Next();
        return;
    }
    VR_CST_Spawn(TRUE);
};

// The doors moved onto the settled body (state 2 -> 3).
void() VR_CST_Doors =
{
    entity g = vr_cst_g;
    vector at;
    vr_cst_cut0 = ragdolllimbs(g, 2);
    vr_cst_calls0 = vr_crush_calls;
    vr_cst_gibs0 = vr_crush_gibs;
    vr_cst_z0 = g.origin_z;
    vr_cst_joint = -1;
    if(vr_cst_case == 1 || vr_cst_case == 6)
    {
        vr_cst_joint = VR_CST_Forearm(g);
        if(vr_cst_joint < 0)
        {
            VR_CST_Again();
            return;
        }
        vr_cst_arm = ragdolllimbs(g, 4, vr_cst_joint - 1); // (the whole arm from its shoulder, before the cut)
        at = ragdollpoint(g, vr_cst_joint + 1, '0 0 0', 2); // (its hand: the arm's end, clear of the body)
        if(vr_cst_case == 1)
        {
            entity s = VR_CST_Mover("crush_small");
            VR_CST_Put(s, at + '0 0 40');
            VR_CST_Move(s, at - '0 0 1' * (at_z - 1));
        }
        else
        {
            // (Across the forearm, along whichever level axis is more square to it: the two 16-unit slabs sweep 10 units
            // each from either side of its hand, never along the arm towards the body.)
            vector side = VR_CST_Across(g, vr_cst_joint);
            entity a = VR_CST_Mover("crush_pair_a");
            entity b = VR_CST_Mover("crush_pair_b");
            vector base = at;
            base_z = 1;
            VR_CST_Put(a, base - side * 18);
            VR_CST_Put(b, base + side * 18);
            VR_CST_Move(a, base - side * 8.5);
            VR_CST_Move(b, base + side * 8.5);
        }
    }
    else if(vr_cst_case == 2)
    {
        at = ragdollpoint(g, ragdolllimbs(g, 3), '0 0 0', 2);
        vector out = at - g.origin; // (from its pelvis out through its head: the block's middle 5 units past the head's,
        out_z = 0;                  // clear of its chest)
        at = at + normalize(out) * 5;
        vector lo = at - '8 8 0';
        lo_z = -2;
        if(!VR_CST_Clear(g, lo, at + '8 8 48', VR_Limb_Bit(3) | VR_Limb_Bit(4))) // (its head, or its neck: the head's cut)
        {
            VR_CST_Again();
            return;
        }
        entity h = VR_CST_Mover("crush_small");
        VR_CST_Put(h, at + '0 0 40');
        VR_CST_Move(h, at - '0 0 1' * (at_z - 1));
    }
    else if(vr_cst_case == 3 || vr_cst_case == 4)
    {
        entity w = VR_CST_Mover("crush_big");
        at = (g.absmin + g.absmax) * 0.5;
        if(vr_cst_case == 4)
        {
            at_x = g.absmax_x + 24 + (w.maxs_x - w.mins_x) * 0.5; // (its near edge 24 units off the body's box)
        }
        at_z = 1;
        VR_CST_Put(w, at + '0 0 64');
        VR_CST_Move(w, at);
    }
    else
    {
        VR_CST_Move(VR_CST_Mover("crush_lift"), VR_CST_Spot(5) + '0 0 96');
    }
    VR_Test_Print(sprintf("crushtest: %s: doors moving (body at %v, joint %g)\n", VR_CST_Name(vr_cst_case), g.origin, vr_cst_joint));
    vr_cst_state = 3;
    vr_cst_frames = 0;
};

// The case's checks, its doors stopped.
void() VR_CST_Judge =
{
    entity g = vr_cst_g;
    string n = VR_CST_Name(vr_cst_case);
    float cut = ragdolllimbs(g, 2) - (ragdolllimbs(g, 2) & vr_cst_cut0);
    float gibbed = vr_crush_gibs > vr_cst_gibs0;
    float calls = vr_crush_calls - vr_cst_calls0;
    VR_Test_Print(sprintf("crushtest: %s: %g crushes, bones cut %g, gibbed %g, headless %g, body z %.0f (was %.0f)\n", n, calls,
        cut, gibbed, g.vr_headless, g.origin_z, vr_cst_z0));
    if(vr_cst_case == 1 || vr_cst_case == 6)
    {
        float arm = vr_cst_arm;
        VR_Test_Check((cut != 0) && ((cut & arm) == cut) && !gibbed && !g.vr_headless,
            sprintf("%s: the forearm's arm cut (bones %g of %g), nothing else, no gib", n, cut, arm));
    }
    else if(vr_cst_case == 2)
    {
        VR_Test_Check(g.vr_headless && !gibbed, sprintf("%s: beheaded, no gib", n));
    }
    else if(vr_cst_case == 3)
    {
        VR_Test_Check(gibbed, sprintf("%s: gibbed", n));
    }
    else if(vr_cst_case == 4)
    {
        VR_Test_Check((calls == 0) && (cut == 0) && !gibbed, sprintf("%s: nothing crushed", n));
    }
    else
    {
        VR_Test_Check((calls == 0) && (cut == 0) && !gibbed, sprintf("%s: nothing crushed", n));
        VR_Test_Check(g.origin_z > vr_cst_z0 + 60, sprintf("%s: the body carried up (%.0f units)", n, g.origin_z - vr_cst_z0));
    }
    if(!gibbed && g)
    {
        remove(g);
    }
    VR_CST_Next();
};

void() VR_CrushTest_Frame =
{
    entity p = VR_Player();
    if(vr_cst_state == 0)
    {
        float req = cvar_hget(cvarh_vr_crush_test);
        if(!req || !p)
        {
            return;
        }
        cvar_set("vr_crush_test", "0");
        if(req == 1)
        {
            VR_CST_Begin(p, 1, 6);
        }
        else if(req >= 2 && req <= 7)
        {
            VR_CST_Begin(p, req - 1, req - 1);
        }
        return;
    }
    vr_cst_frames = vr_cst_frames + 1;
    if(vr_cst_frames > VR_CST_GIVEUP)
    {
        VR_Test_Check(FALSE, sprintf("%s: timed out in state %g", VR_CST_Name(vr_cst_case), vr_cst_state));
        VR_CST_Next();
        return;
    }
    if(vr_cst_state == 1)
    {
        if(vr_cst_frames < 10)
        {
            return; // (its spawn done: its health set as it starts)
        }
        vector spot = VR_CST_Spot(vr_cst_case) + '0 0 24'; // (put back on its spot: it may have stepped off; the lift's: on it)
        if(vr_cst_case == 5)
        {
            spot_z = spot_z + 16;
        }
        vr_cst_g.velocity = '0 0 0';
        setorigin(vr_cst_g, spot);
        T_Damage(vr_cst_g, vr_cst_g, p, vr_cst_g.health + 1); // (no knock: it dies where it is put)
        vr_cst_state = 2;
        vr_cst_frames = 0;
        return;
    }
    if(vr_cst_state == 2)
    {
        vector m = (vr_cst_g.absmin + vr_cst_g.absmax) * 0.5;
        vr_cst_still = (vlen(m - vr_cst_mid) < 0.6) ? vr_cst_still + 1 : 0;
        vr_cst_mid = m;
        if(isragdoll(vr_cst_g) && (vr_cst_still >= 36))
        {
            VR_CST_Doors();
        }
        return;
    }
    if(vr_cst_state == 3)
    {
        // (Every mover stopped: SUB_CalcMoveDone zeroes its velocity; a gibbed body judged at once.)
        float moving = FALSE;
        for(entity e = find(world, classname, "func_wall"); e; e = find(e, classname, "func_wall"))
        {
            if(e.velocity != '0 0 0')
            {
                moving = TRUE;
            }
        }
        if(vr_crush_gibs != vr_cst_gibs0)
        {
            VR_CST_Judge();
            return;
        }
        if((vr_cst_frames < 3) || moving)
        {
            return;
        }
        vr_cst_state = 4; // (then a while with the doors shut on it, or resting on the stopped lift)
        vr_cst_frames = 0;
        return;
    }
    // (Shut: the physics' steps after the brushes stop see a squeeze through (vr_ragdoll_crush_time, 2 frames at 72 Hz):
    // 12 frames; the lift: half a second resting on it.)
    if((vr_cst_state == 4) && ((vr_crush_gibs != vr_cst_gibs0) || (vr_cst_frames >= ((vr_cst_case == 5) ? 36 : 12))))
    {
        VR_CST_Judge();
    }
};
#endif
