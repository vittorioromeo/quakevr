// Included by vr_rigstudio_strike.cpp inside its private namespace.
// vr_rigstudio_test_strikekeys (open the studio with a melee weapon: `vr_rigstudio monster_vr_grunt 13`; ends on
// `rigstudio strikekeys: N passed, M failed`): the Horizontal strike's keys. An in-between added halfway between the
// wind-up's and the blow's keys (the keys as blended at five times unchanged, the hand drawn there unchanged), edited
// (the weapon's goal moves with it: the game blends it), retimed (kept between its neighbours; undone), the blow's
// key retimed and put back (Default Time); the text saved and read back (the key exactly), the act's times unchanged
// (the blow lands when it did); removed (the blend back as it was), the removal undone and the text put back exactly.
struct KeysTest
{
    bool           on{false};
    int            step{0};
    int            waited{0};
    testkit::Tally tally;
    za::String     text0;
    float          times0[4]{};
    float          keys0[agpose::numPhases]{};
    float          sample[5]{};
    agpose::Key    blend0[5];
    int            phase{-1};
    glm::vec3      hand0{0.f}, hand1{0.f}, target0{0.f};
    float          keyT{0.f};
    int            undos{0};
    int            pose{agpose::Horizontal}; // (the Overhead where the Horizontal has in-between keys already)
    int            fitted0{0};
};
KeysTest ktest; // seat-shared: one Rig Studio window on the first seat

[[nodiscard]] float keyDiff(const agpose::Key& a, const agpose::Key& b)
{
    float most = 0.f;
    for (int p = 0; p < agpose::Time; p++)
    {
        most = za::max(most, glm::length(a.v[p] - b.v[p]));
    }
    return most;
}

[[nodiscard]] int keyCount()
{
    int n = 0;
    for (const bool h : sw().has)
    {
        n += h ? 1 : 0;
    }
    return n;
}

void testStrikeKeys_f()
{
    if (!st.open)
    {
        Cbuf_AddText("vr_rigstudio monster_vr_grunt 13\n"); // (its own enemy: a sword grunt)
    }
    ktest       = KeysTest{};
    ktest.on    = true;
    ktest.text0 = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
    Con_Printf("rigstudio strikekeys: begun\n");
}

void strikeKeysTestTick()
{
    if (!ktest.on)
    {
        return;
    }
    Studio::Swing&  s    = sw();
    testkit::Tally& t    = ktest.tally;
    const char*     name = "rigstudio strikekeys";
    ktest.waited++;
    const auto next = [&]()
    {
        ktest.step++;
        ktest.waited = 0;
    };
    const auto hand = [&]()
    {
        const glm::mat4 sm = spaceMatrix(st.note.space);
        return glm::vec3{sm * glm::vec4{st.note.placed.hand[0].pos, 1.f}};
    };
    const auto blendMoved = [&]()
    {
        float most = 0.f;
        for (int i = 0; i < 5; i++)
        {
            most = za::max(most,
                           keyDiff(agpose::keyAt(st.pdKind, st.pdClass, st.pdPose, actTimes(), ktest.sample[i]),
                                   ktest.blend0[i]));
        }
        return most;
    };
    if (ktest.waited > 72 * 20)
    {
        t.check(false, name, va("timed out (step %d)", ktest.step));
        ktest.step = 99;
    }
    switch (ktest.step)
    {
        case 0: // the Horizontal strike held by Play (the subject's kind and class)
            if (st.subject <= 0 || st.subjKind < 0 || st.subjClass < 0 || !noteFreshNow())
            {
                break;
            }
            st.pdKind  = st.subjKind;
            st.pdClass = st.subjClass;
            st.pdPose  = ktest.pose;
            st.pdPhase = 0;
            Cvar_SetValueQuick(&vr_rigstudio_onion, 0.f);
            st.showPoseData = true;
            frameSelection();
            swingPlay();
            s.speed = 1.f;
            s.loop  = false;
            next();
            break;
        case 1:
            if (s.timed && s.heldPose == ktest.pose && !s.playing && ktest.waited > 2)
            {
                if (keyCount() != agpose::numPhases && ktest.pose == agpose::Horizontal)
                {
                    // (its Horizontal has in-between keys, the shipped sword's: the Overhead's named three)
                    ktest.pose   = agpose::Overhead;
                    ktest.step   = 0;
                    ktest.waited = 0;
                    break;
                }
                t.check(keyCount() == agpose::numPhases, name, va("the strike's keys: %d (want the named 3)", keyCount()));
                for (int i = 0; i < 4; i++)
                {
                    ktest.times0[i] = s.times[i];
                }
                for (int k = 0; k < agpose::numPhases; k++)
                {
                    ktest.keys0[k] = s.keys[k];
                }
                const float a = s.keys[0], b = s.keys[1];
                const float at[5] =
                    {a + (b - a) * 0.2f, a + (b - a) * 0.4f, a + (b - a) * 0.5f, a + (b - a) * 0.7f, (b + s.keys[2]) * 0.5f};
                for (int i = 0; i < 5; i++)
                {
                    ktest.sample[i] = at[i];
                    ktest.blend0[i] = agpose::keyAt(st.pdKind, st.pdClass, st.pdPose, actTimes(), at[i]);
                }
                Con_Printf("rigstudio strikekeys: %s, class %d: times %.3f %.3f %.3f %.3f, keys %.4f %.4f %.4f\n",
                           agpose::poseName(st.pdClass, st.pdPose),
                           st.pdClass,
                           s.times[0],
                           s.times[1],
                           s.times[2],
                           s.times[3],
                           s.keys[0],
                           s.keys[1],
                           s.keys[2]);
                strikeSetTime(ktest.sample[2]); // (halfway between the wind-up's and the blow's keys)
                next();
            }
            break;
        case 2: // an in-between added there: nothing changes
            if (ktest.waited == 12)
            {
                ktest.hand0   = hand();
                ktest.target0 = st.note.t.weapon[0].pos;
                ktest.fitted0 = agpose::swingFit().fitted;
                ktest.phase   = strikeAddKey();
                const bool ok = t.check(ktest.phase >= agpose::numPhases && keyCount() == agpose::numPhases + 1,
                                        name,
                                        va("added: phase %d, %d keys", ktest.phase, keyCount()));
                if (ok)
                {
                    const float kt = s.keys[ktest.phase];
                    t.check(za::abs(kt - ktest.sample[2]) < 0.002f && kt > s.keys[0] && kt < s.keys[1],
                            name,
                            va("at the playhead between its neighbours: %.4f (%.4f .. %.4f)", kt, s.keys[0], s.keys[1]));
                    const float moved = blendMoved();
                    t.check(moved < 0.06f, name, va("the blend unchanged at five times: %.4f at most", moved));
                }
                next();
            }
            break;
        case 3: // the hand drawn on it where it was; then the key edited: the hand with it
            if (ktest.waited == 12)
            {
                ktest.hand1    = hand();
                const float d  = glm::length(ktest.hand1 - ktest.hand0);
                const float dt = glm::length(st.note.t.weapon[0].pos - ktest.target0);
                t.check(d < 0.1f && dt < 0.1f,
                        name,
                        va("the hand drawn where it was before the add: %.3f units (its weapon's goal %.3f)", d, dt));
                if (agpose::isSwing(st.pdPose) && !agpose::isGunClass(st.pdClass))
                {
                    const agpose::SwingFit& fit = agpose::swingFit();
                    t.check(fit.fitted == ktest.fitted0 + 1 && fit.lastOff < 0.05f && fit.lastTurn < 0.5f,
                            name,
                            va("the added key fitted to the weapon on its straight way: %d fit, %.3f units and %.2f "
                               "degrees from where it was",
                               fit.fitted - ktest.fitted0,
                               fit.lastOff,
                               fit.lastTurn));
                }
                ktest.target0 = st.note.t.weapon[0].pos;
                const int c   = pickedCode(ktest.phase);
                pushPoseUndo(c);
                agpose::Key k = agpose::value(c);
                k.v[agpose::RPos].z += 8.f;
                agpose::set(c, k);
                next();
            }
            break;
        case 4:
            if (ktest.waited == 12)
            {
                // (the game's goal for the weapon, before the arm's IK and reach: QC's blend of the keys, whole on this one)
                const glm::vec3 dg = st.note.t.weapon[0].pos - ktest.target0;
                t.check(za::abs(dg.z - 8.f) < 0.3f && za::abs(dg.x) + za::abs(dg.y) < 0.3f,
                        name,
                        va("the edited in-between played: the weapon's goal moved %.2f %.2f %.2f (want 0 0 8; the hand %.2f, in "
                           "reach as it allows)",
                           dg.x,
                           dg.y,
                           dg.z,
                           glm::length(hand() - ktest.hand1)));
                Cbuf_AddText("screenshot\n");
                // retimed: 0.02 s on; then past the blow's key (kept before it), undone
                const float kt = s.keys[ktest.phase];
                strikeKeyTime(kt + 0.02f, true);
                t.check(za::abs(s.keys[ktest.phase] - (kt + 0.02f)) < 0.002f,
                        name,
                        va("retimed: %.4f (want %.4f)", s.keys[ktest.phase], kt + 0.02f));
                ktest.keyT = s.keys[ktest.phase];
                strikeKeyTime(s.keys[1] + 0.1f, true);
                t.check(s.keys[ktest.phase] < s.keys[1] && s.keys[ktest.phase] > s.keys[1] - 0.01f,
                        name,
                        va("dragged past the blow: kept before it (%.4f < %.4f)", s.keys[ktest.phase], s.keys[1]));
                undo();
                readKeyTimes();
                t.check(za::abs(s.keys[ktest.phase] - ktest.keyT) < 1e-4f, name, va("undone: %.4f", s.keys[ktest.phase]));
                // the blow's key retimed, then on its own place again
                st.pdPhase = 1;
                strikeKeyTime(ktest.keys0[1] + 0.01f, true);
                const float moved = s.keys[1];
                pushPoseUndo(pickedCode(1));
                agpose::clearKeyTime(pickedCode(1));
                readKeyTimes();
                t.check(za::abs(moved - ktest.keys0[1] - 0.01f) < 0.002f && za::abs(s.keys[1] - ktest.keys0[1]) < 1e-5f,
                        name,
                        va("the blow's key retimed %.4f, Default Time %.4f (was %.4f)", moved, s.keys[1], ktest.keys0[1]));
                st.pdPhase = ktest.phase;
                strikePark();
                next();
            }
            break;
        case 5: // the in-between's diamond dragged 0.02 s on by the mock mouse: picked, retimed, one undo step
            if (ktest.waited == 6)
            {
                const float len = strikeLength();
                const float x   = keysUi.barAt.x + keysUi.barW * s.keys[ktest.phase] / len;
                const float y   = keysUi.barAt.y + keysUi.barH * 0.25f;
                ktest.keyT      = s.keys[ktest.phase];
                ktest.undos     = static_cast<int>(st.undo.size());
                st.pdPhase      = 0; // (the press picks it)
                strikePark();
                mockLine(glm::vec2{x, y}, glm::vec2{x + keysUi.barW * 0.02f / len, y});
                next();
            }
            break;
        case 6:
            if (ktest.waited > 2 && !mockBusy())
            {
                const float moved = s.keys[ktest.phase] - ktest.keyT;
                t.check(za::abs(moved - 0.02f) < 0.004f && st.pdPhase == ktest.phase &&
                            static_cast<int>(st.undo.size()) == ktest.undos + 1,
                        name,
                        va("its diamond dragged: moved %.4f s (want 0.02), picked %d, %d undo steps",
                           moved,
                           st.pdPhase,
                           static_cast<int>(st.undo.size()) - ktest.undos));
                undo();
                readKeyTimes();
                t.check(za::abs(s.keys[ktest.phase] - ktest.keyT) < 1e-4f,
                        name,
                        va("the drag undone: %.4f", s.keys[ktest.phase]));
                strikeSetTime((s.keys[1] + s.keys[2]) * 0.5f);
                mockLine(keysUi.add, keysUi.add); // (Add Key at Playhead clicked)
                next();
            }
            break;
        case 7:
            if (ktest.waited > 2 && !mockBusy())
            {
                t.check(keyCount() == agpose::numPhases + 2 && st.pdPhase != ktest.phase && st.pdPhase >= agpose::numPhases,
                        name,
                        va("Add Key clicked: %d keys, picked %d", keyCount(), st.pdPhase));
                mockLine(keysUi.remove, keysUi.remove); // (Remove Key clicked: the one just added)
                next();
            }
            break;
        case 8:
            if (ktest.waited > 2 && !mockBusy())
            {
                t.check(keyCount() == agpose::numPhases + 1 && agpose::hasKey(pickedCode(ktest.phase)),
                        name,
                        va("Remove Key clicked: %d keys, the first in-between kept", keyCount()));
                st.pdPhase = ktest.phase;
                strikePark();
                next();
            }
            break;
        case 9: // saved and read back; the act's times as they were
            if (ktest.waited == 6)
            {
                const int         c      = pickedCode(ktest.phase);
                const agpose::Key before = agpose::value(c);
                const za::String  text{vr_agrunt_poses.string};
                Cvar_SetQuick(&vr_agrunt_poses, "");
                const bool gone = !agpose::hasKey(c);
                Cvar_SetQuick(&vr_agrunt_poses, text.cStr());
                const agpose::Key after = agpose::value(c);
                t.check(gone && agpose::hasKey(c) && ZA_MEMCMP(&before, &after, sizeof(before)) == 0,
                        name,
                        va("saved and read back: the key exactly (text %d chars)",
                           static_cast<int>(ZA_STRLEN(text.cStr()))));
                za::String dump;
                agpose::dumpText(dump);
                (void)agoffgrip::dumpText(dump); // (riggrip: the off hand's hotspots)
                t.check(ZA_STRSTR(dump.cStr(), va("%s, in-between", agpose::poseName(st.pdClass, st.pdPose))) != nullptr,
                        name,
                        "the dump's row names the in-between");
                bool same = true;
                for (int i = 0; i < 4; i++)
                {
                    same = same && s.times[i] == ktest.times0[i];
                }
                t.check(same, name, "the act's phases (its blow's time) unchanged by its keys");
                next();
            }
            break;
        case 10: // removed: the blend as it was; the removal undone; the text back
            if (ktest.waited == 6)
            {
                st.pdPhase         = ktest.phase;
                const bool removed = strikeRemoveKey();
                t.check(removed && keyCount() == agpose::numPhases && st.pdPhase < agpose::numPhases,
                        name,
                        va("removed: %d keys, picked %d", keyCount(), st.pdPhase));
                const float moved = blendMoved();
                t.check(moved < 1e-4f, name, va("the blend back as it was: %.5f", moved));
                st.pdPhase = 1;
                t.check(!strikeRemoveKey(), name, "a named key is never removed");
                undo();
                readKeyTimes();
                t.check(keyCount() == agpose::numPhases + 1, name, va("the removal undone: %d keys", keyCount()));
                Cvar_SetQuick(&vr_agrunt_poses, ktest.text0.cStr());
                readKeyTimes();
                t.check(keyCount() == agpose::numPhases && ZA_STRCMP(vr_agrunt_poses.string, ktest.text0.cStr()) == 0,
                        name,
                        "the text put back");
                next();
            }
            break;
        default:
            if (ktest.step >= 11)
            {
                s.on      = false;
                s.playing = false;
                ktest.on  = false;
                t.verdict(name);
            }
            break;
    }
}

// vr_rigstudio_test_swingpath <pose> [log] [bound] [gap]: the weapon's path over a strike as it is drawn (ROUND28
// "swings"). The subject held in the strike (Overhead 14 .. Backhand 17) is scrubbed from its start to its end a frame
// (1/72 s) a step, its keys' own times among the steps; at each the drawn weapon's hand and tip (meleeaudit::blade) are
// read in the subject's own space. Between each two keys (the act's start, its keys, its end): how far the tip and the
// hand leave one plane through the two ends (the best of the planes holding the chord: 0 for any path in one plane),
// how far the weapon's direction leaves the plane of its two end directions, the tip's travel and its largest step.
// Each stretch where the tip travels must stay within `bound` units of its plane as sent (0.75 if not given), and the
// drawn hand (the game's own arms: the Pose Keys tool) within `gap` units of its goal (4 if not given). `log`: an
// `SWP|` line a step (Misc/quakevr/meleeaudit/swingpath.py draws them). Ends `rigstudio swingpath: N passed, M failed`.
// For each in-between key (a strike's phases 3..9) it also prints how far the straight way would pass from the key's
// own pose without it (ROUND28 "swings3"): between its two neighbours, and between the named keys either side of it
// (every in-between key out): the hand's place (units) and the weapon's turn (degrees) where the way comes nearest.
struct PathTest
{
    bool                  on{false};
    int                   step{0};
    int                   waited{0};
    int                   pose{agpose::Overhead};
    int                   second{0}; // a second pose to measure after it (0 none)
    bool                  log{false};
    float                 bound{0.75f};
    float                 gapBound{4.f}; // the drawn hand from its goal (the arms: reach, limits, a frame behind)
    testkit::Tally        tally;
    za::Vector<float>     at;    // the steps' times
    za::Vector<glm::vec3> hands; // read at each (the subject's own space)
    za::Vector<glm::vec3> tips;
    za::Vector<glm::vec3> dirs;
    za::Vector<glm::vec3> goalTips; // the weapon's goal (the pose, before the arms place it): its tip, its direction
    za::Vector<glm::vec3> goalDirs;
    za::Vector<glm::vec3> goalHands; // (its hand and its edge: the in-between keys' report)
    za::Vector<glm::vec3> goalUps;
    za::Vector<int>       boundPhase;     // the stretches' ends' key phases (-1: the act's start, its end)
    float                 placedGap{0.f}; // the studio's placed weapon from its goal, at most (units)
    float                 drawnGap{0.f};  // the drawn weapon's hand from the goal's
    bool                  shot{false};    // a screenshot at the first key (log 2)
    za::Vector<float>     bounds;         // the stretches' ends: 0, the keys' times, the act's length
    int                   i{0};
};
PathTest ptest; // seat-shared: a test of the Rig Studio, one window on the first seat

// How far `p[from..to]` leave one plane holding the chord from the first to the last: the least, over those planes, of
// the largest distance. (No chord, under a unit: the largest distance from the first.)
[[nodiscard]] float offPlane(const za::Vector<glm::vec3>& p, int from, int to)
{
    const glm::vec3 a = p[static_cast<za::SizeT>(from)], b = p[static_cast<za::SizeT>(to)];
    const float     len  = glm::length(b - a);
    float           most = 0.f;
    if (len < 1.f)
    {
        for (int k = from; k <= to; k++)
        {
            most = za::max(most, glm::length(p[static_cast<za::SizeT>(k)] - a));
        }
        return most;
    }
    const glm::vec3 d  = (b - a) / len;
    const glm::vec3 e1 = glm::normalize(
        glm::cross(d, za::abs(d.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    const glm::vec3 e2    = glm::cross(d, e1);
    const auto      worst = [&](float phi)
    {
        const glm::vec3 n = e1 * za::cos(phi) + e2 * za::sin(phi);
        float           w = 0.f;
        for (int k = from; k <= to; k++)
        {
            w = za::max(w, za::abs(glm::dot(p[static_cast<za::SizeT>(k)] - a, n)));
        }
        return w;
    };
    constexpr float pi   = 3.14159265f;
    float           best = 1e9f, bestPhi = 0.f;
    for (int s = 0; s < 180; s++)
    {
        const float phi = static_cast<float>(s) * pi / 180.f;
        const float w   = worst(phi);
        if (w < best)
        {
            best    = w;
            bestPhi = phi;
        }
    }
    for (int s = -20; s <= 20; s++)
    {
        best = za::min(best, worst(bestPhi + static_cast<float>(s) * pi / 3600.f));
    }
    return best;
}

void testSwingPath_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio swingpath: open the studio with a melee weapon first (vr_rigstudio monster_vr_grunt 13)\n");
        testkit::verdict("rigstudio swingpath", 0, 1);
        return;
    }
    ptest      = PathTest{};
    ptest.on   = true;
    ptest.pose = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : agpose::Overhead;
    if (Cmd_Argc() > 1 && ZA_STRCHR(Cmd_Argv(1), ','))
    {
        ptest.second = Q_atoi(ZA_STRCHR(Cmd_Argv(1), ',') + 1); // (<pose>,<pose>: two strikes a run)
    }
    ptest.log  = Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) != 0;
    ptest.shot = Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) == 2;
    if (Cmd_Argc() > 3)
    {
        ptest.bound = static_cast<float>(Q_atof(Cmd_Argv(3)));
    }
    if (Cmd_Argc() > 4)
    {
        ptest.gapBound = static_cast<float>(Q_atof(Cmd_Argv(4)));
    }
    Con_Printf("rigstudio swingpath: begun\n");
}

void swingPathTestTick()
{
    if (!ptest.on)
    {
        return;
    }
    Studio::Swing&  s    = sw();
    testkit::Tally& t    = ptest.tally;
    const char*     name = "rigstudio swingpath";
    ptest.waited++;
    if (ptest.waited > 72 * 20)
    {
        t.check(false, name, va("timed out (step %d)", ptest.step));
        ptest.step = 99;
    }
    switch (ptest.step)
    {
        case 0:
            if (st.subject <= 0 || st.subjKind < 0 || st.subjClass < 0 || !noteFreshNow())
            {
                break;
            }
            st.pdKind  = st.subjKind;
            st.pdClass = st.subjClass;
            st.pdPose  = ptest.pose;
            st.pdPhase = 0;
            Cvar_SetValueQuick(&vr_rigstudio_onion, 0.f);
            st.showPoseData = true;
            // (Pose Keys: the game's own pose drawn; under another tool the arms ride the studio's pose's arm bones,
            // the weapon with them, 19-49 units from its goal: ROUND28 "swings2")
            st.tool     = Tool::PoseKeys;
            st.lastTool = Tool::PoseKeys; // (not "entered": the window's pose stays the strike's)
            swingPlay();
            s.speed      = 1.f;
            s.loop       = false;
            ptest.step   = 1;
            ptest.waited = 0;
            break;
        case 1:
            if (s.timed && s.heldPose == ptest.pose && ptest.waited > 2)
            {
                const float len = strikeLength();
                ptest.bounds.pushBack(0.f);
                ptest.boundPhase.pushBack(-1);
                for (int k = 0; k < agpose::maxStrikeKeys; k++)
                {
                    if (s.has[k] && s.keys[k] > 0.f && s.keys[k] < len)
                    {
                        za::SizeT at = ptest.bounds.size();
                        ptest.bounds.pushBack(s.keys[k]);
                        ptest.boundPhase.pushBack(k);
                        for (; at > 0 && ptest.bounds[at - 1] > ptest.bounds[at]; at--)
                        {
                            const float v            = ptest.bounds[at - 1];
                            ptest.bounds[at - 1]     = ptest.bounds[at];
                            ptest.bounds[at]         = v;
                            const int ph             = ptest.boundPhase[at - 1];
                            ptest.boundPhase[at - 1] = ptest.boundPhase[at];
                            ptest.boundPhase[at]     = ph;
                        }
                    }
                }
                ptest.bounds.pushBack(len);
                ptest.boundPhase.pushBack(-1);
                // (a frame a step, and each key's own time: the stretches' ends read exactly)
                za::SizeT nb = 1;
                for (float at = 0.f; at < len; at += frameStep)
                {
                    while (nb < ptest.bounds.size() && ptest.bounds[nb] <= at + 1e-4f)
                    {
                        if (ptest.bounds[nb] < at - 1e-4f || ptest.at.empty() || ptest.at.back() < ptest.bounds[nb] - 1e-4f)
                        {
                            ptest.at.pushBack(ptest.bounds[nb]);
                        }
                        nb++;
                    }
                    if (ptest.at.empty() || ptest.at.back() < at - 1e-4f)
                    {
                        ptest.at.pushBack(at);
                    }
                }
                for (; nb < ptest.bounds.size(); nb++)
                {
                    if (ptest.at.back() < ptest.bounds[nb] - 1e-4f)
                    {
                        ptest.at.pushBack(ptest.bounds[nb]);
                    }
                }
                Con_Printf("rigstudio swingpath: kind %d class %d pose %d (%s): times %.3f %.3f %.3f %.3f, %d keys, %d steps\n",
                           st.pdKind,
                           st.pdClass,
                           st.pdPose,
                           agpose::poseName(st.pdClass, st.pdPose),
                           s.times[0],
                           s.times[1],
                           s.times[2],
                           s.times[3],
                           static_cast<int>(ptest.bounds.size()) - 2,
                           static_cast<int>(ptest.at.size()));
                strikeSetTime(ptest.at[0]);
                ptest.i      = 0;
                ptest.step   = 2;
                ptest.waited = 0;
            }
            break;
        case 2:
            if (ptest.waited >= 4)
            {
                glm::vec3  hilt{0.f}, tip{0.f}, hand{0.f};
                const bool ok = meleeaudit::blade(st.subject, hilt, tip, &hand);
                glm::vec3  org{0.f};
                float      yaw = 0.f;
                {
                    const progs::ServerVm vm;
                    if (sv.active && st.subject > 0 && st.subject < sv.qcvm.num_edicts)
                    {
                        const edict_t* e = EDICT_NUM(st.subject);
                        org              = glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
                        yaw              = e->v.angles[1] * 3.14159265f / 180.f;
                    }
                }
                const float c = za::cos(yaw), sn = za::sin(yaw);
                const auto  own = [&](const glm::vec3& w)
                {
                    const glm::vec3 r = w - org;
                    return glm::vec3{r.x * c + r.y * sn, -r.x * sn + r.y * c, r.z};
                };
                if (!ok)
                {
                    t.check(false,
                            name,
                            va("no drawn weapon at %.3f s", static_cast<double>(ptest.at[static_cast<za::SizeT>(ptest.i)])));
                    ptest.step = 99;
                    break;
                }
                const glm::vec3 h = own(hand), tp = own(tip), hl = own(hilt);
                ptest.hands.pushBack(h);
                ptest.tips.pushBack(tp);
                ptest.dirs.pushBack(glm::normalize(tp - hl));
                // (the goal: the weapon's frame wanted, its tip as far along it as the drawn one's from its hand)
                const glm::mat4 sm = spaceMatrix(st.note.space);
                const glm::vec3 gh = own(glm::vec3{sm * glm::vec4{st.note.t.weapon[0].pos, 1.f}});
                const glm::vec3 gdw = glm::vec3{sm * glm::vec4{st.note.t.weapon[0].rot * glm::vec3{1.f, 0.f, 0.f}, 0.f}};
                const glm::vec3 gd = glm::normalize(glm::vec3{gdw.x * c + gdw.y * sn, -gdw.x * sn + gdw.y * c, gdw.z});
                const glm::vec3 gtip = gh + gd * glm::length(tp - h);
                ptest.goalTips.pushBack(gtip);
                ptest.goalDirs.pushBack(gd);
                {
                    const glm::vec3 guw = glm::vec3{sm * glm::vec4{st.note.t.weapon[0].rot * glm::vec3{0.f, 0.f, 1.f}, 0.f}};
                    ptest.goalHands.pushBack(gh);
                    ptest.goalUps.pushBack(
                        glm::normalize(glm::vec3{guw.x * c + guw.y * sn, -guw.x * sn + guw.y * c, guw.z}));
                }
                const glm::vec3 ph = own(glm::vec3{sm * glm::vec4{st.note.placed.weapon[0].pos, 1.f}});
                ptest.placedGap    = za::max(ptest.placedGap, glm::length(ph - gh));
                ptest.drawnGap     = za::max(ptest.drawnGap, glm::length(h - gh));
                if (ptest.shot && ptest.i > 0 && ptest.at[static_cast<za::SizeT>(ptest.i)] == ptest.bounds[1])
                {
                    Cbuf_AddText("screenshot\n");
                }
                if (ptest.log)
                {
                    Con_Printf("SWP|%d|%d|%d|%d|%.4f|%.3f %.3f %.3f|%.3f %.3f %.3f|%.3f %.3f %.3f|%.3f %.3f %.3f\n",
                               st.pdKind,
                               st.pdClass,
                               st.pdPose,
                               ptest.i,
                               static_cast<double>(ptest.at[static_cast<za::SizeT>(ptest.i)]),
                               static_cast<double>(h.x),
                               static_cast<double>(h.y),
                               static_cast<double>(h.z),
                               static_cast<double>(tp.x),
                               static_cast<double>(tp.y),
                               static_cast<double>(tp.z),
                               static_cast<double>(gh.x),
                               static_cast<double>(gh.y),
                               static_cast<double>(gh.z),
                               static_cast<double>(gtip.x),
                               static_cast<double>(gtip.y),
                               static_cast<double>(gtip.z));
                }
                ptest.i++;
                ptest.waited = 0;
                if (ptest.i >= static_cast<int>(ptest.at.size()))
                {
                    ptest.step = 3;
                    break;
                }
                strikeSetTime(ptest.at[static_cast<za::SizeT>(ptest.i)]);
            }
            break;
        case 3:
        {
            float worstAll = 0.f;
            for (za::SizeT b = 0; b + 1 < ptest.bounds.size(); b++)
            {
                int from = -1, to = -1;
                for (za::SizeT k = 0; k < ptest.at.size(); k++)
                {
                    if (from < 0 && ptest.at[k] >= ptest.bounds[b] - 1e-4f)
                    {
                        from = static_cast<int>(k);
                    }
                    if (ptest.at[k] <= ptest.bounds[b + 1] + 1e-4f)
                    {
                        to = static_cast<int>(k);
                    }
                }
                if (from < 0 || to <= from)
                {
                    continue;
                }
                const float tipOff  = offPlane(ptest.tips, from, to);
                const float goalOff = offPlane(ptest.goalTips, from, to);
                float       apart   = 0.f; // (the drawn weapon's direction from its goal's, at most)
                for (int k = from; k <= to; k++)
                {
                    apart = za::max(apart,
                                    (1.f / deg) * za::acos(za::clamp(glm::dot(ptest.dirs[static_cast<za::SizeT>(k)],
                                                                              ptest.goalDirs[static_cast<za::SizeT>(k)]),
                                                                     -1.f,
                                                                     1.f)));
                }
                const float handOff = offPlane(ptest.hands, from, to);
                const glm::vec3 da = ptest.dirs[static_cast<za::SizeT>(from)], db = ptest.dirs[static_cast<za::SizeT>(to)];
                const glm::vec3 n      = glm::cross(da, db);
                const float     turn   = (1.f / deg) * (za::acos(za::clamp(glm::dot(da, db), -1.f, 1.f)));
                float           dirOff = 0.f, travel = 0.f, stepMost = 0.f;
                for (int k = from; k <= to; k++)
                {
                    if (glm::length(n) > 0.05f)
                    {
                        dirOff = za::max(dirOff,
                                         (1.f / deg) *
                                             (za::asin(za::clamp(za::abs(glm::dot(ptest.dirs[static_cast<za::SizeT>(k)],
                                                                                  glm::normalize(n))),
                                                                 0.f,
                                                                 1.f))));
                    }
                    if (k > from)
                    {
                        const float d = glm::length(
                            ptest.tips[static_cast<za::SizeT>(k)] - ptest.tips[static_cast<za::SizeT>(k - 1)]);
                        travel += d;
                        stepMost = za::max(stepMost, d);
                    }
                }
                const float chord = glm::length(
                    ptest.tips[static_cast<za::SizeT>(to)] - ptest.tips[static_cast<za::SizeT>(from)]);
                Con_Printf(
                    "rigstudio swingpath: pose %d stretch %d (%.3f-%.3f s): tip off its plane %.2f, hand %.2f, "
                    "goal tip %.2f\n",
                    st.pdPose,
                    static_cast<int>(b),
                    static_cast<double>(ptest.bounds[b]),
                    static_cast<double>(ptest.bounds[b + 1]),
                    static_cast<double>(tipOff),
                    static_cast<double>(handOff),
                    static_cast<double>(goalOff));
                Con_Printf(
                    "rigstudio swingpath: pose %d stretch %d more: direction %.1f deg off a %.0f deg turn, travel %.1f, "
                    "chord %.1f, step %.2f, off goal %.0f deg\n",
                    st.pdPose,
                    static_cast<int>(b),
                    static_cast<double>(dirOff),
                    static_cast<double>(turn),
                    static_cast<double>(travel),
                    static_cast<double>(chord),
                    static_cast<double>(stepMost),
                    static_cast<double>(apart));
                if (chord >= 2.f)
                {
                    // (the weapon as sent: the one the hit, the parry, the tell and the clients' arms read. The drawn
                    // one is the arms' answer to it: their reach and their wrists' limits can hold it a little off)
                    worstAll = za::max(worstAll, goalOff);
                    t.check(goalOff <= ptest.bound,
                            name,
                            va("stretch %d: the tip as sent leaves its plane by %.2f units (at most %.2f; drawn %.2f)",
                               static_cast<int>(b),
                               static_cast<double>(goalOff),
                               static_cast<double>(ptest.bound),
                               static_cast<double>(tipOff)));
                }
            }
            {
                // (the in-between keys: the straight way without each, against the key's own pose)
                const auto poseAt = [&](za::SizeT b, agpose::SwingPose& out)
                {
                    for (za::SizeT k = 0; k < ptest.at.size(); k++)
                    {
                        if (za::abs(ptest.at[k] - ptest.bounds[b]) <= 1e-4f)
                        {
                            out = agpose::SwingPose{ptest.goalHands[k], ptest.goalDirs[k], ptest.goalUps[k]};
                            return true;
                        }
                    }
                    return false;
                };
                const auto frame = [](const agpose::SwingPose& p)
                {
                    const glm::vec3 f = glm::normalize(p.fw);
                    const glm::vec3 u = glm::normalize(p.up - f * glm::dot(p.up, f));
                    return glm::mat3{f, glm::cross(u, f), u};
                };
                const auto passes = [&](za::SizeT a, za::SizeT k, za::SizeT b, float& place, float& turn)
                {
                    agpose::SwingPose pa, pk, pb;
                    if (!poseAt(a, pa) || !poseAt(k, pk) || !poseAt(b, pb))
                    {
                        return false;
                    }
                    place = 1e9f;
                    turn  = 0.f;
                    // (where the way comes nearest: the hand's distance and the turn weighed as the game weighs them,
                    // a point 30 units along the weapon)
                    float best = 1e9f;
                    for (int i = 0; i <= 200; i++)
                    {
                        const agpose::SwingPose w = agpose::swingAt(pa, pb, static_cast<float>(i) / 200.f);
                        const glm::mat3         r = frame(w) * glm::transpose(frame(pk));
                        const float ang = za::acos(za::clamp((r[0][0] + r[1][1] + r[2][2] - 1.f) * 0.5f, -1.f, 1.f));
                        const float d   = glm::length(w.pos - pk.pos);
                        if (d + ang * 30.f < best)
                        {
                            best  = d + ang * 30.f;
                            place = d;
                            turn  = ang / deg;
                        }
                    }
                    return true;
                };
                for (za::SizeT b = 1; b + 1 < ptest.bounds.size(); b++)
                {
                    if (ptest.boundPhase[b] < 3)
                    {
                        continue;
                    }
                    za::SizeT na = b - 1, nb = b + 1;
                    while (na > 0 && ptest.boundPhase[na] >= 3)
                    {
                        na--;
                    }
                    while (nb + 1 < ptest.bounds.size() && ptest.boundPhase[nb] >= 3)
                    {
                        nb++;
                    }
                    float p1 = 0.f, t1 = 0.f, p2 = 0.f, t2 = 0.f;
                    if (passes(b - 1, b, b + 1, p1, t1) && passes(na, b, nb, p2, t2))
                    {
                        Con_Printf(
                            "rigstudio swingpath: midkey kind %d class %d pose %d phase %d at %.3f s: without it, between "
                            "its neighbours (%.3f, %.3f s) the way passes %.2f units %.1f deg from it; between the named "
                            "keys (%.3f, %.3f s) %.2f units %.1f deg\n",
                            st.pdKind,
                            st.pdClass,
                            st.pdPose,
                            ptest.boundPhase[b],
                            static_cast<double>(ptest.bounds[b]),
                            static_cast<double>(ptest.bounds[b - 1]),
                            static_cast<double>(ptest.bounds[b + 1]),
                            static_cast<double>(p1),
                            static_cast<double>(t1),
                            static_cast<double>(ptest.bounds[na]),
                            static_cast<double>(ptest.bounds[nb]),
                            static_cast<double>(p2),
                            static_cast<double>(t2));
                    }
                }
            }
            t.check(ptest.drawnGap <= ptest.gapBound,
                    name,
                    va("pose %d: the drawn weapon's hand stays within %.1f units of its goal (%.2f at most)",
                       st.pdPose,
                       static_cast<double>(ptest.gapBound),
                       static_cast<double>(ptest.drawnGap)));
            Con_Printf(
                "rigstudio swingpath: kind %d class %d pose %d: worst off its plane %.2f; from the goal: placed %.1f, "
                "drawn %.1f\n",
                st.pdKind,
                st.pdClass,
                st.pdPose,
                static_cast<double>(worstAll),
                static_cast<double>(ptest.placedGap),
                static_cast<double>(ptest.drawnGap));
            ptest.placedGap = 0.f;
            ptest.drawnGap  = 0.f;
            ptest.at.clear();
            ptest.hands.clear();
            ptest.tips.clear();
            ptest.dirs.clear();
            ptest.goalTips.clear();
            ptest.goalDirs.clear();
            ptest.goalHands.clear();
            ptest.goalUps.clear();
            ptest.boundPhase.clear();
            ptest.bounds.clear();
            ptest.waited = 0;
            ptest.step   = ptest.second > 0 ? 0 : 99;
            ptest.pose   = ptest.second > 0 ? ptest.second : ptest.pose;
            ptest.second = 0;
            break;
        }
        default:
            strikePark();
            ptest.on = false;
            t.verdict(name);
            break;
    }
}
