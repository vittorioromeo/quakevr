#ifdef QVR_TESTS
// vr_elite3_test.qc -- `vr_agrunt_test 238` (vrtesthall, god, notarget): elites recover faster, get up faster
// and resist becoming an active ragdoll (ROUND26.md, "elite3"; vr_elite_recover, vr_elite_getup, vr_elite_steady; his
// words 2026-11-28: "recover faster from a stagger, get up faster from active ragdoll state, and resist becoming an
// active ragdoll a little bit more"). An ordinary armed grunt and an elite one side by side, fresh for each case:
//   0 the thresholds: every knockdown chance (VR_KD_Scale) divided by vr_elite_steady, the time down (VR_KD_DownScale)
//     by vr_elite_getup; a thrown body's strike just over the stagger tier (vr_ragknock_stagger x 1.15) on each: the
//     ordinary one staggers, the elite stands; a parry's stagger time divided by vr_elite_recover
//   1 a stagger (VR_Knockdown_Stagger, a shove's speed, steady: it recovers), E3_TRIALS times: each one's time from the
//     shove to back on its feet; the elite's mean under the ordinary's x E3_STAGGER_MOST
//   2 a knockdown (VR_Knockdown_Start, its time down fixed: vr_knockdown_time_min = _max = E3_DOWN), E3_TRIALS times:
//     each one's time to its get-up due and to standing; the elite's own timer x 1/vr_elite_getup, its rise quicker
// Each case waits on its outcome (back up, fallen, standing), E3_GIVEUP s the safety net (FAIL "timed out").
//   map vrtesthall;wait30;god;notarget;vr_agrunt_test 238     -QuitOn "test 238 over"

float E3_TRIALS = 3;
float E3_GIVEUP = 12;         // s: a trial's safety net
float E3_DOWN = 1.5;          // s: the fixed time down (case 2)
float E3_STAGGER_MOST = 0.92; // the elite's mean stagger at most this share of the ordinary's

float e3_case, e3_trial, e3_frames, e3_t0;
float e3_done[2];             // (ordinary, elite) this trial: 0 going, 1 recovered or standing, 2 fell
float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
float e3_sum[2], e3_risesum[2], e3_n[2];
float e3_keep_min, e3_keep_max;
entity e3_ents[2];

void() VR_E3_Spawn =
{
    vr_att_dist = 200;
    e3_ents[0] = VR_ATT_Spawn(0, WID_SHOTGUN, -70, 0);
    e3_ents[1] = VR_ATT_Spawn(0, WID_SHOTGUN, 70, VR_ATTR_ELITE);
    vr_att_dist = 0;
    e3_done[0] = e3_done[1] = 0;
    e3_took[0] = e3_took[1] = e3_rose[0] = e3_rose[1] = 0;
};

void() VR_E3_Clear =
{
    VR_AGT_Remove(e3_ents[0]);
    VR_AGT_Remove(e3_ents[1]);
    e3_ents[0] = e3_ents[1] = world;
};

// Case 0: the thresholds, at once.
void() VR_E3_Thresholds =
{
    entity n = e3_ents[0];
    entity e = e3_ents[1];
    float steady = cvar_hget(cvarh_vr_elite_steady);
    float getup = cvar_hget(cvarh_vr_elite_getup);
    float recover = cvar_hget(cvarh_vr_elite_recover);
    VR_AGT_Check(sprintf("elite3: the elite is one (%g), the other not (%g)", VR_Attrs(e), VR_Attrs(n)),
        (VR_Attrs(e) & VR_ATTR_ELITE) && !VR_Attrs(n));
    VR_AGT_Check(sprintf("elite3: knockdown chances x%.3f (1 / vr_elite_steady %g)", VR_KD_Scale(e) / max(0.001, VR_KD_Scale(n)),
        steady), VR_ATT_Near(VR_KD_Scale(e) * steady, VR_KD_Scale(n)));
    VR_AGT_Check(sprintf("elite3: time down x%.3f (1 / vr_elite_getup %g)", VR_KD_DownScale(e) / VR_KD_DownScale(n), getup),
        VR_ATT_Near(VR_KD_DownScale(e) * getup, VR_KD_DownScale(n)));
    // A thrown body (a test entity, 80 kg) struck just over the stagger tier on the ordinary one: under it on the elite.
    entity body = spawn();
    body.classname = "elite3_body";
    setorigin(body, n.origin + '0 0 40');
    VR_KdTrig_Class(n, 80);
    float tier = cvar_hget(cvarh_vr_ragknock_stagger) * 1.15;
    float speed = tier * vr_kdt_tweight * max(1, cvar_hget(cvarh_vr_kdtrig_thrown_speed)) / 80;
    makevectors('0 1 0' * vr_agt_player.angles_y);
    n.vr_kdt_bump = e.vr_kdt_bump = 0;
    VR_KdTrig_BodyHit(n, body, 80, v_forward * speed);
    setorigin(body, e.origin + '0 0 40');
    VR_KdTrig_BodyHit(e, body, 80, v_forward * speed);
    remove(body);
    VR_AGT_Check(sprintf("elite3: a thrown body at strike %.2f (%.0f u/s): the ordinary one staggers (%g), the elite stands (%g)",
        tier, speed, n.vr_kdt_bump, e.vr_kdt_bump), n.vr_kdt_bump >= 1 && e.vr_kdt_bump == 0);
    // A parry's stagger: its time divided (VR_Parry_InterruptFor; no ragdoll: the pose's).
    vr_parry_noragdoll = 1;
    VR_Parry_InterruptFor(e, vr_agt_player, 1);
    float elite = vr_parry_last_stagger;
    vr_parry_noragdoll = 0;
    VR_AGT_Check(sprintf("elite3: a parry's 1 s stagger on the elite %.3f s (1 / vr_elite_recover %g)", elite, recover),
        VR_ATT_Near(elite * recover, 1));
};

// Each one's outcome this frame (cases 1, 2).
void(float i) VR_E3_Watch =
{
    entity g = e3_ents[i];
    if(e3_done[i] || g == world)
    {
        return;
    }
    if(e3_case == 2 && g.vr_kd_rise && !e3_rose[i])
    {
        e3_rose[i] = time - e3_t0;
    }
    if(g.health <= 0)
    {
        e3_done[i] = 2;
    }
    else if(!g.vr_knockdown)
    {
        e3_done[i] = 1; // (back on its feet: VR_Knockdown_Afoot)
    }
    else if(e3_case == 1 && !g.vr_kd_stagger)
    {
        e3_done[i] = 2; // (its stagger over, still down: it fell instead)
    }
    e3_took[i] = time - e3_t0;
};

void() VR_E3_Begin =
{
    float i;
    makevectors('0 1 0' * vr_agt_player.angles_y);
    e3_t0 = time;
    for(i = 0; i < 2; i++)
    {
        entity g = e3_ents[i];
        if(e3_case == 1)
        {
            g.velocity = v_forward * 300 + '0 0 60'; // (a two-hand shove's: VR_Push)
            if(!VR_Knockdown_Stagger(g, v_forward, 1, 1) || !g.vr_kd_stagger)
            {
                e3_done[i] = 2;
            }
        }
        else if(!VR_Knockdown_Start(g))
        {
            e3_done[i] = 2;
        }
    }
};

void() VR_E3_Over =
{
    float i;
    for(i = 0; i < 2; i++)
    {
        if(e3_n[i] > 0)
        {
            e3_sum[i] = e3_sum[i] / e3_n[i];
            e3_risesum[i] = e3_risesum[i] / e3_n[i];
        }
    }
    float want = 1 / cvar_hget(cvarh_vr_elite_recover);
    if(e3_case == 1)
    {
        VR_AGT_Check(sprintf("elite3: stagger to back on its feet: ordinary %.2f s, elite %.2f s (x%.2f; 1 / vr_elite_recover %.2f), "
            "%g and %g of %g recovered", e3_sum[0], e3_sum[1], e3_sum[0] > 0 ? e3_sum[1] / e3_sum[0] : 0, want, e3_n[0], e3_n[1],
            E3_TRIALS), e3_n[0] == E3_TRIALS && e3_n[1] == E3_TRIALS && e3_sum[1] < e3_sum[0] * E3_STAGGER_MOST);
        return;
    }
    want = 1 / cvar_hget(cvarh_vr_elite_getup);
    float rise0 = e3_sum[0] - e3_risesum[0];
    float rise1 = e3_sum[1] - e3_risesum[1];
    VR_AGT_Check(sprintf("elite3: knocked down, its get-up due: ordinary %.2f s, elite %.2f s (x%.2f; 1 / vr_elite_getup %.2f)",
        e3_risesum[0], e3_risesum[1], e3_risesum[0] > 0 ? e3_risesum[1] / e3_risesum[0] : 0, want),
        e3_n[0] == E3_TRIALS && e3_n[1] == E3_TRIALS && fabs(e3_risesum[1] - e3_risesum[0] * want) < 0.12);
    VR_AGT_Check(sprintf("elite3: its get-up to standing: ordinary %.2f s, elite %.2f s (x%.2f); down to standing %.2f s against %.2f s",
        rise0, rise1, rise0 > 0 ? rise1 / rise0 : 0, e3_sum[1], e3_sum[0]), rise1 > 0 && rise1 < rise0 * 0.92 && e3_sum[1] < e3_sum[0]);
};

void() VR_E3_Frame =
{
    float i;
    if(e3_frames == 0 && e3_case == 0)
    {
        VR_AGT_Print("elite3: an ordinary and an elite armed grunt: thresholds, staggers, get-ups");
        e3_keep_min = cvar_hget(cvarh_vr_knockdown_time_min);
        e3_keep_max = cvar_hget(cvarh_vr_knockdown_time_max);
        e3_trial = 0;
        e3_sum[0] = e3_sum[1] = e3_risesum[0] = e3_risesum[1] = e3_n[0] = e3_n[1] = 0;
    }
    e3_frames = e3_frames + 1;
    if(e3_frames == 1)
    {
        VR_E3_Spawn();
        return;
    }
    if(e3_case == 0)
    {
        if(e3_frames == 3)
        {
            VR_E3_Thresholds();
            VR_E3_Clear();
            e3_case = 1;
            e3_frames = 0;
        }
        return;
    }
    if(e3_frames == 3)
    {
        if(e3_case == 2)
        {
            cvar_set("vr_knockdown_time_min", ftos(E3_DOWN));
            cvar_set("vr_knockdown_time_max", ftos(E3_DOWN));
        }
        VR_E3_Begin();
        return;
    }
    if(e3_frames < 3)
    {
        return;
    }
    VR_E3_Watch(0);
    VR_E3_Watch(1);
    float timedOut = time - e3_t0 > E3_GIVEUP;
    if(!(e3_done[0] && e3_done[1]) && !timedOut)
    {
        return;
    }
    for(i = 0; i < 2; i++)
    {
        VR_AGT_Print(sprintf("elite3: case %g trial %g: the %s one %s after %.2f s (get-up due %.2f)%s", e3_case, e3_trial,
            i ? "elite" : "ordinary", e3_done[i] == 1 ? "up" : e3_done[i] == 2 ? "fell" : "still going", e3_took[i], e3_rose[i],
            timedOut ? " (timed out)" : ""));
    }
    if(timedOut)
    {
        VR_AGT_Check(sprintf("elite3: case %g trial %g timed out", e3_case, e3_trial), FALSE);
    }
    for(i = 0; i < 2; i++)
    {
        if(e3_done[i] == 1)
        {
            e3_sum[i] = e3_sum[i] + e3_took[i];
            e3_risesum[i] = e3_risesum[i] + e3_rose[i];
            e3_n[i] = e3_n[i] + 1;
        }
    }
    VR_E3_Clear();
    e3_frames = 0;
    e3_trial = e3_trial + 1;
    if(e3_trial < E3_TRIALS)
    {
        return;
    }
    VR_E3_Over();
    e3_trial = 0;
    e3_sum[0] = e3_sum[1] = e3_risesum[0] = e3_risesum[1] = e3_n[0] = e3_n[1] = 0;
    if(e3_case == 1)
    {
        e3_case = 2;
        return;
    }
    cvar_set("vr_knockdown_time_min", ftos(e3_keep_min));
    cvar_set("vr_knockdown_time_max", ftos(e3_keep_max));
    e3_case = 0;
    cvar_set("vr_agrunt_test", "0");
};
#endif
