// vr_dazzlestudio_sweep.inc -- `vr_dazzlestudio test sweep [zero] [shots] [kind N]` (included by vr_dazzlestudio.cpp, in its
// anonymous namespace): the shield pose with every weapon its kind may hold (the studio's weapon picker's lists: one weapon,
// its fists, and every right weapon of a pair, the left the same), each kind and set. His words 2026-11-30: "poses look
// good for most ranged weapons, but the same pose can look bad for melee weapons" (ROUND26.md "dazzle4").
//
// For each: the subject settled shielding fully, then its drawn shielding forearm (the middle of its elbow and its hand's
// grip, and its hand) in its body's space (its origin, its yaw: forward, left, up), the hand's miss (the hand sent less the
// hand drawn), and each held weapon's clearance from its drawn head (the weapon's drawn line, held::drawnExtent, less its
// radius, from the head's middle less a head's radius: below 0 the weapon is in its head). Checked: the forearm and the
// hand within sweepSpotMost of where the kind's own weapon (one weapon) or two revolvers (two) put them, every weapon clear
// of the head. Lines "dazzle4: ..." per weapon and "dazzle4 spread: ..." per kind and set; verdict "dazzlesweep: N passed,
// M failed". `zero`: the tweaks cleared for the run (the shipped poses otherwise); `shots`: a screenshot of each (the
// strips: Misc/quakevr/dazzle4_strips.py); `kind N`: that kind only.

constexpr const char* sweepName = "dazzlesweep";
constexpr int sweepItemsMost = 512;
constexpr float sweepSpotMost = 1.5f;   // units the forearm's middle and the hand may land off the reference weapon's
constexpr float sweepHeadShare = 0.18f; // a head's radius: its arm's drawn length (shoulder, elbow, grip) times this (the grunt's 20: 3.6)
constexpr float sweepGirthShare = 0.15f; // a weapon's girth counted at most this share (the engine's agShieldClear: 3 grunt units)
constexpr float sweepHandShare = 0.12f; // the weapon's length its hand holds either side of its grip, as share (the grunt's: 2.4)
constexpr int sweepStaleFrames = 40;    // frames after a new subject before its drawn arms count (the last one's age out: 36)
constexpr int sweepRestlessFrames = 360; // frames after which a pose that never stands still is measured as it is
constexpr float sweepAimMost = 5.f;     // degrees a gun's drawn line may point off its target while it shields (dazzle6)
constexpr float sweepNudgeUp = 3.f;     // `nudge <class>`: that gun class's gun hand moved up this much (the isolation check)

struct SweepItem
{
    int kind{0};
    int set{0};
    int code{0}; // the right hand's "weapon" code (-1 fists); two weapons: the left the same
    int probe{0}; // the melee set's check (the grunt, one weapon): 1 a melee weapon as the ranged set has it, 2 its melee
                  // set its own and moved up by sweepMeleeUp, 3 its own shotgun again (the ranged set untouched)
};
constexpr float sweepMeleeUp = 3.f;

struct SweepGroup
{
    bool have{false};
    glm::vec3 refF{0.f}, refH{0.f};
    float worstF{0.f}, worstH{0.f}, leastClear{1e9f};
    char worstFName[48]{}, leastClearName[48]{};
    int n{0};
    bool shotClass[64]{}; // (the pose classes shot in this kind and set)
};

struct Sweep
{
    bool on{false};
    bool zero{false};
    float stretch{-1.f}; // (`stretch X`: every set's dazzle stretch X for the run; the file read back after)
    bool shots{false};
    bool clipShots{false}; // (`clips`: a screenshot of each weapon in its head less the client's head clearance, dazzle5)
    bool clipped{false};   // (sweepMeasure's: this one was)
    int onlyKind{-1};
    int onlySet{-1};             // (`set S`: that set only)
    int nudge{-1};               // (`nudge <class>`: that gun class's gun hand up sweepNudgeUp in every kind; dazzle6)
    float worstAim{0.f};         // (the worst gun's aim error, degrees: the verdict's line)
    char worstAimName[96]{};
    int most{sweepItemsMost};    // (`most N`: the first N weapons of each kind and set)
    SweepItem items[sweepItemsMost];
    int count{0};
    int at{0};
    int frames{0};
    int spawnedAt{-1};
    int shotFrame{-1};
    int shotsTaken{0};
    int skipKind{-1};
    SweepGroup group;
    glm::vec3 probeH{0.f}, rangedH{0.f}; // (the melee check's: its hand as the ranged set put it; the shotgun's)
    bool haveRanged{false};
    glm::vec3 gunAt{0.f}, gunFw{0.f}; // (this weapon's drawn gun, body space: the dzr lines)
    bool haveGun{false};
    bool dirty{false}; // (the table changed by the run: read back after)
    char fileWas[64]{};
    testkit::Tally tally;
};
Sweep sweep; // (seat-shared, as the window)

void sweepAdd(int kind, int set, int code)
{
    int inGroup = 0;
    for(int i = 0; i < sweep.count; i++)
    {
        inGroup += sweep.items[i].kind == kind && sweep.items[i].set == set ? 1 : 0;
    }
    if((sweep.onlySet >= 0 && set != sweep.onlySet) || inGroup >= sweep.most)
    {
        return;
    }
    if(sweep.count < sweepItemsMost)
    {
        sweep.items[sweep.count++] = SweepItem{kind, set, code};
    }
}

void sweepBuild()
{
    sweep.count = 0;
    for(int kind = 0; kind < dazzledata::kindCount; kind++)
    {
        if(sweep.onlyKind >= 0 && kind != sweep.onlyKind)
        {
            continue;
        }
        WeaponList one;
        buildWeapons(one, kind, -1);
        if(one.count == 0)
        {
            continue; // (AD's kinds without AD's data)
        }
        const int own = listed(one, weaponOf(kind)) ? weaponOf(kind) : one.rows[0].code; // (the reference: its own)
        sweepAdd(kind, 0, own);
        for(int i = 0; i < one.count; i++)
        {
            if(one.rows[i].code != own)
            {
                sweepAdd(kind, 0, one.rows[i].code);
            }
        }
        sweepAdd(kind, 0, -1);
        WeaponList pairs;
        buildWeapons(pairs, kind, 0);
        if(pairs.count == 0)
        {
            continue;
        }
        sweepAdd(kind, 1, WID_REVOLVER);
        for(int i = 0; i < pairs.count; i++)
        {
            if(pairs.rows[i].code != WID_REVOLVER)
            {
                sweepAdd(kind, 1, pairs.rows[i].code);
            }
        }
    }
    // (the melee set's check: the grunt with a sword, its own shotgun after)
    WeaponList grunt;
    buildWeapons(grunt, 0, -1);
    if((sweep.onlyKind < 0 || sweep.onlyKind == 0) && sweep.onlySet <= 0 && listed(grunt, WID_SWORD) &&
        listed(grunt, WID_SHOTGUN) && sweep.count + 3 <= sweepItemsMost)
    {
        sweep.items[sweep.count++] = SweepItem{0, 0, WID_SWORD, 1};
        sweep.items[sweep.count++] = SweepItem{0, 0, WID_SWORD, 2};
        sweep.items[sweep.count++] = SweepItem{0, 0, WID_SHOTGUN, 3};
    }
}

// `v` (world) in the subject's body's space (its origin, its yaw).
[[nodiscard]] glm::vec3 sweepBody(const glm::vec3& v, const glm::vec3& org, float yaw)
{
    glm::vec3 ax[3];
    bodyAxes(yaw, ax);
    const glm::vec3 d = v - org;
    return glm::vec3{glm::dot(d, ax[0]), glm::dot(d, ax[1]), glm::dot(d, ax[2])};
}

// The weapon `propOfs` of the subject names (a field: vr_ag_prop, vr_ag_prop2) as drawn: its clearance from `head` (its
// drawn line's distance less its radius); false: none held or not drawn.
[[nodiscard]] bool weaponClear(edict_t* e, int propOfs, const glm::vec3& head, float hand, float girthMost, float& clear)
{
    if(propOfs < 0)
    {
        return false;
    }
    const int prog = progs::fieldInt(e, propOfs);
    if(prog == 0)
    {
        return false;
    }
    edict_t* w = PROG_TO_EDICT(prog);
    glm::vec3 at, fw, up, back, front;
    float radius = 0.f;
    if(!w || !hitreact::drawnWeapon(NUM_FOR_EDICT(w), at, fw, up) || !held::drawnExtent(w, back, front, radius))
    {
        return false;
    }
    const glm::vec3 left = glm::cross(up, fw);
    const glm::vec3 a = at + fw * back.x + left * back.y + up * back.z;
    const glm::vec3 b = at + fw * front.x + left * front.y + up * front.z;
    glm::vec3 c{0.f};
    if(!geom::closestOnSegmentOutside(head, a, b, at, hand, c)) // (less what its hand holds: the shielding one is before its eyes)
    {
        return false;
    }
    clear = glm::distance(head, c) - za::min(radius, girthMost); // (a hammer's or a guard's width: the engine's cap too)
    return true;
}

void sweepGroupEnd()
{
    SweepGroup& g = sweep.group;
    if(!g.have)
    {
        return;
    }
    const SweepItem& it = sweep.items[sweep.at];
    Con_Printf("dazzle4 spread: %s %s: forearm %.2f hand %.2f clear %.2f (%d)\n", dazzledata::kindLabel(it.kind),
        it.set ? "dual" : "single", static_cast<double>(g.worstF), static_cast<double>(g.worstH), static_cast<double>(g.leastClear), g.n);
    Con_Printf("dazzle4 spread worst: %s; least clear: %s\n", g.worstFName, g.leastClearName);
    g = SweepGroup{};
}

void sweepVerdict()
{
    if(sweep.at < sweep.count)
    {
        sweepGroupEnd();
    }
    sweep.on = false;
    Cvar_SetValueQuick(&vr_dazzlestudio_dual, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_weapon, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_weapon2, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_kind, 0.f);
    if(sweep.zero || sweep.stretch >= 0.f || sweep.dirty)
    {
        Cvar_Set("vr_dazzle_file", sweep.fileWas);
        (void)dazzledata::load();
    }
    closeWindow();
    Con_Printf("dazzle6 aim worst: %.2f deg (%s)\n", static_cast<double>(sweep.worstAim), sweep.worstAimName[0] ? sweep.worstAimName : "none");
    sweep.tally.verdict(sweepName);
}

void sweepNext()
{
    const SweepItem was = sweep.items[sweep.at];
    sweep.at++;
    sweep.frames = 0;
    sweep.spawnedAt = -1;
    sweep.shotFrame = -1;
    win.still = 0;
    if(sweep.at >= sweep.count || sweep.items[sweep.at].kind != was.kind || sweep.items[sweep.at].set != was.set)
    {
        sweep.at--;
        sweepGroupEnd();
        sweep.at++;
    }
}

void sweepMeasure(const Pose& p)
{
    const SweepItem& it = sweep.items[sweep.at];
    testkit::Tally& t = sweep.tally;
    const char* name = weaponName(win.weapons[0], it.code);
    sweep.haveGun = false;
    char label[96];
    q_snprintf(label, sizeof(label), "%s %s %s", dazzledata::kindLabel(it.kind), it.set ? "dual" : "single", name);
    const progs::ServerVm vm;
    edict_t* e = progs::edictAt(win.subject);
    glm::vec3 sh, el, hd, head;
    if(!e || !hitreact::drawnArm(win.subject, 1, sh, el, hd) || !hitreact::drawnHead(win.subject, head))
    {
        t.check(false, sweepName, va("%s: not drawn", label));
        return;
    }
    const glm::vec3 org{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
    // (the shield's pose: its grip point less the client's head clearance, which turns that hand about its wrist (dazzle5:
    // its elbow and wrist stay, "dazzle5 arm"); as drawn otherwise)
    glm::vec3 hp = hd;
    (void)hitreact::clearedGrip(win.subject, 1, hp);
    const glm::vec3 F = sweepBody((el + hp) * 0.5f, org, p.yaw);
    const glm::vec3 H = sweepBody(hp, org, p.yaw);
    const float miss = glm::distance(p.at[TargetHand], hd);
    const float armDrawn = glm::distance(sh, el) + glm::distance(el, hd);
    const float headR = sweepHeadShare * armDrawn;
    const float handLen = sweepHandShare * armDrawn;
    float clear = 1e9f;
    float c = 0.f;
    const float girthMost = sweepGirthShare * armDrawn;
    if(weaponClear(e, progs::fields().vr_ag_prop, head, handLen, girthMost, c))
    {
        clear = za::min(clear, c - headR);
    }
    if(weaponClear(e, progs::fields().vr_ag_prop2, head, handLen, girthMost, c))
    {
        clear = za::min(clear, c - headR);
    }
    // (dazzle5: the weapons' drawn surfaces, the client's own measure of its head clearance, checked when it has one; the
    // line above printed beside it)
    const float lineClear = clear;
    float meshClear = 0.f, meshRaw = 0.f;
    const bool mesh = hitreact::shieldHeadClear(win.subject, meshClear, meshRaw);
    if(mesh)
    {
        clear = meshClear;
    }
    sweep.clipped = (mesh && meshRaw < 0.f) || lineClear < 0.f;
    float by = 1.f;
    (void)hitreact::poseStretch(win.subject, by);
    if(it.probe != 0)
    {
        // (the melee set's check)
        if(it.probe == 1)
        {
            sweep.probeH = H;
            t.check(true, sweepName, va("melee set: %s as the ranged set puts it", label));
        }
        else if(it.probe == 2)
        {
            const glm::vec3 d = H - sweep.probeH;
            const glm::vec3 T = sweepBody(p.at[TargetHand], org, p.yaw);
            Con_Printf("dazzle4 melee moved %.2f %.2f %.2f (T %.1f %.1f %.1f miss %.2f)\n", static_cast<double>(d.x),
                static_cast<double>(d.y), static_cast<double>(d.z), static_cast<double>(T.x), static_cast<double>(T.y),
                static_cast<double>(T.z), static_cast<double>(glm::distance(p.at[TargetHand], hd)));
            t.check(za::abs(d.z - sweepMeleeUp) < 0.6f && za::abs(d.x) < 0.6f && za::abs(d.y) < 0.6f, sweepName,
                va("melee set: its own, hand up %.1f: the hand %.2f %.2f %.2f moved", static_cast<double>(sweepMeleeUp),
                    static_cast<double>(d.x), static_cast<double>(d.y), static_cast<double>(d.z)));
        }
        else
        {
            t.check(!sweep.haveRanged || glm::distance(H, sweep.rangedH) < 0.05f, sweepName,
                va("melee set: the shotgun's hand as before it (%.3f off)", sweep.haveRanged ? static_cast<double>(glm::distance(H, sweep.rangedH)) : 0.0));
        }
        return;
    }
    if(it.kind == 0 && it.set == 0 && it.code == WID_SHOTGUN)
    {
        sweep.rangedH = H;
        sweep.haveRanged = true;
    }
    {
        // (dazzle6: the gun hand's weapon aimed at its target while it shields: the angle between its drawn line and its
        // muzzle's line to the point the server aims it at, VR_AGP_ArmsGun's: from its gun along its aim, 200 units (no
        // enemy). Guns only, aiming (vr_dazzlestudio_aim). And the gun hand as drawn, its body's space: the isolation
        // check compares these lines between a run and a `nudge` run)
        edict_t* prop = PROG_TO_EDICT(progs::fieldInt(e, progs::fields().vr_ag_prop));
        const int klass = classNow();
        const int gc = dazzledata::gunClassOf(klass);
        glm::vec3 gAt{0.f}, gFw{0.f}, gUp{0.f};
        const glm::vec3 aim = progs::fieldVec(e, progs::fields().vr_ag_aim);
        if(prop && prop != qcvm->edicts && hitreact::drawnWeapon(NUM_FOR_EDICT(prop), gAt, gFw, gUp))
        {
            const glm::vec3 G = sweepBody(gAt, org, p.yaw);
            const glm::vec3 Gf = sweepBody(org + glm::normalize(gFw), org, p.yaw);
            sweep.gunAt = G;
            sweep.gunFw = Gf;
            sweep.haveGun = true;
            float err = -1.f;
            if(agpose::isGunClass(klass) && glm::length(aim) > 0.5f)
            {
                const glm::vec3 po{prop->v.origin[0], prop->v.origin[1], prop->v.origin[2]};
                const glm::vec3 T = po + glm::normalize(aim) * 200.25f;
                const glm::vec3 muz = progs::fieldVec(prop, progs::fields().vr_agp_muz);
                const glm::vec3 f = glm::normalize(gFw), u = glm::normalize(gUp - f * glm::dot(gUp, f));
                const glm::vec3 m = gAt + f * muz.x + glm::cross(u, f) * muz.y + u * muz.z;
                err = glm::degrees(za::acos(za::clamp(glm::dot(f, glm::normalize(T - m)), -1.f, 1.f)));
                if(err > sweep.worstAim)
                {
                    sweep.worstAim = err;
                    q_strlcpy(sweep.worstAimName, label, sizeof(sweep.worstAimName));
                }
                t.check(err <= sweepAimMost, sweepName, va("%s: its gun aimed at its target, %.2f deg off (at most %.0f)", label,
                    static_cast<double>(err), static_cast<double>(sweepAimMost)));
            }
            Con_Printf("dazzle6 gun: %s [%s] at %.2f %.2f %.2f fw %.3f %.3f %.3f aim %.2f\n", label, dazzledata::gunClassName(gc),
                static_cast<double>(G.x), static_cast<double>(G.y), static_cast<double>(G.z), static_cast<double>(Gf.x),
                static_cast<double>(Gf.y), static_cast<double>(Gf.z), static_cast<double>(err));
        }
    }
    SweepGroup& g = sweep.group;
    if(!g.have)
    {
        g.have = true;
        g.refF = F;
        g.refH = H;
    }
    const float offF = glm::distance(F, g.refF), offH = glm::distance(H, g.refH);
    if(offF > g.worstF)
    {
        g.worstF = offF;
        q_strlcpy(g.worstFName, name, sizeof(g.worstFName));
    }
    g.worstH = za::max(g.worstH, offH);
    if(clear < g.leastClear)
    {
        g.leastClear = clear;
        q_strlcpy(g.leastClearName, name, sizeof(g.leastClearName));
    }
    g.n++;
    // (short lines: the console wraps long ones)
    const glm::vec3 T = sweepBody(p.at[TargetHand], org, p.yaw);
    const float armL = glm::distance(sh, el) + glm::distance(el, hd);
    const glm::vec3 E = sweepBody(head, org, p.yaw), S = sweepBody(sh, org, p.yaw);
    Con_Printf("dazzle4 head %.1f %.1f %.1f F-head %.1f %.1f %.1f sh %.1f %.1f %.1f\n", static_cast<double>(E.x),
        static_cast<double>(E.y), static_cast<double>(E.z), static_cast<double>(F.x - E.x), static_cast<double>(F.y - E.y),
        static_cast<double>(F.z - E.z), static_cast<double>(S.x), static_cast<double>(S.y), static_cast<double>(S.z));
    Con_Printf("dazzle4: %s\n", label);
    Con_Printf("dazzle4 F %.1f %.1f %.1f (%.2f) H %.1f %.1f %.1f (%.2f)\n", static_cast<double>(F.x), static_cast<double>(F.y),
        static_cast<double>(F.z), static_cast<double>(offF), static_cast<double>(H.x), static_cast<double>(H.y),
        static_cast<double>(H.z), static_cast<double>(offH));
    Con_Printf("dazzle4 T %.1f %.1f %.1f miss %.2f reach %.1f arm %.1f st x%.2f clr %.2f\n", static_cast<double>(T.x),
        static_cast<double>(T.y), static_cast<double>(T.z), static_cast<double>(miss), static_cast<double>(glm::distance(sh, p.at[TargetHand])),
        static_cast<double>(armL), static_cast<double>(by), clear > 1e8f ? 99.0 : static_cast<double>(clear));
    {
        // (dazzlerig: the drawn pose to 4 decimals, short lines: the old path's run against the keys', dazzlerig_compare.py)
        const glm::vec3 Hd = sweepBody(hd, org, p.yaw), El = sweepBody(el, org, p.yaw);
        Con_Printf("dzr E %.4f %.4f %.4f\n", static_cast<double>(El.x), static_cast<double>(El.y), static_cast<double>(El.z));
        Con_Printf("dzr H %.4f %.4f %.4f\n", static_cast<double>(Hd.x), static_cast<double>(Hd.y), static_cast<double>(Hd.z));
        if(sweep.haveGun)
        {
            Con_Printf("dzr G %.4f %.4f %.4f\n", static_cast<double>(sweep.gunAt.x), static_cast<double>(sweep.gunAt.y),
                static_cast<double>(sweep.gunAt.z));
            Con_Printf("dzr Gf %.5f %.5f %.5f\n", static_cast<double>(sweep.gunFw.x), static_cast<double>(sweep.gunFw.y),
                static_cast<double>(sweep.gunFw.z));
        }
        if(glm::quat hq; hitreact::drawnHandTurn(win.subject, 1, hq))
        {
            // (the shielding hand's drawn turn, model space: one weapon its bare hand's turn shows on it)
            Con_Printf("dzr Hq %.5f %.5f %.5f %.5f\n", static_cast<double>(hq.w), static_cast<double>(hq.x),
                static_cast<double>(hq.y), static_cast<double>(hq.z));
        }
        edict_t* prop2 = progs::fields().vr_ag_prop2 >= 0 ? PROG_TO_EDICT(progs::fieldInt(e, progs::fields().vr_ag_prop2)) : nullptr;
        glm::vec3 lAt{0.f}, lFw{0.f}, lUp{0.f};
        if(prop2 && prop2 != qcvm->edicts && hitreact::drawnWeapon(NUM_FOR_EDICT(prop2), lAt, lFw, lUp))
        {
            // (the shielding hand's weapon, two weapons: its turn shows on it)
            const glm::vec3 L = sweepBody(lAt, org, p.yaw), Lf = sweepBody(org + glm::normalize(lFw), org, p.yaw);
            const glm::vec3 Lu = sweepBody(org + glm::normalize(lUp), org, p.yaw);
            Con_Printf("dzr L %.4f %.4f %.4f\n", static_cast<double>(L.x), static_cast<double>(L.y), static_cast<double>(L.z));
            Con_Printf("dzr Lf %.5f %.5f %.5f\n", static_cast<double>(Lf.x), static_cast<double>(Lf.y), static_cast<double>(Lf.z));
            Con_Printf("dzr Lu %.5f %.5f %.5f\n", static_cast<double>(Lu.x), static_cast<double>(Lu.y), static_cast<double>(Lu.z));
        }
    }
    if(glm::vec3 wr; hitreact::drawnWrist(win.subject, 1, wr))
    {
        // (the shielding forearm itself, elbow to wrist: the head clearance turns the hand about the wrist)
        const glm::vec3 E = sweepBody(el, org, p.yaw), W = sweepBody(wr, org, p.yaw);
        Con_Printf("dzr W %.4f %.4f %.4f\n", static_cast<double>(W.x), static_cast<double>(W.y), static_cast<double>(W.z));
        Con_Printf("dazzle5 arm: E %.2f %.2f %.2f W %.2f %.2f %.2f\n", static_cast<double>(E.x), static_cast<double>(E.y),
            static_cast<double>(E.z), static_cast<double>(W.x), static_cast<double>(W.y), static_cast<double>(W.z));
    }
    Con_Printf("dazzle5 clear: mesh %.2f uncorrected %.2f line %.2f\n", mesh ? static_cast<double>(meshClear) : 99.0,
        mesh ? static_cast<double>(meshRaw) : 99.0, lineClear > 1e8f ? 99.0 : static_cast<double>(lineClear));
    t.check(offF <= sweepSpotMost && offH <= sweepSpotMost, sweepName,
        va("%s: the forearm %.2f and the hand %.2f off its reference weapon's (at most %.1f)", label, static_cast<double>(offF),
            static_cast<double>(offH), static_cast<double>(sweepSpotMost)));
    t.check(clear >= 0.f, sweepName, va("%s: its weapons clear of its head (%.2f)", label, clear > 1e8f ? 0.0 : static_cast<double>(clear)));
}

void sweepFrame()
{
    if(!sweep.on)
    {
        return;
    }
    if(sweep.at >= sweep.count)
    {
        sweepVerdict();
        return;
    }
    const SweepItem& it = sweep.items[sweep.at];
    if(it.kind == sweep.skipKind)
    {
        sweepNext();
        return;
    }
    if(sweep.frames == 0)
    {
        Cvar_SetValueQuick(&vr_dazzlestudio_kind, static_cast<float>(it.kind));
        Cvar_SetValueQuick(&vr_dazzlestudio_dual, static_cast<float>(it.set));
        Cvar_SetValueQuick(&vr_dazzlestudio_weapon, static_cast<float>(it.code));
        Cvar_SetValueQuick(&vr_dazzlestudio_weapon2, 0.f);
        Cvar_SetValueQuick(&vr_dazzlestudio_bayonet, 0.f);
        if(it.probe == 2)
        {
            dazzledata::setMeleeOwn(0, 0, true);
            dazzledata::meleeAt(0, 0).hand.z += sweepMeleeUp;
            sweep.dirty = true;
        }
    }
    sweep.frames++;
    const Pose p = readPose();
    if(sweep.spawnedAt < 0 && win.subjectKind == it.kind && win.subjectDual == it.set && win.subjectWid == it.code &&
        sweep.frames > 1)
    {
        sweep.spawnedAt = sweep.frames;
        if(!win.subject)
        {
            Con_Printf("dazzle4: %s could not be put there: its kind skipped\n", dazzledata::kindLabel(it.kind));
            sweep.skipKind = it.kind;
            sweepNext();
            return;
        }
    }
    if(sweep.frames > testStepFrames)
    {
        sweep.tally.check(false, sweepName, va("%s %s weapon %d: timed out (put %d, holds %d, still %d)", dazzledata::kindLabel(it.kind),
            it.set ? "dual" : "single", it.code, sweep.spawnedAt, win.subjectWid, win.still));
        sweepNext();
        return;
    }
    if(sweep.shotFrame >= 0)
    {
        if(sweep.frames == sweep.shotFrame + 3)
        {
            Cbuf_AddText("screenshot\n");
            sweep.shotsTaken++;
        }
        if(sweep.frames >= sweep.shotFrame + 6)
        {
            sweepNext();
        }
        return;
    }
    const bool still = settled(p, 20, it.set);
    // (a pose that never stands quite still, the grunt's axe held ready: measured after sweepRestlessFrames, shielding fully)
    const bool restless = sweep.spawnedAt >= 0 && sweep.frames - sweep.spawnedAt > sweepRestlessFrames && p.ok &&
                          p.shieldw > 0.999f && p.shown[TargetElbow] && p.shown[TargetGun];
    if(sweep.spawnedAt < 0 || sweep.frames - sweep.spawnedAt < sweepStaleFrames || !(still || restless))
    {
        return;
    }
    if(!still)
    {
        Con_Printf("dazzle4: (not quite still: measured after %d frames)\n", sweepRestlessFrames);
    }
    sweepMeasure(p);
    // (shots: the first weapon of each pose class in each kind and set, its family's look)
    const int klass = classNow();
    const bool firstOfClass = klass >= 0 && klass < 64 && !sweep.group.shotClass[klass];
    if(firstOfClass)
    {
        sweep.group.shotClass[klass] = true;
    }
    if(((sweep.shots && firstOfClass) || (sweep.clipShots && sweep.clipped)) && it.probe == 0)
    {
        Con_Printf("dazzle4 shot %d: %s %s %s (%s)\n", sweep.shotsTaken, dazzledata::kindLabel(it.kind), it.set ? "dual" : "single",
            weaponName(win.weapons[0], it.code), agpose::classTitle(klass));
        sweep.shotFrame = sweep.frames;
        return;
    }
    sweepNext();
}

void startSweep()
{
    sweep.tally.reset();
    sweep.zero = false;
    sweep.dirty = false;
    sweep.haveRanged = false;
    sweep.stretch = -1.f;
    sweep.shots = false;
    sweep.clipShots = false;
    sweep.clipped = false;
    sweep.onlyKind = -1;
    sweep.onlySet = -1;
    sweep.nudge = -1;
    sweep.most = sweepItemsMost;
    // (dazzle6: the subject's gun aimed at you, as a dazzled enemy firing; `noaim`: held at rest)
    Cvar_SetValueQuick(&vr_dazzlestudio_aim, 1.f);
    for(int i = 2; i < Cmd_Argc(); i++)
    {
        if(!ZA_STRCMP(Cmd_Argv(i), "noaim"))
        {
            Cvar_SetValueQuick(&vr_dazzlestudio_aim, 0.f);
        }
    }
    for(int i = 2; i < Cmd_Argc(); i++)
    {
        if(!ZA_STRCMP(Cmd_Argv(i), "set") && i + 1 < Cmd_Argc())
        {
            sweep.onlySet = atoi(Cmd_Argv(i + 1));
        }
        if(!ZA_STRCMP(Cmd_Argv(i), "most") && i + 1 < Cmd_Argc())
        {
            sweep.most = za::max(1, atoi(Cmd_Argv(i + 1)));
        }
        sweep.zero = sweep.zero || !ZA_STRCMP(Cmd_Argv(i), "zero");
        sweep.shots = sweep.shots || !ZA_STRCMP(Cmd_Argv(i), "shots");
        sweep.clipShots = sweep.clipShots || !ZA_STRCMP(Cmd_Argv(i), "clips");
        if(!ZA_STRCMP(Cmd_Argv(i), "kind") && i + 1 < Cmd_Argc())
        {
            sweep.onlyKind = atoi(Cmd_Argv(i + 1));
        }
        if(!ZA_STRCMP(Cmd_Argv(i), "stretch") && i + 1 < Cmd_Argc())
        {
            sweep.stretch = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(i + 1))), 0.f, Tweak::stretchMost);
        }
        if(!ZA_STRCMP(Cmd_Argv(i), "nudge") && i + 1 < Cmd_Argc())
        {
            for(int c = 0; c < dazzledata::gunClassCount; c++)
            {
                sweep.nudge = !ZA_STRCMP(Cmd_Argv(i + 1), dazzledata::gunClassName(c)) ? c : sweep.nudge;
            }
        }
    }
    sweep.worstAim = 0.f;
    sweep.worstAimName[0] = 0;
    if(sweep.nudge >= 0)
    {
        for(int k = 0; k < dazzledata::kindCount; k++)
        {
            dazzledata::gunAt(k, sweep.nudge).off.z += sweepNudgeUp;
        }
        sweep.dirty = true; // (the file read back after)
        Con_Printf("dazzle6: the %s class's gun hand nudged up %.1f\n", dazzledata::gunClassName(sweep.nudge), static_cast<double>(sweepNudgeUp));
    }
    q_strlcpy(sweep.fileWas, vr_dazzle_file.string, sizeof(sweep.fileWas));
    if(sweep.zero)
    {
        Cvar_Set("vr_dazzle_file", testFile);
        dazzledata::clear();
    }
    if(sweep.stretch >= 0.f)
    {
        for(int k = 0; k < dazzledata::kindCount; k++)
        {
            dazzledata::at(k, 0).stretch = dazzledata::at(k, 1).stretch = sweep.stretch;
        }
    }
    Cvar_SetValueQuick(&vr_dazzlestudio_live, 0.f);
    Cvar_SetValueQuick(&vr_dazzlestudio_turn, 0.f);
    sweepBuild();
    openWindow();
    if(!win.open || sweep.count == 0)
    {
        sweep.tally.check(false, sweepName, win.open ? "no weapons listed (no level loaded?)" : "the window did not open");
        sweep.on = true;
        sweep.at = sweep.count;
        sweepVerdict();
        return;
    }
    sweep.on = true;
    sweep.at = 0;
    sweep.frames = 0;
    sweep.spawnedAt = -1;
    sweep.shotFrame = -1;
    sweep.shotsTaken = 0;
    sweep.skipKind = -1;
    sweep.group = SweepGroup{};
    win.still = 0;
    Con_Printf("dazzle4: %d weapons to sweep%s\n", sweep.count, sweep.zero ? " (no tweaks)" : "");
}
