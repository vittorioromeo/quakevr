// Included by vr_rigstudio_copy.cpp inside its private namespace.
// ---- vr_rigstudio_test_copy ----

void copyCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio_copy: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    cpy.t.c.check(ok);
}

void copyTestEnd()
{
    CopyTest& t = cpy.t;
    if (cpy.state == 1)
    {
        copyJobCancel();
    }
    if (cpy.state == 2)
    {
        copyJobApply(false);
    }
    Cvar_SetQuick(&vr_agrunt_poses, t.poses0.cStr());
    Cvar_SetQuick(&vr_agrunt_ik_stretch, t.stretch0.cStr());
    cpy.follow = true;
    copyClearTo();
    t.phase = -1;
    t.c.verdict("rigstudio_copy");
}

// The window's choices for a test's copy: From (kind, klass, pose), one target ticked.
void copyTestSetup(int kind, int klass, int pose, int what, unsigned parts, bool replace)
{
    cpy.follow  = false;
    cpy.kind    = kind;
    cpy.klass   = klass;
    cpy.pose    = pose;
    cpy.phase   = 0;
    cpy.what    = what;
    cpy.parts   = parts;
    cpy.mirror  = false;
    cpy.replace = replace;
    cpy.how     = HowEye;
    copyClearTo();
}

void copyTestTick()
{
    CopyTest& t = cpy.t;
    if (t.phase < 0)
    {
        return;
    }
    if (++t.wait > 6000)
    {
        copyCheck("the test's step", false, va("step %d never ended", t.phase));
        copyTestEnd();
        return;
    }
    using namespace agpose;
    constexpr unsigned arms = PartRight | PartLeft | PartTorso | PartTimes;
    const int          axe = code(0, Axe, Aim, 0), sword = code(0, Sword, Aim, 0), two = code(0, Melee2, Aim, 0);
    const auto         moved = [](int c, const glm::vec3& by, const glm::vec3& torso)
    {
        Key k = value(c);
        k.v[RPos] += by;
        k.v[Torso] += torso;
        set(c, k);
    };
    switch (t.phase)
    {
        case 0:
        {
            if (!st.open || st.subjKind < 0)
            {
                return;
            }
            t.poses0   = za::String{copyPosesText()};
            t.stretch0 = za::String{copyStretchText()};
            t.base     = qolStandInCount();
            // 1. his first example: the Ready pose from the axe to the sword, the same humanoid
            const Key twoWas = value(two), swordWas = value(sword);
            moved(axe, glm::vec3{1.f, 2.f, 3.f}, glm::vec3{0.f});
            const int undoWas = static_cast<int>(st.undo.size());
            copyTestSetup(0, Axe, Aim, WhatPose, arms, true);
            cpy.to[0][Sword] = true;
            const bool ran   = copyJobStart(true, false);
            copyCheck("Ready from Axe to Sword",
                      ran && cpy.state == 0 && copySameKey(value(sword), value(axe)) && !copySameKey(value(sword), swordWas),
                      va("the Sword's Ready is the Axe's (right hand %.2f %.2f %.2f)",
                         static_cast<double>(value(sword).v[RPos].x),
                         static_cast<double>(value(sword).v[RPos].y),
                         static_cast<double>(value(sword).v[RPos].z)));
            copyCheck("Two-Handed Melee untouched", copySameKey(value(two), twoWas, 0.0001f), "its Ready as it was");
            copyCheck("one undo step",
                      static_cast<int>(st.undo.size()) == undoWas + 1,
                      va("%d more", static_cast<int>(st.undo.size()) - undoWas));
            undo();
            copyCheck("undone", copySameKey(value(sword), swordWas, 0.0001f), "the Sword's Ready back");
            // 2. his second: one Ready pose to every one-handed melee class of the humanoid
            copyTestSetup(0, Axe, Aim, WhatPose, arms, true);
            copyPickOneHanded();
            (void)copyJobStart(true, false);
            copyCheck("Ready to all one-handed melee",
                      copySameKey(value(sword), value(axe)),
                      "every one-handed class the grunt holds is the Axe's");
            // 3. a key in his config (the Sword's, just written) is kept unless Replace is ticked; a target with only
            // a shipped pose of its own is replaced; the line beside Apply says so before; one undo restores both
            moved(axe, glm::vec3{-2.f, 0.f, 1.f}, glm::vec3{0.f});
            const Key swordMine = value(sword);
            copyTestSetup(0, Axe, Aim, WhatPose, arms, false);
            cpy.how = HowNumbers;
            copyRefreshInfo();
            int rowKind = -1, rowClass = -1, row = -1;
            for (int k = 0; k < copyKindCount() && row < 0; k++)
            {
                for (const int c : classOrder)
                {
                    const int d = copyTargetOf(axe, k, c, WhatPose, false);
                    if (d >= 0 && d != editTarget(sword) && cpy.info[k][c].holds && shippedOwn(d) && !tuned(d) &&
                        !copySameKey(value(d), value(axe)))
                    {
                        rowKind  = k;
                        rowClass = c;
                        row      = d;
                        break;
                    }
                }
            }
            const Key rowWas = row >= 0 ? value(row) : Key{};
            cpy.to[0][Sword] = true;
            if (row >= 0)
            {
                cpy.to[rowKind][rowClass] = true;
            }
            const CopyCount n3    = copyCount();
            const int       undo3 = static_cast<int>(st.undo.size());
            copyCheck("the count before Apply",
                      row >= 0 && n3.changes == 1 && n3.keeps == 1 && n3.shipped == 1,
                      va("changes %d keys, keeps %d he tuned (%d over a shipped pose: %s, %s)",
                         n3.changes,
                         n3.keeps,
                         n3.shipped,
                         row >= 0 ? kindTitle(rowKind) : "none",
                         row >= 0 ? classTitle(rowClass) : "none"));
            (void)copyJobStart(true, false);
            int kept3 = 0, changed3 = 0, shipped3 = 0;
            for (const CopyCell& c : cpy.cells)
            {
                kept3 += c.kept;
                changed3 += c.keys;
                shipped3 += c.shipped;
            }
            copyCheck("a config key kept",
                      tuned(sword) && copySameKey(value(sword), swordMine, 0.0001f) && kept3 == 1,
                      "the Sword's own Ready as it was, counted kept");
            copyCheck("a shipped pose replaced",
                      row >= 0 && !copySameKey(value(row), rowWas, 0.0001f) && changed3 == 1 && shipped3 == 1 &&
                          (rowKind != 0 || copySameKey(value(row), value(axe))) &&
                          static_cast<int>(st.undo.size()) == undo3 + 1,
                      "the target with only a shipped pose has the copy, Replace not ticked, one undo step");
            undo();
            copyCheck("undo restores both",
                      row >= 0 && copySameKey(value(row), rowWas, 0.0001f) && !tuned(row) && shippedOwn(row) &&
                          copySameKey(value(sword), swordMine, 0.0001f) && tuned(sword),
                      "the shipped pose back and not in his config, the Sword's key his");
            copyTestSetup(0, Axe, Aim, WhatPose, arms, false);
            cpy.to[0][Sword] = true;
            cpy.replace      = true;
            (void)copyJobStart(true, false);
            copyCheck("Replace overwrites it", copySameKey(value(sword), value(axe)), "the Sword's Ready is the Axe's");
            // 4. only the torso
            moved(axe, glm::vec3{4.f, 0.f, 0.f}, glm::vec3{7.f, 0.f, 0.f});
            const Key swordWas4 = value(sword);
            copyTestSetup(0, Axe, Aim, WhatPose, PartTorso, true);
            cpy.to[0][Sword] = true;
            (void)copyJobStart(true, false);
            copyCheck("only the torso",
                      za::abs(value(sword).v[Torso].x - value(axe).v[Torso].x) < 0.011f &&
                          glm::length(value(sword).v[RPos] - swordWas4.v[RPos]) < 0.001f,
                      va("the torso's yaw %.1f, the right hand where it was", static_cast<double>(value(sword).v[Torso].x)));
            // 5. a strike with its times: an in-between key goes along
            Key between          = value(code(0, Axe, Overhead, 0));
            between.v[Time]      = glm::vec3{1.5f, 1.f, 0.f};
            between.v[RPos]      = between.v[RPos] + glm::vec3{0.f, 0.f, 2.f};
            const int axeBetween = code(0, Axe, Overhead, 3), swordBetween = code(0, Sword, Overhead, 3);
            set(axeBetween, between);
            copyTestSetup(0, Axe, Overhead, WhatPose, arms, true);
            cpy.to[0][Sword] = true;
            (void)copyJobStart(true, false);
            copyCheck("a strike with its times",
                      hasKey(axeBetween) && hasKey(swordBetween) && copySameKey(value(swordBetween), value(axeBetween)) &&
                          copySameKey(value(code(0, Sword, Overhead, 1)), value(code(0, Axe, Overhead, 1))),
                      va("the Sword's Overhead has the Axe's in-between key at %.2f",
                         static_cast<double>(value(swordBetween).v[Time].x)));
            // 6. mirrored: the fists' guard, left and right swapped
            const int guard = code(0, Fists, Aim, 0);
            Key       g     = value(guard);
            g.v[RPos]       = glm::vec3{1.f, -2.f, 3.f};
            g.v[LPos]       = glm::vec3{4.f, 5.f, 6.f};
            g.v[RTurn]      = glm::vec3{10.f, 20.f, 30.f};
            set(guard, g);
            const Key guardWas = value(guard);
            copyTestSetup(0, Fists, Aim, WhatPose, arms, true);
            cpy.mirror       = true;
            cpy.to[0][Fists] = true;
            (void)copyJobStart(true, false);
            const Key gm = value(guard);
            copyCheck("mirrored",
                      glm::length(gm.v[RPos] - glm::vec3{4.f, -5.f, 6.f}) < 0.02f &&
                          glm::length(gm.v[LPos] - glm::vec3{1.f, 2.f, 3.f}) < 0.02f &&
                          glm::length(gm.v[LTurn] - glm::vec3{-10.f, 20.f, -30.f}) < 0.02f &&
                          copySameKey(mirrored(mirrored(guardWas)), guardWas, 0.0001f),
                      va("the right fist at the left's place mirrored (%.1f %.1f %.1f)",
                         static_cast<double>(gm.v[RPos].x),
                         static_cast<double>(gm.v[RPos].y),
                         static_cast<double>(gm.v[RPos].z)));
            // 7. Ctrl+C, an edit, Ctrl+V: the key back
            const int screen[4] = {st.pdKind, st.pdClass, st.pdPose, st.pdPhase};
            st.pdKind           = 0;
            st.pdClass          = Axe;
            st.pdPose           = Aim;
            st.pdPhase          = 0;
            copyClipCopy();
            const Key copied = value(axe);
            moved(axe, glm::vec3{0.f, 6.f, 0.f}, glm::vec3{0.f});
            const bool pasted = copyClipPaste();
            st.pdKind         = screen[0];
            st.pdClass        = screen[1];
            st.pdPose         = screen[2];
            st.pdPhase        = screen[3];
            copyCheck("Ctrl+C, Ctrl+V", pasted && copySameKey(value(axe), copied), "the key on screen is the one copied");
            // 8. between humanoids, by eye: the grunt's rifle aimed, to the enforcer, the knight and the death knight
            t.before = za::String{copyPosesText()};
            t.cam    = st.cam;
            copyTestSetup(0, Gun, Aim, WhatPose, arms, true);
            copyPickEveryKind();
            const bool began = copyJobStart(false, false);
            copyCheck("a copy between humanoids runs on stand-ins",
                      began && cpy.state == 1,
                      va("%d poses to fit", static_cast<int>(cpy.eyeCells.size())));
            t.phase = began ? 1 : 99;
            t.wait  = 0;
            return;
        }
        case 1: // the preview ready
        {
            if (cpy.state == 1)
            {
                return;
            }
            int   measured = 0;
            float angle = 0.f, reach = 0.f;
            for (const CopyCell& c : cpy.cells)
            {
                measured += c.measured ? 1 : 0;
                angle = za::max(angle, c.angle);
                reach = za::max(reach, c.reach);
            }
            t.eyeAngle = angle;
            t.eyeReach = reach;
            copyCheck("by eye: every target measured",
                      cpy.state == 2 && measured == static_cast<int>(cpy.cells.size()) && measured >= 1,
                      va("%d of %d humanoids, the weapon within %.2f degrees, the hand within %.2f units",
                         measured,
                         static_cast<int>(cpy.cells.size()),
                         static_cast<double>(angle),
                         static_cast<double>(reach)));
            copyCheck("the preview's humanoids stand beside the subject",
                      qolStandInCount() > t.base,
                      va("%d stand-ins (%d before)", qolStandInCount(), t.base));
            // (the row framed: every stand-in on the screen, clear of its edges)
            int   seen = 0, standing = 0;
            float leftmost = 1.f, rightmost = 0.f;
            for (int i = 0; i < standInMost; i++)
            {
                const posestudio::Note* sn = qolStandInNote(i);
                if (!sn)
                {
                    continue;
                }
                standing++;
                glm::vec2 at{0.f};
                if (st.view.project(sn->space.origin, at) && st.view.w > 1.f)
                {
                    const float x = (at.x - st.view.x) / st.view.w;
                    leftmost      = za::min(leftmost, x);
                    rightmost     = za::max(rightmost, x);
                    seen += x > 0.03f && x < 0.97f ? 1 : 0;
                }
            }
            copyCheck("the whole row in view",
                      cpy.camSaved && standing >= 2 && seen == standing,
                      va("%d of %d stand-ins on screen, from %.2f to %.2f of its width",
                         seen,
                         standing,
                         static_cast<double>(leftmost),
                         static_cast<double>(rightmost)));
            copyJobApply(false);
            copyCheck("his view back after Discard",
                      !cpy.camSaved && glm::length(st.cam.focus - t.cam.focus) < 0.01f &&
                          za::abs(st.cam.dist - t.cam.dist) < 0.01f && za::abs(st.cam.yaw - t.cam.yaw) < 0.01f &&
                          za::abs(st.cam.pitch - t.cam.pitch) < 0.01f,
                      va("the camera %.0f units off its focus, as before", static_cast<double>(st.cam.dist)));
            copyCheck("Discard puts every key back",
                      !ZA_STRCMP(copyPosesText(), t.before.cStr()),
                      "vr_agrunt_poses as before the preview");
            // (the old fit, measured the same way)
            cpy.how = HowFitted;
            (void)copyJobStart(false, true);
            t.phase = 2;
            t.wait  = 0;
            return;
        }
        case 2: // the old fit measured
        {
            if (cpy.state == 1)
            {
                return;
            }
            float angle = 0.f, reach = 0.f;
            for (const CopyCell& c : cpy.cells)
            {
                angle = za::max(angle, c.angle);
                reach = za::max(reach, c.reach);
            }
            copyCheck("by eye is no worse than the old fit",
                      t.eyeAngle <= angle + 0.5f && t.eyeReach <= reach + 0.25f,
                      va("the old fit: the weapon within %.2f degrees, the hand within %.2f units (by eye %.2f, %.2f)",
                         static_cast<double>(angle),
                         static_cast<double>(reach),
                         static_cast<double>(t.eyeAngle),
                         static_cast<double>(t.eyeReach)));
            copyJobApply(false);
            // 9. applied: one undo step
            const int undoWas = static_cast<int>(st.undo.size());
            cpy.how           = HowEye;
            cpy.measureAll    = false;
            (void)copyJobStart(true, false);
            t.undoWas = undoWas;
            t.phase   = 3;
            t.wait    = 0;
            return;
        }
        case 3: // applied
        {
            if (cpy.state == 1)
            {
                return;
            }
            const bool changed = ZA_STRCMP(copyPosesText(), t.before.cStr()) != 0;
            copyCheck("Apply keeps the copy as one undo step",
                      cpy.state == 0 && changed && static_cast<int>(st.undo.size()) == t.undoWas + 1,
                      va("%d more undo steps", static_cast<int>(st.undo.size()) - t.undoWas));
            undo();
            copyCheck("undone", !ZA_STRCMP(copyPosesText(), t.before.cStr()), "vr_agrunt_poses as before the copy");
            t.phase = 4;
            t.wait  = 0;
            return;
        }
        case 4: // the stand-ins gone
            if (t.wait < 8)
            {
                return;
            }
            copyCheck("no humanoid left behind",
                      qolStandInCount() == t.base,
                      va("%d stand-ins (%d before)", qolStandInCount(), t.base));
            copyTestEnd();
            return;
        default:
            copyTestEnd();
            return;
    }
}

void copyTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_copy: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    cpy.t       = CopyTest{};
    cpy.t.phase = 0;
}
