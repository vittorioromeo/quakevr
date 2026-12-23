// Included by vr_rigstudio_qol.cpp inside its private namespace.
// ---- vr_rigstudio_test_qol ----

void tcheck(const char* what, bool ok, const char* text)
{
    Con_Printf("%s: %s: %s: %s\n", q.t.autofix ? "rigstudio_autofix" : "rigstudio_qol", what, text, ok ? "PASS" : "FAIL");
    q.t.c.check(ok);
}

void tend()
{
    q.t.phase     = -1;
    q.fix.testWay = 1.f;
    q.t.c.verdict(q.t.autofix ? "rigstudio_autofix" : "rigstudio_qol");
}

[[nodiscard]] bool sameKey(const agpose::Key& a, int code)
{
    const agpose::Key b = agpose::value(code);
    return !ZA_MEMCMP(&a, &b, sizeof(agpose::Key));
}

[[nodiscard]] float keyDist(const agpose::Key& a, const agpose::Key& b, int part)
{
    return glm::length(a.v[part] - b.v[part]);
}

[[nodiscard]] glm::quat turnOf(const glm::vec3& v)
{
    const float l = glm::length(v);
    return l < 1e-5f ? glm::quat{1.f, 0.f, 0.f, 0.f} : glm::angleAxis(l * deg, v / l);
}

[[nodiscard]] float turnDegrees(const glm::quat& a, const glm::quat& b)
{
    const glm::quat d = glm::normalize(b * glm::inverse(a));
    return 2.f * za::atan2(glm::length(glm::vec3{d.x, d.y, d.z}), za::abs(d.w)) / deg;
}

// The overlay's arm joints against the drawn model's (Pose Keys: the bones from the game's own pose).
void checkOverlay(char* text, int size, bool& ok)
{
    ok                          = false;
    const agarms::Placed& P     = st.note.placed;
    float                 worst = 0.f;
    int                   n     = 0;
    for (int s = 0; s < 2; s++)
    {
        glm::vec3 sh, el, ha;
        if (!hitreact::drawnArm(st.subject, s, sh, el, ha))
        {
            continue;
        }
        // (the overlay's elbow: the bone nearest the solved elbow among the posed pivots)
        float best = 1e9f;
        for (int b = 0; b < st.numBones; b++)
        {
            best = za::min(best, glm::length(toWorld(rigpose::apply(st.F[b], st.pivots[b])) - el));
        }
        worst = za::max(worst, best);
        n++;
    }
    (void)P;
    rigpose::Rigid F[maxBones];
    const bool     drawnOk = drawnSkeleton(F);
    q_snprintf(text,
               static_cast<size_t>(size),
               "%d arms, the overlay's nearest joint to each drawn elbow %.2f units off (drawn skeleton %s)",
               n,
               static_cast<double>(worst),
               drawnOk ? "kept" : "none");
    ok = n == 2 && worst < 1.f;
}

void autofixTestTick();
void solveTestTick();

void testTick()
{
    RigstudioQolTest& t = q.t;
    if (t.phase < 0)
    {
        return;
    }
    char text[300];
    if (++t.total > 72 * 240)
    {
        tcheck("the test", false, "timed out");
        tend();
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    if (t.autofix)
    {
        autofixTestTick();
        return;
    }
    switch (t.phase)
    {
        case 0: // the subject a shotgun grunt, the Pose Keys tool in Aim
            if (!noteFresh() || st.subjClass != agpose::Gun || st.subjKind != 0)
            {
                return;
            }
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.selected = false;
            st.pdPose       = agpose::Aim;
            st.pdPart       = 0;
            t.wait          = 40;
            t.phase         = 1;
            return;
        case 1: // the overlay follows the pose (his 11-30 words): its joints on the drawn arms
        {
            bool ok = false;
            checkOverlay(text, sizeof(text), ok);
            tcheck("Pose Keys overlay on the drawn arms", ok, text);
            t.code     = agpose::editTarget(curCode());
            t.key0     = agpose::value(t.code);
            t.undoSize = static_cast<int>(st.undo.size());
            // G, X twice (local: the key's forward), 2.5 typed, Enter
            const bool began = modalBegin(false);
            modalSetAxis(0);
            modalSetAxis(0);
            q_strlcpy(q.modal.typed, "2.5", sizeof(q.modal.typed));
            modalApply(q.modal.start, false);
            modalEnd(true);
            const agpose::Key k = agpose::value(t.code);
            const glm::vec3   d = k.v[agpose::RPos] - t.key0.v[agpose::RPos];
            q_snprintf(text,
                       sizeof(text),
                       "began %d, Right Place moved %.3f %.3f %.3f",
                       began ? 1 : 0,
                       static_cast<double>(d.x),
                       static_cast<double>(d.y),
                       static_cast<double>(d.z));
            tcheck("G X X 2.5: the key 2.5 forward", began && glm::length(d - glm::vec3{2.5f, 0.f, 0.f}) < 0.06f, text);
            tcheck("one undo step",
                   static_cast<int>(st.undo.size()) == t.undoSize + 1,
                   va("%d -> %d", t.undoSize, static_cast<int>(st.undo.size())));
            undo();
            tcheck("undone exactly", sameKey(t.key0, t.code), "Right Place as before");
            redo();
            tcheck("redone", keyDist(agpose::value(t.code), k, agpose::RPos) < 1e-4f, "Right Place moved again");
            undo();
            // G, Z, 3, Esc: nothing changed, no undo entry
            (void)modalBegin(false);
            modalSetAxis(2);
            q_strlcpy(q.modal.typed, "3", sizeof(q.modal.typed));
            modalApply(q.modal.start, false);
            modalEnd(false);
            tcheck("G Z 3 Esc: cancelled",
                   sameKey(t.key0, t.code) && static_cast<int>(st.undo.size()) == t.undoSize,
                   va("undo entries %d (were %d)", static_cast<int>(st.undo.size()), t.undoSize));
            t.wait  = settleFrames;
            t.phase = 2;
            return;
        }
        case 2: // R, Z local, 20 typed: the weapon's turn 20 degrees
        {
            const bool began = modalBegin(true);
            modalSetAxis(2);
            modalSetAxis(2);
            q_strlcpy(q.modal.typed, "20", sizeof(q.modal.typed));
            modalApply(q.modal.start, false);
            modalEnd(true);
            const float a = turnDegrees(turnOf(t.key0.v[agpose::RTurn]), turnOf(agpose::value(t.code).v[agpose::RTurn]));
            q_snprintf(text, sizeof(text), "began %d, Right Turn turned %.2f deg", began ? 1 : 0, static_cast<double>(a));
            tcheck("R Z Z 20: the weapon turned 20 degrees", began && za::abs(a - 20.f) < 0.3f, text);
            undo();
            // A nudge: Alt+Up's half unit up
            (void)nudge(glm::vec3{0.f, 0.f, 0.5f});
            const glm::vec3 d = agpose::value(t.code).v[agpose::RPos] - t.key0.v[agpose::RPos];
            q_snprintf(text,
                       sizeof(text),
                       "Right Place moved %.3f %.3f %.3f",
                       static_cast<double>(d.x),
                       static_cast<double>(d.y),
                       static_cast<double>(d.z));
            tcheck("nudge up 0.5", glm::length(d - glm::vec3{0.f, 0.f, 0.5f}) < 0.06f, text);
            undo();
            tcheck("nudge undone", sameKey(t.key0, t.code), "as before");
            // The key steps
            stepKey(1);
            const int p1 = st.pdPose, ph1 = st.pdPhase;
            stepKey(-1);
            tcheck("step key on and back",
                   (p1 != agpose::Aim || ph1 != 0) && st.pdPose == agpose::Aim && st.pdPhase == 0,
                   va("on: %s %d, back: %s", agpose::poseName(st.pdClass, p1), ph1, agpose::poseName(st.pdClass, st.pdPose)));
            // Snapshots: saved, the key changed, restored, undone
            saveSet("rigqol_test");
            agpose::Key k = t.key0;
            k.v[agpose::RPos].x += 3.f;
            agpose::set(t.code, k);
            (void)restoreSet("rigqol_test");
            tcheck("snapshot restored", sameKey(t.key0, t.code), "the key as saved");
            undo();
            tcheck("snapshot restore undone", keyDist(agpose::value(t.code), k, agpose::RPos) < 1e-4f, "the changed key back");
            agpose::set(t.code, t.key0);
            (void)dropSet("rigqol_test");
            // The ghost: the shipped key with the key 6 forward
            k = agpose::shippedValue(t.code);
            k.v[agpose::RPos].x += 6.f;
            agpose::set(t.code, k);
            q.ghost.source = 0;
            t.wait         = settleFrames;
            t.phase        = 3;
            return;
        }
        case 3:
            t.pos0 = st.note.placed.weapon[0].pos;
            ghostCapture();
            t.phase = 4;
            return;
        case 4:
            if (q.ghost.capture > 0)
            {
                return;
            }
            {
                const float d = glm::length(q.ghost.note.placed.weapon[0].pos - t.pos0);
                q_snprintf(text,
                           sizeof(text),
                           "have %d, its gun %.2f units from the subject's",
                           q.ghost.have ? 1 : 0,
                           static_cast<double>(d));
                tcheck("ghost of the shipped key captured", q.ghost.have && d > 3.f, text);
                q.ghost.ab = true;
                t.wait     = settleFrames;
                t.phase    = 5;
            }
            return;
        case 5:
        {
            const float d = glm::length(st.note.placed.weapon[0].pos - q.ghost.note.placed.weapon[0].pos);
            tcheck("A/B: the subject shows the ghost's key",
                   d < 0.5f,
                   va("its gun %.2f units from the ghost's", static_cast<double>(d)));
            q.ghost.ab = false;
            t.wait     = settleFrames;
            t.phase    = 6;
            return;
        }
        case 6:
        {
            const float d = glm::length(st.note.placed.weapon[0].pos - t.pos0);
            tcheck("A/B off: back to the key", d < 0.5f, va("its gun %.2f units from before", static_cast<double>(d)));
            // An unreachable key: the gun 30 forward
            agpose::Key k = t.key0;
            k.v[agpose::RPos].x += 30.f;
            agpose::set(t.code, k);
            q.holdSince = host_framecount;
            // (rigsolve: the verdict waits for the hands to stand, the arm's ease to the new key over: longer)
            t.wait  = settleFrames * 6;
            t.phase = 7;
            return;
        }
        case 7:
        {
            const Row* r      = rowOf(st.subjKind, st.subjClass, agpose::Aim, 0);
            char       d[200] = "none";
            if (r)
            {
                describe(*r, d, sizeof(d));
            }
            tcheck("Problems: the pushed-out key listed live", r && (r->flags & IssueReach) && r->live, d);
            t.undoSize = static_cast<int>(st.undo.size());
            fixStart();
            t.phase = 8;
            return;
        }
        case 8:
        {
            if (q.fix.i >= 0)
            {
                return;
            }
            const agpose::Key k     = agpose::value(t.code);
            const float       moved = k.v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "%s; the key now %.2f forward of before (was 30)",
                       q.fix.report,
                       static_cast<double>(moved));
            const Row* fr = rowOf(st.subjKind, st.subjClass, agpose::Aim, 0); // (Auto-Fix's own issues gone; a grip's may stay)
            tcheck("Auto-Fix: in reach, the least move",
                   !(fr && (fr->flags & (IssueReach | IssuePushed))) && moved < 25.f &&
                       st.note.placed.reach[0] < issueAt[0] + 0.1f,
                   text);
            undo();
            tcheck("Auto-Fix one undo step",
                   za::abs(agpose::value(t.code).v[agpose::RPos].x - t.key0.v[agpose::RPos].x - 30.f) < 0.011f &&
                       static_cast<int>(st.undo.size()) == t.undoSize,
                   "the key 30 forward again");
            agpose::set(t.code, t.key0);
            // Views: ortho, isolate, the part framed
            t.fov0 = r_refdef.fov_x;
            setOrtho(true);
            q.isolate = false;
            t.wait    = 4;
            t.phase   = 9;
            return;
        }
        case 9:
        {
            cvar_t* w = Cvar_FindVar("r_drawworld");
            q_snprintf(text,
                       sizeof(text),
                       "fov %.1f (was %.1f), r_drawworld %.0f",
                       static_cast<double>(r_refdef.fov_x),
                       static_cast<double>(t.fov0),
                       static_cast<double>(w ? w->value : -1.f));
            tcheck("ortho on: narrow, the room hidden", r_refdef.fov_x < 15.f && w && w->value == 0.f, text);
            setOrtho(false);
            t.wait  = 4;
            t.phase = 10;
            return;
        }
        case 10:
        {
            cvar_t* w = Cvar_FindVar("r_drawworld");
            tcheck("ortho off: as before",
                   za::abs(r_refdef.fov_x - t.fov0) < 0.5f && w && w->value != 0.f,
                   va("fov %.1f, r_drawworld %.0f",
                      static_cast<double>(r_refdef.fov_x),
                      static_cast<double>(w ? w->value : -1.f)));
            rigpose::Rigid f;
            const bool     framed = posePart(0, f) && framePart();
            tcheck("frame the picked part",
                   framed && glm::length(st.cam.focus - f.pos) < 0.01f && st.cam.dist <= 40.f,
                   "the focus on the right weapon");
            // The class picker: a pistol
            st.pdClass = agpose::Pistol;
            (void)equip(0, agpose::Pistol);
            t.wait  = 0;
            t.phase = 11;
            return;
        }
        case 11:
            if (st.subjClass != agpose::Pistol || st.subjKind != 0 || !noteFresh())
            {
                if (++t.wait > 900)
                {
                    tcheck("Class: Pistol equips a pistol", false, va("the subject's class %d", st.subjClass));
                    tend();
                }
                return;
            }
            tcheck("Class: Pistol equips the nail pistol",
                   st.choice.weapon == 29,
                   va("weapon %d (%s)", st.choice.weapon, toolgun::armed::codeName(st.choice.weapon)));
            stepClass(-1); // (back to the rifle: the shotgun)
            t.wait  = 0;
            t.phase = 12;
            return;
        case 12:
            if (st.subjClass != agpose::Gun || !noteFresh())
            {
                if (++t.wait > 900)
                {
                    tcheck("step class back to Rifle", false, va("the subject's class %d", st.subjClass));
                    tend();
                }
                return;
            }
            tcheck("step class back: Rifle, the shotgun", st.choice.weapon == 4, va("weapon %d", st.choice.weapon));
            // The Compare grid and a scan of the rifle's keys
            q.grid = true;
            scanStart(agpose::Gun);
            t.phase = 13;
            return;
        case 13:
            if (q.scanning)
            {
                return;
            }
            {
                int kinds = 0, rifles = 0;
                for (int i = 0; i < q.gridCount; i++)
                {
                    kinds += q.g[i].kind >= 0 ? 1 : 0;
                    rifles += q.g[i].klass == agpose::Gun ? 1 : 0;
                }
                q_snprintf(text,
                           sizeof(text),
                           "%d humanoids, %d told their kind, %d holding a rifle; %d keys measured, %d rows",
                           q.gridCount,
                           kinds,
                           rifles,
                           q.scanCount,
                           static_cast<int>(q.rows.size()));
                tcheck("Compare grid and scan",
                       q.gridCount >= 4 && rifles == q.gridCount && q.scanCount >= q.gridCount * 4,
                       text);
                if (!q.rows.empty())
                {
                    const Row r = q.rows[0];
                    jumpTo(r.kind, r.klass, r.pose, r.phase);
                    q.t.code = r.kind * 1000 + r.pose * 10 + r.phase;
                }
                q.grid  = false;
                t.wait  = 0;
                t.phase = 14;
            }
            return;
        case 14:
            if (q.jumpPose >= 0)
            {
                return;
            }
            if (q.rows.empty())
            {
                tcheck("jump to a row", true, "(no rows: nothing to jump to)");
            }
            else
            {
                tcheck("jump to a row",
                       st.pdKind == t.code / 1000 && st.pdPose == (t.code / 10) % 100,
                       va("now %s %s", agpose::kindTitle(st.pdKind), agpose::poseName(st.pdClass, st.pdPose)));
            }
            tcheck("the grid gone", q.gridCount == 0, va("%d left", q.gridCount));
            tcheck("the key put back", sameKey(t.key0, agpose::code(0, agpose::Gun, agpose::Aim, 0)), "Aim as it was");
            tend();
            return;
        default:
            tend();
            return;
    }
}

void rigstudioQolTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_qol: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    q.t       = RigstudioQolTest{};
    q.t.phase = 0;
}

/// ---- vr_rigstudio_test_autofix (rigauto2): the Problems window's triage, Auto-Fix's reach and off-hand fixes, its
// undo, a batch's preview and Apply ----

[[nodiscard]] bool listed(const Row* r)
{
    q.ordered = false;
    orderRows();
    for (int i : q.order)
    {
        if (&q.rows[i] == r)
        {
            return true;
        }
    }
    return false;
}

void fixOne(int kind, int klass, int pose, int phase)
{
    q.fix.jobs.clear();
    q.fix.jobs.pushBack(jobOf(kind, klass, pose, phase));
    fixBegin(false);
}

void autofixTestTick()
{
    RigstudioQolTest& t = q.t;
    char              text[300];
    const int         aim   = agpose::code(0, agpose::Gun, agpose::Aim, 0);
    const int         carry = agpose::code(0, agpose::Gun, agpose::Carry, 0);
    switch (t.phase)
    {
        case 0: // the subject a shotgun grunt, the Pose Keys tool in Aim; the triage on measures made by hand
        {
            if (!noteFresh() || st.subjClass != agpose::Gun || st.subjKind != 0)
            {
                return;
            }
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.selected = false;
            st.pdPose       = agpose::Aim;
            st.pdPart       = 0;
            q.fKind = q.fClass = q.fIssue = q.fGroup = -1;
            q.showSmall = q.showCosmetic = q.classOnly = false;
            q.rows.clear();
            float w[numIssues]{};
            w[0] = 3.f;
            record(0, agpose::Gun, agpose::Cast, 0, IssueReach, w, false);
            record(deathKnight, agpose::Gun, agpose::Cast, 0, IssueReach, w, false);
            tcheck("Cast listed only on the death knight",
                   !rowOf(0, agpose::Gun, agpose::Cast, 0) && rowOf(deathKnight, agpose::Gun, agpose::Cast, 0),
                   va("%d rows", static_cast<int>(q.rows.size())));
            record(0, agpose::Gun, agpose::Pickup, 0, IssueReach, w, false);
            record(0, agpose::Pistol, agpose::Pickup, 0, IssueReach, w, false);
            const Row* p = rowOf(0, agpose::Gun, agpose::Pickup, 0);
            tcheck("the shared Pickup: one row, its classes listed",
                   p && p == rowOf(0, agpose::Pistol, agpose::Pickup, 0) && p->numHits == 2 &&
                       agpose::classOf(p->owner) == agpose::sharedClass,
                   va("%d classes in it", p ? p->numHits : 0));
            int same = 0, own = 0;
            for (int c : agpose::gunCategories)
            {
                if (c != agpose::Gun)
                {
                    record(0, c, agpose::Aim, 0, IssueReach, w, false);
                    (agpose::sourceCode(agpose::code(0, c, agpose::Aim, 0)) == aim ? same : own)++;
                }
            }
            const Row* a = rowOf(0, agpose::Gun, agpose::Aim, 0);
            tcheck("the gun categories on the rifle's key listed once, in its row",
                   same == 0 || (a && a->numHits == same),
                   va("%d on the rifle's Aim, %d their own; the rifle's row %d classes", same, own, a ? a->numHits : 0));
            float s[numIssues]{};
            s[0] = 1.5f;
            record(1, agpose::Gun, agpose::Carry, 0, IssueReach, s, false);
            const Row* sm     = rowOf(1, agpose::Gun, agpose::Carry, 0);
            const bool hidden = !listed(sm);
            q.showSmall       = true;
            const bool shownS = listed(sm);
            q.showSmall       = false;
            tcheck("1.5 u short: small, hidden until Small is ticked",
                   sm && sm->tier == TierSmall && hidden && shownS,
                   va("tier %s", sm ? tierNames[sm->tier] : "none"));
            float z[numIssues]{};
            record(2, agpose::Gun, agpose::Carry, 0, 0u, z, false, true);
            const Row*    lg = rowOf(2, agpose::Gun, agpose::Carry, 0);
            const Summary su = summarize();
            tcheck("a let go listed apart, not a problem",
                   lg && lg->letGo && lg->flags == 0 && su.letGo == 1 && !listed(lg),
                   va("let go %d, keys with problems %d", su.letGo, su.keys));
            bool sorted = true;
            for (za::SizeT k = 1; k < q.order.size(); k++)
            {
                sorted = sorted && poseGroup(q.rows[q.order[k - 1]].pose) <= poseGroup(q.rows[q.order[k]].pose);
            }
            summaryText(su, text, sizeof(text));
            tcheck("sorted: the stances, the strikes, the rare poses", sorted && q.order.size() >= 3, text);
            {
                // (rigsolve4) Auto-Fix's "worse", by a row's own measures (reach, in the body, wrist)
                const auto worse = [](unsigned b, glm::vec3 bv, bool bLet, unsigned a, glm::vec3 av, bool aLet)
                {
                    float bw[numIssues]{}, aw[numIssues]{};
                    for (int k = 0; k < 3; k++)
                    {
                        bw[k] = bv[k];
                        aw[k] = av[k];
                    }
                    return fixWorse(b, bw, bLet, a, aw, aLet);
                };
                const glm::vec3 none{0.f};
                // (his Death Knight Sword Overhead wind-up: 2.8 u past its arm, 4.0 after)
                const bool grew = worse(IssueReach, {2.8f, 0.f, 0.f}, false, IssueReach, {4.f, 0.f, 0.f}, false);
                const bool gone = worse(IssuePushed | IssueWrist, {0.f, 0.8f, 6.3f}, false, 0u, none, false);
                // (the sum better, one listed measure larger)
                const bool one = worse(IssueReach | IssuePushed, {4.f, 0.6f, 0.f}, false, IssuePushed, {0.f, 1.2f, 0.f}, false);
                const bool less  = worse(IssueReach, {4.f, 0.f, 0.f}, false, IssueReach, {1.1f, 0.f, 0.f}, false);
                const bool let   = worse(0u, none, false, 0u, none, true);
                const bool fresh = worse(IssueReach, {3.f, 0.f, 0.f}, false, IssueWrist, {0.f, 0.f, 9.f}, false);
                tcheck("Auto-Fix's worse: a listed measure larger than before, a new issue, a hand let go; never a smaller one",
                       grew && !gone && one && !less && let && fresh,
                       va("2.8 -> 4.0 u %d, issues gone %d, one of two larger %d, 4.0 -> 1.1 u %d, let go %d, a new issue %d",
                          grew,
                          gone,
                          one,
                          less,
                          let,
                          fresh));
                // (rigsolve3's move for a hand too near its shoulder: out from it; one past its arm: towards it)
                posestudio::Note n;
                n.t.goal[1]          = agarms::Goal::Point;
                n.placed.shoulder[1] = glm::vec3{0.f, 8.f, 20.f};
                n.placed.wristAt[1]  = glm::vec3{4.f, 8.f, 20.f};
                n.placed.chest.pos   = glm::vec3{0.f, 0.f, 20.f};
                n.placed.reach[1]    = 0.8f;
                n.placed.tooNear[1]  = 0.8f;
                glm::vec3   by[2]{none, none};
                float       turned  = 0.f;
                const float m1      = fixMove(n, aim, agpose::Aim, turned, false, by);
                const float out1    = glm::dot(by[1], glm::normalize(n.placed.wristAt[1] - n.placed.shoulder[1]));
                n.placed.tooNear[1] = 0.f;
                const float m2      = fixMove(n, aim, agpose::Aim, turned, false, by);
                const float out2    = glm::dot(by[1], glm::normalize(n.placed.wristAt[1] - n.placed.shoulder[1]));
                tcheck("Auto-Fix's move: a hand 0.8 u too near its shoulder goes out from it, one past its arm towards it",
                       m1 > 0.8f && out1 > 0.8f && m2 > 0.8f && out2 < -0.8f,
                       va("too near: %.2f u out from the shoulder; past its arm: %.2f u",
                          static_cast<double>(out1),
                          static_cast<double>(out2)));
            }
            q.rows.clear();
            q.ordered = false;
            // A key out of reach: the gun 30 forward
            t.code        = aim;
            t.key0        = agpose::value(aim);
            t.key1        = agpose::value(carry);
            agpose::Key k = t.key0;
            k.v[agpose::RPos].x += 30.f;
            agpose::set(aim, k);
            q.holdSince = host_framecount;
            t.wait      = settleFrames * 2;
            t.phase     = 1;
            return;
        }
        case 1:
        {
            const Hit* h = hitOf(0, agpose::Gun, agpose::Aim, 0);
            // (rigsolve4: waited for, not counted on after a fixed 48 frames: the key's verdict comes once the hands
            // stand still, later since a moved goal is eased (swings4); at most 300 frames more)
            if (!(h && h->live && (h->flags & IssueReach)) && t.tries++ < 300)
            {
                return;
            }
            tcheck("the key out of reach listed live, big",
                   h && (h->flags & IssueReach) && h->live && tierOfFlags(h->flags, h->worst, nullptr) == TierBig,
                   va("reach %.2f", static_cast<double>(h ? h->worst[0] : 0.f)));
            t.undoSize = static_cast<int>(st.undo.size());
            fixOne(0, agpose::Gun, agpose::Aim, 0);
            t.phase = 2;
            return;
        }
        case 2:
        {
            if (q.fix.i >= 0 || q.fix.jobs.empty())
            {
                return;
            }
            const FixJob j     = q.fix.jobs[0];
            const float  moved = agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "%s, %d rounds, the key now %.2f forward of before (was 30), reach %.2f",
                       fixStatusNames[j.status],
                       j.rounds,
                       static_cast<double>(moved),
                       static_cast<double>(st.note.placed.reach[0]));
            tcheck("Auto-Fix: in reach by the miss itself, in few rounds",
                   j.status == FixDone && j.rounds <= 3 && moved < 25.f && st.note.placed.reach[0] < issueAt[0],
                   text);
            undo();
            tcheck("one undo step puts it back",
                   za::abs(agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x - 30.f) < 0.011f &&
                       static_cast<int>(st.undo.size()) == t.undoSize,
                   "the key 30 forward again");
            // The off hand off its grip: the second grip 14 forward along the gun (the hand slid back)
            agpose::Key g = t.key0;
            g.v[agpose::GripPos].x += 14.f;
            agpose::set(aim, g);
            q.holdSince = host_framecount;
            t.wait      = settleFrames * 2;
            t.phase     = 3;
            return;
        }
        case 3:
        {
            const Hit* h = hitOf(0, agpose::Gun, agpose::Aim, 0);
            tcheck("the off hand slid off its grip, listed",
                   h && (h->flags & IssueGrip),
                   va("slid %.2f, held %d", static_cast<double>(st.note.placed.slid), st.note.placed.held2 ? 1 : 0));
            t.undoSize = static_cast<int>(st.undo.size());
            fixOne(0, agpose::Gun, agpose::Aim, 0);
            t.phase = 4;
            return;
        }
        case 4:
        {
            if (q.fix.i >= 0 || q.fix.jobs.empty())
            {
                return;
            }
            const FixJob      j  = q.fix.jobs[0];
            const agpose::Key k  = agpose::value(aim);
            const float       gx = k.v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x - 14.f;
            const float       rp = keyDist(k, t.key0, agpose::RPos);
            q_snprintf(text,
                       sizeof(text),
                       "%s, %d rounds; Grip Place moved %.2f along the gun, Right Place %.2f; slid %.2f",
                       fixStatusNames[j.status],
                       j.rounds,
                       static_cast<double>(gx),
                       static_cast<double>(rp),
                       static_cast<double>(j.afterW[4]));
            tcheck("Auto-Fix: the off hand by its Grip Place, the gun left where it was",
                   (j.status == FixDone || j.status == FixBetter) && gx < -1.f && rp < 0.02f && !(j.after & IssueGrip),
                   text);
            undo();
            tcheck("one undo step puts it back",
                   za::abs(agpose::value(aim).v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x - 14.f) < 0.011f &&
                       static_cast<int>(st.undo.size()) == t.undoSize,
                   "the grip 14 forward again");
            // A batch: Carry and Aim both out of reach, each held (live rows), then Fix All Big in View's preview
            agpose::set(aim, t.key0);
            agpose::Key c = t.key1;
            c.v[agpose::RPos].x += 30.f;
            agpose::set(carry, c);
            q.rows.clear();
            st.pdPose   = agpose::Carry;
            q.holdSince = host_framecount;
            t.wait      = settleFrames * 2;
            t.phase     = 5;
            return;
        }
        case 5:
        {
            agpose::Key a = t.key0;
            a.v[agpose::RPos].x += 30.f;
            agpose::set(aim, a);
            st.pdPose   = agpose::Aim;
            q.holdSince = host_framecount;
            // (rigsolve3: the subject arrives at its Aim key: its second grip taken and settled before its row)
            t.wait  = arriveMost + arriveTake + arriveSettle + settleFrames * 2;
            t.phase = 6;
            return;
        }
        case 6:
        {
            const Summary su = summarize();
            tcheck("both keys listed big", su.bigAll == 2, va("%d big", su.bigAll));
            t.undoSize = static_cast<int>(st.undo.size());
            fixBig(true);
            t.phase = 7;
            return;
        }
        case 7:
        {
            if (q.fix.i >= 0)
            {
                return;
            }
            int done = 0;
            for (const FixJob& j : q.fix.jobs)
            {
                done += j.status == FixDone ? 1 : 0;
            }
            const float ax = agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            const float cx = agpose::value(carry).v[agpose::RPos].x - t.key1.v[agpose::RPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "%d keys, %d fixed; after the preview Aim %.2f and Carry %.2f forward (30 each), undo entries %d (were %d)",
                       static_cast<int>(q.fix.jobs.size()),
                       done,
                       static_cast<double>(ax),
                       static_cast<double>(cx),
                       static_cast<int>(st.undo.size()),
                       t.undoSize);
            tcheck("Fix All Big in View: both fixed, a preview (each key put back until Apply)",
                   q.fix.ready && q.fix.jobs.size() == 2 && done == 2 && za::abs(ax - 30.f) < 0.011f &&
                       za::abs(cx - 30.f) < 0.011f && static_cast<int>(st.undo.size()) == t.undoSize,
                   text);
            fixApply(true);
            const float ax2 = agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            const float cx2 = agpose::value(carry).v[agpose::RPos].x - t.key1.v[agpose::RPos].x;
            tcheck("Apply: both keys fixed, one undo step",
                   ax2 < 25.f && cx2 < 25.f && static_cast<int>(st.undo.size()) == t.undoSize + 1,
                   va("Aim %.2f, Carry %.2f forward", static_cast<double>(ax2), static_cast<double>(cx2)));
            undo();
            const float ax3 = agpose::value(aim).v[agpose::RPos].x - t.key0.v[agpose::RPos].x;
            const float cx3 = agpose::value(carry).v[agpose::RPos].x - t.key1.v[agpose::RPos].x;
            tcheck("one undo puts both back",
                   za::abs(ax3 - 30.f) < 0.011f && za::abs(cx3 - 30.f) < 0.011f,
                   va("Aim %.2f, Carry %.2f forward", static_cast<double>(ax3), static_cast<double>(cx3)));
            agpose::set(aim, t.key0);
            agpose::set(carry, t.key1);
            tcheck("the keys put back", sameKey(t.key0, aim) && sameKey(t.key1, carry), "Aim and Carry as they were");
            // (rigsolve4) A fix that makes it worse: the gun 30 forward, every move the wrong way
            agpose::Key k = t.key0;
            k.v[agpose::RPos].x += 30.f;
            agpose::set(aim, k);
            t.key1 = k;
            q.rows.clear();
            q.fix.testWay = -1.f;
            q.holdSince   = host_framecount;
            t.wait        = arriveMost + arriveTake + arriveSettle + settleFrames * 2;
            t.phase       = 8;
            return;
        }
        case 8:
        {
            const Hit* h = hitOf(0, agpose::Gun, agpose::Aim, 0);
            t.reach0     = h ? h->worst[0] : 0.f;
            t.undoSize   = static_cast<int>(st.undo.size());
            fixOne(0, agpose::Gun, agpose::Aim, 0);
            t.phase = 9;
            return;
        }
        case 9:
        {
            if (q.fix.i >= 0 || q.fix.jobs.empty())
            {
                return;
            }
            const FixJob j = q.fix.jobs[0];
            q_snprintf(text,
                       sizeof(text),
                       "%s, %d round%s, moved %.2f u the wrong way; the row's reach %.2f u before, %.2f after; the key %s",
                       fixStatusNames[j.status],
                       j.rounds,
                       j.rounds == 1 ? "" : "s",
                       static_cast<double>(j.moved),
                       static_cast<double>(t.reach0),
                       static_cast<double>(j.afterW[0]),
                       sameKey(t.key1, aim) ? "as it was" : "CHANGED");
            tcheck("Auto-Fix: a move that leaves the row's measure worse is put back, the key as it was (hand work)",
                   j.status == FixHand && j.rounds >= 1 && j.moved > 0.5f && t.reach0 > issueAt[0] &&
                       sameKey(t.key1, aim) && za::abs(j.afterW[0] - j.beforeW[0]) < 0.001f,
                   text);
            q.fix.testWay = 1.f;
            agpose::set(aim, t.key0);
            tend();
            return;
        }
        default:
            tend();
            return;
    }
}

void rigstudioAutofixTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_autofix: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    q.t         = RigstudioQolTest{};
    q.t.autofix = true;
    q.t.phase   = 0;
}

/// ---- vr_rigstudio_test_solve (rigsolve): the off hand's key never ahead of the hand; a far-off grip offset named
// as the cause, with its Reset; another hotspot in reach offered ----
// The subject a shotgun grunt (vr_rigstudio monster_vr_grunt 4), its Aim key. Ends `rigstudio_solve: N passed, M failed`.
struct SolveTest
{
    int            phase{-1}, wait{0}, total{0}, drags{0}, frames{0};
    bool           asDrawn{false};
    agpose::Key    key0;
    float          slid0{0.f}, x0{0.f}, oldWay{0.f}, dist{2.f};
    int            undo0{0};
    testkit::Tally c;
    float          trial{0.f};    // (rigsolve4: the other hotspot's slide as tried)
    bool           picked{false}; // ... picks0 taken
    za::String     picks0;        // ... vr_agrunt_offgrips before the test's picks
};
SolveTest       solveTest;        // seat-shared: the Rig Studio is one flat-screen window
rigpose::Rigid  solveDragFrom;    // seat-shared: ... a test drag's handle at its grab (world)
constexpr float offSlack = 0.25f; // (vr_posestudio.cpp offDrawnUnits: a hand this near its goal is on it)

void solveCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio_solve: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    solveTest.c.check(ok);
}

void solveEnd()
{
    SolveTest& t = solveTest;
    agpose::clearPreview();
    agpose::set(agpose::code(0, agpose::Gun, agpose::Aim, 0), t.key0);
    if (t.picked)
    {
        Cvar_SetQuick(&vr_agrunt_offgrips, t.picks0.cStr());
    }
    t.phase = -1;
    t.c.verdict("rigstudio_solve");
}

// One frame of a handle drag of the off hand's grip, `dist` units forward along the gun, held four frames, then let go.
// True once let go.
bool solveDrag(bool asDrawn)
{
    SolveTest&     t   = solveTest;
    const int      aim = agpose::code(0, agpose::Gun, agpose::Aim, 0);
    rigpose::Rigid f;
    if (t.frames == 0)
    {
        if (!posePart(12, f) || !posestudio::deskBegin(st.note, 12, aim, agpose::Aim, asDrawn))
        {
            return true;
        }
        t.frames = 1;
        return false;
    }
    if (t.frames <= 5)
    {
        // (the mouse: `dist` units along the gun from the grab's place, reached over four frames and held)
        rigpose::Rigid at = solveDragFrom;
        at.pos += partAxes(12) * glm::vec3{t.dist * za::min(1.f, static_cast<float>(t.frames) / 4.f), 0.f, 0.f};
        posestudio::deskDrag(st.note, at, glm::quat{1.f, 0.f, 0.f, 0.f});
        t.frames++;
        return false;
    }
    posestudio::deskEnd(true);
    (void)posestudio::deskSaid();
    t.frames    = 0;
    q.holdSince = host_framecount;
    return true;
}

void solveTestTick()
{
    SolveTest& t = solveTest;
    if (t.phase < 0)
    {
        return;
    }
    if (++t.total > 72 * 240)
    {
        solveCheck("the test", false, "timed out");
        solveEnd();
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    const int             aim = agpose::code(0, agpose::Gun, agpose::Aim, 0);
    const agarms::Placed& P   = st.note.placed;
    char                  text[400];
    switch (t.phase)
    {
        case 0: // the subject a shotgun grunt in Aim; his enforcer's values of 119020 on its grip offset
        {
            if (!noteFresh() || st.subjClass != agpose::Gun || st.subjKind != 0)
            {
                return;
            }
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.selected = false;
            st.pdPose       = agpose::Aim;
            st.pdPart       = 12;
            q.fKind = q.fClass = q.fIssue = q.fGroup = -1;
            q.showSmall = q.showCosmetic = q.classOnly = false;
            q.rows.clear();
            t.key0                = agpose::value(aim);
            agpose::Key k         = t.key0;
            k.v[agpose::GripPos]  = glm::vec3{25.87f, -1.55f, -4.f};
            k.v[agpose::GripTurn] = glm::vec3{-20.4f, 65.f, -30.8f};
            agpose::set(aim, k);
            q.holdSince = host_framecount;
            t.wait      = 200; // (the grip's dwell and ease, then the verdict's window)
            t.phase     = 1;
            return;
        }
        case 1: // listed by its cause, not as a reach or a let go; the Reset
        {
            const Row* r = rowOf(0, agpose::Gun, agpose::Aim, 0);
            describe(r ? *r : Row{}, text, sizeof(text));
            solveCheck("a grip offset 26 forward: the row names the offset, not the reach",
                       r && (r->flags & IssueFar) && !(r->flags & IssueGrip) && listed(r) && r->tier == TierBig &&
                           keyFar(r->owner) && strstr(text, "off-hand offset far off") && !P.held2,
                       text);
            t.undo0 = static_cast<int>(st.undo.size());
            resetFarGrip(aim);
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 2;
            return;
        }
        case 2:
        {
            const agpose::Key k = agpose::value(aim);
            const Row*        r = rowOf(0, agpose::Gun, agpose::Aim, 0);
            q_snprintf(text,
                       sizeof(text),
                       "grip offset now %.2f u, %.1f deg; the hand %s, slid %.2f; undo steps +%d",
                       static_cast<double>(glm::length(k.v[agpose::GripPos])),
                       static_cast<double>(glm::length(k.v[agpose::GripTurn])),
                       P.held2 ? "on its grip" : "off the gun",
                       static_cast<double>(P.slid),
                       static_cast<int>(st.undo.size()) - t.undo0);
            solveCheck("Reset: the offset zero, the hand back on its grip, the row gone, one undo step",
                       glm::length(k.v[agpose::GripPos]) < 0.001f && glm::length(k.v[agpose::GripTurn]) < 0.001f &&
                           P.held2 && (!r || !(r->flags & IssueFar)) && static_cast<int>(st.undo.size()) == t.undo0 + 1 &&
                           glm::length(k.v[agpose::RPos] - t.key0.v[agpose::RPos]) < 0.001f,
                       text);
            // The drags: the grip 14 forward (the hand slides back along the gun, still holding)
            agpose::Key s = t.key0;
            s.v[agpose::GripPos].x += 14.f;
            agpose::set(aim, s);
            q.holdSince = host_framecount;
            t.wait      = 120;
            t.phase     = 3;
            return;
        }
        case 3: // another hotspot in reach is offered (rigsolve4: by its trial), and its pick solves it
        {
            t.slid0       = P.slid;
            t.trial       = P.trials > 0 ? P.trialSlid[0] : -1.f;
            const int use = useGripFor(st.note, 0, agpose::Gun, agpose::Aim);
            q_snprintf(text,
                       sizeof(text),
                       "slid %.2f back, held %d; offered grip %d (hotspot %d tried: would take it %d, slid %.2f, reach %.2f)",
                       static_cast<double>(P.slid),
                       P.held2 ? 1 : 0,
                       use,
                       P.trials > 0 ? P.trialNth[0] : 0,
                       P.trials > 0 && P.trialTake[0] ? 1 : 0,
                       static_cast<double>(t.trial),
                       static_cast<double>(P.trials > 0 ? P.trialReach[0] : -1.f));
            solveCheck("14 forward: the hand slides back, and the shotgun's other hotspot (in reach) is offered",
                       P.held2 && P.slid > 2.f && use == 2,
                       text);
            t.picks0 = za::String{vr_agrunt_offgrips.string ? vr_agrunt_offgrips.string : ""};
            t.picked = true;
            gripPick(2, false);
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 20;
            return;
        }
        case 20: // ... the offered pick made: solved, as its trial told
        {
            const GripSpots g = gripSpots();
            q_snprintf(text,
                       sizeof(text),
                       "hotspot %d picked: the hand held %d, slid %.2f, reach %.2f (tried: slid %.2f)",
                       g.inEffect,
                       P.held2 ? 1 : 0,
                       static_cast<double>(P.slid),
                       static_cast<double>(P.reach[1]),
                       static_cast<double>(t.trial));
            solveCheck("the offered pick solves it, as its trial told: the hand on hotspot 2, no slide, in reach",
                       g.inEffect == 2 && P.held2 && P.slid <= issueAt[4] && P.reach[1] <= issueAt[0] &&
                           za::abs(P.slid - t.trial) < 0.5f,
                       text);
            // (the pick undone; hotspot 2 given a grip offset of its own, 14 forward too: there it would slide as well)
            undo();
            agoffgrip::setKeyGrip(aim, g.slot, 2, glm::vec3{14.f, 0.f, 0.f}, glm::vec3{0.f});
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 21;
            return;
        }
        case 21: // a hotspot that would not help is not offered
        {
            t.trial       = P.trials > 0 ? P.trialSlid[0] : -1.f;
            const int use = useGripFor(st.note, 0, agpose::Gun, agpose::Aim);
            q_snprintf(text,
                       sizeof(text),
                       "on hotspot %d slid %.2f back, held %d; hotspot %d tried: slid %.2f, would take it %d; offered grip %d",
                       gripSpots().inEffect,
                       static_cast<double>(P.slid),
                       P.held2 ? 1 : 0,
                       P.trials > 0 ? P.trialNth[0] : 0,
                       static_cast<double>(t.trial),
                       P.trials > 0 && P.trialTake[0] ? 1 : 0,
                       use);
            solveCheck("the other hotspot 14 forward too: tried, the hand would slide there as well: not offered",
                       gripSpots().inEffect == 1 && P.held2 && P.slid > 2.f && P.trials == 1 && P.trialNth[0] == 2 &&
                           t.trial > issueAt[4] && use == 0,
                       text);
            gripPick(2, false);
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 22;
            return;
        }
        case 22: // ... the pick made all the same: what the trial told
        {
            q_snprintf(text,
                       sizeof(text),
                       "hotspot %d picked: the hand held %d, slid %.2f back (tried: %.2f; on hotspot 1: %.2f)",
                       gripSpots().inEffect,
                       P.held2 ? 1 : 0,
                       static_cast<double>(P.slid),
                       static_cast<double>(t.trial),
                       static_cast<double>(t.slid0));
            solveCheck("that pick made all the same does what its trial told: the hand slid back there too",
                       gripSpots().inEffect == 2 && za::abs(P.slid - t.trial) < 0.5f && (!P.held2 || P.slid > issueAt[4]),
                       text);
            undo();
            Cvar_SetQuick(&vr_agrunt_offgrips, t.picks0.cStr()); // (hotspot 2's offset dropped: as before the test)
            q.holdSince = host_framecount;
            t.wait      = 200;
            t.phase     = 23;
            return;
        }
        case 23: // then three drags the old way (as Auto-Fix's own moves still are)
        {
            t.slid0   = P.slid;
            t.drags   = 0;
            t.frames  = 0;
            t.asDrawn = false;
            t.phase   = 4;
            return;
        }
        case 4:
        case 6:
        {
            if (t.frames == 0)
            {
                if (!posePart(12, solveDragFrom))
                {
                    solveCheck("the drag", false, "no grip offset handle on the subject");
                    solveEnd();
                    return;
                }
            }
            if (!solveDrag(t.asDrawn))
            {
                return;
            }
            t.wait = 40;
            if (++t.drags < 3)
            {
                return;
            }
            t.wait  = 120;
            t.phase = t.phase + 1;
            return;
        }
        case 5:
        {
            t.oldWay = agpose::value(aim).v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "the key %.2f forward of his after three drags of 2 (began at 14, the hand slid %.2f), the hand "
                       "now slid %.2f",
                       static_cast<double>(t.oldWay),
                       static_cast<double>(t.slid0),
                       static_cast<double>(P.slid));
            solveCheck("the old way: every drag against the arm's reach adds to the key, the hand where it was",
                       t.oldWay > 14.f + 5.5f && P.slid > t.slid0 + 5.f,
                       text);
            agpose::Key s = t.key0;
            s.v[agpose::GripPos].x += 14.f;
            agpose::set(aim, s);
            q.holdSince = host_framecount;
            t.drags     = 0;
            t.frames    = 0;
            t.asDrawn   = true;
            t.wait      = 120;
            t.phase     = 6;
            return;
        }
        case 7:
        {
            const float now = agpose::value(aim).v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x;
            q_snprintf(text,
                       sizeof(text),
                       "the key %.2f forward of his after three drags of 2 (began at 14, the hand then slid %.2f: its reach "
                       "%.2f), the hand now slid %.2f, held %d",
                       static_cast<double>(now),
                       static_cast<double>(t.slid0),
                       static_cast<double>(14.f - t.slid0),
                       static_cast<double>(P.slid),
                       P.held2 ? 1 : 0);
            solveCheck("a drag starts and ends where the hand is drawn: the key stays at the arm's reach",
                       now < 14.f - t.slid0 + 1.f && now > 14.f - t.slid0 - 1.5f && P.held2 && P.slid < 0.5f,
                       text);
            // (one long drag, 14 past the reach: where the old way left the hand off the gun and its handle gone)
            t.dist   = 14.f;
            t.frames = 0;
            t.phase  = 8;
            return;
        }
        case 8:
        {
            if (t.frames == 0 && !posePart(12, solveDragFrom))
            {
                solveCheck("the long drag", false, "no grip offset handle on the subject");
                solveEnd();
                return;
            }
            if (!solveDrag(true))
            {
                return;
            }
            t.wait  = 200;
            t.phase = 9;
            return;
        }
        case 9:
        {
            const float    now = agpose::value(aim).v[agpose::GripPos].x - t.key0.v[agpose::GripPos].x;
            rigpose::Rigid f;
            q_snprintf(text,
                       sizeof(text),
                       "the key %.2f forward of his (its reach %.2f), the hand slid %.2f, held %d, its handle %s",
                       static_cast<double>(now),
                       static_cast<double>(14.f - t.slid0),
                       static_cast<double>(P.slid),
                       P.held2 ? 1 : 0,
                       posePart(12, f) ? "there" : "GONE");
            solveCheck("one drag 14 past the reach: the hand still on the gun, its handle there, the key at its reach",
                       now < 14.f - t.slid0 + 1.f && P.held2 && P.slid < 0.5f && posePart(12, f),
                       text);
            // (in reach nothing is taken off: a drag of 2 back is 2 back)
            agpose::set(aim, t.key0);
            q.holdSince = host_framecount;
            t.wait      = 120;
            t.phase     = 10;
            return;
        }
        case 10:
        {
            rigpose::Rigid f;
            const bool     can = posePart(12, f) && posestudio::deskBegin(st.note, 12, aim, agpose::Aim);
            if (can)
            {
                f.pos += partAxes(12) * glm::vec3{-2.f, 0.f, 0.f};
                posestudio::deskDrag(st.note, f, glm::quat{1.f, 0.f, 0.f, 0.f});
                posestudio::deskEnd(true);
            }
            const glm::vec3 d = agpose::value(aim).v[agpose::GripPos] - t.key0.v[agpose::GripPos];
            q_snprintf(text,
                       sizeof(text),
                       "the key moved %.2f %.2f %.2f (the hand was slid %.2f at the grab)",
                       static_cast<double>(d.x),
                       static_cast<double>(d.y),
                       static_cast<double>(d.z),
                       static_cast<double>(P.slid));
            solveCheck("a hand in reach: a drag of 2 back moves the key 2 back, nothing else",
                       can && P.slid < offSlack && glm::length(d - glm::vec3{-2.f, 0.f, 0.f}) < 0.02f,
                       text);
            solveEnd();
            return;
        }
        default:
            solveEnd();
            return;
    }
}

void solveTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_solve: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    solveTest       = SolveTest{};
    solveTest.phase = 0;
}

// ---- vr_rigstudio_test_causes (rigsolve3): a reach named by its cause with the button that solves it; the rows too
// small to see not counted.

void causesTest_f()
{
    testkit::Tally c;
    const auto     check = [&](const char* what, bool ok, const char* text)
    {
        Con_Printf("rigstudio_causes: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
        c.check(ok);
    };
    // (a row's text as the window writes it: its issues, then its hint)
    const auto text = [](const posestudio::Note& n, float listed, int useGrip, char* out, int size)
    {
        Row r;
        r.flags    = IssueReach;
        r.worst[0] = listed;
        r.why      = reachWhyOf(n, listed);
        r.useGrip  = useGrip;
        char hint[96];
        describe(r, out, size);
        solveHint(r, hint, sizeof(hint));
        q_strlcat(out, hint, static_cast<size_t>(size));
    };
    const auto has = [](const char* t, const char* part) { return strstr(t, part) != nullptr; };
    char       t[256];
    {
        posestudio::Note n;
        n.placed.reach[0] = 2.3f;
        text(n, 2.3f, 0, t, sizeof(t));
        check("the weapon hand past its arm",
              has(t, "right hand 2.3 u past its arm at full IK stretch") && has(t, "Fix moves the weapon nearer"),
              t);
        n.placed.reach[0] = 0.f;
        n.placed.reach[1] = 1.4f;
        text(n, 1.4f, 2, t, sizeof(t));
        check("the off hand past its arm, another hotspot offered",
              has(t, "left hand 1.4 u past its arm") && has(t, "Use grip 2"),
              t);
    }
    {
        posestudio::Note n;
        n.placed.reach[0]   = 0.9f;
        n.placed.cleared[0] = 0.9f;
        text(n, 0.9f, 0, t, sizeof(t));
        check("a hand turned out of the torso",
              has(t, "right hand kept 0.9 u out of the torso") && !has(t, "out of reach"),
              t);
    }
    {
        posestudio::Note n;
        n.placed.reach[1]   = 0.8f;
        n.placed.tooNear[1] = 0.8f;
        text(n, 0.8f, 0, t, sizeof(t));
        check("a hand too near its shoulder",
              has(t, "left hand 0.8 u too near its shoulder") && has(t, "Fix moves it out"),
              t);
    }
    {
        posestudio::Note n;
        n.placed.reach[0]   = 1.1f;
        n.placed.limited[0] = 1.1f;
        text(n, 1.1f, 0, t, sizeof(t));
        check("a hand held by its shoulder's limit", has(t, "right hand held 1.1 u back by its shoulder's limit"), t);
        n.placed.reach[0] = 0.f;
        text(n, 0.7f, 0, t, sizeof(t));
        check("a reach only at a moment of a moving pose", has(t, "at a moment of its motion"), t);
    }
    {
        // (the rows too small to see: not counted, not listed, unless Cosmetic is ticked)
        // (two rows laid on the list, counted, taken off again: the list as it was)
        const bool show0 = q.showCosmetic;
        const int  f0[4] = {q.fKind, q.fClass, q.fIssue, q.fGroup};
        q.fKind = q.fClass = q.fIssue = q.fGroup = -1;
        q.showCosmetic                           = false;
        const Summary a0                         = summarize();
        q.showCosmetic                           = true;
        const Summary b0                         = summarize();
        float         w[numIssues]{};
        w[0] = 0.7f;
        record(0, agpose::Gun, agpose::Aim, 0, IssueReach, w, false);
        w[0] = 3.f;
        record(0, agpose::Gun, agpose::Carry, 0, IssueReach, w, false);
        const Summary b = summarize();
        q.showCosmetic  = false;
        const Summary a = summarize();
        q_snprintf(t,
                   sizeof(t),
                   "unticked %d more keys (%d more below what shows), ticked %d more keys",
                   a.keys - a0.keys,
                   a.below - a0.below,
                   b.keys - b0.keys);
        check("a row too small to see is not counted",
              a.keys - a0.keys == 1 && a.below - a0.below == 1 && a.bigAll - a0.bigAll == 1 && b.keys - b0.keys == 2 &&
                  b.cosmetic - b0.cosmetic == 1,
              t);
        w[0] = 0.f;
        record(0, agpose::Gun, agpose::Aim, 0, 0u, w, false);
        record(0, agpose::Gun, agpose::Carry, 0, 0u, w, false);
        q.showCosmetic = show0;
        q.fKind        = f0[0];
        q.fClass       = f0[1];
        q.fIssue       = f0[2];
        q.fGroup       = f0[3];
        q.ordered      = false;
    }
    c.verdict("rigstudio_causes");
}

// ---- vr_rigstudio_test_classes (rigspear): every kind's every Class picker entry gives its weapon and the subject is
// posed in it, or says why not (the kind holds no weapon of the class). His words 2026-12-01: "Pole Weapon (Spear)"
// said the humanoid held none, yet the Subject menu's spear posed it so.

struct ClassTest
{
    int            phase{-1}; // -1 off; 0 the next entry; 1 waiting for the subject posed in it
    int            tk{0}, ci{0};
    int            wait{0}, total{0};
    testkit::Tally c;
};
ClassTest ct; // seat-shared: the Rig Studio is one flat-screen window

void classTestEnd()
{
    ct.phase = -1;
    ct.c.verdict("rigstudio_classes");
}

void classTestTick()
{
    if (ct.phase < 0)
    {
        return;
    }
    if (++ct.total > 72 * 600)
    {
        Con_Printf("rigstudio_classes: the test: timed out: FAIL\n");
        ct.c.check(false);
        classTestEnd();
        return;
    }
    const int   klass    = agpose::classOrder[ct.ci];
    const char* kindName = toolgun::armed::kindName(ct.tk);
    if (ct.phase == 0)
    {
        if (ct.tk >= toolgun::armed::kindCount())
        {
            classTestEnd();
            return;
        }
        if (!toolgun::armed::listed(ct.tk))
        {
            ct.tk++; // (not offered now)
            ct.ci = 0;
            return;
        }
        int        c1 = 0, c2 = 0;
        const bool has = weaponsFor(ct.tk, klass, c1, c2);
        // (the spear: every kind holding it gives it to the Pole class; his report)
        const bool spear = toolgun::armed::fits(ct.tk, 106) != 0;
        if (klass == agpose::Pole && spear && !has)
        {
            Con_Printf("rigstudio_classes: %s %s: holds the spear, the picker gives none: FAIL\n",
                       kindName,
                       agpose::classTitle(klass));
            ct.c.check(false);
        }
        st.pdKind  = ct.tk;
        st.pdClass = klass;
        if (!equip(ct.tk, klass))
        {
            // (why: equip said it; a class the kind holds nothing of is no fault)
            Con_Printf("rigstudio_classes: %s %s: none to hold (%s): %s\n",
                       kindName,
                       agpose::classTitle(klass),
                       klass == agpose::Pole && spear ? "it holds the spear" : "no weapon of the class",
                       has ? "FAIL" : "PASS");
            ct.c.check(!has);
            ct.ci++;
            ct.tk += ct.ci >= agpose::numClassOrder ? 1 : 0;
            ct.ci %= agpose::numClassOrder;
            return;
        }
        ct.phase = 1;
        ct.wait  = 0;
        return;
    }
    // (posed: QC's class of the subject now standing, as its pose came)
    if (st.subjKind == ct.tk && st.subjClass == klass && noteFresh())
    {
        Con_Printf("rigstudio_classes: %s %s: holds %s, posed %s: PASS\n",
                   kindName,
                   agpose::classTitle(klass),
                   toolgun::armed::codeName(st.choice.weapon),
                   agpose::classTitle(st.subjClass));
        ct.c.check(true);
    }
    else if (++ct.wait > 240)
    {
        Con_Printf("rigstudio_classes: %s %s: holds %s, posed %s: FAIL\n",
                   kindName,
                   agpose::classTitle(klass),
                   toolgun::armed::codeName(st.choice.weapon),
                   st.subjClass < 0 ? "(none)" : agpose::classTitle(st.subjClass));
        ct.c.check(false);
    }
    else
    {
        return;
    }
    ct.phase = 0;
    ct.ci++;
    ct.tk += ct.ci >= agpose::numClassOrder ? 1 : 0;
    ct.ci %= agpose::numClassOrder;
}

void classTest_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio_classes: the studio is not open (vr_rigstudio monster_vr_grunt 4)\n");
        return;
    }
    toolgun::armed::refresh();
    ct       = ClassTest{};
    ct.phase = 0;
    ct.tk    = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, za::max(0, toolgun::armed::kindCount() - 1)) : 0;
}
