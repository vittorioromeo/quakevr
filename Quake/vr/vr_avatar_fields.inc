// Wire order. QVR_CAL(name, scale, minimum, maximum, client input).
// Only the view evaluates the last argument. Holster entries are filled as a group.
QVR_CAL("height", 1000.f, 500, 2500, vr_height_calibration.value), // mm (the eyes' standing height, calibrated)
    QVR_CAL("seated", 1000.f, 0, 2500, vr_seated_height.value),    // mm (0: not measured)
    QVR_CAL("arm", 1000.f, 250, 2000, vr_body_arm_length.value),   // thousandths of the proportions of his height
    QVR_CAL("scale", 1000.f, 250, 4000, vr_world_scale.value),     // thousandths: how big he is in the world
    QVR_CAL("hand", 1.f, 0, 2, vr_handedness.value),               // 1 right-handed, 2 left-handed, 0 custom
    QVR_CAL("gadget", 1.f, 0, 1, vr_gadget_arm.value),             // the wrist gadget's arm: 0 left, 1 right
    QVR_CAL("gloves", 1.f, 0, 2, vr_gloves.value),                 // 0 none, 1 fingerless, 2 full
    QVR_CAL("hue", 1.f, 0, 360, vr_glove_hue.value),               // degrees
    QVR_CAL("sat", 255.f, 0, 255, vr_glove_saturation.value), QVR_CAL("light", 255.f, 0, 255, vr_glove_lightness.value),
    QVR_CAL("nails", 1.f, 0, 1, vr_nails.value), QVR_CAL("tone", 100.f, -100, 100, vr_skin_tone.value),
    QVR_CAL("body", 1.f, 0, 3, static_cast<float>(body::mode())), // (flat: full body)
    QVR_CAL("build", 1.f, 0, 3, vr_body_build.value), QVR_CAL("bracers", 1.f, 0, 1, vr_body_bracers.value),
    QVR_CAL("pauldrons", 1.f, 0, 1, vr_body_pauldrons.value),
    // His arms as his body poses them (Body Calibration's measurements with his tweaks: bodycal::ownArms; MP_PLAN B3c).
    QVR_CAL("upper", 10.f, 0, 600, arms.measuredCm[0]), // mm (0: not measured)
    QVR_CAL("fore", 10.f, 0, 600, arms.measuredCm[1]), QVR_CAL("tupper", 10.f, -500, 500, arms.tweakCm[0]), // mm
    QVR_CAL("tfore", 10.f, -500, 500, arms.tweakCm[1]),
    QVR_CAL("sback", 1000.f, -500, 500, arms.shoulderOffset.x), // mm from the model's
    QVR_CAL("sup", 1000.f, -500, 500, arms.shoulderOffset.y), QVR_CAL("sout", 1000.f, -500, 500, arms.shoulderOffset.z),
    QVR_CAL("srise", 10.f, -1800, 1800, arms.rise), // tenths of a degree
    QVR_CAL("sswing", 10.f, -1800, 1800, arms.swing),
    // His painted nails' colour (B6).
    QVR_CAL("nhue", 1.f, 0, 360, vr_nail_hue.value), QVR_CAL("nsat", 255.f, 0, 255, vr_nail_saturation.value),
    QVR_CAL("nlight", 255.f, 0, 255, vr_nail_lightness.value), QVR_CAL("ngloss", 255.f, 0, 255, vr_nail_gloss.value),
    // Seated play (his body posed as his own seated: no leg fit), a flat-screen player's body height, his pauldrons (B6b).
    QVR_CAL("sitting", 1.f, 0, 1, seated::active() ? 1.f : 0.f),
    QVR_CAL("flatheight", 1000.f, 1000, 2200, vr_flat_body_height.value), // mm
    QVR_CAL("pstyle", 1.f, 0, 2, vr_body_pauldron_style.value),
    QVR_CAL("psize", 100.f, 25, 400, vr_body_pauldron_size.value), // hundredths
    QVR_CAL("pfollow", 255.f, 0, 255, vr_body_pauldron_follow.value),
    QVR_CAL("pfwd", 1000.f, -500, 500, vr_body_pauldron_forward.value), // thousandths
    QVR_CAL("pout", 1000.f, -500, 500, vr_body_pauldron_out.value),
    QVR_CAL("pup", 1000.f, -500, 500, vr_body_pauldron_up.value),
    // (holstersync; his words 2026-11-23: "Other players' holster placement should be synced in multiplayer, they should
    // not all share the host's preferences") His holsters where his own placement puts them on his standing body
    // (body::standingHolsters: his offsets, Hotspots trims, body, build, height and seated layout all in it), filled by
    // fillOwnHolsters: "hk" 1 known (0: none yet, his copy wears the defaults), each holster's place in the frame of the
    // part that carries it (mm of the body), then the four on the body's plates (out, up: thousandths; clearance mm).
    QVR_CAL("hk", 1.f, 0, 1, 0.f),
#define QVR_CAL_AT(h)                                                                               \
    QVR_CAL("at" #h "x", 1000.f, -2000, 2000, 0.f), QVR_CAL("at" #h "y", 1000.f, -2000, 2000, 0.f), \
        QVR_CAL("at" #h "z", 1000.f, -2000, 2000, 0.f)
#define QVR_CAL_PLATE(h)                                                                                \
    QVR_CAL("po" #h "x", 1000.f, -1000, 1000, 0.f), QVR_CAL("po" #h "y", 1000.f, -1000, 1000, 0.f),     \
        QVR_CAL("po" #h "z", 1000.f, -1000, 1000, 0.f), QVR_CAL("pu" #h "x", 1000.f, -1000, 1000, 0.f), \
        QVR_CAL("pu" #h "y", 1000.f, -1000, 1000, 0.f), QVR_CAL("pu" #h "z", 1000.f, -1000, 1000, 0.f), \
        QVR_CAL("pc" #h, 1000.f, -1000, 1000, 0.f)
    QVR_CAL_AT(0), QVR_CAL_AT(1), QVR_CAL_AT(2), QVR_CAL_AT(3), QVR_CAL_AT(4), QVR_CAL_AT(5), QVR_CAL_PLATE(2),
    QVR_CAL_PLATE(3), QVR_CAL_PLATE(4), QVR_CAL_PLATE(5),
#undef QVR_CAL_AT
#undef QVR_CAL_PLATE
    // (mpsync, his item 11: a voice change was only this client's, and played every player's pain with it) His voice.
    QVR_CAL("voice", 1.f, 0, 1, vr_voice.value),
    QVR_CAL("sway", 100.f, 0, 100, vr_body_motion_vr.value), // hundredths (vrbody)
    QVR_CAL("hsway", 100.f, 0, 100, vr_body_holster_sway.value),
