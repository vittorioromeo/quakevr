// vr_sightalign_table.inc -- the sight lines of the guns without painted sights (vr_sightalign.cpp): model, rear, front
// (model units, as the frames' vertices). A line on the model's middle, parallel to its barrel (its x), from above the
// middle of the fist to the muzzle, 0.05 over the highest part of the mesh between (Misc/quakevr/sightline_table.py); the
// grapple's ends before its claws, the laser cannon's runs along its barrel (below the handle and frame).
// The grunts' burst gun and the enforcers' rifle: their modelled sights (make_enemyguns.py: the rear ears' tops and the
// post's top, level with them), the rifle's zeroed at 10 m.
{"progs/v_grpple.mdl", {8.09f, 0.f, 8.83f}, {20.00f, 0.f, 8.83f}},
    {"progs/v_nail.mdl", {-2.05f, 0.f, 6.08f}, {20.21f, 0.f, 6.08f}},
    {"progs/v_lava.mdl", {-2.05f, 0.f, 6.08f}, {20.21f, 0.f, 6.08f}},
    {"progs/v_nail2.mdl", {2.46f, 0.f, 7.66f}, {40.08f, 0.f, 7.66f}},
    {"progs/v_lava2.mdl", {2.46f, 0.f, 7.66f}, {40.08f, 0.f, 7.66f}},
    {"progs/v_rock.mdl", {-1.32f, 0.f, 9.70f}, {30.80f, 0.f, 9.70f}},
    {"progs/v_multi.mdl", {-1.32f, 0.f, 9.76f}, {30.80f, 0.f, 9.76f}},
    {"progs/v_prox.mdl", {-1.58f, 0.f, 9.72f}, {30.79f, 0.f, 9.72f}},
    {"progs/v_rock2.mdl", {5.70f, 0.f, 10.70f}, {56.11f, 0.f, 10.70f}},
    {"progs/v_multi2.mdl", {5.70f, 0.f, 10.70f}, {56.11f, 0.f, 10.70f}},
    {"progs/v_laserg.mdl", {50.00f, 0.f, -7.86f}, {105.17f, 0.f, -7.86f}},
    {"progs/v_gruntgun.mdl", {-2.15f, 0.f, 11.600f}, {28.15f, 0.f, 11.600f}},
    {"progs/v_enfrifle.mdl", {6.30f, 0.f, 10.799f}, {23.00f, 0.f, 10.659f}},
    // The flare gun: its modelled sights (build_flaregun.py, the Body's frame), the rear notch's top (its cheeks' top)
    // and the front blade's top (raised level with them, 2026-11-06) on one line parallel to both bores.
    {"progs/v_flaregun.mdl", {1.15f, 0.f, 6.412f}, {11.75f, 0.f, 6.412f}},
    // The heavy revolver: its modelled sights (Misc/quakevr/models_src/revolver/README.md, the Body's frame): the rear
    // notch's top, the front blade's top, 2.12 over the bore.
    {"progs/v_revolver.mdl", {3.764f, 0.f, 9.178f}, {20.314f, 0.f, 9.178f}},
    // AD support: the centurion's plasma gun (vr_adgunart.cpp: the burst rifle with a capacitor drum on top, its rings' tops
    // at z 18.8 from x -2.4 to 17, and two cathode tubes standing to 18.2 ahead of it): learnt along its top the line lay
    // 0.05 over the drum, the eye on it and the ironsight's view all drum (his 2026-11-11 note: "the ADS button does
    // nothing"); over it by a clear unit, from the fist to the muzzle (#adv4: an older save's eliminator's, the same gun).
    {"progs/v_gruntgun.mdl#adv5", {4.98f, 0.f, 19.85f}, {33.15f, 0.f, 19.85f}},
    {"progs/v_gruntgun.mdl#adv4", {4.98f, 0.f, 19.85f}, {33.15f, 0.f, 19.85f}},
    // AD support: AD's crossbow (turned, vr_adguns.cpp): along its rail, just over the string's latch (measured on AD 1.80p1).
    {"progs/w_dcrossbow.mdl#gun0", {0.00f, 0.f, 4.39f}, {26.00f, 0.f, -0.64f}},
    {"progs/w_dcrossbow.mdl#gun", {0.00f, 0.f, 4.39f}, {26.00f, 0.f, -0.64f}},
