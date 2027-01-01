// The armed humanoids' weapon-prop pose (QC vr_armedgrunt_pose.qc VR_AGP_Pose and its helpers) in the engine: the same
// float steps in the same order as the QuakeC VM takes them, on QC's own globals and fields (its helpers that stay QC's,
// the parry's, the blows', the chainsaw's engine, read and write them as before), so the results are QuakeC's (agent
// qcpu2). Included by vr_builtins.cpp (qvr::progs, its anonymous namespace), after
// vr_builtins_held.inc and vr_builtins_hitmodel.inc (their builtins are called here as QuakeC calls them).
// Left to QuakeC (agpose answers FALSE before doing anything): the toolgun's ghost (vr_agp_quiet), the debug prints
// (vr_agrunt_debug 2), the Pose Studio's holds and Live mode, the Grip Editor's freeze, test 90's hold, a pole weapon
// (the spear's two-handed hold and thrust: VR_AGP_Pole), a bayonet's thrust (VR_AGP_THRUST).

// QuakeC's float arithmetic (pr_exec.c's ops, pr_cmds.c's builtins): float steps, -ffp-contract=off (vr.cmake).
struct AgV
{
    float x, y, z;
};
inline AgV operator+(AgV a, AgV b)
{
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}
inline AgV operator-(AgV a, AgV b)
{
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
inline AgV operator*(AgV a, float f)
{
    return {a.x * f, a.y * f, a.z * f};
}
inline float agDot(AgV a, AgV b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
} // OP_MUL_V
inline bool agEq(AgV a, AgV b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
inline bool agZero(AgV a)
{
    return a.x == 0.f && a.y == 0.f && a.z == 0.f;
}
inline float agNeg(float f)
{
    return 0.f - f;
} // (FTEQCC's unary minus: 0 - x)
inline float agMin(float a, float b)
{
    return a > b ? b : a;
} // PF_min, PF_max
inline float agMax(float a, float b)
{
    return a < b ? b : a;
}
inline float agSin(float f)
{
    return static_cast<float>(sin(static_cast<double>(f)));
}
inline float agCos(float f)
{
    return static_cast<float>(cos(static_cast<double>(f)));
}
inline float agAtan2(float a, float b)
{
    return static_cast<float>(atan2(static_cast<double>(a), static_cast<double>(b)));
}
inline float agFloor(float f)
{
    return static_cast<float>(floor(static_cast<double>(f)));
}
inline float agFabs(float f)
{
    return static_cast<float>(fabs(static_cast<double>(f)));
}
inline float agRint(float f)
{
    return agpsRint(f);
} // PF_rint
inline float agAnd(float a, float b)
{
    return static_cast<float>(static_cast<int>(a) & static_cast<int>(b));
} // OP_BITAND_F
inline float agOr(float a, float b)
{
    return static_cast<float>(static_cast<int>(a) | static_cast<int>(b));
}
inline float agVlen(AgV v) // PF_vlen
{
    const double d = static_cast<double>(v.x) * v.x + static_cast<double>(v.y) * v.y + static_cast<double>(v.z) * v.z;
    return static_cast<float>(sqrt(d));
}
inline AgV agNormalize(AgV v) // PF_normalize
{
    double d = static_cast<double>(v.x) * v.x + static_cast<double>(v.y) * v.y + static_cast<double>(v.z) * v.z;
    d        = sqrt(d);
    if (d == 0)
    {
        return {0.f, 0.f, 0.f};
    }
    d = 1 / d;
    return {static_cast<float>(v.x * d), static_cast<float>(v.y * d), static_cast<float>(v.z * d)};
}
inline AgV agCross(AgV a, AgV b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
} // VR_Cross
inline AgV agLerp(AgV a, AgV b, float t)
{
    return a + (b - a) * t;
} // VR_Lerp
inline float agSmooth(float x) // VR_Smooth
{
    x = agMin(1.f, agMax(0.f, x));
    return x * x * (3.f - 2.f * x);
}
inline AgV agMirror(AgV v)
{
    return {v.x, agNeg(v.y), v.z};
} // VR_AGP_Mirror
inline AgV agLoad(const float* p)
{
    return {p[0], p[1], p[2]};
}
inline void agStore(float* p, AgV v)
{
    p[0] = v.x;
    p[1] = v.y;
    p[2] = v.z;
}
constexpr float agPi    = 3.14159265f;
constexpr float agToDeg = 180.f / agPi; // (QC's folded constants: 180 / 3.14159265, 3.14159265 / 180)
constexpr float agToRad = agPi / 180.f;

// QC's constants this port reads (FTEQCC keeps no names for them: vr_ad_guns_defs.qc, vr_armedgrunt.qc,
// vr_armedgrunt_pose.qc).
constexpr float agc_QVR_WPNFLAG_SWORD_KIND      = 3840.f;
constexpr float agc_QVR_WPNFLAG_SWORD_KIND_UNIT = 256.f;
constexpr float agc_VR_ADMELEE_HAMMER           = 5.f;
constexpr float agc_VR_ADMELEE_MACE             = 6.f;
constexpr float agc_VR_ADMELEE_PHANTOM          = 7.f;
constexpr float agc_VR_AG_CODE_SHADOWAXE        = 101.f;
constexpr float agc_VR_AG_CODE_WIDOWMAKER       = 102.f;
constexpr float agc_VR_AG_CODE_PLASMAGUN        = 103.f;
constexpr float agc_VR_AG_CODE_ADMELEE          = 110.f;
constexpr float agc_VR_AG_LIFT_TIME             = 0.3f;
constexpr float agc_VR_AGK_TUG_EASE             = 0.25f;
constexpr int   agc_VR_ATTR_ELITE               = 2; // (QC vr_attrs.qc's VR_ATTR_ELITE bit of .vr_attrs)

// QC's names this port reads and writes, found by name at each progs load (any missing: agpose leaves it to QuakeC).
// clang-format off
#define AGP_FIELDS(X) \
    X(vr_ag_kind) X(vr_ag_act) X(vr_ag_act_tick) X(vr_ag_act_hit) X(vr_ag_act_at) X(vr_ag_act_cast) X(vr_ag_act_kind) \
    X(vr_ag_act_speed) X(vr_ag_act_hand) X(vr_ag_act_var) X(vr_ag_act_hitl) X(vr_ag_prop) X(vr_ag_prop2) X(vr_drp_t0) \
    X(vr_ag_took_at) X(vr_ag_took_grab) X(vr_ag_took_org) X(vr_ag_took_fw) X(vr_ag_took_up) X(vr_agk_held) \
    X(vr_agk_live) X(vr_ag_aimw) X(vr_ag_aimdir) X(vr_ag_aim) X(vr_agp_twist) X(vr_ag_kick_at) X(vr_agp_rl_at) \
    X(vr_ag_readyw) X(vr_agp_rdy) X(vr_agp_runw) X(vr_agk_tugt) X(vr_agk_tugw) X(vr_ag_tug_pl) X(vr_ag_strikes_l) \
    X(weaponflags) X(weaponinst) X(vr_ag_left) X(vr_agp_geo) X(vr_agp_muz) X(vr_agp_butt) X(vr_agp_sec) X(vr_ag_hk) \
    X(vr_ag_hk_at) X(vr_ag_pfw) X(vr_ag_pup) X(wi_adup) X(vr_knockdown) X(vr_ag_shieldw) X(vr_ag_shield_at) X(vr_ag_dazzle_hold) \
    X(vr_attrs) X(search_time) X(vr_fa_crouch) X(vr_fa_lunge) X(vr_fa_tuck) X(vr_fa_lean) X(vr_fa_pitch) \
    X(vr_fa_crouch_n) X(vr_fa_lunge_n) X(vr_fa_tuck_n) X(vr_fa_lean_n) X(vr_fa_pitch_n) X(vr_fa_roll_at) \
    X(vr_fa_roll_for) X(vr_fa_roll_yaw) X(vr_fa_pose_at)
#define AGP_GLOBALS(X) \
    X(vr_agp_wr) X(vr_agp_v) X(vr_agp_fw) X(vr_agp_up) X(vr_agp_wo) X(vr_agp_flags) X(vr_agp_wl) X(vr_agp_vl) \
    X(vr_agp_f) X(vr_agp_r) X(vr_agp_quiet) X(vr_agp_events) X(vr_agk_rp) X(vr_agk_rr) X(vr_agk_lp) X(vr_agk_lr) X(vr_agk_er) \
    X(vr_agk_el) X(vr_agk_t) X(vr_agk_on) X(vr_agk_gp) X(vr_agk_gr) X(vr_agk_mode) X(vr_agk_gun) X(vr_agk_stretch) \
    X(vr_agk_tugs) X(vr_agk_hpose) X(vr_agk_hphase) X(vr_agk_hplay) X(vr_agk_test_hold) X(vr_agp_tw) X(vr_agp_ts) \
    X(vr_agp_th) X(vr_agp_tr) X(vr_agp_kw) X(vr_agp_kwfw) X(vr_agp_kc) X(vr_agp_ke) X(vr_agp_kefw) X(vr_agp_sawat) \
    X(vr_agp_sawfw) X(vr_agp_sfw) X(vr_agp_sup) X(vr_agp_gunat) X(vr_agp_onehand) X(vr_agp_gunpose) X(vr_agp_ww) \
    X(vr_agp_wf) X(vr_agp_tq) X(vr_agp_drawr) X(vr_agp_drawl) X(vr_agp_waist) X(vr_agp_elr) X(vr_agp_ell) X(vr_agp_shpole) X(vr_agp_shturn) X(vr_agp_shstretch) \
    X(vr_agp_trq) X(vr_agp_trc) X(vr_agp_trs) X(vr_agk_ba) X(vr_agk_bb) X(vr_agk_bf) X(vr_agk_rep) X(vr_agk_repent) \
    X(vr_agk_k_rp) X(vr_agk_k_rr) X(vr_agk_k_lp) X(vr_agk_k_lr) X(vr_agk_k_er) X(vr_agk_k_el) X(vr_agk_k_t) \
    X(vr_agk_k_gp) X(vr_agk_k_gr) X(vr_agh_set) X(vr_agp_fwl) X(vr_agp_upl) X(vr_agpar_mw) X(vr_am_filled) \
    X(vr_am_kind) X(vr_am_anchor) X(vr_am_anchor_at) X(vr_am_sh_r) X(vr_am_sh_l) X(vr_am_arm) X(vr_am_grip_r) \
    X(vr_am_gun_fw) X(vr_am_fit_scale) X(vr_am_fit_shift) X(vr_am_hand) X(vr_am_gun_rear) X(vr_am_gun_muzzle) \
    X(vr_am_gun_roll) X(vr_am_f_run) X(vr_ad_data) X(vr_am_eye) \
    \
   
#define AGP_FUNCS(X) \
    X(VR_AM_Row) X(VR_AGP_Geo) X(VR_AGP_Strike) X(VR_DRP_Frame) X(VR_AGPar_Pose) X(VR_AGPar_Meet) \
    X(VR_AGP_Saw) X(VR_AGP_Demo) X(VR_AGP_CastLands) X(VR_AGP_ShoveLands) X(VR_AI_Origin) X(VR_AGP_Shield) \
    X(VR_AG_ShieldPole) X(VR_AGP_PoseQC)
#define AGP_CVARS(X) \
    X(vr_agrunt_debug) X(vr_agrunt_freeze) X(vr_agrunt_tug_ik_stretch) X(vr_agrunt_upper) X(vr_agrunt_aim_twist) \
    X(vr_agrunt_take_bend) X(vr_agrunt_take_bend_kneel) X(vr_aglegs) X(vr_agarms_shoulder) X(vr_agrunt_second_reach) \
    X(vr_agrunt_strike_torso) X(vr_agrunt_strike_shoulder) X(vr_agrunt_strike_demo) X(vr_agrunt_reload_time) \
    X(vr_agrunt_reload_ssg) X(vr_heavy_recoil_time) X(vr_grunt_burst) X(vr_elite_reload)
// clang-format on

struct AgpBind
{
    const dprograms_t* progs{nullptr}; // the progs bound for
    bool               ok{false};
#define AGP_DECL_FIELD(n)  int fo_##n{-1};
#define AGP_DECL_GLOBAL(n) float* g_##n{nullptr};
#define AGP_DECL_FUNC(n)   func_t fn_##n{0};
#define AGP_DECL_CVAR(n)   const cvar_t* cv_##n{nullptr};
    AGP_FIELDS(AGP_DECL_FIELD)
    AGP_GLOBALS(AGP_DECL_GLOBAL)
    AGP_FUNCS(AGP_DECL_FUNC)
    AGP_CVARS(AGP_DECL_CVAR)
#undef AGP_DECL_FIELD
#undef AGP_DECL_GLOBAL
#undef AGP_DECL_FUNC
#undef AGP_DECL_CVAR
};
AgpBind agp; // (the server's VM: the main thread)

[[nodiscard]] ddef_t* agpGlobalDef(const char* name) // (once a progs load)
{
    for (int i = 0; i < qcvm->progs->numglobaldefs; i++)
    {
        ddef_t* def = &qcvm->globaldefs[i];
        if (!ZA_STRCMP(PR_GetString(def->s_name), name))
        {
            return def;
        }
    }
    return nullptr;
}

[[nodiscard]] bool agpBound()
{
    if (agp.progs == qcvm->progs)
    {
        return agp.ok;
    }
    agp                = AgpBind{};
    agp.progs          = qcvm->progs;
    bool       ok      = true;
    const auto missing = [&ok](const char* what, const char* name)
    {
        Con_DPrintf("agpose: no %s %s: armed humanoids' poses by QuakeC\n", what, name);
        ok = false;
    };
#define AGP_BIND_FIELD(n)                          \
    if ((agp.fo_##n = ED_FindFieldOffset(#n)) < 0) \
    {                                              \
        missing("field", #n);                      \
    }
#define AGP_BIND_GLOBAL(n)                  \
    if (ddef_t* d = agpGlobalDef(#n))       \
    {                                       \
        agp.g_##n = &qcvm->globals[d->ofs]; \
    }                                       \
    else                                    \
    {                                       \
        missing("global", #n);              \
    }
#define AGP_BIND_FUNC(n)                  \
    if (!(agp.fn_##n = findFunction(#n))) \
    {                                     \
        missing("function", #n);          \
    }
#define AGP_BIND_CVAR(n)                               \
    {                                                  \
        const cvar_t* v = Cvar_FindVar(#n);            \
        if (!v)                                        \
        {                                              \
            v = tunableFind(#n);                       \
        }                                              \
        if (!v)                                        \
        {                                              \
            v = localeffects::dedicatedClientCvar(#n); \
        }                                              \
        if (!v)                                        \
        {                                              \
            missing("cvar", #n);                       \
        }                                              \
        agp.cv_##n = v;                                \
    }
    AGP_FIELDS(AGP_BIND_FIELD)
    AGP_GLOBALS(AGP_BIND_GLOBAL)
    AGP_FUNCS(AGP_BIND_FUNC)
    AGP_CVARS(AGP_BIND_CVAR)
#undef AGP_BIND_FIELD
#undef AGP_BIND_GLOBAL
#undef AGP_BIND_FUNC
#undef AGP_BIND_CVAR
    for (const float* g : bindings().agPose)
    {
        ok = ok && g != nullptr;
    }
    agp.ok = ok;
    return ok;
}

// A setting's value; 0 with no such setting.
[[nodiscard]] float agpCv(const cvar_t* c)
{
    return c ? c->value : 0.f;
}

#define AF(e, n)    (reinterpret_cast<float*>(&(e)->v)[agp.fo_##n])
#define AFP(e, n)   (&AF(e, n))
#define AFV(e, n)   agLoad(AFP(e, n))
#define AFE(e, n)   PROG_TO_EDICT(*reinterpret_cast<int*>(AFP(e, n)))
#define AG(n)       (*agp.g_##n)
#define AGV(n)      agLoad(agp.g_##n)
#define AGSET(n, v) agStore(agp.g_##n, (v))
#define ACV(n)      agpCv(agp.cv_##n)

[[nodiscard]] inline edict_t* agWorld()
{
    return qcvm->edicts;
}
[[nodiscard]] inline bool agHas(const edict_t* e)
{
    return e != qcvm->edicts;
}
[[nodiscard]] inline float agTime()
{
    return pr_global_struct->time;
}
[[nodiscard]] inline AgV agOrigin(const edict_t* e)
{
    return agLoad(e->v.origin);
}

// A QC function's parameters (as the VM passes them) and its run (`self` left as it is: VR_AGP_Pose's).
inline void agArgE(int i, const edict_t* e)
{
    G_INT(OFS_PARM0 + 3 * i) = EDICT_TO_PROG(e);
}
inline void agArgF(int i, float f)
{
    G_FLOAT(OFS_PARM0 + 3 * i) = f;
}
inline void agArgV(int i, AgV v)
{
    agStore(G_VECTOR(OFS_PARM0 + 3 * i), v);
}
[[nodiscard]] inline AgV agRetV()
{
    return agLoad(G_VECTOR(OFS_RETURN));
}
inline void agRun(func_t f, int argc)
{
    qcvm->argc = argc;
    PR_ExecuteProgram(f);
}

// Builtins as QuakeC calls them.
[[nodiscard]] AgV agWdp(const edict_t* e, float a, float what) // weapondrawnpose
{
    agArgE(0, e);
    agArgF(1, a);
    agArgF(2, what);
    qcvm->argc = 3;
    PF_weapondrawnpose();
    return agRetV();
}
[[nodiscard]] AgV agModelVertex(const edict_t* e, float v) // QC modelvertex (modelanchorpoint)
{
    AgV a{0.f, 0.f, 0.f};
    a.x = -2.f - v;
    agArgE(0, e);
    agArgV(1, a);
    qcvm->argc = 2;
    PF_modelanchorpoint();
    return agRetV();
}
// (qcbuiltins2) agModelVertex for `n` vertices of `e` with its model's frame set up once (hitmodel::vertexPoints: the same
// points as modelanchorpoint's; the QC globals untouched: the caller's next agModelVertex sets them as the last of the run
// would). False (nothing done): more than 8, or a value modelanchorpoint reads otherwise (below 0: a triangle or nothing).
[[nodiscard]] bool agModelVertices(const edict_t* e, const float* vs, int n, AgV* out)
{
    constexpr int most = 8;
    if (n > most)
    {
        return false;
    }
    int verts[most];
    for (int i = 0; i < n; ++i)
    {
        const float a0 = -2.f - vs[i]; // (modelanchorpoint's reading of its argument, as agModelVertex passes it)
        if (!(a0 <= -2.f))
        {
            return false;
        }
        verts[i] = static_cast<int>(-a0 - 2.f + 0.5f);
    }
    glm::vec3 pts[most];
    hitmodel::vertexPoints(const_cast<edict_t*>(e), verts, n, glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]}, pts);
    for (int i = 0; i < n; ++i)
    {
        out[i] = {pts[i].x, pts[i].y, pts[i].z};
    }
    return true;
}
void agMakeVectors(AgV a) // makevectors
{
    vec3_t ang{a.x, a.y, a.z};
    AngleVectors(ang, pr_global_struct->v_forward, pr_global_struct->v_right, pr_global_struct->v_up);
}
[[nodiscard]] AgV agVecToAngles(AgV v) // PF_vectoangles
{
    float yaw, pitch;
    if (v.y == 0 && v.x == 0)
    {
        yaw   = 0;
        pitch = v.z > 0 ? 90.f : 270.f;
    }
    else
    {
        // (C's double atan2 and sqrt, as pr_cmds.c's: not C++'s float overloads)
        yaw = static_cast<float>(static_cast<int>(atan2(static_cast<double>(v.y), static_cast<double>(v.x)) * 180 / M_PI));
        if (yaw < 0)
        {
            yaw += 360;
        }
        const float forward = static_cast<float>(sqrt(static_cast<double>(v.x * v.x + v.y * v.y)));
        pitch               = static_cast<float>(
            static_cast<int>(atan2(static_cast<double>(v.z), static_cast<double>(forward)) * 180 / M_PI));
        if (pitch < 0)
        {
            pitch += 360;
        }
    }
    return {pitch, yaw, 0.f};
}
bool agSwingIsDry();
void agSetOrigin(edict_t* e, AgV o) // PF_setorigin
{
    agStore(e->v.origin, o);
    if (!agSwingIsDry())
    {
        SV_LinkEdict(e, false);
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The helpers (vr_armedgrunt_pose.qc, vr_armedmon.qc, vr_armedgrunt.qc), each as its QC.

// VR_AM_PoseKind: the kind whose pose keys, grips and holds row `k` takes (vr_agpose_shared.h: AD's death guard, row 4,
// VR_AGK_KIND_ADKNIGHT; the crossbow knight, row 5, VR_AGK_KIND_ADCROSSBOW (retarget2); without AD's data the knight's,
// as VR_AM_Resolve; adposekind: before, this read the row itself, so in the game AD's rows took no keys at all). The
// game's VR_AM_PoseKind the same (qcidiom1: it said 4 for both knights).
[[nodiscard]] float agPoseKind(float k)
{
    if (k < VR_AGK_KIND_ADKNIGHT || k == VR_AGK_KIND_OGRE)
    {
        return k;
    }
    if (vr_ad_mounted.value == 0.f)
    {
        return VR_AGK_KIND_KNIGHT;
    }
    return k >= VR_AGK_KIND_ADCROSSBOW ? VR_AGK_KIND_ADCROSSBOW : VR_AGK_KIND_ADKNIGHT;
}

void agRow(float k) // VR_AM_Row (filled: at once)
{
    if (AG(vr_am_filled) == VR_QC_AgRigBaseGen() && k == AG(vr_am_kind)) // (rigauto3: its generation, VR_AM_Row)
    {
        return;
    }
    agArgF(0, k);
    agRun(agp.fn_VR_AM_Row, 1);
}
[[nodiscard]] AgV agFit(edict_t* g, AgV l) // VR_AM_Fit
{
    agRow(AF(g, vr_ag_kind));
    const AgV sc = AGV(vr_am_fit_scale), sh = AGV(vr_am_fit_shift);
    return {l.x * sc.x + sh.x, l.y * sc.y + sh.y, l.z * sc.z + sh.z};
}
void agBody(edict_t* g) // VR_AGP_Body
{
    agMakeVectors({0.f, g->v.angles[1], 0.f});
    AGSET(vr_agp_f, agLoad(pr_global_struct->v_forward));
    AGSET(vr_agp_r, agLoad(pr_global_struct->v_right));
}
[[nodiscard]] AgV agToWorld(AgV l) // VR_AGP_ToWorld
{
    return AGV(vr_agp_f) * l.x - AGV(vr_agp_r) * l.y + AgV{0.f, 0.f, 1.f} * l.z;
}
[[nodiscard]] AgV agToLocal(AgV w) // VR_AGP_ToLocal
{
    return {agDot(w, AGV(vr_agp_f)), agNeg(agDot(w, AGV(vr_agp_r))), w.z};
}
[[nodiscard]] AgV agNlerp(AgV a, AgV b, float t) // VR_AGP_Nlerp
{
    const AgV m = a + (b - a) * t;
    return agVlen(m) > 0.0001f ? agNormalize(m) : b;
}
[[nodiscard]] AgV agBezier(AgV a, AgV c, AgV b, float t) // VR_AGP_Bezier
{
    return a * ((1.f - t) * (1.f - t)) + c * (2.f * t * (1.f - t)) + b * (t * t);
}
[[nodiscard]] float agEase(float x, float to, float rate) // VR_AGP_Ease
{
    const float ft = pr_global_struct->frametime;
    return x < to ? agMin(to, x + rate * ft) : agMax(to, x - rate * ft);
}
[[nodiscard]] AgV agRotate(AgV v, AgV k, float deg) // VR_AG_Rotate
{
    const float c = agCos(deg * agToRad);
    const float s = agSin(deg * agToRad);
    AgV         kv;
    kv.x = k.y * v.z - k.z * v.y;
    kv.y = k.z * v.x - k.x * v.z;
    kv.z = k.x * v.y - k.y * v.x;
    return v * c + kv * s + k * (agDot(k, v) * (1.f - c));
}
[[nodiscard]] float agClass(float wid) // VR_AG_Class
{
    if (wid < 0 || wid == WID_FIST)
    {
        return VR_AG_CLASS_FISTS;
    }
    if (wid == WID_AXE || wid == WID_SWORD || wid == WID_CROWBAR || wid == WID_CHAINSAW || wid == WID_MJOLNIR ||
        wid == WID_SUPERAXE)
    {
        return VR_AG_CLASS_MELEE;
    }
    if (wid == WID_GRENADE_LAUNCHER || wid == WID_ROCKET_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ADROCKET ||
        wid == WID_ADGRENADE)
    {
        return VR_AG_CLASS_EXPLOSIVE;
    }
    if (wid == WID_NAILGUN || wid == WID_SUPER_NAILGUN || wid == WID_LIGHTNING || wid == WID_LASER_CANNON ||
        wid == WID_ADPYRO || wid == WID_ADFUMIGATOR)
    {
        return VR_AG_CLASS_AUTO;
    }
    if ((wid == WID_GRUNTGUN && ACV(vr_grunt_burst) != 0.f) || wid == WID_ADPLASMA || wid == WID_ADCENTURION)
    {
        return VR_AG_CLASS_BURST;
    }
    return VR_AG_CLASS_GUN;
}
[[nodiscard]] float agMeleeKind(float flags) // VR_ADMelee_Kind
{
    return agFloor(agAnd(flags, agc_QVR_WPNFLAG_SWORD_KIND) / agc_QVR_WPNFLAG_SWORD_KIND_UNIT);
}
[[nodiscard]] bool agMeleeHeavy(float k) // VR_ADMelee_Heavy
{
    return k == agc_VR_ADMELEE_HAMMER || k == agc_VR_ADMELEE_MACE || k == agc_VR_ADMELEE_PHANTOM;
}
[[nodiscard]] bool agHeavy(edict_t* p) // VR_AGP_Heavy
{
    if (agHas(AFE(PROG_TO_EDICT(p->v.owner), vr_ag_prop2)))
    {
        return false;
    }
    const float wid = p->v.weapon;
    if (wid == WID_SWORD)
    {
        return agMeleeHeavy(agMeleeKind(AF(p, weaponflags)));
    }
    return wid == WID_AXE || wid == WID_MJOLNIR || wid == WID_CHAINSAW || wid == WID_SUPERAXE;
}
// Its held melee weapon's class for the readable swing (meleetell::weaponClass; QC VR_AGP_TellClass)
[[nodiscard]] int agTellClass(edict_t* g)
{
    edict_t* p = AFE(g, vr_ag_prop);
    if (!agHas(p))
    {
        return meleetell::classSword;
    }
    return meleetell::weaponClass(agHeavy(p), p->v.weapon, agMeleeKind(AF(p, weaponflags)));
}
[[nodiscard]] AgV agV(const glm::vec3& v)
{
    return {v.x, v.y, v.z};
}
[[nodiscard]] glm::vec3 agGlm(AgV v)
{
    return {v.x, v.y, v.z};
}
[[nodiscard]] float agHoldCode(edict_t* p) // VR_AGH_Code
{
    const float wid = p->v.weapon;
    if (AG(vr_ad_data) != 0.f && agHas(AFE(p, weaponinst)) && AF(AFE(p, weaponinst), wi_adup) != 0.f)
    {
        if (wid == WID_AXE)
        {
            return agc_VR_AG_CODE_SHADOWAXE;
        }
        if (wid == WID_SUPER_SHOTGUN)
        {
            return agc_VR_AG_CODE_WIDOWMAKER;
        }
        if (wid == WID_LIGHTNING)
        {
            return agc_VR_AG_CODE_PLASMAGUN;
        }
    }
    if (wid == WID_SWORD)
    {
        const float k = agMeleeKind(AF(p, weaponflags));
        return agMeleeHeavy(k) ? agc_VR_AG_CODE_ADMELEE + k : static_cast<float>(WID_SWORD);
    }
    return wid;
}
[[nodiscard]] float agHands(edict_t* g, edict_t* p) // VR_AGH_Hands
{
    AG(vr_agh_set) = 0.f;
    if (!agHas(p) || !agHas(g) || agHas(AFE(g, vr_ag_prop2)))
    {
        return 0.f;
    }
    const AgV h    = agWdp(agWorld(), agPoseKind(AF(g, vr_ag_kind)) * 1000.f + agHoldCode(p), 24.f);
    AG(vr_agh_set) = h.y;
    return h.x;
}
[[nodiscard]] bool agTwoHanded(edict_t* p) // VR_AGP_TwoHanded
{
    edict_t* owner = PROG_TO_EDICT(p->v.owner);
    if (agHas(AFE(owner, vr_ag_prop2)))
    {
        return false;
    }
    const float h = agHands(owner, p);
    if (twohand::poleWeapon(weapons::slotForName(PR_GetString(p->v.model))))
    {
        return AG(vr_agh_set) != 1.f;
    }
    return h != 0.f ? (h == 2.f) : agHeavy(p);
}

constexpr float agPunch = 1.f, agSwing = 2.f, agSaw = 3.f, agShove = 4.f, agCast = 5.f, agThrust = 6.f; // VR_AGP_PUNCH...
constexpr float agfLeft = 2.f, agfLeftWpn = 8.f, agfFree = 4.f, agfTwo = 16.f, agfBody = 32.f, agfFixed = 1.f;
constexpr float agfAnchor = 64.f, agfReach = 128.f;

[[nodiscard]] float agSpeed(edict_t* g) // VR_AGP_Speed
{
    const float sp  = AF(g, vr_ag_act_speed);
    const float act = AF(g, vr_ag_act);
    return (sp > 0 && sp < 1 && (act == agSwing || act == agPunch)) ? agMax(0.1f, sp) : 1.f;
}
void agTimes(edict_t* g) // VR_AGP_Times
{
    float       tw, ts, th = 0.f, tr;
    const float act = AF(g, vr_ag_act);
    AG(vr_agp_th)   = 0.f;
    if (act == agPunch)
    {
        const float k = AF(g, vr_ag_act_kind);
        tw            = k == 0 ? 0.08f : k == 1 ? 0.12f : 0.14f;
        ts            = k == 0 ? 0.1f : k == 1 ? 0.11f : 0.13f;
        tr            = k == 0 ? 0.18f : 0.24f;
        meleetell::punchTimes(tw, ts, tr); // (meleeunarmed: each phase by its multiplier, vr_unarmed_tell_mul_*)
    }
    else if (act == agSaw)
    {
        const onesaw::Times t = onesaw::oneHanded(static_cast<int>(agPoseKind(AF(g, vr_ag_kind))))
                                    ? onesaw::times(static_cast<int>(AF(g, vr_ag_act_kind)))
                                    : onesaw::twoHandedTimes;
        tw                    = t.wind;
        ts                    = t.blow;
        th                    = t.hold;
        tr                    = t.back;
        meleetell::skillTimes(tw, tr); // (meleeskill: its revving up and its way back by the difficulty)
    }
    else if (act == agCast)
    {
        tw = 0.3f; // VR_AGP_CAST_RAISE, _HOLD, _LOWER
        ts = 0.45f;
        tr = 0.3f;
    }
    else if (act == agShove)
    {
        tw = 0.18f; // VR_AGP_SHOVE_WIND, _PUSH, _RECOVER, _BACK
        ts = 0.12f;
        th = 0.1f;
        tr = 0.16f;
        meleetell::shoveTimes(tw, ts, th, tr); // (meleeunarmed: as a punch's)
    }
    else
    {
        edict_t*   prop  = AFE(g, vr_ag_prop);
        const bool heavy = agHas(prop) && agHeavy(prop);
        tw               = heavy ? 0.36f : 0.28f;
        ts               = heavy ? 0.18f : 0.15f;
        tr               = heavy ? 0.36f : 0.3f;
        if (act == agSwing)
        {
            meleetell::swingTimes(agTellClass(g), AF(g, vr_ag_act_kind), tw, ts, tr); // (its recovery from above)
        }
    }
    const float sp = agSpeed(g);
    if (sp < 1)
    {
        tw = tw / sp;
        ts = ts / sp;
        th = th / sp;
        tr = tr / sp;
    }
    AG(vr_agp_tw) = tw;
    AG(vr_agp_ts) = ts;
    AG(vr_agp_th) = th;
    AG(vr_agp_tr) = tr;
}
[[nodiscard]] AgV agTargetLocal(edict_t* g) // VR_AGP_TargetLocal
{
    edict_t* t = PROG_TO_EDICT(g->v.enemy);
    if (!agHas(t))
    {
        return {40.f, 0.f, 10.f};
    }
    agArgE(0, t);
    agRun(agp.fn_VR_AI_Origin, 1);
    const AgV   o  = agRetV();
    const float up = agAnd(t->v.flags, FL_CLIENT) != 0.f ? 8.f : (t->v.mins[2] + t->v.maxs[2]) * 0.5f;
    const AgV   at = o + AgV{0.f, 0.f, 1.f} * up;
    return agToLocal(at - agOrigin(g));
}
void agStrike(edict_t* g, edict_t* p, AgV from, AgV dir) // VR_AGP_Strike (QuakeC's)
{
    agArgE(0, g);
    agArgE(1, p);
    agArgV(2, from);
    agArgV(3, dir);
    agRun(agp.fn_VR_AGP_Strike, 4);
}
void agCallGE(func_t f, edict_t* g, edict_t* p)
{
    agArgE(0, g);
    agArgE(1, p);
    agRun(f, 2);
}
// Arm `left`'s reach (rigauto3: vr_agpose_rigbase's left arm its own; off: vr_am_arm, as before)
[[nodiscard]] float agArmOf(float left)
{
    return qvr::agrigbase::armOf(static_cast<int>(AG(vr_am_kind)), left != 0.f ? 1 : 0, AG(vr_am_arm));
}
[[nodiscard]] AgV agHang(float left) // VR_AGP_Hang
{
    const AgV sh = left != 0.f ? AGV(vr_am_sh_l) : AGV(vr_am_sh_r);
    const AgV d  = agNormalize(left != 0.f ? AgV{0.3f, 0.15f, -1.f} : AgV{0.3f, -0.15f, -1.f});
    return sh + d * (0.8f * agArmOf(left) + 2.5f);
}

void agPunchBlow(edict_t* g, AgV fist, AgV way) // VR_AGP_PunchBlow: a punch's blow, its fist at `fist` moving along `way`
{
    AF(g, vr_ag_act_hit) = 1.f;
    agBody(g);
    const AgV fw = agToWorld(way);
    agStrike(g, agWorld(), agOrigin(g) + agToWorld(fist) - agNormalize(fw) * 6.f, agNormalize(fw));
    agBody(g);
}

void agFists(edict_t* g, AgV handL) // VR_AGP_Fists
{
    (void)handL;
    AF(g, vr_ag_readyw) = agEase(AF(g, vr_ag_readyw), agHas(PROG_TO_EDICT(g->v.enemy)) ? 0.75f : 0.f, 3.f);
    float       k       = AF(g, vr_ag_readyw);
    AgV         r{9.f, -5.f, 13.f}; // VR_AGP_GUARD_R
    AgV         l{11.f, 5.f, 15.f}; // VR_AGP_GUARD_L
    const float s = agTime() - AF(g, vr_ag_act_at);
    if (AF(g, vr_ag_act) == agPunch)
    {
        agTimes(g);
        const float tw = AG(vr_agp_tw), ts = AG(vr_agp_ts), tr = AG(vr_agp_tr);
        const float kind  = AF(g, vr_ag_act_kind);
        const bool  left  = kind == 0 || kind == 2;
        const AgV   sh    = left ? AgV{0.f, 9.7f, 12.f} : AgV{0.f, -9.7f, 12.f}; // VR_AGP_SHOULDER_L, _R
        const AgV   guard = left ? l : r;
        AgV         tl    = agTargetLocal(g);
        if (kind == 4)
        {
            tl.z = tl.z + 4.f;
        }
        const AgV d    = tl - sh;
        const AgV hit  = sh + agNormalize(d) * agMin(agVlen(d) - 2.f, 21.f); // VR_AGP_ARM_REACH
        AgV       wind = guard - AgV{3.f, 0.f, 0.f};
        AgV       ctl  = (guard + hit) * 0.5f;
        if (kind == 2 || kind == 3)
        {
            wind = guard + (left ? AgV{-4.f, 8.f, 0.f} : AgV{-4.f, -8.f, 0.f});
            ctl  = sh + (left ? AgV{12.f, 12.f, 3.f} : AgV{12.f, -12.f, 3.f});
        }
        else if (kind == 4)
        {
            wind = {6.f, -6.f, 2.f};
            ctl  = {13.f, -5.f, 3.f};
        }
        AgV   fist;
        float m = 1.f;
        if (s < tw)
        {
            fist = agLerp(guard, wind, agSmooth(s / tw));
            m    = k + (1.f - k) * agSmooth(s * agSpeed(g) / 0.06f);
        }
        else if (s < tw + ts)
        {
            // (meleeunarmed: its strike to the blow and its follow-through each by its multiplier)
            const float u  = meleetell::punchFrac((s - tw) / ts);
            const float pe = agSmooth(u);
            fist           = agBezier(wind, ctl, hit, pe);
            if (AF(g, vr_ag_act_hit) == 0.f && u >= meleetell::punchBlow)
            {
                agPunchBlow(g, fist, fist - wind);
            }
        }
        else
        {
            // (meleeunarmed: a blow the strike's last frames stepped over -- its follow-through shorter than a frame --
            // lands now from its full reach, never lost)
            if (AF(g, vr_ag_act_hit) == 0.f)
            {
                agPunchBlow(g, hit, hit - wind);
            }
            const float u2 = (s - AG(vr_agp_tw) - AG(vr_agp_ts)) / AG(vr_agp_tr);
            (void)tr;
            fist = agLerp(hit, guard, agSmooth(u2));
            m    = 1.f - (1.f - k) * agSmooth((u2 - 0.6f) / 0.4f);
        }
        k = m;
        if (left)
        {
            l = fist;
        }
        else
        {
            r = fist;
        }
    }
    agRow(AF(g, vr_ag_kind));
    const float kg = agMin(1.f, k / 0.75f);
    AG(vr_agp_wr)  = 1.f;
    AGSET(vr_agp_v, agLerp(agHang(0.f), agFit(g, r), kg) - AGV(vr_am_anchor_at));
    AG(vr_agp_flags) = agfLeft;
    AG(vr_agp_wl)    = 1.f;
    AGSET(vr_agp_vl, agLerp(agHang(1.f), agFit(g, l), kg) - AGV(vr_am_anchor_at));
}

void agSwingKeys(edict_t* g, float kind) // VR_AGP_SwingKeys (meleetell::keys: its class's, the one table)
{
    const meleetell::Keys& k = meleetell::keys(agTellClass(g), kind);
    AGSET(vr_agp_kw, agV(k.w));
    AGSET(vr_agp_kwfw, agV(k.wfw));
    AGSET(vr_agp_kc, agV(k.c));
    AGSET(vr_agp_ke, agV(k.e));
    AGSET(vr_agp_kefw, agV(k.efw));
}
[[nodiscard]] bool agRightSwings(edict_t* g) // VR_AGP_RightSwings
{
    return !agHas(AFE(g, vr_ag_prop2)) || AF(g, vr_ag_act_hand) != 1.f;
}
[[nodiscard]] bool agSwingOneHand(edict_t* g, edict_t* p) // VR_AGP_SwingOneHand
{
    return AF(g, vr_ag_act) == agSwing && agHas(p) && p->v.weapon != WID_CHAINSAW && !agHas(AFE(g, vr_ag_prop2));
}
[[nodiscard]] AgV agArc(AgV v, AgV a, AgV b) // VR_AGP_Arc
{
    AgV         k = agCross(a, b);
    const float s = agVlen(k);
    const float c = agDot(a, b);
    if (s < 0.00001f)
    {
        if (c > 0)
        {
            return v;
        }
        k = agCross(a, agFabs(a.z) < 0.9f ? AgV{0.f, 0.f, 1.f} : AgV{1.f, 0.f, 0.f});
        return agRotate(v, agNormalize(k), 180.f);
    }
    return agRotate(v, k * (1.f / s), agAtan2(s, c) * agToDeg);
}
void agGeo(edict_t* p) // VR_AGP_Geo (QuakeC's, once a weapon)
{
    if (AF(p, vr_agp_geo) != 0.f)
    {
        return;
    }
    agArgE(0, p);
    agRun(agp.fn_VR_AGP_Geo, 1);
}
void agSawHold(edict_t* g, float rdy) // VR_AGP_SawHold
{
    agRow(AF(g, vr_ag_kind));
    const AgV g0 = agNormalize(AGV(vr_am_gun_fw));
    const AgV d  = rdy != 0.f ? agNormalize(AgV{0.88f, 0.45f, 0.1f}) : agNormalize(g0 + AgV{0.5f, 0.f, -0.25f});
    const AgV at = AGV(vr_am_sh_r) + agArc(AGV(vr_am_grip_r) - AGV(vr_am_sh_r), g0, d);
    const AgV sh = AGV(vr_am_fit_shift), sc = AGV(vr_am_fit_scale);
    AGSET(vr_agp_sawat, (AgV{(at.x - sh.x) / sc.x, (at.y - sh.y) / sc.y, (at.z - sh.z) / sc.z}));
    AGSET(vr_agp_sawfw, d);
}
[[nodiscard]] AgV agSawReach(edict_t* p, AgV at, AgV fw) // VR_AGP_SawReach
{
    agGeo(p);
    const AgV sec = AFV(p, vr_agp_sec);
    if (agZero(sec) || sec.z >= 999)
    {
        return at;
    }
    fw               = agNormalize(fw);
    const AgV   up   = agNormalize(AgV{0.f, 0.f, 1.f} - fw * fw.z);
    const AgV   side = agCross(up, fw);
    const AgV   off  = fw * sec.x + side * sec.y + up * sec.z;
    const float most = 0.9f * agArmOf(1.f);
    const AgV   shL = AGV(vr_am_sh_l), shR = AGV(vr_am_sh_r);
    for (float i = 0; i < 3; i++)
    {
        const AgV   h = at + off;
        const float d = agVlen(h - shL);
        if (d > most)
        {
            at = at - agNormalize(h - shL) * (d - most);
        }
        const float mr = 0.92f * AG(vr_am_arm);
        const float dr = agVlen(at - shR);
        if (dr > mr)
        {
            at = shR + (at - shR) * (mr / dr);
        }
    }
    return at;
}
void agOrient(AgV t, AgV b, AgV r, AgV hint) // VR_AGP_Orient
{
    b            = agNormalize(b);
    AgV       x0 = agArc({1.f, 0.f, 0.f}, t, b);
    AgV       z0 = agArc({0.f, 0.f, 1.f}, t, b);
    const AgV r0 = agArc(r, t, b);
    AgV       rp = r0 - b * agDot(r0, b);
    AgV       hp = hint - b * agDot(hint, b);
    if (agVlen(rp) > 0.001f && agVlen(hp) > 0.001f)
    {
        rp              = agNormalize(rp);
        hp              = agNormalize(hp);
        const float ang = agAtan2(agDot(agCross(rp, hp), b), agDot(rp, hp)) * agToDeg;
        x0              = agRotate(x0, b, ang);
        z0              = agRotate(z0, b, ang);
    }
    const AgV fw = agNormalize(x0);
    AGSET(vr_agp_fw, fw);
    AGSET(vr_agp_up, agNormalize(z0 - fw * agDot(z0, fw)));
}
[[nodiscard]] AgV agInFrame(AgV l) // VR_AGP_InFrame
{
    const AgV fw = AGV(vr_agp_fw), up = AGV(vr_agp_up);
    return fw * l.x + agCross(up, fw) * l.y + up * l.z;
}
[[nodiscard]] AgV agRunBob(edict_t* g) // VR_AGP_RunBob
{
    agRow(AF(g, vr_ag_kind));
    const float fr      = AG(vr_am_f_run);
    const bool  running = g->v.frame >= fr && g->v.frame < fr + 8;
    AF(g, vr_agp_runw)  = agEase(AF(g, vr_agp_runw), running ? 1.f : 0.f, 4.f);
    const float ph      = agTime() * 1.25f * 6.2832f;
    const float w       = AF(g, vr_agp_runw);
    return AgV{0.f, 0.f, 1.f} * (0.8f * w * agSin(ph * 2.f)) + AgV{0.f, 1.f, 0.f} * (0.6f * w * agSin(ph));
}
void agBladeHand(edict_t* p, AgV fw, AgV edge) // VR_AGP_BladeHand
{
    agGeo(p);
    const AgV muz = AFV(p, vr_agp_muz);
    const AgV t   = agVlen(muz) > 1 ? agNormalize(muz) : AgV{1.f, 0.f, 0.f};
    agOrient(t, fw, {1.f, 0.f, 0.f}, edge);
}

void agMelee(edict_t* g, edict_t* p) // VR_AGP_Melee
{
    const bool saw      = p->v.weapon == WID_CHAINSAW;
    AF(g, vr_ag_readyw) = agEase(AF(g, vr_ag_readyw), 0.7f, 3.f);
    AgV ready           = saw ? AgV{9.f, -7.f, 1.f} : AgV{10.f, -7.f, 4.f}; // VR_AGP_SAW_READY, VR_AGP_READY
    AgV readyFw         = agNormalize(saw ? AgV{0.95f, 0.05f, 0.25f} : AgV{0.3f, 0.1f, 0.95f});
    AF(g, vr_agp_rdy)   = agEase(AF(g, vr_agp_rdy), agHas(PROG_TO_EDICT(g->v.enemy)) ? 1.f : 0.f, 2.5f);
    const float rk      = agSmooth(AF(g, vr_agp_rdy));
    const bool  two     = agTwoHanded(p);
    if (saw)
    {
        agSawHold(g, 0.f);
        const AgV sawCarry   = AGV(vr_agp_sawat);
        const AgV sawCarryFw = AGV(vr_agp_sawfw);
        agSawHold(g, 1.f);
        ready   = agLerp(sawCarry, AGV(vr_agp_sawat), rk);
        readyFw = agNlerp(sawCarryFw, AGV(vr_agp_sawfw), rk);
    }
    else
    {
        {
            glm::vec3 r = agGlm(ready), rf = agGlm(readyFw);
            meleetell::guard(agTellClass(g), r, rf); // (its class's natural guard)
            ready   = agV(r);
            readyFw = agV(rf);
        }
        ready   = agLerp(two ? AgV{9.f, -5.f, 3.f} : AgV{6.f, -9.f, 3.f}, ready, rk); // VR_AGP_PORT, VR_AGP_CARRY_R
        readyFw = agNlerp(agNormalize(two ? AgV{0.35f, 0.55f, 0.75f} : AgV{0.95f, -0.1f, 0.15f}), readyFw, rk);
    }
    AgV         pos = ready;
    AgV         fw  = readyFw;
    AgV         edge{1.f, 0.f, 0.f};
    const float s      = agTime() - AF(g, vr_ag_act_at);
    const float act    = AF(g, vr_ag_act);
    float       noteDz = 0.f; // (the Rig Studio's probe: meleetell::note)
    if ((act == agSwing || act == agSaw) && agRightSwings(g))
    {
        agTimes(g);
        const AgV   tl = agTargetLocal(g);
        const float dz = agMin(12.f, agMax(-12.f, tl.z - 8.f));
        noteDz         = dz;
        AgV         w, wfw, c, e, efw;
        const float kind = AF(g, vr_ag_act_kind);
        if (saw)
        {
            w   = {5.f, -8.f, 4.f};
            wfw = {0.95f, 0.f, 0.3f};
            e   = {14.f, -2.f, 0.f};
            e.z = e.z + dz;
            efw = agNormalize(tl - e);
            c   = (w + e) * 0.5f;
        }
        else
        {
            agSwingKeys(g, kind);
            w   = AGV(vr_agp_kw);
            wfw = AGV(vr_agp_kwfw);
            c   = AGV(vr_agp_kc);
            e   = AGV(vr_agp_ke);
            efw = AGV(vr_agp_kefw);
        }
        const int  tellCls = agTellClass(g);
        const bool tell    = act == agSwing && !saw;
        if (tell)
        {
            w = agV(meleetell::chamberOf(tellCls, agGlm(w), agGlm(c))); // (drawn further back)
        }
        if (!saw)
        {
            c.z = c.z + dz * 0.5f;
            e.z = e.z + dz;
        }
        wfw            = agNormalize(wfw);
        efw            = agNormalize(efw);
        const AgV cfw  = agNormalize(c - AgV{0.f, -9.7f, 12.f}) * 2.f;
        edge           = agNormalize(efw - wfw);
        const float tw = AG(vr_agp_tw), ts = AG(vr_agp_ts), th = AG(vr_agp_th), tr = AG(vr_agp_tr);
        const float tStrike = tw + ts;
        if (s < tw)
        {
            const float u = agSmooth(tell ? meleetell::windFrac(s, tw, tellCls) : s / tw); // (then its hold)
            pos           = agLerp(ready, w, u);
            fw            = agNlerp(readyFw, wfw, u);
        }
        else if (s < tStrike)
        {
            // (a swing's strike and follow-through each by its multiplier: the blow at the strike's end)
            const float x  = (s - tw) / ts;
            const float u1 = agSmooth(tell ? meleetell::strikeFrac(x) : x);
            pos            = agBezier(w, c, e, u1);
            fw             = agNormalize(agBezier(wfw, cfw, efw, u1));
            if (AF(g, vr_ag_act_hit) == 0.f && u1 >= meleetell::blowEased && !saw)
            {
                AF(g, vr_ag_act_hit) = 1.f;
                agBody(g);
                const AgV from = agOrigin(g) + agToWorld(pos);
                agStrike(g, p, from, agNormalize(agToWorld(tl - pos)));
                agBody(g);
            }
        }
        else if (s < tStrike + th)
        {
            const float u3 = (s - tStrike) / agMax(th, 0.01f);
            pos            = e + efw * (1.5f * agSin(u3 * 6.2832f * 3.f));
            fw             = efw;
        }
        else
        {
            const float u2 = agSmooth((s - tStrike - th) / tr);
            pos            = agLerp(e, ready, u2);
            fw             = agNlerp(efw, readyFw, u2);
        }
    }
    edge = agNormalize(edge - fw * agDot(edge, fw));
    if (agZero(edge))
    {
        edge = {0.f, 0.f, 1.f};
    }
    agBody(g);
    agRow(AF(g, vr_ag_kind));
    AG(vr_agp_wr) = 1.f;
    AGSET(vr_agp_v, agFit(g, pos) - AGV(vr_am_anchor_at));
    if (saw)
    {
        AGSET(vr_agp_v, agSawReach(p, AGV(vr_agp_v) + AGV(vr_am_anchor_at), fw) - AGV(vr_am_anchor_at));
    }
    else
    {
        meleetell::note(g, agTellClass(g), agGlm(AGV(vr_am_fit_scale)), agGlm(AGV(vr_am_fit_shift)), noteDz, agGlm(pos));
    }
    AGSET(vr_agp_fw, agToWorld(fw));
    AGSET(vr_agp_up, agToWorld(edge));
    AG(vr_agp_wo) = 0.f;
    if (!two || agSwingOneHand(g, p))
    {
        AG(vr_agp_flags) = agfLeft;
        AG(vr_agp_wl)    = 1.f;
        AGSET(vr_agp_vl, agLerp(agHang(1.f), agFit(g, {7.f, 9.f, 4.f}), rk) - AGV(vr_am_anchor_at)); // VR_AGP_FREE_L
    }
    else if ((agHands(g, p) == 2.f) && (AG(vr_agh_set) == 2.f))
    {
        AG(vr_agp_flags) = agfTwo;
    }
}

void agMeleeLeft(edict_t* g, edict_t* p) // VR_AGP_MeleeLeft
{
    const float r       = agSmooth(AF(g, vr_agp_rdy));
    const AgV   carry   = agMirror({6.f, -9.f, 3.f});
    const AgV   carryFw = agMirror({0.95f, -0.1f, 0.15f});
    AgV         pos     = agLerp(carry, {10.f, 7.f, 4.f}, r); // VR_AGP_READY_L
    const AgV   readyFw = agNlerp(agNormalize(carryFw), agNormalize({0.3f, -0.1f, 0.95f}), r);
    AgV         fw      = readyFw;
    const AgV   ready   = pos;
    AgV         edge{1.f, 0.f, 0.f};
    const float s = agTime() - AF(g, vr_ag_act_at);
    if (AF(g, vr_ag_act) == agSwing && AF(g, vr_ag_act_hand) != 0.f)
    {
        agTimes(g);
        const AgV   tl = agTargetLocal(g);
        const float dz = agMin(12.f, agMax(-12.f, tl.z - 8.f));
        agSwingKeys(g, AF(g, vr_ag_act_kind));
        AgV       w       = agMirror(AGV(vr_agp_kw));
        const AgV wfw     = agNormalize(agMirror(AGV(vr_agp_kwfw)));
        AgV       c       = agMirror(AGV(vr_agp_kc));
        const int tellCls = agTellClass(g);
        w                 = agV(meleetell::chamberOf(tellCls, agGlm(w), agGlm(c)));
        AgV       e       = agMirror(AGV(vr_agp_ke));
        const AgV efw     = agNormalize(agMirror(AGV(vr_agp_kefw)));
        c.z               = c.z + dz * 0.5f;
        e.z               = e.z + dz;
        const AgV cfw     = agNormalize(c - AgV{0.f, 9.7f, 12.f}) * 2.f;
        edge              = agNormalize(efw - wfw);
        const float tw = AG(vr_agp_tw), ts = AG(vr_agp_ts), tr = AG(vr_agp_tr);
        const float tStrike = tw + ts;
        if (s < tw)
        {
            const float u = agSmooth(meleetell::windFrac(s, tw, tellCls)); // (then its hold)
            pos           = agLerp(ready, w, u);
            fw            = agNlerp(readyFw, wfw, u);
        }
        else if (s < tStrike)
        {
            const float u1 = agSmooth(meleetell::strikeFrac((s - tw) / ts));
            pos            = agBezier(w, c, e, u1);
            fw             = agNormalize(agBezier(wfw, cfw, efw, u1));
            if (AF(g, vr_ag_act_hitl) == 0.f && AF(g, vr_ag_act_hit) != 2.f && u1 >= meleetell::blowEased)
            {
                AF(g, vr_ag_act_hitl) = 1.f;
                agBody(g);
                agStrike(g, p, agOrigin(g) + agToWorld(pos), agNormalize(agToWorld(tl - pos)));
                AF(g, vr_ag_strikes_l) = AF(g, vr_ag_strikes_l) + 1.f;
            }
        }
        else
        {
            const float u2 = agSmooth((s - tStrike) / tr);
            pos            = agLerp(e, ready, u2);
            fw             = agNlerp(efw, readyFw, u2);
        }
    }
    edge = agNormalize(edge - fw * agDot(edge, fw));
    if (agZero(edge))
    {
        edge = {0.f, 0.f, 1.f};
    }
    agBody(g);
    AGSET(vr_agp_vl, agFit(g, pos));
    AGSET(vr_agp_fwl, agToWorld(fw));
    AGSET(vr_agp_upl, agToWorld(edge));
}
void agLeftBlade(edict_t* g, edict_t* pL) // VR_AGP_LeftBlade
{
    agMeleeLeft(g, pL);
    const AgV keepFw = AGV(vr_agp_fw);
    const AgV keepUp = AGV(vr_agp_up);
    agBladeHand(pL, AGV(vr_agp_fwl), AGV(vr_agp_upl));
    AGSET(vr_agp_fwl, AGV(vr_agp_fw));
    AGSET(vr_agp_upl, AGV(vr_agp_up));
    AGSET(vr_agp_fw, keepFw);
    AGSET(vr_agp_up, keepUp);
    agRow(AF(g, vr_ag_kind));
    AGSET(vr_agp_vl, AGV(vr_agp_vl) - AGV(vr_am_anchor_at));
    AG(vr_agp_wl)    = 1.f;
    AG(vr_agp_flags) = agOr(agfLeft, agfLeftWpn);
}

[[nodiscard]] bool agLong(edict_t* p) // VR_AGP_Long
{
    agGeo(p);
    const AgV sec = AFV(p, vr_agp_sec);
    return (!agZero(sec) && sec.z < 999) || AFV(p, vr_agp_butt).x < -7;
}
void agArmsOne(edict_t* g, edict_t* p, float left, float a, AgV tl) // VR_AGP_ArmsOne
{
    agGeo(p);
    const AgV             sh    = left != 0.f ? AGV(vr_am_sh_l) : AGV(vr_am_sh_r);
    const float           arm   = agArmOf(left);
    const float           reach = arm + 2.f;
    const AgV             side  = left != 0.f ? AgV{0.f, 1.f, 0.f} : AgV{0.f, -1.f, 0.f};
    const onesaw::AimHold at1   = onesaw::aimHold(static_cast<int>(agPoseKind(AF(g, vr_ag_kind))));
    const AgV             sh2   = sh - AgV{0.f, 0.f, at1.below * arm};
    const AgV             hold  = sh2 + agNormalize(tl - sh2) * (at1.out * reach);
    const AgV             low   = sh + agNormalize(AgV{0.35f, 0.f, -0.94f} + side * 0.35f) * (0.8f * reach);
    const AgV             at    = agLerp(low, hold, a);
    const AgV             down  = agV(onesaw::hanging(low.z, AFV(p, vr_agp_muz).x, agGlm(side)));
    AgV                   d     = agNormalize(agLerp(down, agNormalize(tl - at), a));
    agOrient({1.f, 0.f, 0.f}, d, {0.f, 0.f, 1.f}, {0.f, 0.f, 1.f});
    if (a > 0)
    {
        d = agNormalize(agLerp(d, agNormalize(tl - (at + agInFrame(AFV(p, vr_agp_muz)))), a));
        agOrient({1.f, 0.f, 0.f}, d, {0.f, 0.f, 1.f}, {0.f, 0.f, 1.f});
    }
    AGSET(vr_agp_gunat, at);
}
[[nodiscard]] AgV agSecondReach(edict_t* p, AgV at, float most) // VR_AGP_SecondReach
{
    agGeo(p);
    const AgV sec = AFV(p, vr_agp_sec);
    if (agZero(sec) || sec.z >= 999)
    {
        return at;
    }
    const AgV   off    = agInFrame(sec);
    const float reachL = most;
    const AgV   shL = AGV(vr_am_sh_l), shR = AGV(vr_am_sh_r);
    for (float i = 0; i < 3; i++)
    {
        const AgV   h = at + off;
        const float d = agVlen(h - shL);
        if (d <= reachL)
        {
            break;
        }
        at               = at - agNormalize(h - shL) * (d - reachL);
        const AgV fromSh = at - shR;
        if (agVlen(fromSh) > most)
        {
            at = shR + agNormalize(fromSh) * most;
        }
    }
    return at;
}
[[nodiscard]] float agKickLeft(edict_t* p) // VR_AG_KickLeft
{
    const float t = agMax(0.01f, ACV(vr_heavy_recoil_time));
    return AF(p, vr_ag_hk) * agMax(0.f, 1.f - (agTime() - AF(p, vr_ag_hk_at)) / t);
}
// vr_agrunt_reload_time's shipped default (vr_tunables.inc): weapons.txt's ag_reload is seconds at it (QC VR_AG_ReloadTime too)
inline constexpr float agReloadShipped = 1.5f;
[[nodiscard]] float    agReloadTime(edict_t* g) // VR_AG_ReloadTime
{
    float    t    = agMax(0.02f, ACV(vr_agrunt_reload_time));
    edict_t* prop = AFE(g, vr_ag_prop);
    // elitereload: an elite's reload vr_elite_reload times quicker (QC VR_AG_ReloadTime: VR_ATTR_ELITE)
    const float elite = (static_cast<int>(AF(g, vr_attrs)) & agc_VR_ATTR_ELITE) ? agMax(0.1f, ACV(vr_elite_reload)) : 1.f;
    // syshands2: the weapon's own (weapons.txt ag_reload: seconds at the shipped 1.5, scaled with the tunable)
    const int   slot = agHas(prop) ? weapons::slotForName(PR_GetString(prop->v.model)) : -1;
    const float own  = slot >= 0 ? weapons::value(slot, weapons::Key::AgReload) : 0.f;
    if (own > 0.f)
    {
        return agMax(0.02f, own * t / agReloadShipped) / elite;
    }
    if (agHas(prop) && prop->v.weapon == WID_SUPER_SHOTGUN)
    {
        t = t * agMax(0.05f, ACV(vr_agrunt_reload_ssg));
    }
    return t / elite;
}

// Gun `p`'s aim (VR_AGP_ArmsGun's first part): how far its arm is raised, 0..1; `tl` where it aims (body space).
[[nodiscard]] float agAimAt(edict_t* g, edict_t* p, AgV& tl)
{
    const AgV aim = AFV(g, vr_ag_aim);
    if (!agZero(aim))
    {
        agStore(AFP(g, vr_ag_aimdir), aim);
    }
    AF(g, vr_ag_aimw) = agEase(AF(g, vr_ag_aimw), !agZero(aim) ? 1.f : 0.f, !agZero(aim) ? 7.f : 4.f);
    const float a     = agSmooth(AF(g, vr_ag_aimw));
    agBody(g);
    tl               = agHas(PROG_TO_EDICT(g->v.enemy)) ? agTargetLocal(g) : AgV{200.f, 0.f, 10.f};
    const AgV aimdir = AFV(g, vr_ag_aimdir);
    if (!agZero(aimdir) && agHas(p))
    {
        tl = agToLocal(agOrigin(p) - agOrigin(g)) + agToLocal(aimdir) * agMax(64.f, agVlen(tl));
    }
    const float fl = agVlen({tl.x, tl.y, 0.f});
    if (fl > 1 && tl.x < fl * 0.866f)
    {
        const float ty = tl.y > 0 ? 0.5f : -0.5f;
        tl.x           = fl * 0.866f;
        tl.y           = fl * ty;
    }
    return a;
}
// Its left hand's gun pL (VR_AGP_ArmsGun's last part): held one-handed, aimed by `a` at tl, kicking; `rl` 0..1 a reload
// with its other hand full (the ogre's, its saw in it): the gun drawn in to its chest and tipped up, then back; < 0 none.
void agGunLeft(edict_t* g, edict_t* pL, float a, AgV tl, float rl)
{
    agArmsOne(g, pL, 1.f, a, tl);
    AgV         gL  = AGV(vr_agp_gunat);
    AgV         fwL = AGV(vr_agp_fw);
    AgV         upL = AGV(vr_agp_up);
    const float kl  = 1.f - (agTime() - AF(pL, vr_ag_kick_at)) / 0.2f;
    if (kl > 0 && AF(pL, vr_ag_kick_at) > 0)
    {
        const AgV   rightL = agCross(fwL, upL);
        const float kkl    = agpose::shotKick(static_cast<int>(pL->v.weapon), kl);
        gL                 = gL - fwL * (3.f * kkl) + AgV{0.f, 0.f, 1.f} * kkl;
        fwL                = agRotate(fwL, rightL, 12.f * kkl);
        upL                = agRotate(upL, rightL, 12.f * kkl);
    }
    if (rl >= 0.f && rl <= 1.f)
    {
        const float s      = agSin(rl * agPi);
        const float s2     = agSin(agMin(1.f, rl * 1.6f) * agPi);
        const AgV   rightL = agCross(fwL, upL);
        const AgV   home   = AGV(vr_am_sh_l) + AgV{0.42f, -0.18f, -0.42f} * agArmOf(1.f);
        gL                 = agLerp(gL, home, 0.8f * agSmooth(agMin(1.f, 1.6f * s)));
        fwL                = agRotate(fwL, rightL, 38.f * s);
        upL                = agRotate(upL, rightL, 38.f * s);
        upL                = agRotate(upL, fwL, 28.f * s2);
    }
    AGSET(vr_agp_fwl, agToWorld(fwL));
    AGSET(vr_agp_upl, agToWorld(upL));
    AG(vr_agp_wl) = 1.f;
    AGSET(vr_agp_vl, gL - AGV(vr_am_anchor_at));
    AG(vr_agp_flags) = agOr(agfLeft, agfLeftWpn);
}

void agArmsGun(edict_t* g, edict_t* p, edict_t* pL) // VR_AGP_ArmsGun
{
    agRow(AF(g, vr_ag_kind));
    AgV         tl;
    const float a     = agAimAt(g, p, tl);
    const float arm   = AG(vr_am_arm);
    const float scale = arm / 16.7f;
    AgV         gR, fwR, upR;
    const AgV   shR = AGV(vr_am_sh_r), gripR = AGV(vr_am_grip_r);
    if (agHas(pL) || AG(vr_agp_onehand) != 0.f || !agLong(p))
    {
        agArmsOne(g, p, 0.f, a, tl);
        gR = AGV(vr_agp_gunat);
    }
    else
    {
        const AgV g0       = agNormalize(AGV(vr_am_gun_fw));
        AgV       butt     = AFV(p, vr_agp_butt);
        butt.x             = agMin(butt.x, -0.5f * arm);
        const AgV   pocket = shR + AgV{1.5f, 2.5f, -1.5f} * scale;
        const float sh     = a * agMin(1.f, agMax(0.f, ACV(vr_agarms_shoulder)));
        AgV         d      = agNormalize(
            agLerp(agNormalize(g0 + AgV{0.5f, 0.f, -0.25f}), agNormalize(tl - agLerp(gripR, pocket, sh)), a));
        agOrient({1.f, 0.f, 0.f}, d, {0.f, 0.f, 1.f}, {0.f, 0.f, 1.f});
        gR = agLerp(shR + agArc(gripR - shR, g0, d), pocket - agInFrame(butt), sh);
        if (a > 0)
        {
            d = agNormalize(agLerp(d, agNormalize(tl - (gR + agInFrame(AFV(p, vr_agp_muz)))), a));
            agOrient({1.f, 0.f, 0.f}, d, {0.f, 0.f, 1.f}, {0.f, 0.f, 1.f});
            gR = agLerp(shR + agArc(gripR - shR, g0, d), pocket - agInFrame(butt), sh);
        }
        const AgV   fromSh = gR - shR;
        const float most   = 0.92f * (arm + 2.5f);
        if (agVlen(fromSh) > most)
        {
            gR = shR + agNormalize(fromSh) * most;
        }
        if (ACV(vr_agrunt_second_reach) != 0.f)
        {
            gR = agLerp(agSecondReach(p, gR, most), gR, a);
        }
    }
    fwR                = AGV(vr_agp_fw);
    upR                = AGV(vr_agp_up);
    const float kickAt = agHas(pL) ? AF(p, vr_ag_kick_at) : AF(g, vr_ag_kick_at);
    const float k      = 1.f - (agTime() - kickAt) / 0.2f;
    const AgV   right  = agCross(fwR, upR);
    if (k > 0 && kickAt > 0)
    {
        const float kk = agpose::shotKick(static_cast<int>(p->v.weapon), k) *
                         (agClass(p->v.weapon) == VR_AG_CLASS_EXPLOSIVE ? 1.5f : 1.f);
        gR             = gR - fwR * (3.f * kk) + AgV{0.f, 0.f, 1.f} * kk;
        fwR            = agRotate(fwR, right, 12.f * kk);
        upR            = agRotate(upR, right, 12.f * kk);
    }
    const float hk = agKickLeft(p);
    if (hk > 0)
    {
        fwR = agRotate(fwR, right, hk);
        upR = agRotate(upR, right, hk);
    }
    const float rl = AF(g, vr_agp_rl_at) > 0 ? (agTime() - AF(g, vr_agp_rl_at)) / agMax(0.1f, agReloadTime(g)) : -1.f;
    if ((rl >= 0) && (rl <= 1) && (!agHas(pL)))
    {
        const float s  = agSin(rl * agPi);
        fwR            = agRotate(fwR, right, -25.f * s);
        upR            = agRotate(upR, right, -25.f * s);
        upR            = agRotate(upR, fwR, -30.f * s);
        gR             = gR + AgV{1.f, 2.f, -1.f} * s;
        const AgV belt = AGV(vr_am_sh_l) + AgV{3.f, -4.f, -15.f} * scale;
        AGSET(vr_agp_fw, fwR);
        AGSET(vr_agp_up, upR);
        AgV       magL = AFV(p, vr_agp_muz) * 0.4f;
        const AgV sec  = AFV(p, vr_agp_sec);
        if ((!agZero(sec)) && (sec.z < 999))
        {
            magL = sec;
        }
        const AgV   mag  = gR + agInFrame(magL);
        const float u    = rl < 0.4f ? agSmooth(rl / 0.4f) : 1.f - agSmooth((rl - 0.4f) / 0.45f);
        AG(vr_agp_flags) = agOr(AG(vr_agp_flags), agfLeft);
        AG(vr_agp_wl)    = 1.f;
        AGSET(vr_agp_vl, agLerp(mag, belt, u) - AGV(vr_am_anchor_at));
    }
    AG(vr_agp_wr) = 1.f;
    AGSET(vr_agp_v, gR - AGV(vr_am_anchor_at));
    AGSET(vr_agp_fw, agToWorld(fwR));
    AGSET(vr_agp_up, agToWorld(upR));
    AG(vr_agp_wo) = 0.f;
    if (agHas(pL))
    {
        agGunLeft(g, pL, a, tl, -1.f);
        AGSET(vr_agp_fw, agToWorld(fwR));
        AGSET(vr_agp_up, agToWorld(upR));
    }
}

// ---- The saw in one hand (ogrearmed: vr_agonesaw.hpp; the game's pose code calls these too: VR_QC_AgOneSaw) ----
[[nodiscard]] bool agOneSaw(edict_t* g, edict_t* p)
{
    return agHas(p) && p->v.weapon == WID_CHAINSAW && onesaw::oneHanded(static_cast<int>(agPoseKind(AF(g, vr_ag_kind))));
}
// Humanoid g's keyframes now: its stance, or its stroke; `gun` its left hand's gun, or none.
[[nodiscard]] onesaw::Out agOneSawKeys(edict_t* g, edict_t* gun)
{
    onesaw::In in;
    if (AF(g, vr_ag_act) == agSaw)
    {
        agTimes(g);
        in.stroke = static_cast<int>(AF(g, vr_ag_act_kind));
        in.s      = agTime() - AF(g, vr_ag_act_at);
        in.t      = {AG(vr_agp_tw), AG(vr_agp_ts), AG(vr_agp_th), AG(vr_agp_tr)};
    }
    agRow(AF(g, vr_ag_kind));
    in.ready        = AF(g, vr_agp_rdy);
    in.run          = AF(g, vr_agp_runw);
    in.aim          = agHas(gun) ? AF(g, vr_ag_aimw) : 0.f;
    in.gun          = agHas(gun);
    in.time         = agTime();
    in.arm          = AG(vr_am_arm);
    in.armLeft      = agArmOf(1.f);
    in.shoulder     = agGlm(AGV(vr_am_sh_r));
    in.shoulderLeft = agGlm(AGV(vr_am_sh_l));
    in.target       = agGlm(agTargetLocal(g));
    in.waist        = agGlm(agFit(g, {-4.7f, 0.9f, 4.8f})); // (agTurnPose's)
    return onesaw::pose(in);
}
// Its arms: the saw in its right hand, its left hand free or holding gun `gun` (its left blade is agLeftBlade's).
void agSawOne(edict_t* g, edict_t* gun)
{
    AF(g, vr_ag_readyw) = agEase(AF(g, vr_ag_readyw), 0.7f, 3.f);
    AF(g, vr_agp_rdy)   = agEase(AF(g, vr_agp_rdy), agHas(PROG_TO_EDICT(g->v.enemy)) ? 1.f : 0.f, 2.5f);
    AgV   tl{0.f, 0.f, 0.f};
    float a = 0.f;
    if (agHas(gun))
    {
        agRow(AF(g, vr_ag_kind));
        a = agAimAt(g, gun, tl);
    }
    const onesaw::Out o = agOneSawKeys(g, gun);
    agBody(g);
    if (agHas(gun))
    {
        const float rl = AF(g, vr_agp_rl_at) > 0 ? (agTime() - AF(g, vr_agp_rl_at)) / agMax(0.1f, agReloadTime(g)) : -1.f;
        agGunLeft(g, gun, a, tl, rl);
        AG(vr_agp_gunpose) = 1.f;
    }
    else
    {
        AG(vr_agp_flags) = agfLeft;
        AG(vr_agp_wl)    = 1.f;
        AGSET(vr_agp_vl, agV(o.left) - AGV(vr_am_anchor_at));
    }
    AG(vr_agp_wr) = 1.f;
    AG(vr_agp_wo) = 0.f;
    AGSET(vr_agp_v, agV(o.hand) - AGV(vr_am_anchor_at));
    AGSET(vr_agp_fw, agToWorld(agV(o.fw)));
    AGSET(vr_agp_up, agToWorld(agV(o.up)));
}
// Its body with it (agTorsoNow's): false: no saw in one hand.
[[nodiscard]] bool agOneSawTorso(edict_t* g)
{
    edict_t*   prop = AFE(g, vr_ag_prop);
    edict_t*   two  = AFE(g, vr_ag_prop2);
    const bool main = agOneSaw(g, prop);
    if ((!main && !agOneSaw(g, two)) || g->v.health <= 0 || agHas(AFE(g, vr_ag_tug_pl)))
    {
        return false;
    }
    if (AF(g, vr_ag_act) == agSwing)
    {
        return false; // (its other hand's blade swings: any swing's body)
    }
    edict_t*          other = main ? two : prop;
    const bool        gun   = agHas(other) && agClass(other->v.weapon) != VR_AG_CLASS_MELEE;
    const onesaw::Out o     = agOneSawKeys(g, gun ? other : agWorld());
    const AgV         zero{0.f, 0.f, 0.f};
    AGSET(vr_agp_tq, agV(o.torso));
    AGSET(vr_agp_drawr, zero);
    AGSET(vr_agp_drawl, zero);
    AGSET(vr_agp_elr, agV(o.elbow));
    AGSET(vr_agp_ell, zero);
    return true;
}

void agPhase(edict_t* g) // VR_AGP_Phase
{
    agTimes(g);
    const float tw = AG(vr_agp_tw), ts = AG(vr_agp_ts), th = AG(vr_agp_th), tr = AG(vr_agp_tr);
    const float s      = agTime() - AF(g, vr_ag_act_at);
    const float tS     = tw + ts;
    const bool  punch  = AF(g, vr_ag_act) == agPunch;
    const float follow = AF(g, vr_ag_act) == agSaw ? 0.f : 1.f;
    const float h      = punch ? 0.8f : 0.55f;
    float       ww = 0.f, wf = 0.f;
    if (s < tw)
    {
        ww = agSmooth(AF(g, vr_ag_act) == agSwing ? meleetell::windFrac(s, tw, agTellClass(g)) : s / tw);
    }
    else if (s < tS)
    {
        float u = (s - tw) / ts;
        if (AF(g, vr_ag_act) == agSwing)
        {
            u = meleetell::strikeFrac(u); // (its strike and follow-through each by its multiplier)
        }
        else if (punch)
        {
            u = meleetell::punchFrac(u); // (meleeunarmed: a punch's)
        }
        if (!punch)
        {
            u = agSmooth(u);
        }
        if (u < h)
        {
            ww = punch ? 1.f - agSmooth(u / h) : agCos(1.5708f * u / h);
        }
        else
        {
            wf = follow * (punch ? agSmooth((u - h) / (1.f - h)) : agSin(1.5708f * (u - h) / (1.f - h)));
        }
    }
    else if (s < tS + th)
    {
        wf = follow;
    }
    else
    {
        wf = follow * (1.f - agSmooth((s - tS - th) / agMax(tr, 0.01f)));
    }
    AG(vr_agp_ww) = ww;
    AG(vr_agp_wf) = wf;
}
[[nodiscard]] bool agTorsoNow(edict_t* g) // VR_AGP_TorsoNow
{
    if (agOneSawTorso(g))
    {
        return true;
    }
    const AgV zero{0.f, 0.f, 0.f};
    AGSET(vr_agp_tq, zero);
    AGSET(vr_agp_drawr, zero);
    AGSET(vr_agp_drawl, zero);
    AGSET(vr_agp_elr, zero);
    AGSET(vr_agp_ell, zero);
    const float act = AF(g, vr_ag_act);
    // (meleetell: its sideways stance near its enemy, a melee weapon held, the weapon's shoulder back)
    float stance = 0.f;
    if (ACV(vr_agrunt_strike_torso) > 0 && g->v.health > 0 && !agHas(AFE(g, vr_ag_tug_pl)) && (act == 0.f || act == agSwing))
    {
        edict_t* prop = AFE(g, vr_ag_prop);
        if (agHas(prop) && agClass(prop->v.weapon) == VR_AG_CLASS_MELEE && prop->v.weapon != WID_CHAINSAW)
        {
            // (meleesmooth: its distance from where it is drawn, not from its origin's ten steps a second: the stance
            // turned in as a stair, a third of a unit of hand a step)
            const glm::vec3 lagW = meleetell::drawnLag(g);
            const AgV       tl   = agTargetLocal(g) - agToLocal(AgV{lagW.x, lagW.y, lagW.z});
            stance = meleetell::stanceYaw(agSmooth(AF(g, vr_agp_rdy)), agVlen(AgV{tl.x, tl.y, 0.f})) *
                     ACV(vr_agrunt_strike_torso) * (1.f - agMin(1.f, AF(g, vr_agk_tugw))); // (none in a tug)
        }
    }
    if (act != agPunch && act != agSwing && act != agSaw)
    {
        if (stance != 0.f)
        {
            AGSET(vr_agp_tq, (AgV{-stance, 0.f, 0.f}));
            return true;
        }
        return false;
    }
    const float torso    = ACV(vr_agrunt_strike_torso);
    const float shoulder = ACV(vr_agrunt_strike_shoulder);
    if (torso <= 0 && shoulder <= 0)
    {
        return false;
    }
    agPhase(g);
    AgV         w, f, draw, elbow;
    bool        left = false;
    bool        both = false;
    const float kind = AF(g, vr_ag_act_kind);
    if (act == agPunch)
    {
        left = (kind == 0 || kind == 2);
        // clang-format off
        if(kind == 0)      { w = {-6, -1, -1};  f = {12, 4, 2};   draw = {-2, 0, 1};  elbow = {-1, -0.3f, -0.5f}; }
        else if(kind == 1) { w = {-16, -3, -3}; f = {26, 6, 4};   draw = {-4, 0, 1};  elbow = {-1, -0.4f, -0.3f}; }
        else if(kind == 4) { w = {-12, 8, 5};   f = {16, -7, -4}; draw = {-2, 0, -4}; elbow = {-0.6f, -0.3f, -1}; }
        else               { w = {-22, 0, -4};  f = {30, 4, 5};   draw = {-2, -3, 1}; elbow = {-0.3f, -1, 0.5f}; }
        // clang-format on
    }
    else if (act == agSaw)
    {
        w     = {-14, -5, -2};
        f     = {0, 0, 0};
        draw  = {-4, 0, 0};
        elbow = {-1, -0.5f, -0.3f};
    }
    else
    {
        // clang-format off
        if(kind == 0)      { w = {-14, -9, -7}; f = {12, 15, 6};   draw = {0, 0, 0};  elbow = {-0.4f, -0.7f, 0.8f}; }
        else if(kind == 1) { w = {-28, -5, -8}; f = {24, 10, 8};   draw = {-5, -1, 4}; elbow = {-0.5f, -0.8f, 0.6f}; }
        else if(kind == 2) { w = {-32, 0, -3};  f = {28, 4, 3};    draw = {-5, -2, 1}; elbow = {-0.6f, -0.8f, 0.3f}; }
        else               { w = {16, 4, 5};    f = {-20, -5, -6}; draw = {3, 3, 1};  elbow = {0.3f, -0.6f, 0.5f}; }
        // clang-format on
        edict_t* prop = AFE(g, vr_ag_prop);
        if (agHas(prop) && agHeavy(prop))
        {
            w = w * 1.15f;
            f = f * 1.15f;
        }
        w = w * meleetell::twist(); // (meleetell: its shoulders turned plainer to the chamber's side)
        if (agHas(AFE(g, vr_ag_prop2)))
        {
            left = AF(g, vr_ag_act_hand) == 1.f;
            both = AF(g, vr_ag_act_hand) == 2.f;
        }
    }
    const float ww = AG(vr_agp_ww), wf = AG(vr_agp_wf);
    const float v     = AF(g, vr_ag_act_var);
    const float a     = 0.8f + 0.4f * v;
    const float v2    = v * 7.31f;
    const float b     = 0.8f + 0.4f * (v2 - agFloor(v2));
    const float side  = left ? -1.f : 1.f;
    const float twist = both ? 0.f : 1.f;
    AgV         tq;
    tq.x = (w.x * ww + f.x * wf) * a * torso * side * twist;
    tq.y = (w.y * ww + f.y * wf) * b * torso;
    tq.z = (w.z * ww + f.z * wf) * b * shoulder * side * twist;
    if (stance != 0.f)
    {
        tq.x = tq.x - stance * (1.f - ww) * (1.f - wf); // (its stance, given way to the swing's own turn)
    }
    AgV sawElbow{0.f, 0.f, 0.f};
    if (act == agSwing && agOneSaw(g, AFE(g, vr_ag_prop)))
    {
        const onesaw::Out o = agOneSawKeys(g, agWorld()); // (its saw held as in its stance, its body from it and back)
        tq                  = tq + agV(o.torso) * ((1.f - ww) * (1.f - wf));
        sawElbow            = agV(o.elbow);
    }
    AGSET(vr_agp_tq, tq);
    draw  = draw * (ww * shoulder * b);
    elbow = agNormalize(elbow) * (0.8f * ww * agMin(1.f, shoulder));
    if (!left || both)
    {
        AGSET(vr_agp_drawr, draw);
        AGSET(vr_agp_elr, elbow);
    }
    if (left || both)
    {
        AGSET(vr_agp_drawl, agMirror(draw));
        AGSET(vr_agp_ell, agMirror(elbow));
    }
    if (!agZero(sawElbow))
    {
        AGSET(vr_agp_elr, sawElbow);
    }
    return true;
}
[[nodiscard]] AgV agTurnDir(AgV d) // VR_AGP_TurnDir (turnrpy)
{
    const AgV tq = AGV(vr_agp_tq);
    if (!agEq(tq, AGV(vr_agp_trq)))
    {
        AGSET(vr_agp_trq, tq);
        const float r = tq.z * agToRad;
        const float p = tq.y * agToRad;
        const float y = tq.x * agToRad;
        AGSET(vr_agp_trc, (AgV{agCos(r), agCos(p), agCos(y)}));
        AGSET(vr_agp_trs, (AgV{agSin(r), agSin(p), agSin(y)}));
    }
    agArgV(0, d);
    agArgV(1, AGV(vr_agp_trc));
    agArgV(2, AGV(vr_agp_trs));
    qcvm->argc = 3;
    PF_turnrpy();
    return agRetV();
}
[[nodiscard]] AgV agTurnPose(edict_t* g, AgV posL, AgV handL) // VR_AGP_TurnPose
{
    // (meleesmooth: the waist where the body is drawn, as posL and handL are: a stepping monster is drawn up to a step
    // and a turn behind its origin and angles, and a turn about the waist at its origin moved the hands by the
    // turn's share of that lag, back and forth ten times a second: 1-2 units at the stance's 8 degrees, 3 for a
    // knight turning on the spot, more in a strike. meleetell::turnShift: by each hand's share of the anchor (a hand
    // placed on the body itself, wr 0, has no lag in it), the shoulders' whole)
    const glm::vec3 shift3 = meleetell::turnShift(g, glm::vec3{handL.x, handL.y, handL.z});
    const AgV       shift{shift3.x, shift3.y, shift3.z};
    const AgV       waist = agFit(g, {-4.7f, 0.9f, 4.8f}); // VR_AGP_WAIST
    const AgV       pivR = waist + shift * AG(vr_agp_wr), pivL = waist + shift * AG(vr_agp_wl), piv = waist + shift;
    const AgV       o = agFit(g, {0.f, 0.f, 0.f});
    agRow(AF(g, vr_ag_kind));
    const float arm = AG(vr_am_arm);
    const AgV   shR = AGV(vr_am_sh_r), shL = AGV(vr_am_sh_l);
    const AgV   mv = handL - AGV(vr_am_anchor_at);
    const float fr = agMin(1.f, agMax(0.f, (0.85f * arm - agVlen(posL - (shR + mv))) / (0.2f * arm)));
    const float fl = agMin(1.f,
                           agMax(0.f,
                                 (0.85f * arm - agVlen(handL * AG(vr_agp_wl) + AGV(vr_agp_vl) - (shL + mv))) / (0.2f * arm)));
    AgV pr = posL + (agFit(g, AGV(vr_agp_drawr)) - o) * fr;
    pr     = pivR + agTurnDir(pr - pivR);
    AgV pl = handL * AG(vr_agp_wl) + AGV(vr_agp_vl) + (agFit(g, AGV(vr_agp_drawl)) - o) * fl;
    pl     = pivL + agTurnDir(pl - pivL);
    agRow(AF(g, vr_ag_kind));
    const AgV moved = handL - AGV(vr_am_anchor_at);
    float     far   = agVlen(posL - (shR + moved));
    AgV       sh    = piv + agTurnDir(shR + moved - piv);
    if (agVlen(pr - sh) > far)
    {
        pr = sh + agNormalize(pr - sh) * far;
    }
    far = agVlen(handL * AG(vr_agp_wl) + AGV(vr_agp_vl) - (shL + moved));
    sh  = piv + agTurnDir(shL + moved - piv);
    if (agAnd(AG(vr_agp_flags), agfLeft) != 0.f && agVlen(pl - sh) > far)
    {
        pl = sh + agNormalize(pl - sh) * far;
    }
    AGSET(vr_agp_v, AGV(vr_agp_v) + (pr - posL));
    AGSET(vr_agp_vl, pl - handL * AG(vr_agp_wl));
    agBody(g);
    AGSET(vr_agp_fw, agToWorld(agTurnDir(agToLocal(AGV(vr_agp_fw)))));
    AGSET(vr_agp_up, agToWorld(agTurnDir(agToLocal(AGV(vr_agp_up)))));
    if (agAnd(AG(vr_agp_flags), agfLeftWpn) != 0.f)
    {
        AGSET(vr_agp_fwl, agToWorld(agTurnDir(agToLocal(AGV(vr_agp_fwl)))));
        AGSET(vr_agp_upl, agToWorld(agTurnDir(agToLocal(AGV(vr_agp_upl)))));
    }
    return pr;
}

// The Pose Studio's keys (VR_AGK_*).
[[nodiscard]] bool agkIsGun(float kclass) // VR_AGK_IsGun
{
    return kclass == VR_AGK_GUN || kclass == VR_AGK_TWOGUNS || (kclass >= VR_AGK_PISTOL && kclass <= VR_AGK_WIDOWMAKER);
}
[[nodiscard]] float agkClass(edict_t* g, edict_t* p) // VR_AGK_Class
{
    if (!agHas(p))
    {
        return VR_AGK_FISTS;
    }
    const float c = agClass(p->v.weapon);
    if (agOneSaw(g, p))
    {
        return VR_AGK_SAW; // (in one hand, whatever its other holds)
    }
    if (agHas(AFE(g, vr_ag_prop2)))
    {
        return c == VR_AG_CLASS_MELEE ? VR_AGK_TWOMELEE : VR_AGK_TWOGUNS;
    }
    if (c == VR_AG_CLASS_MELEE)
    {
        if (p->v.weapon != WID_CHAINSAW && twohand::poleWeapon(weapons::slotForName(PR_GetString(p->v.model))))
        {
            return VR_AGK_POLE; // (QC's: a pole weapon's own keys; its holder posed by QuakeC, agPose)
        }
        // (rigsplit: one-handed its readable swing's class: VR_AGK_SWORD, VR_AGK_AXE, VR_AGK_HAMMER)
        return p->v.weapon == WID_CHAINSAW
                   ? VR_AGK_SAW
                   : (agTwoHanded(p)
                          ? VR_AGK_MELEE2
                          : static_cast<float>(
                                VR_AGK_SWORD +
                                meleetell::weaponClass(agHeavy(p), p->v.weapon, agMeleeKind(AF(p, weaponflags)))));
    }
    const AgV h = agWdp(agWorld(), agPoseKind(AF(g, vr_ag_kind)) * 1000.f + agHoldCode(p), 24.f);
    return h.z != 0.f ? h.z : static_cast<float>(VR_AGK_GUN);
}
[[nodiscard]] float agkTugStretch(edict_t* g) // VR_AGK_TugStretch
{
    const float dt     = agMin(0.1f, agMax(0.f, agTime() - AF(g, vr_agk_tugt)));
    AF(g, vr_agk_tugt) = agTime();
    const float want   = agHas(AFE(g, vr_ag_tug_pl)) ? 1.f : 0.f;
    const float step   = dt / agc_VR_AGK_TUG_EASE;
    const float tw     = AF(g, vr_agk_tugw);
    AF(g, vr_agk_tugw) = want > tw ? agMin(want, tw + step) : agMax(want, tw - step);
    const float t      = AF(g, vr_agk_tugw);
    const float w      = t * t * (3.f - 2.f * t);
    AG(vr_agk_tugs)    = 1.f + (agMax(1.f, ACV(vr_agrunt_tug_ik_stretch)) - 1.f) * w;
    return AG(vr_agk_tugs);
}
void agkAdd(float code, float w, bool mirror) // VR_AGK_Add
{
    if (w <= 0.001f)
    {
        return;
    }
    if (AG(vr_agk_rep) != 0.f)
    {
        const float wr = agMin(w, 0.99f);
        (void)agWdp(PROG_TO_EDICT(*reinterpret_cast<int*>(agp.g_vr_agk_repent)), mirror ? agNeg(code + wr) : code + wr, 23.f);
    }
    agArgF(0, code);
    qcvm->argc = 1;
    PF_agposekey();
    if (agRetV().x == 0.f)
    {
        return;
    }
    AgV rp = AGV(vr_agk_k_rp), rr = AGV(vr_agk_k_rr), lp = AGV(vr_agk_k_lp), lr = AGV(vr_agk_k_lr);
    AgV er = AGV(vr_agk_k_er), el = AGV(vr_agk_k_el), t = AGV(vr_agk_k_t);
    if (mirror)
    {
        AgV k = rp;
        rp    = agMirror(lp);
        lp    = agMirror(k);
        k     = rr;
        rr    = {agNeg(lr.x), lr.y, agNeg(lr.z)};
        lr    = {agNeg(k.x), k.y, agNeg(k.z)};
        k     = er;
        er    = agMirror(el);
        el    = agMirror(k);
        t     = {agNeg(t.x), t.y, agNeg(t.z)};
    }
    AGSET(vr_agk_rp, AGV(vr_agk_rp) + rp * w);
    AGSET(vr_agk_rr, AGV(vr_agk_rr) + rr * w);
    AGSET(vr_agk_lp, AGV(vr_agk_lp) + lp * w);
    AGSET(vr_agk_lr, AGV(vr_agk_lr) + lr * w);
    AGSET(vr_agk_er, AGV(vr_agk_er) + er * w);
    AGSET(vr_agk_el, AGV(vr_agk_el) + el * w);
    AGSET(vr_agk_t, AGV(vr_agk_t) + t * w);
    if (!mirror)
    {
        AGSET(vr_agk_gp, AGV(vr_agk_gp) + AGV(vr_agk_k_gp) * w);
        AGSET(vr_agk_gr, AGV(vr_agk_gr) + AGV(vr_agk_k_gr) * w);
    }
    AG(vr_agk_on) = 1.f;
}
[[nodiscard]] float agkMode(float code) // VR_AGK_Mode
{
    return agRint(agWdp(agWorld(), code, 27.f).x);
}
void agkBlend(edict_t* g, float code) // VR_AGK_Blend
{
    agTimes(g);
    agArgF(0, code);
    agArgF(1, agTime() - AF(g, vr_ag_act_at));
    agArgV(2, {AG(vr_agp_tw), AG(vr_agp_ts), AG(vr_agp_th)});
    agArgF(3, AG(vr_agp_tr));
    qcvm->argc = 4;
    PF_agstrikeblend();
    const AgV b   = agRetV();
    AG(vr_agk_ba) = b.x;
    AG(vr_agk_bb) = b.y;
    AG(vr_agk_bf) = b.z;
}
void agkAddBlend(float code, bool mirror) // VR_AGK_AddBlend
{
    if (AG(vr_agk_ba) >= 0)
    {
        agkAdd(code + AG(vr_agk_ba), 1.f - AG(vr_agk_bf), mirror);
    }
    if (AG(vr_agk_bb) >= 0)
    {
        agkAdd(code + AG(vr_agk_bb), AG(vr_agk_bf), mirror);
    }
}
void agkKeys(edict_t* g, edict_t* p) // VR_AGK_Keys
{
    const AgV zero{0.f, 0.f, 0.f};
    AGSET(vr_agk_rp, zero);
    AGSET(vr_agk_rr, zero);
    AGSET(vr_agk_lp, zero);
    AGSET(vr_agk_lr, zero);
    AGSET(vr_agk_er, zero);
    AGSET(vr_agk_el, zero);
    AGSET(vr_agk_t, zero);
    AGSET(vr_agk_gp, zero);
    AGSET(vr_agk_gr, zero);
    AG(vr_agk_mode)                              = 0.f;
    AG(vr_agk_on)                                = 0.f;
    AG(vr_agk_rep)                               = AF(g, vr_agk_live);
    *reinterpret_cast<int*>(agp.g_vr_agk_repent) = EDICT_TO_PROG(g);
    const float kclass                           = agkClass(g, p);
    const float kind                             = agPoseKind(AF(g, vr_ag_kind));
    const float base                             = kind * VR_AGK_KIND + kclass * VR_AGK_CLASS;
    const AgV   st                               = agWdp(agWorld(), kind * 100.f + kclass, 28.f);
    AG(vr_agk_stretch)                           = st.x * agkTugStretch(g);
    const float act                              = AF(g, vr_ag_act);
    float       wc                               = 0.f;
    if (act == agCast)
    {
        agTimes(g);
        const float tw = AG(vr_agp_tw), ts = AG(vr_agp_ts), tr = AG(vr_agp_tr);
        const float sc = agTime() - AF(g, vr_ag_act_at);
        wc = sc < tw ? agSmooth(sc / tw) : sc < tw + ts ? 1.f : 1.f - agSmooth((sc - tw - ts) / agMax(tr, 0.01f));
    }
    float wp = 0.f;
    if (AF(g, vr_ag_took_at) > 0 && agHas(p))
    {
        if (agTime() < AF(g, vr_ag_took_grab))
        {
            wp = agSmooth((agTime() - AF(g, vr_ag_took_at)) / agMax(0.01f, AF(g, vr_ag_took_grab) - AF(g, vr_ag_took_at)));
        }
        else
        {
            wp = 1.f - agSmooth((agTime() - AF(g, vr_ag_took_grab)) / agc_VR_AG_LIFT_TIME);
        }
    }
    float wa;
    if (kclass == VR_AGK_FISTS)
    {
        wa = agMin(1.f, AF(g, vr_ag_readyw) / 0.75f);
    }
    else if (agkIsGun(kclass))
    {
        wa = agSmooth(AF(g, vr_ag_aimw));
    }
    else
    {
        wa = agSmooth(AF(g, vr_agp_rdy));
    }
    wp = agMax(0.f, wp - wc) + wc;
    agkAdd(base, (1.f - wp) * (1.f - wa), false);
    agkAdd(base + VR_AGK_AIM * VR_AGK_POSE, (1.f - wp) * wa, false);
    const float wrun = (1.f - wp) * AF(g, vr_agp_runw) * (1.f - wa);
    agkAdd(base + VR_AGK_RUN * VR_AGK_POSE, wrun, false);
    agkAdd(base + VR_AGK_PICKUP * VR_AGK_POSE, wp - wc, false);
    agkAdd(base + VR_AGK_CAST * VR_AGK_POSE, wc, false);
    AG(vr_agk_gun) = 0.f;
    if (agHas(p) && agkIsGun(kclass) && kclass != VR_AGK_TWOGUNS)
    {
        AG(vr_agk_gun) = 1.f;
    }
    if (AG(vr_agk_gun) != 0.f)
    {
        const float mp = agkMode(base + VR_AGK_PICKUP * VR_AGK_POSE);
        const float mr = agkMode(base + VR_AGK_RUN * VR_AGK_POSE);
        const float mc = agkMode(base + VR_AGK_CAST * VR_AGK_POSE);
        if (wc >= 0.5f && mc != 0.f)
        {
            AG(vr_agk_mode) = mc;
        }
        else if (wp - wc >= 0.5f && mp != 0.f)
        {
            AG(vr_agk_mode) = mp;
        }
        else if ((1.f - wp) * wa >= 0.5f)
        {
            AG(vr_agk_mode) = agkMode(base + VR_AGK_AIM * VR_AGK_POSE);
        }
        else if ((1.f - wp) * AF(g, vr_agp_runw) >= 0.5f && mr != 0.f)
        {
            AG(vr_agk_mode) = mr;
        }
        else
        {
            AG(vr_agk_mode) = agkMode(base);
        }
    }
    const bool oneSaw = kclass == VR_AGK_SAW && onesaw::oneHanded(static_cast<int>(kind));
    if (oneSaw && act == agSwing)
    {
        return; // (its other hand's blade swung: the saw's keys are its saw's strokes')
    }
    if (act == agPunch || act == agSwing || act == agSaw)
    {
        const float k    = AF(g, vr_ag_act_kind);
        float       pose = oneSaw ? static_cast<float>(onesaw::strokePose(static_cast<int>(k))) : VR_AGK_SAWTHRUST;
        bool        mir  = false;
        if (act == agPunch)
        {
            pose = k == 0 ? VR_AGK_JAB : k == 1 ? VR_AGK_CROSS : k == 4 ? VR_AGK_UPPERCUT : VR_AGK_HOOK;
            mir  = k == 2;
        }
        else if (act == agSwing)
        {
            pose = kclass == VR_AGK_POLE ? VR_AGK_THRUST : VR_AGK_OVERHEAD + agMin(3.f, k);
            if (agHas(AFE(g, vr_ag_prop2)) && AF(g, vr_ag_act_hand) == 2.f)
            {
                pose = VR_AGK_DUAL;
            }
            else if (agHas(AFE(g, vr_ag_prop2)))
            {
                mir = AF(g, vr_ag_act_hand) == 1.f;
            }
        }
        agkBlend(g, base + pose * VR_AGK_POSE);
        agkAddBlend(base + pose * VR_AGK_POSE, mir);
    }
    else if (act == agShove)
    {
        float sb = base;
        if (AG(vr_agk_gun) != 0.f && kclass != VR_AGK_PISTOL && agHands(g, p) == 1.f)
        {
            sb = kind * VR_AGK_KIND + VR_AGK_PISTOL * VR_AGK_CLASS;
        }
        sb = sb + VR_AGK_SHOVE * VR_AGK_POSE;
        agkBlend(g, sb);
        agkAddBlend(sb, false);
        const float wka = AG(vr_agk_ba) >= 0 ? 1.f - AG(vr_agk_bf) : 0.f;
        const float wkb = AG(vr_agk_bb) >= 0 ? AG(vr_agk_bf) : 0.f;
        if (AG(vr_agk_gun) != 0.f && wka + wkb >= 0.5f)
        {
            const float ph = wkb > wka ? AG(vr_agk_bb) : AG(vr_agk_ba);
            const float ms = agkMode(sb + ph);
            if (ms != 0.f)
            {
                AG(vr_agk_mode) = ms;
            }
        }
    }
}
void agkQuery(edict_t* g, edict_t* p) // VR_AGK_Query
{
    const AgV h       = agWdp(g, agPoseKind(AF(g, vr_ag_kind)) * 100.f + agkClass(g, p), 19.f);
    AG(vr_agk_hpose)  = h.x;
    AG(vr_agk_hphase) = h.y;
    AG(vr_agk_hplay)  = h.z;
}
void agTurnFrame(AgV fw0, AgV up0, AgV fw1, AgV up1, float u) // VR_AGP_TurnFrame
{
    fw0            = agNormalize(fw0);
    fw1            = agNormalize(fw1);
    AgV         k  = agCross(fw0, fw1);
    float       s  = agVlen(k);
    const float th = agAtan2(s, agDot(fw0, fw1)) * agToDeg;
    if (s < 0.00001f)
    {
        k = agCross(fw0, agFabs(fw0.z) < 0.9f ? AgV{0.f, 0.f, 1.f} : AgV{1.f, 0.f, 0.f});
        s = agVlen(k);
    }
    k               = k * (1.f / s);
    AgV upArc       = agRotate(up0, k, th);
    upArc           = agNormalize(upArc - fw1 * agDot(upArc, fw1));
    const AgV   u1  = agNormalize(up1 - fw1 * agDot(up1, fw1));
    const float r   = agAtan2(agDot(agCross(upArc, u1), fw1), agDot(upArc, u1)) * agToDeg;
    const AgV   sfw = agNormalize(agRotate(fw0, k, th * u));
    AGSET(vr_agp_sfw, sfw);
    const AgV up = agRotate(agRotate(up0, k, th * u), sfw, r * u);
    AGSET(vr_agp_sup, agNormalize(up - sfw * agDot(up, sfw)));
}
[[nodiscard]] AgV agAxeStickAngles(AgV fw, AgV up) // VR_AxeStick_Angles
{
    AgV a = agVecToAngles(fw);
    a.x   = a.x * -1.f;
    a.z   = 0.f;
    agMakeVectors(a);
    AgV vu = agLoad(pr_global_struct->v_up);
    AgV c;
    c.x              = vu.y * up.z - vu.z * up.y;
    c.y              = vu.z * up.x - vu.x * up.z;
    c.z              = vu.x * up.y - vu.y * up.x;
    const float roll = agAtan2(agDot(c, fw), agDot(vu, up)) * agToDeg;
    a.z              = roll;
    agMakeVectors(a);
    vu = agLoad(pr_global_struct->v_up);
    if (agDot(vu, up) < 0.999f)
    {
        a.z = agNeg(roll);
    }
    return a;
}

// ---------------------------------------------------------------------------------------------------------------------
// The dazzle shield's weapons kept out of its head (his words 2026-11-30; ROUND26.md "dazzle4"; the native pose's,
// after QC's VR_AGP_Shield and the shoulders' reach): each weapon held while it shields (its line butt to muzzle, the
// weapon's own vr_agp_butt / vr_agp_muz) kept vr_agrunt_dazzle_head (its kind's units: the grunt's, times its arm
// against the grunt's 15.2) from its head's middle (vr_am_eye), by the least change: the gun hand's weapon slid away
// (its hand with it), the shielding hand's weapon (two weapons) turned about its grip (the hand stays before its eyes).
// Eased with the shield. `anchor`: the chest's anchor now (the hands' targets are from it by vr_agp_wr / _wl).
constexpr float agShieldHand = 2.5f; // the weapon's length its hand holds (either side of its grip; the grunt's units;
                                     // the shielding hand's weapon is held before its eyes on purpose)

void agShieldClear(edict_t* g, edict_t* p, edict_t* pL, AgV anchor)
{
    const float sw = AF(g, vr_ag_shieldw);
    if (sw <= 0.f || vr_agrunt_dazzle_head.value <= 0.f)
    {
        return;
    }
    const float w = agSmooth(agMin(1.f, sw));
    agRow(AF(g, vr_ag_kind));
    const float s      = AG(vr_am_arm) / 15.2f;
    const AgV   head   = AGV(vr_am_eye);
    const float clearR = vr_agrunt_dazzle_head.value * s;
    for (int side = 0; side < 2; side++)
    {
        edict_t* wpn = side == 0 ? p : pL;
        if (!agHas(wpn) || (side == 1 && agAnd(AG(vr_agp_flags), agfLeftWpn) == 0.f))
        {
            continue;
        }
        const AgV grip = side == 0 ? anchor * AG(vr_agp_wr) + AGV(vr_agp_v) : anchor * AG(vr_agp_wl) + AGV(vr_agp_vl);
        const AgV fw   = agNormalize(agToLocal(side == 0 ? AGV(vr_agp_fw) : AGV(vr_agp_fwl)));
        const AgV up   = agNormalize(agToLocal(side == 0 ? AGV(vr_agp_up) : AGV(vr_agp_upl)));
        const AgV lf   = agCross(up, fw);
        // (its drawn model's line and girth, held::drawnExtent (QC's disarm volumes'); else its butt and muzzle)
        glm::vec3 back{0.f}, front{0.f};
        float     girth = 0.f;
        if (!held::drawnExtent(wpn, back, front, girth))
        {
            const AgV muz = AFV(wpn, vr_agp_muz), butt = AFV(wpn, vr_agp_butt);
            back  = glm::vec3{butt.x, butt.y, butt.z};
            front = glm::vec3{muz.x, muz.y, muz.z};
            girth = 0.f;
        }
        const AgV       a = grip + fw * back.x + lf * back.y + up * back.z;
        const AgV       b = grip + fw * front.x + lf * front.y + up * front.z;
        const glm::vec3 ga{a.x, a.y, a.z}, gb{b.x, b.y, b.z}, gh{head.x, head.y, head.z};
        const glm::vec3 axis = glm::length(gb - ga) > 1e-3f ? glm::normalize(gb - ga) : glm::vec3{1.f, 0.f, 0.f};
        glm::vec3       c{0.f};
        if (!geom::closestOnSegmentOutside(gh, ga, gb, glm::vec3{grip.x, grip.y, grip.z}, agShieldHand * s, c))
        {
            continue;
        }
        const float need = clearR + za::min(girth, 3.f * s) - glm::distance(c, gh);
        if (need <= 0.f)
        {
            continue;
        }
        glm::vec3 out = c - gh;
        out -= axis * glm::dot(out, axis);
        // (through its middle: away to its gun hand's side, the right; the shielding one's to its left)
        out = glm::length(out) > 1e-3f ? glm::normalize(out) : glm::vec3{0.f, side == 0 ? -1.f : 1.f, 0.f};
        if (side == 0)
        {
            const glm::vec3 pv = out * (need * w);
            const AgV       push{pv.x, pv.y, pv.z};
            AGSET(vr_agp_v, AGV(vr_agp_v) + push);
            continue;
        }
        // (the shielding weapon turned about its grip: the point nearest its head moved out by `need`, at most 75 degrees)
        const glm::vec3 gg{grip.x, grip.y, grip.z};
        const float     arm = glm::distance(c, gg);
        if (arm < 0.5f)
        {
            continue;
        }
        const glm::vec3 cr = glm::cross(c - gg, out);
        if (glm::length(cr) < 1e-4f)
        {
            continue;
        }
        const float     ang = za::min(75.f * agToRad, need / arm) * w;
        const glm::vec3 k   = glm::normalize(cr);
        const AgV       kk{k.x, k.y, k.z};
        const float     co = agCos(ang), si = agSin(ang);
        const auto      turned = [&](AgV v) { return v * co + agCross(kk, v) * si + kk * (agDot(kk, v) * (1.f - co)); };
        AGSET(vr_agp_fwl, agNormalize(agToWorld(turned(fw))));
        AGSET(vr_agp_upl, agNormalize(agToWorld(turned(up))));
    }
}

// The gun hand's weapon kept aimed at its target while it shields (his words 2026-11-30, dazzle item 2: "even if they're
// covering their face, their other hand should correctly aim the weapon towards the target"; ROUND26.md "dazzle6"). QC's
// VR_AGP_Shield moves the gun hand (its class's gun tweak) and turns it (gun_turn) after VR_AGP_ArmsGun aimed it, and the
// head clearance slides it: the weapon turned back onto the point agArmsGun aims at, its muzzle's line from where its hand
// is now, by the shortest turn (a tweak's roll about the aim line kept), as far as it aims (vr_ag_aimw). Guns only.
void agShieldAim(edict_t* g, edict_t* p, AgV anchor)
{
    if (!agHas(p) || agClass(p->v.weapon) == VR_AG_CLASS_MELEE || agClass(p->v.weapon) == VR_AG_CLASS_FISTS)
    {
        return;
    }
    const float a = agSmooth(agMin(1.f, agMax(0.f, AF(g, vr_ag_aimw))));
    if (a <= 0.f)
    {
        return;
    }
    // (its target as agArmsGun's: its enemy, or along its aim from its gun; kept ahead of it)
    AgV       tl     = agHas(PROG_TO_EDICT(g->v.enemy)) ? agTargetLocal(g) : AgV{200.f, 0.f, 10.f};
    const AgV aimdir = AFV(g, vr_ag_aimdir);
    if (!agZero(aimdir))
    {
        tl = agToLocal(agOrigin(p) - agOrigin(g)) + agToLocal(aimdir) * agMax(64.f, agVlen(tl));
    }
    const float fl = agVlen({tl.x, tl.y, 0.f});
    if (fl > 1 && tl.x < fl * 0.866f)
    {
        tl.x = fl * 0.866f;
        tl.y = fl * (tl.y > 0 ? 0.5f : -0.5f);
    }
    const AgV grip = anchor * AG(vr_agp_wr) + AGV(vr_agp_v);
    const AgV fw0  = agNormalize(agToLocal(AGV(vr_agp_fw)));
    const AgV up0  = agNormalize(agToLocal(AGV(vr_agp_up)));
    const AgV muz  = AFV(p, vr_agp_muz);
    AgV       fw = fw0, up = up0, axis{0.f, 0.f, 0.f};
    float     ang = 0.f;
    for (int i = 0; i < 3; i++)
    {
        // (its muzzle's line through the target: the muzzle where the turn so far puts it)
        const AgV lf   = agCross(up, fw);
        const AgV want = tl - (grip + fw * muz.x + lf * muz.y + up * muz.z);
        if (agVlen(want) < 1.f)
        {
            return;
        }
        const AgV   wn = agNormalize(want);
        const AgV   cr = agCross(fw0, wn);
        const float c  = agMin(1.f, agMax(-1.f, agDot(fw0, wn)));
        if (agVlen(cr) < 1e-5f)
        {
            axis = AgV{0.f, 0.f, 0.f};
            ang  = 0.f;
            break;
        }
        axis = agNormalize(cr);
        ang  = za::acos(c) * agToDeg;
        fw   = agRotate(fw0, axis, ang);
        up   = agRotate(up0, axis, ang);
    }
    if (ang <= 0.f)
    {
        return;
    }
    AGSET(vr_agp_fw, agNormalize(agToWorld(agRotate(fw0, axis, ang * a))));
    AGSET(vr_agp_up, agNormalize(agToWorld(agRotate(up0, axis, ang * a))));
}

// The dazzle shield as the pose goes out (PF_agposesend, before it writes: every armed humanoid's pose, the engine's and
// QuakeC's, the studios' frozen subjects too; ROUND26.md "dazzle4"). `stretch`: the IK stretch the message carries (its kind's and the dazzle's own).
// - Its hand's place is in its body (before its eyes, VR_AGP_Shield's vr_ag_shield_at), not on its chest's anchor: sent
//   unanchored by the shield's share. Each client put it on the anchor its frames draw, a few units off between one
//   weapon's frames and another's: the same pose looked different with each weapon, a sword's hand 5 units off a shotgun's.
// - It reaches as far as its arm's IK stretch takes it: the pose held it within its unstretched reach (0.93 arm + 2.5
//   from its shoulder), so the arm's IK never had a goal out of reach and the stretch (the Dazzle IK Stretch too) did nothing.
// - The same reach and elbow whatever it holds: its arms' IK stretch while it shields its kind's Rifle class's (two weapons:
//   Two Guns') plus its Dazzle IK Stretch, not its weapon's class's (a sword's x1.2 reached shorter than a shotgun's x1.3,
//   the hand short of its place); its elbow's way the shield's (VR_AG_ShieldPole), not the shield's laid on the pose keys'
//   left elbow (each class's keys had their own: a sword's forearm 2.7 units off a shotgun's).
// - Its weapons out of its head (agShieldClear).
// `stretch` (in: as the pose sent it; out: the shield's) and `body` (the body block sent: its poles) as the writer has them.
// True: the shield is up (the writer tells the clients so: the off-hand block's 64, their head clearance; ROUND26.md
// "dazzle5").
bool agGripSubject(edict_t* g, int& ent, int& kind, qmodel_t*& model) // (riggrip: vr_builtins_held.inc)
{
    if (!agpBound())
    {
        return false;
    }
    g = g ? g : PROG_TO_EDICT(*reinterpret_cast<int*>(agp.g_vr_agk_repent));
    if (!agHas(g))
    {
        return false;
    }
    edict_t*  p     = AFE(g, vr_ag_prop);
    const int index = agHas(p) ? static_cast<int>(p->v.modelindex) : 0;
    ent             = NUM_FOR_EDICT(g);
    kind            = static_cast<int>(agPoseKind(AF(g, vr_ag_kind)));
    model           = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    return true;
}

bool agShieldSend(edict_t* g, edict_t* p, edict_t* pL, int sendFl, float& stretch, bool body)
{
    if (!agpBound() || !agHas(g))
    {
        return false;
    }
    const float sw = agSmooth(agMin(1.f, agMax(0.f, AF(g, vr_ag_shieldw))));
    if (sw <= 0.f || g->v.health <= 0)
    {
        return false;
    }
    const bool two  = agHas(AFE(g, vr_ag_prop2));
    const bool dual = two && (vr_agrunt_dazzle_dual.value != 0.f || AF(g, vr_ag_dazzle_hold) > 0.f); // VR_AG_ShieldDual
    if ((sendFl & static_cast<int>(agfLeft)) == 0 || (two && (!dual || (sendFl & static_cast<int>(agfLeftWpn)) == 0)))
    {
        return false; // (not raised now: QC's VR_AGP_Shield left the off hand as it was)
    }
    agRow(AF(g, vr_ag_kind));
    {
        const int   pk    = static_cast<int>(agPoseKind(AF(g, vr_ag_kind)));
        const bool  melee = agHas(p) && agClass(p->v.weapon) == VR_AG_CLASS_MELEE;
        const float ref   = agpose::stretch(pk, two ? agpose::TwoGuns : agpose::Gun);
        const float extra = dazzledata::stretchNow(static_cast<int>(AG(vr_am_kind)), two ? 1 : 0, melee); // (its Dazzle Shield key's)
        const float shieldSt = agMin(ref + extra, agMax(ref, agpose::stretchMost));
        stretch              = stretch + (shieldSt - stretch) * sw;
    }
    const AgV anchor = AGV(vr_am_anchor_at);
    AgV at = agToLocal(AFV(g, vr_ag_shield_at) - agOrigin(g)); // (where VR_AGP_Shield sent it, before the reach clamp)
    if (body)
    {
        // (its elbow's way: the shield's, not added to the keys' left pole; VR_AGP_Shield's vr_agp_shpole, the same)
        agArgE(0, g);
        agArgV(1, at);
        agRun(agp.fn_VR_AG_ShieldPole, 2);
        const AgV pole = agRetV() * (sw * agMin(1.f, agMax(0.f, vr_agrunt_dazzle_elbow.value)));
        const AgV keys = AGV(vr_agp_ell) - pole; // (what the pose's keys or a strike had there)
        AgV       ell  = keys * (1.f - sw) + pole;
        if (agVlen(ell) > 1.f)
        {
            ell = agNormalize(ell);
        }
        AGSET(vr_agp_ell, ell);
    }
    const AgV   sh   = AGV(vr_am_sh_l);
    const float most = (0.93f * agArmOf(1.f) + 2.5f) *
                       (agMax(1.f, stretch) +
                        za::clamp(vr_agarms_stretch_base.value, 0.f, 0.5f)); // (and the clients' base stretch: dazzle6)
    if (agVlen(at - sh) > most)
    {
        at = sh + agNormalize(at - sh) * most;
    }
    AG(vr_agp_wl) = 1.f - sw;
    AGSET(vr_agp_vl, at - anchor * (1.f - sw));
    // (its gun aimed at its target, its weapons out of its head, aimed again after the slide: dazzle6)
    agShieldAim(g, p, anchor);
    agShieldClear(g, p, pL, anchor);
    agShieldAim(g, p, anchor);
    return true;
}

// Where its head looks (agpose): from its eyes to its enemy's, in its body's space (degrees: `yaw` to its left, `pitch`
// up), while it aims, strikes or has seen it in the last 5 s. False: nowhere of its own (its frames').
[[nodiscard]] bool agLookAt(edict_t* g, float& yaw, float& pitch)
{
    if (!agpBound() || !agHas(g) || g->v.health <= 0)
    {
        return false;
    }
    edict_t* t = PROG_TO_EDICT(g->v.enemy);
    // (the monsters' own search_time: 5 s from when it last saw it, ai.qc ai_run)
    if (!agHas(t) || t->v.health <= 0 ||
        (AF(g, vr_ag_aimw) <= 0.f && AF(g, vr_ag_act) == 0.f && AF(g, search_time) < agTime()))
    {
        return false;
    }
    agRow(AF(g, vr_ag_kind));
    const bool player = agAnd(t->v.flags, FL_CLIENT) != 0.f;
    AgV at = agOrigin(t) +
             (player ? AgV{t->v.view_ofs[0], t->v.view_ofs[1], t->v.view_ofs[2]} : AgV{0.f, 0.f, t->v.maxs[2] * 0.8f});
    if (player && progs::fields().headpos >= 0)
    {
        const glm::vec3 head = progs::fieldVec(t, progs::fields().headpos); // (a headset's own)
        if (glm::distance(head, geom::vec(t->v.origin)) < 64.f)
        {
            at = {head.x, head.y, head.z};
        }
    }
    const AgV   d   = agToLocal(at - agOrigin(g)) - AGV(vr_am_eye);
    const float out = agVlen({d.x, d.y, 0.f});
    yaw             = agAtan2(d.y, d.x) * agToDeg;
    pitch           = agAtan2(d.z, out) * agToDeg;
    return out > 1.f && za::fabs(yaw) < 115.f;
}

// ... as its pose's messages have it: whole degrees, held until it is off by more than that: a target almost still
// costs a remote player no bytes.
struct AgLook
{
    int  ent{0}, frame{-1};
    bool on{false};
    int  yaw{0}, pitch{0};
};
constexpr float agLookHeld = 0.75f;
seat::SharedWorld<za::Array<AgLook, rigpose::maxArmedPosed>, seat::Replication::Authoritative> agLooks{"armed heads' looks"};

bool aglookSend(edict_t* g, bool may, int& yaw, int& pitch)
{
    const int num  = NUM_FOR_EDICT(g);
    AgLook*   slot = &agLooks.get()[0];
    for (AgLook& l : agLooks.get())
    {
        if (l.ent == num)
        {
            slot = &l;
            break;
        }
        slot = l.frame < slot->frame ? &l : slot; // (the one longest unused)
    }
    const bool had = slot->ent == num && slot->on;
    float      y = 0.f, p = 0.f;
    slot->ent       = num;
    slot->frame     = host_framecount;
    slot->on        = may && agLookAt(g, y, p);
    const auto hold = [&](int& held, float now)
    { held = had && za::fabs(now - static_cast<float>(held)) <= agLookHeld ? held : static_cast<int>(za::lround(now)); };
    if (slot->on)
    {
        hold(slot->yaw, y);
        hold(slot->pitch, p);
    }
    yaw   = slot->yaw;
    pitch = slot->pitch;
    return slot->on;
}

// Its stance (vr_agstance.hpp): what the game asks for (.vr_fa_crouch ..) followed at each part's own rate, eased at
// both ends as sent; its weapons moved as far as its chest carries them, so what reads their places (a shot's muzzle, a
// hand taking hold of one, a parry) finds them where they are drawn.
agstance::Stance agStanceSend(edict_t* g, edict_t* p, edict_t* pL, bool taking)
{
    agstance::Stance s;
    if (!agpBound())
    {
        return s;
    }
    const float now      = agTime();
    const float was      = AF(g, vr_fa_pose_at);
    const float dt       = was > 0.f ? za::clamp(now - was, 0.f, 0.25f) : 0.f;
    AF(g, vr_fa_pose_at) = now;
    const auto to        = [dt](float& at, float want, float seconds)
    {
        const float step = dt / za::max(seconds, 0.02f);
        at += za::clamp(want - at, -step, step);
        return at;
    };
    const auto eased = [](float x)
    {
        const float a = za::clamp(za::fabs(x), 0.f, 1.f);
        const float e = a * a * (3.f - 2.f * a);
        return x < 0.f ? -e : e;
    };
    const float down = vr_foeai_crouch_time.value;
    s.crouch         = eased(to(AF(g, vr_fa_crouch_n), taking ? 0.f : AF(g, vr_fa_crouch), down));
    s.lunge          = eased(to(AF(g, vr_fa_lunge_n), taking ? 0.f : AF(g, vr_fa_lunge), vr_foeai_lunge_time.value));
    s.tuck           = eased(to(AF(g, vr_fa_tuck_n), taking ? 0.f : AF(g, vr_fa_tuck), 0.16f));
    s.lean           = eased(to(AF(g, vr_fa_lean_n), taking ? 0.f : AF(g, vr_fa_lean), vr_foeai_lean_time.value));
    // (the pitch: followed, its speed never cut off at once)
    float& pitch = AF(g, vr_fa_pitch_n);
    pitch += ((taking ? 0.f : AF(g, vr_fa_pitch)) - pitch) * (1.f - za::exp(-dt / 0.07f));
    pitch   = za::fabs(pitch) < 0.05f && AF(g, vr_fa_pitch) == 0.f ? 0.f : pitch;
    s.pitch = pitch;
    if (const float at = AF(g, vr_fa_roll_at), takes = AF(g, vr_fa_roll_for); at > 0.f && takes > 0.f && now < at + takes)
    {
        s.roll    = za::clamp((now - at) / takes, 0.004f, 1.f);
        s.rollYaw = za::remainder(AF(g, vr_fa_roll_yaw) - g->v.angles[1], 360.f);
        // (the roll's own shape, kept in what the parts are followed from: it gets up from its crouch after it at their rates)
        const agstance::RollShape r = agstance::rollShape(s.roll);
        AF(g, vr_fa_crouch_n) = za::max(AF(g, vr_fa_crouch_n) - dt / 0.12f, r.crouch); // (out of a crouch: at once)
        AF(g, vr_fa_tuck_n)   = r.tuck;
        pitch                 = r.pitch;
        s.crouch              = eased(AF(g, vr_fa_crouch_n));
        s.tuck                = eased(r.tuck);
        s.pitch               = pitch;
    }
    if (taking || !s.any())
    {
        return s;
    }
    const int kind = za::clamp(static_cast<int>(AF(g, vr_ag_kind)), 0, agstance::kinds - 1);
    for (edict_t* held : {p, pL})
    {
        if (!agHas(held))
        {
            continue;
        }
        const agstance::Body& b     = agstance::bodies[kind];
        const AgV             local = agToLocal(agOrigin(held) - agOrigin(g));
        const glm::vec3       from{local.x, local.y, local.z};
        // (not turned with its chest: aimed on, or in its own stroke; a roll's the only turn, its place alone)
        const glm::vec3 chest = b.waist + glm::vec3{0.f, 0.f, agstance::chestOver * b.hips};
        const glm::vec3 shift = agstance::carried(s, b, chest, agstance::crouchDrop(b, kind, vr_foeai_crouch_depth.value)) -
                                chest;
        agSetOrigin(held, agOrigin(g) + agToWorld(AgV{from.x + shift.x, from.y + shift.y, from.z + shift.z}));
    }
    return s;
}

// VR_AGP_Pose. False: left to QuakeC (nothing done).
[[nodiscard]] bool agPose(edict_t* g, edict_t* p)
{
    if (AG(vr_agp_quiet) != 0.f || ACV(vr_agrunt_debug) >= 2 || AG(vr_agk_test_hold) != 0.f)
    {
        return false;
    }
    // A pole weapon (the spear: its slot's Other Hand Anywhere 3; QC VR_AGP_Pole): its two-handed hold and thrust are
    // QuakeC's alone (spearfix: rare, one copy of the pose).
    if (p && p != qcvm->edicts && twohand::poleWeapon(weapons::slotForName(PR_GetString(p->v.model))))
    {
        return false;
    }
    // A bayonet's thrust (agbayonet; QC VR_AGP_THRUST, VR_AGP_ThrustPose): QuakeC's alone too (short and rare; its
    // gun's pose is the aimed one under it, the same as the engine's).
    if (AF(g, vr_ag_act) == agThrust)
    {
        return false;
    }
    AG(vr_agk_hpose) = -1.f;
    agkQuery(g, p);
    const bool frozen = ACV(vr_agrunt_freeze) != 0.f && g->v.health > 0 && AF(g, vr_agk_live) == 0.f; // VR_AG_Still
    if (frozen || AG(vr_agk_hpose) >= 0 || AF(g, vr_agk_held) != 0.f || AF(g, vr_agk_live) != 0.f)
    {
        return false;
    }
    const float time = agTime();
    // VR_AM_Hand (its vertices' middle: only its trace_fraction is used now)
    agRow(AF(g, vr_ag_kind));
    {
        const AgV hv = AGV(vr_am_hand);
        // (qcbuiltins2: only the last vertex's call, whose trace_fraction is read: the point is unused and the
        // first two calls' globals are all set again by the third; a vertex, not a triangle, whose call sets the normal.)
        if (-2.f - hv.x <= -2.f && -2.f - hv.y <= -2.f)
        {
            (void)agModelVertex(g, hv.z);
        }
        else
        {
            const AgV h = agModelVertex(g, hv.x) + agModelVertex(g, hv.y) + agModelVertex(g, hv.z);
            (void)(h * (1.f / 3.f));
        }
    }
    if (pr_global_struct->trace_fraction == 0)
    {
        return true;
    }
    agRow(AF(g, vr_ag_kind)); // VR_AM_Anchor
    const float anchorV = AG(vr_am_anchor);
    agRow(AF(g, vr_ag_kind)); // VR_AM_GunRear, _GunMuzzle, _GunUp
    const AgV rearV = AGV(vr_am_gun_rear), muzV = AGV(vr_am_gun_muzzle), rollV = AGV(vr_am_gun_roll);
    // (qcbuiltins2: the first six vertices with the frame set up once, the last by modelanchorpoint, leaving the
    // globals as before; agRow is a no-op for the same kind, its row filled.)
    const float six[6] = {anchorV, rearV.x, rearV.y, muzV.x, muzV.y, rollV.x};
    AgV         pts[6];
    const bool  batched = agModelVertices(g, six, 6, pts);
    const AgV   hand    = batched ? pts[0] : agModelVertex(g, anchorV);
    const AgV rear = batched ? (pts[1] + pts[2]) * 0.5f : (agModelVertex(g, rearV.x) + agModelVertex(g, rearV.y)) * 0.5f;
    agRow(AF(g, vr_ag_kind));
    const AgV muzzle = batched ? (pts[3] + pts[4]) * 0.5f : (agModelVertex(g, muzV.x) + agModelVertex(g, muzV.y)) * 0.5f;
    const AgV gx = agNormalize(muzzle - rear);
    agRow(AF(g, vr_ag_kind));
    AgV gz = batched ? pts[5] - agModelVertex(g, rollV.y) : agModelVertex(g, rollV.x) - agModelVertex(g, rollV.y);
    gz     = agNormalize(gz - gx * agDot(gz, gx));
    if (agZero(gz))
    {
        gz = {0.f, 0.f, 1.f};
    }
    const AgV gy = agCross(gz, gx);
    if (AF(g, vr_ag_act) != 0.f && time - AF(g, vr_ag_act_tick) > 0.25f)
    {
        AF(g, vr_ag_act) = 0.f;
    }
    if (AF(g, vr_ag_act) == agCast && AF(g, vr_ag_act_hit) == 0.f && time - AF(g, vr_ag_act_tick) < 0.15f)
    {
        agTimes(g);
        if (time - AF(g, vr_ag_act_at) >= AG(vr_agp_tw) - 0.001f)
        {
            agArgE(0, g);
            agRun(agp.fn_VR_AGP_CastLands, 1);
        }
    }
    if (AF(g, vr_ag_act) == agShove && AF(g, vr_ag_act_hit) == 0.f && time - AF(g, vr_ag_act_tick) < 0.15f)
    {
        agTimes(g);
        if (time - AF(g, vr_ag_act_at) >= AG(vr_agp_tw) + AG(vr_agp_ts) - 0.001f)
        {
            agArgE(0, g);
            agRun(agp.fn_VR_AGP_ShoveLands, 1);
        }
    }
    edict_t* pL = agWorld();
    if (agHas(p) && agHas(AFE(g, vr_ag_prop2)))
    {
        edict_t* pa = AFE(g, vr_ag_prop);
        edict_t* pb = AFE(g, vr_ag_prop2);
        p           = AF(pa, vr_ag_left) != 0.f ? pb : pa;
        pL          = AF(pa, vr_ag_left) != 0.f ? pa : pb;
    }
    agBody(g);
    const AgV handL    = agToLocal(hand - agOrigin(g));
    AG(vr_agp_flags)   = 0.f;
    AG(vr_agp_gunpose) = 0.f;
    AG(vr_agpar_mw)    = 0.f;
    AG(vr_agp_wl)      = 0.f;
    AGSET(vr_agp_vl, (AgV{0.f, 0.f, 0.f}));
    AGSET(vr_agp_fw, gx);
    AGSET(vr_agp_up, gz);
    AG(vr_agp_wo) = 1.f;
    const float c = agHas(p) ? agClass(p->v.weapon) : static_cast<float>(VR_AG_CLASS_FISTS);
    // VR_AGP_Demo (its QuakeC when it may begin one)
    if (!(ACV(vr_agrunt_strike_demo) == 0.f || agHas(PROG_TO_EDICT(g->v.enemy)) || AF(g, vr_ag_act) != 0.f ||
          g->v.health <= 0 || AF(g, vr_knockdown) != 0.f || AF(g, vr_ag_took_at) > 0 ||
          (c != VR_AG_CLASS_FISTS && c != VR_AG_CLASS_MELEE)))
    {
        agArgE(0, g);
        agArgF(1, c);
        agRun(agp.fn_VR_AGP_Demo, 2);
    }
    agkKeys(g, p);
    if (c == VR_AG_CLASS_MELEE)
    {
        if (agRightSwings(g))
        {
            agCallGE(agp.fn_VR_DRP_Frame, g, p);
        }
        if (agHas(pL) && AF(g, vr_ag_act_hand) != 0.f)
        {
            agCallGE(agp.fn_VR_DRP_Frame, g, pL);
        }
    }
    else if (agHas(pL) && AFE(g, vr_ag_prop) == pL && agClass(pL->v.weapon) == VR_AG_CLASS_MELEE)
    {
        agCallGE(agp.fn_VR_DRP_Frame, g, pL);
    }
    if (c == VR_AG_CLASS_FISTS)
    {
        agFists(g, handL);
    }
    else if (c == VR_AG_CLASS_MELEE)
    {
        const bool one  = agOneSaw(g, p);
        const bool gunL = one && agHas(pL) && agClass(pL->v.weapon) != VR_AG_CLASS_MELEE;
        if (one)
        {
            agSawOne(g, gunL ? pL : agWorld());
        }
        else
        {
            agMelee(g, p);
        }
        agCallGE(agp.fn_VR_AGPar_Pose, g, p);
        if (!one && p->v.weapon == WID_CHAINSAW)
        {
            agOrient({1.f, 0.f, 0.f}, AGV(vr_agp_fw), {0.f, 0.f, 1.f}, agToWorld({0.f, 0.f, 1.f}));
        }
        else if (!one)
        {
            agBladeHand(p, AGV(vr_agp_fw), AGV(vr_agp_up));
        }
        if (agHas(pL) && !gunL)
        {
            agLeftBlade(g, pL);
        }
    }
    else
    {
        const bool  bladeL   = agHas(pL) && agClass(pL->v.weapon) == VR_AG_CLASS_MELEE;
        float       gunHands = agHas(pL) ? 0.f : agHands(g, p);
        const float offMode  = agHas(pL) ? 0.f : AG(vr_agk_mode);
        if (offMode == VR_AGK_OFF_GUN)
        {
            gunHands = 2.f;
        }
        AG(vr_agp_onehand) = (bladeL || (gunHands == 1.f)) ? 1.f : 0.f;
        agArmsGun(g, p, bladeL ? agWorld() : pL);
        AG(vr_agp_onehand) = 0.f;
        if (gunHands == 1.f || offMode == VR_AGK_OFF_FREE)
        {
            AG(vr_agp_flags) = agOr(AG(vr_agp_flags), agfFree);
        }
        else if ((gunHands == 2.f) && (AG(vr_agh_set) == 2.f || offMode == VR_AGK_OFF_GUN))
        {
            AG(vr_agp_flags) = agOr(AG(vr_agp_flags), agfTwo);
        }
        AG(vr_agp_gunpose) = 1.f;
        agCallGE(agp.fn_VR_AGPar_Pose, g, p);
        if (bladeL)
        {
            const AgV   keepFwR = AGV(vr_agp_fw);
            const AgV   keepUpR = AGV(vr_agp_up);
            const AgV   keepVR  = AGV(vr_agp_v);
            const float keepWR  = AG(vr_agp_wr);
            const float fl      = AG(vr_agp_flags);
            const float keepFl  = fl - agAnd(fl, agOr(agfLeft, agfLeftWpn));
            agLeftBlade(g, pL);
            AGSET(vr_agp_fw, keepFwR);
            AGSET(vr_agp_up, keepUpR);
            AGSET(vr_agp_v, keepVR);
            AG(vr_agp_wr)    = keepWR;
            AG(vr_agp_flags) = agOr(agOr(keepFl, agfLeft), agfLeftWpn);
        }
    }
    // (dazzled by a flashlight: its off hand before its eyes; QC vr_armedgrunt_dazzle.qc; holding a melee weapon its
    // kind's melee set: PF_agpose's hint; the engine's own on it in the writer, agShieldSend)
    agCallGE(agp.fn_VR_AGP_Shield, g, p);
    const AgV bob = agRunBob(g);
    AGSET(vr_agp_v, AGV(vr_agp_v) + bob);
    AGSET(vr_agp_vl, AGV(vr_agp_vl) + bob * AG(vr_agp_wl));
    AG(vr_agp_flags) = agOr(AG(vr_agp_flags), agfAnchor);
    agRow(AF(g, vr_ag_kind));
    const AgV   moved  = handL - AGV(vr_am_anchor_at);
    const float most   = 0.93f * AG(vr_am_arm) + 2.5f;
    AgV         grip   = handL * AG(vr_agp_wr) + AGV(vr_agp_v);
    AgV         fromSh = grip - (AGV(vr_am_sh_r) + moved);
    if (agVlen(fromSh) > most)
    {
        AGSET(vr_agp_v, AGV(vr_am_sh_r) + moved + agNormalize(fromSh) * most - handL * AG(vr_agp_wr));
    }
    if (agAnd(AG(vr_agp_flags), agfLeft) != 0.f)
    {
        grip              = handL * AG(vr_agp_wl) + AGV(vr_agp_vl);
        fromSh            = grip - (AGV(vr_am_sh_l) + moved);
        const float mostL = 0.93f * agArmOf(1.f) + 2.5f; // (rigauto3: its own arm's)
        if (agVlen(fromSh) > mostL)
        {
            AGSET(vr_agp_vl, AGV(vr_am_sh_l) + moved + agNormalize(fromSh) * mostL - handL * AG(vr_agp_wl));
        }
    }
    agBody(g);
    AgV   posL     = handL * AG(vr_agp_wr) + AGV(vr_agp_v);
    bool  reaching = false;
    float takeBend = 0.f;
    float takeW    = 0.f;
    if (AF(g, vr_ag_took_at) > 0 && agHas(p) && agHas(pL) && AG(vr_agp_wl) > 0)
    {
        AGSET(vr_agp_vl, handL * AG(vr_agp_wl) + AGV(vr_agp_vl));
        AG(vr_agp_wl) = 0.f;
    }
    if (AF(g, vr_ag_took_at) > 0 && agHas(p))
    {
        const float tookAt = AF(g, vr_ag_took_at), grab = AF(g, vr_ag_took_grab);
        float       u = agMin(1.f, agMax(0.f, (time - grab) / agc_VR_AG_LIFT_TIME));
        if (u >= 1)
        {
            AF(g, vr_ag_took_at) = 0.f;
        }
        u             = u * u * (3.f - 2.f * u);
        const AgV lay = agToLocal(AFV(g, vr_ag_took_org) - agOrigin(g));
        float     dk  = (time - tookAt) / agMax(0.01f, grab - tookAt);
        dk            = agMin(1.f, agMax(0.f, dk));
        takeW         = time < grab ? dk * dk * (3.f - 2.f * dk) : 1.f - u;
        takeBend      = (ACV(vr_aglegs) != 0.f ? ACV(vr_agrunt_take_bend_kneel) : ACV(vr_agrunt_take_bend)) * takeW;
        if (!agHas(pL) && time < grab)
        {
            float d       = (time - tookAt) / agMax(0.01f, grab - tookAt);
            d             = agMin(1.f, agMax(0.f, d));
            d             = d * d * (3.f - 2.f * d);
            AG(vr_agp_wr) = 1.f - d;
            agRow(AF(g, vr_ag_kind));
            AGSET(vr_agp_v, (agHang(0.f) - AGV(vr_am_anchor_at)) * (1.f - d) + lay * d);
            AG(vr_agp_flags) = agOr(AG(vr_agp_flags), agfReach);
            reaching         = true;
            posL             = lay;
            AGSET(vr_agp_fw, AFV(g, vr_ag_took_fw));
            AGSET(vr_agp_up, AFV(g, vr_ag_took_up));
        }
        else if (agHas(pL))
        {
            AGSET(vr_agp_vl, lay + (AGV(vr_agp_vl) - lay) * u);
            agTurnFrame(AFV(g, vr_ag_took_fw), AFV(g, vr_ag_took_up), AGV(vr_agp_fwl), AGV(vr_agp_upl), u);
            AGSET(vr_agp_fwl, AGV(vr_agp_sfw));
            AGSET(vr_agp_upl, AGV(vr_agp_sup));
        }
        else
        {
            posL          = lay + (posL - lay) * u;
            AG(vr_agp_wr) = 0.f;
            AGSET(vr_agp_v, posL);
            agTurnFrame(AFV(g, vr_ag_took_fw), AFV(g, vr_ag_took_up), AGV(vr_agp_fw), AGV(vr_agp_up), u);
            AGSET(vr_agp_fw, AGV(vr_agp_sfw));
            AGSET(vr_agp_up, AGV(vr_agp_sup));
        }
    }
    bool       body    = AF(g, vr_ag_took_at) <= 0 && agTorsoNow(g);
    const bool keyBody = AG(vr_agk_on) != 0.f &&
                         (!agZero(AGV(vr_agk_t)) || !agZero(AGV(vr_agk_er)) || !agZero(AGV(vr_agk_el)));
    if (!body && keyBody && AF(g, vr_ag_took_at) <= 0)
    {
        body = true;
    }
    if (body)
    {
        AGSET(vr_agp_tq, AGV(vr_agp_tq) + AGV(vr_agk_t));
        AGSET(vr_agp_elr, AGV(vr_agp_elr) + AGV(vr_agk_er));
        AGSET(vr_agp_ell, AGV(vr_agp_ell) + AGV(vr_agk_el));
        posL             = agTurnPose(g, posL, handL);
        AG(vr_agp_flags) = agOr(AG(vr_agp_flags), agfBody);
    }
    else if (takeBend > 0.1f || keyBody)
    {
        AgV tq = AGV(vr_agk_t);
        tq.y   = tq.y + takeBend;
        AGSET(vr_agp_tq, tq);
        AGSET(vr_agp_elr, AGV(vr_agk_er));
        AGSET(vr_agp_ell, AGV(vr_agk_el));
        AG(vr_agp_flags) = agOr(agOr(AG(vr_agp_flags), agfBody), agfFixed);
        body             = true;
    }
    if (AG(vr_agp_gunpose) != 0.f && agAnd(AG(vr_agp_flags), agfFixed) == 0.f && ACV(vr_agrunt_upper) != 0.f)
    {
        AgV         tw{0.f, 0.f, 0.f};
        const float aw     = agSmooth(AF(g, vr_ag_aimw));
        const AgV   aimdir = AFV(g, vr_ag_aimdir);
        if (aw > 0 && !agZero(aimdir))
        {
            const AgV   al    = agToLocal(aimdir);
            const float share = ACV(vr_agrunt_aim_twist) * aw;
            tw.x              = agMax(-25.f, agMin(25.f, share * agAtan2(al.y, al.x) * agToDeg));
            tw.y = agMax(-20.f, agMin(20.f, agNeg(share) * agAtan2(al.z, agVlen({al.x, al.y, 0.f})) * agToDeg));
        }
        if (agOneSaw(g, p))
        {
            tw.x = tw.x + onesaw::aimTurn * aw; // (its gun's shoulder forward)
        }
        float* twist = AFP(g, vr_agp_twist);
        twist[0]     = agEase(twist[0], tw.x, 60.f);
        twist[1]     = agEase(twist[1], tw.y, 60.f);
        AgV         tq{twist[0], twist[1], 0.f};
        const float ke = time - AF(g, vr_ag_kick_at);
        if (ke >= 0 && ke < 0.4f && AF(g, vr_ag_kick_at) > 0)
        {
            tq.y = tq.y - 3.f * agSin(ke / 0.4f * agPi);
        }
        const float rlp = AF(g, vr_agp_rl_at) > 0 ? (time - AF(g, vr_agp_rl_at)) / agMax(0.1f, agReloadTime(g)) : -1.f;
        if (rlp >= 0 && rlp <= 1)
        {
            const float rs = agSin(rlp * agPi);
            tq.x           = tq.x + 8.f * rs;
            tq.y           = tq.y + 6.f * rs;
        }
        if (!agZero(tq))
        {
            AGSET(vr_agp_tq, agAnd(AG(vr_agp_flags), agfBody) != 0.f ? AGV(vr_agp_tq) + tq : tq);
            AG(vr_agp_flags) = agOr(AG(vr_agp_flags), agfBody);
            body             = true;
        }
    }
    if (!agZero(AGV(vr_agp_shpole)) && agAnd(AG(vr_agp_flags), agfFixed) == 0.f)
    {
        // (dazzled: its shielding elbow out to its side, QC VR_AGP_Shield; on a strike's or the keys' poles, or alone)
        if (!body)
        {
            const AgV zero{0.f, 0.f, 0.f};
            AGSET(vr_agp_tq, zero);
            AGSET(vr_agp_elr, zero);
            AGSET(vr_agp_ell, zero);
        }
        AGSET(vr_agp_ell, AGV(vr_agp_ell) + AGV(vr_agp_shpole));
        AG(vr_agp_flags) = agOr(AG(vr_agp_flags), agfBody);
        body             = true;
    }
    AGSET(vr_agp_shpole, (AgV{0.f, 0.f, 0.f}));
    if (agVlen(AGV(vr_agp_elr)) > 1)
    {
        AGSET(vr_agp_elr, agNormalize(AGV(vr_agp_elr)));
    }
    if (agVlen(AGV(vr_agp_ell)) > 1)
    {
        AGSET(vr_agp_ell, agNormalize(AGV(vr_agp_ell)));
    }
    if (AG(vr_agk_on) != 0.f)
    {
        agBody(g);
        if (!reaching)
        {
            posL = posL + AGV(vr_agk_rp);
        }
        AGSET(vr_agp_v, AGV(vr_agp_v) + AGV(vr_agk_rp));
        const AgV rr = AGV(vr_agk_rr);
        if (agVlen(rr) > 0.01f)
        {
            const AgV kax = agNormalize(agToWorld(rr));
            AGSET(vr_agp_fw, agRotate(AGV(vr_agp_fw), kax, agVlen(rr)));
            AGSET(vr_agp_up, agRotate(AGV(vr_agp_up), kax, agVlen(rr)));
        }
        if (agAnd(AG(vr_agp_flags), agfLeft) != 0.f)
        {
            AGSET(vr_agp_vl, AGV(vr_agp_vl) + AGV(vr_agk_lp));
        }
        const AgV lr = AGV(vr_agk_lr);
        if (agAnd(AG(vr_agp_flags), agfLeftWpn) != 0.f && agVlen(lr) > 0.01f)
        {
            const AgV kaxl = agNormalize(agToWorld(lr));
            AGSET(vr_agp_fwl, agRotate(AGV(vr_agp_fwl), kaxl, agVlen(lr)));
            AGSET(vr_agp_upl, agRotate(AGV(vr_agp_upl), kaxl, agVlen(lr)));
        }
    }
    if (agHas(p))
    {
        const AgV a = agAxeStickAngles(AGV(vr_agp_fw), AGV(vr_agp_up));
        agStore(p->v.v_angle, a);
        agStore(p->v.angles, a);
        p->v.angles[0] = agNeg(a.x);
        agStore(AFP(p, vr_ag_pfw), AGV(vr_agp_fw));
        agStore(AFP(p, vr_ag_pup), AGV(vr_agp_up));
        agSetOrigin(p, agOrigin(g) + agToWorld(posL));
        AgV meet{0.f, 0.f, 0.f};
        if (!reaching)
        {
            agCallGE(agp.fn_VR_AGPar_Meet, g, p);
            meet = agRetV();
        }
        if (!agZero(meet))
        {
            agRow(AF(g, vr_ag_kind));
            const AgV   sh    = AGV(vr_am_sh_r) + moved;
            const float reach = agMax(most, agVlen(posL - sh));
            AgV         met   = posL + meet;
            if (agVlen(met - sh) > reach)
            {
                met = sh + agNormalize(met - sh) * reach;
            }
            meet = met - posL;
            posL = met;
            AGSET(vr_agp_v, AGV(vr_agp_v) + meet);
            agBody(g);
            agSetOrigin(p, agOrigin(g) + agToWorld(posL));
        }
        if (agAnd(AG(vr_agp_flags), agfLeftWpn) != 0.f)
        {
            const AgV al = agAxeStickAngles(AGV(vr_agp_fwl), AGV(vr_agp_upl));
            agStore(pL->v.v_angle, al);
            agStore(pL->v.angles, al);
            pL->v.angles[0] = agNeg(al.x);
            agStore(AFP(pL, vr_ag_pfw), AGV(vr_agp_fwl));
            agStore(AFP(pL, vr_ag_pup), AGV(vr_agp_upl));
            agSetOrigin(pL, agOrigin(g) + agToWorld(handL * AG(vr_agp_wl) + AGV(vr_agp_vl)));
        }
        if (p->v.weapon == WID_CHAINSAW)
        {
            agCallGE(agp.fn_VR_AGP_Saw, g, p);
            agBody(g);
        }
    }
    AG(vr_agk_on)    = 0.f;
    const AgV shturn = AGV(vr_agp_shturn);
    {
        const AgV zero{0.f, 0.f, 0.f};
        AGSET(vr_agp_shturn, zero); // (VR_AGP_Shield's, this pose's only)
    }
    const float shstretch = AG(vr_agp_shstretch);
    AG(vr_agp_shstretch)  = 0.f;
    float offFl           = 0.f;
    if (!(agHas(p) && AG(vr_agk_gun) != 0.f && !reaching && agAnd(AG(vr_agp_flags), agOr(agfLeft, agfLeftWpn)) == 0.f))
    {
        if (!reaching && agAnd(AG(vr_agp_flags), agfLeft) != 0.f && agAnd(AG(vr_agp_flags), agfLeftWpn) == 0.f &&
            agVlen(shturn) > 0.01f)
        {
            // (the dazzle shield's bare hand turned at the wrist: the free hand's turn in the block, QC VR_AGP_Pose's)
            const AgV zero{0.f, 0.f, 0.f};
            AGSET(vr_agk_lp, zero);
            AGSET(vr_agk_lr, shturn);
            offFl = agOr(offFl, 8.f);
        }
    }
    else
    {
        if (agVlen(AGV(vr_agk_gp)) > 0.001f || agVlen(AGV(vr_agk_gr)) > 0.01f)
        {
            offFl = agOr(offFl, 4.f);
        }
        if (agVlen(AGV(vr_agk_lp)) > 0.001f || agVlen(AGV(vr_agk_lr)) > 0.01f)
        {
            offFl = agOr(offFl, 8.f);
        }
        if (!agHas(pL) && AG(vr_agk_mode) == VR_AGK_OFF_GUN)
        {
            offFl = agOr(offFl, 32.f);
        }
    }
    // (the dazzle shield's own on top, VR_AGP_Shield's: the sum at most agpose::stretchMost, never below its own; QC's)
    const float stf      = agMax(1.f, AG(vr_agk_stretch));
    const float stretchB = agRint(agMin(255.f, agMax(0.f, (agMin(stf + shstretch, agMax(stf, 1.5f)) - 1.f) * 500.f)));
    if (stretchB > 0 && !reaching)
    {
        offFl = agOr(offFl, 16.f);
    }
    float sendFl = AG(vr_agp_flags);
    if (offFl != 0.f)
    {
        const float fl = AG(vr_agp_flags);
        offFl          = agOr(agOr(offFl, agAnd(fl, agfFree) != 0.f ? 1.f : 0.f), agAnd(fl, agfTwo) != 0.f ? 2.f : 0.f);
        sendFl         = agOr(agOr(sendFl, agfFree), agfTwo);
    }
    float takeB = 0.f;
    if (body)
    {
        AGSET(vr_agp_waist, agFit(g, {-4.7f, 0.9f, 4.8f}));
        if (agAnd(AG(vr_agp_flags), agfFixed) != 0.f)
        {
            takeB = agRint(agMin(1.f, agMax(0.f, takeW)) * 127.f) + (agHas(pL) ? 128.f : 0.f);
        }
    }
    agArgE(0, g);
    agArgE(1, reaching ? agWorld() : p);
    agArgE(2, pL);
    agArgF(3, sendFl + offFl * 256.f + (body ? 65536.f : 0.f));
    agArgF(4, stretchB + takeB * 256.f);
    agArgV(5, gx);
    agArgV(6, gy);
    agArgV(7, gz);
    qcvm->argc = 8;
    PF_agposesend();
    return true;
}

// ---- The weapon's straight way between a strike's keys (ROUND28 "swings") ----
// A swing's pose is the swing's own motion with the Pose Keys' numbers mixed on it, so between two keys the weapon
// left the plane the two posed poses lie in (the swing's own bend and the mix of two turns showing through). Now,
// while a swing is between two of its keys (its start, its keys, its end), the pose is made at each of the two keys'
// times as well (a dry run: the same code with the act's clock set there, no blow, nothing sent, the humanoid's and
// its weapons' fields put back), and where the pose is sent (PF_agposesend: QuakeC's writer and the engine's both end
// there) the weapon is laid on the straight way between those two (agpose::swingAt), as far along it as the pose's own
// blend had come (agpose::swingShare: the act's speed, its easing and its wind-up's hold stay). At a key the pose is
// the key's, as posed. A swing begun from another pose than its stance (a chained swing: the stance's weapon stood
// 100 degrees from the last swing's end, taken in one frame) starts from the weapon as it was last sent.
// Everything after the send reads this one weapon: the clients' arms, the hit, the parry, the trail, the Rig Studio.
struct AgSwingMem // an armed humanoid's weapon as last sent, and where its act began from
{
    int               ent{0};
    float             lastAt{-1e9f};   // the time of its last pose
    float             lastActAt{-1.f}; // that pose's act's start (-1: in none)
    agpose::SwingPose last;            // (from its origin, the world's axes)
    float             lastYaw{0.f};    // (the humanoid's yaw at that pose)
    bool              hasStart{false};
    float             startActAt{0.f}, startYaw{0.f};
    agpose::SwingPose start;
};
struct AgSwingRun
{
    bool                   dry{false}; // a dry run: the send keeps the weapon here and writes nothing
    bool                   got{false};
    float                  dryAt{0.f}; // the dry run's time into the act
    agpose::SwingPose      shot;
    bool                   have{false}; // this pose: between two keys' poses
    int                    ent{0};
    agpose::SwingPose      a, b;         // the two keys' poses (the share is read between them)
    agpose::SwingPose      from;         // where the way starts (a, or the weapon as the act began)
    bool                   first{false}; // (the act's first stretch: from its start to its first key)
    za::Vector<za::U8>     keep[3];
    const qmodel_t*        world{nullptr};
    double                 lastTime{0.0};
    za::Vector<AgSwingMem> mem;
};
AgSwingRun agSwingRun; // seat-shared: the server's pose (its VM: the main thread)

bool agSwingIsDry()
{
    return agSwingRun.dry;
}

AgSwingMem& agSwingMemFor(int ent)
{
    AgSwingRun& r   = agSwingRun;
    const float now = agTime();
    if (r.world != sv.worldmodel || static_cast<double>(now) < r.lastTime - 0.5)
    {
        r.mem.clear();
        r.world = sv.worldmodel;
    }
    r.lastTime     = static_cast<double>(now);
    const auto idx = static_cast<za::SizeT>(ent > 0 ? ent : 0);
    if (r.mem.size() <= idx)
    {
        r.mem.resize(idx + 1, AgSwingMem{});
    }
    return r.mem[idx];
}

// A new act starts from the weapon as it was last sent (ROUND28 "swings3"): the act's own start (its stance as the
// act poses it) stands up to 100 degrees from the weapon a chained swing left, and was taken in one frame.
constexpr bool  agSwingFromLast = true;
constexpr float agSwingStartIn  = 0.03f; // s into its act: a pose this early with no ends made holds the last weapon
constexpr float agSwingReach    = 30.f; // a point this far along the weapon: its turn's weight beside its hand's travel

[[nodiscard]] agpose::SwingPose agSwingNow(edict_t* g, edict_t* p)
{
    agpose::SwingPose s;
    s.pos = agGlm(agOrigin(p) - agOrigin(g));
    s.fw  = agGlm(AGV(vr_agp_fw));
    s.up  = agGlm(AGV(vr_agp_up));
    return s;
}

[[nodiscard]] bool agSwingDryAt(edict_t* g, edict_t* p, float s, agpose::SwingPose& out, float end = 0.f, agpose::SwingPose* second = nullptr)
{
    AgSwingRun&  r       = agSwingRun;
    edict_t*     pL      = AFE(g, vr_ag_prop2);
    edict_t*     ents[3] = {g, p, agHas(pL) ? pL : nullptr};
    const size_t size    = static_cast<size_t>(qcvm->edict_size) - offsetof(edict_t, v);
    for (int i = 0; i < 3; i++)
    {
        if (ents[i])
        {
            r.keep[i].resize(size);
            memcpy(r.keep[i].data(), &ents[i]->v, size);
        }
    }
    // Both endpoints start from exactly the same live state. Take one snapshot
    // per pair, restoring it after each evaluation. Aim and pose keys can change
    // between ticks even when the interval does not.
    const auto evaluate = [&](float at, agpose::SwingPose& result)
    {
        AF(g, vr_ag_act_at)   = agTime() - at;
        AF(g, vr_ag_act_hit)  = 2.f; // (no blow, no cut)
        AF(g, vr_ag_act_hitl) = 1.f;
        AF(g, vr_agk_live)    = 0.f; // (the Rig Studio's live report: the real pose's alone)
        // A held blow (VR_DRP_Frame) is the real pose's alone too, as if this frame's were done: you are not put back
        // after, so it landed, or was parried, in each trial and then once more.
        for (int i = 1; i < 3; i++)
        {
            if (ents[i])
            {
                AF(ents[i], vr_drp_t0) = agTime();
            }
        }
        const AgGripFrame savedGrip = agGripFrame;
        r.dry                       = true;
        r.dryAt                     = at;
        r.got                       = false;
        if (!agPose(g, p))
        {
            agCallGE(agp.fn_VR_AGP_PoseQC, g, p);
        }
        r.dry       = false;
        agGripFrame = savedGrip;
        for (int i = 0; i < 3; i++)
        {
            if (ents[i])
            {
                memcpy(&ents[i]->v, r.keep[i].data(), size);
            }
        }
        result = r.shot;
        return r.got;
    };
    return evaluate(s, out) && (!second || evaluate(end, *second));
}

bool agSwingDryTime(float& s)
{
    if (!agSwingRun.dry)
    {
        return false;
    }
    s = agSwingRun.dryAt;
    return true;
}

// From weapon `from` to weapon `to`: the hand's move (units) and the turn (a rotation vector, degrees).
void agSwingDiff(const agpose::SwingPose& from, const agpose::SwingPose& to, float e[6])
{
    const auto frame = [](const agpose::SwingPose& s)
    {
        const float     fl = glm::length(s.fw);
        const glm::vec3 f  = fl > 1e-5f ? s.fw / fl : glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 up = s.up - f * glm::dot(s.up, f);
        const float     ul = glm::length(up);
        const glm::vec3 u = ul > 1e-5f ? up / ul
                                       : (za::fabs(f.z) < 0.9f ? glm::normalize(glm::cross(glm::vec3{0.f, 0.f, 1.f}, f))
                                                               : glm::normalize(glm::cross(glm::vec3{1.f, 0.f, 0.f}, f)));
        return glm::mat3{f, glm::cross(u, f), u};
    };
    glm::quat q = glm::quat_cast(frame(to) * glm::transpose(frame(from)));
    if (q.w < 0.f)
    {
        q = -q;
    }
    const glm::vec3 axis{q.x, q.y, q.z};
    const float     sn = glm::length(axis);
    const glm::vec3 r  = sn > 1e-6f ? axis * (glm::degrees(2.f * za::atan2(sn, q.w)) / sn) : glm::vec3{0.f};
    const glm::vec3 d  = to.pos - from.pos;
    for (int i = 0; i < 3; i++)
    {
        e[i]     = d[i];
        e[3 + i] = r[i];
    }
}

// Add Key at Playhead (agpose::swingFit; ROUND28 "swings2"): key `code`'s right place and turn fitted so the pose
// at `s` (the key's time: the studio holds it there) is weapon `want`. The key's parts reach the weapon through the
// whole pose (its fit, its reach, its torso's turn), so they are found by trying: the pose made with each of the six
// numbers moved a little (dry runs), the six solved for, a few times over. Only here, once a key added.
void agSwingFitKey(edict_t* g, edict_t* p, float s, const agpose::SwingPose& want, int code)
{
    constexpr float   steps[2] = {0.5f, 2.f}; // (a place's units, a turn's degrees)
    const auto        mag      = [](float v) { return v < 0.f ? -v : v; };
    agpose::SwingFit& fit      = agpose::swingFit();
    agpose::Key       k        = agpose::value(code);
    const agpose::Key k0       = k;
    const auto        number   = [](agpose::Key& key, int j) -> float&
    { return j < 3 ? key.v[agpose::RPos][j] : key.v[agpose::RTurn][j - 3]; };
    const auto put = [code](const agpose::Key& key)
    {
        agpose::set(code, key);
        if (agpose::previewing(code))
        {
            agpose::setPreview(code, key); // (the studio's held or dragged key is read from its preview)
        }
    };
    for (int it = 0; it < 6; it++)
    {
        agpose::SwingPose at;
        float             e[6];
        if (!agSwingDryAt(g, p, s, at))
        {
            break;
        }
        agSwingDiff(at, want, e);
        fit.lastOff  = za::sqrt(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
        fit.lastTurn = za::sqrt(e[3] * e[3] + e[4] * e[4] + e[5] * e[5]);
        Con_DPrintf("agswingfit: try %d at %.4f s: %.3f units, %.2f degrees from the weapon as it was (at %.1f %.1f %.1f)\n",
                    it,
                    s,
                    fit.lastOff,
                    fit.lastTurn,
                    want.pos.x,
                    want.pos.y,
                    want.pos.z);
        if (fit.lastOff < 0.02f && fit.lastTurn < 0.15f) // (as near as a key's written digits come)
        {
            break;
        }
        float m[6][7];
        bool  ok = true;
        for (int j = 0; j < 6 && ok; j++)
        {
            agpose::Key kj = k;
            number(kj, j) += steps[j / 3];
            put(kj);
            agpose::SwingPose pj;
            float             ej[6];
            ok = agSwingDryAt(g, p, s, pj);
            agSwingDiff(at, pj, ej);
            for (int i = 0; i < 6; i++)
            {
                m[i][j] = ej[i] / steps[j / 3];
            }
        }
        for (int i = 0; i < 6; i++)
        {
            m[i][6] = e[i];
            Con_DPrintf("agswingfit: number %d moves it %.3f %.3f %.3f, turns it %.3f %.3f %.3f\n",
                        i,
                        m[0][i],
                        m[1][i],
                        m[2][i],
                        m[3][i],
                        m[4][i],
                        m[5][i]);
        }
        // (six equations: elimination, the largest pivot first)
        for (int c = 0; c < 6 && ok; c++)
        {
            int best = c;
            for (int r = c + 1; r < 6; r++)
            {
                best = mag(m[r][c]) > mag(m[best][c]) ? r : best;
            }
            ok = mag(m[best][c]) > 1e-5f;
            for (int j = 0; j < 7 && ok; j++)
            {
                const float v = m[c][j];
                m[c][j]       = m[best][j];
                m[best][j]    = v;
            }
            for (int r = 0; r < 6 && ok; r++)
            {
                if (r != c)
                {
                    const float f = m[r][c] / m[c][c];
                    for (int j = c; j < 7; j++)
                    {
                        m[r][j] -= f * m[c][j];
                    }
                }
            }
        }
        if (!ok)
        {
            k = it == 0 ? k0 : k; // (a number that moves nothing: the key as far as it came)
            break;
        }
        for (int j = 0; j < 6; j++)
        {
            number(k, j) += m[j][6] / m[j][j];
        }
        put(k);
    }
    put(k);
    fit.fitted++;
}

// `s` turned about the up axis by `deg` (the humanoid's yaw since the pose was kept).
[[nodiscard]] agpose::SwingPose agSwingYawed(const agpose::SwingPose& s, float deg)
{
    const float rad = deg * (3.14159265f / 180.f), c = za::cos(rad), n = za::sin(rad);
    const auto  turn = [&](const glm::vec3& v) { return glm::vec3{v.x * c - v.y * n, v.x * n + v.y * c, v.z}; };
    return agpose::SwingPose{turn(s.pos), turn(s.fw), turn(s.up)};
}

// Whether humanoid `g`'s weapon `p` is in a swing that goes the straight way (not the chainsaw's, not while it is
// tugged, down, picking up, or the toolgun's ghost; not with the old blend asked).
[[nodiscard]] bool agSwingStraight(edict_t* g, edict_t* p)
{
    return !agpose::swingOld() && agHas(g) && agHas(p) && AF(g, vr_ag_act) == agSwing && g->v.health > 0 &&
           !(AF(g, vr_ag_took_at) > 0) && !agHas(AFE(g, vr_ag_tug_pl)) && AF(g, vr_knockdown) == 0.f &&
           agClass(p->v.weapon) == VR_AG_CLASS_MELEE && p->v.weapon != WID_CHAINSAW && AG(vr_agp_quiet) == 0.f;
}

// Before the pose: a swing between two keys: their two poses made (agSwingRun.have).
void agSwingPrepare(edict_t* g, edict_t* p)
{
    AgSwingRun& r = agSwingRun;
    r.have        = false;
    if (!agSwingStraight(g, p))
    {
        return;
    }
    const int   ent   = NUM_FOR_EDICT(g);
    AgSwingMem& m     = agSwingMemFor(ent);
    const float actAt = AF(g, vr_ag_act_at);
    const float now   = agTime();
    float       s     = now - actAt;
    bool        held  = false;
    {
        // (the Rig Studio's strike timeline holds it: its time. The pose sets the act's clock from it, so here that
        // clock is still the frame before's, a frame ahead: the stretch after a key was taken a frame early)
        const glm::vec3 hold = rigstudio::strikeQuery(ent);
        if (hold.z != 0.f)
        {
            s    = hold.y;
            held = true;
        }
    }
    agTimes(g);
    agpose::ActTimes at;
    at.swing        = true;
    at.t[0]         = AG(vr_agp_tw);
    at.t[1]         = AG(vr_agp_ts);
    at.t[2]         = AG(vr_agp_th);
    at.t[3]         = AG(vr_agp_tr);
    const float len = at.length();
    if (!(s >= 0.f) || !(s < len))
    {
        return;
    }
    if (agpose::SwingFit& fit = agpose::swingFit(); fit.code >= 0 && fit.ent == ent)
    {
        // (the Rig Studio's Add Key at Playhead: the new key fitted to the weapon as it was sent the frame before)
        const int code = fit.code;
        fit.code       = --fit.frames > 0 ? code : -1;
        if (m.ent == ent && now - m.lastAt >= 0.f && now - m.lastAt < 0.1f && agpose::hasKey(code))
        {
            fit.code = -1;
            agSwingFitKey(g, p, fit.at, m.last, code); // (at the key's own time: the hold may still be on another)
        }
    }
    const float kclass = agkClass(g, p);
    int         pose   = kclass == VR_AGK_POLE ? VR_AGK_THRUST
                                               : VR_AGK_OVERHEAD + static_cast<int>(agMin(3.f, AF(g, vr_ag_act_kind)));
    if (agHas(AFE(g, vr_ag_prop2)) && AF(g, vr_ag_act_hand) == 2.f)
    {
        pose = VR_AGK_DUAL;
    }
    agpose::ActKey keys[agpose::maxStrikeKeys];
    const int n = agpose::actKeys(static_cast<int>(agPoseKind(AF(g, vr_ag_kind))), static_cast<int>(kclass), pose, at, keys);
    float ta = 0.f, tb = len;
    for (int i = 0; i < n; i++)
    {
        const float t = agpose::placeTime(at, keys[i].place);
        if (s >= t)
        {
            ta = za::max(ta, t);
            continue;
        }
        tb = za::min(tb, t);
        break;
    }
    if (!(tb - ta > 1e-4f))
    {
        return;
    }
    if (!agSwingDryAt(g, p, ta, r.a, tb, &r.b))
    {
        return;
    }
    r.first = ta <= 0.f && !held;
    r.from  = r.a;
    r.have  = true;
    r.ent   = ent;
}

// Where the pose is sent. True: a dry run (kept, nothing to write).
bool agSwingSend(edict_t* g, edict_t* p)
{
    AgSwingRun& r = agSwingRun;
    if (!agpBound() || !agHas(g))
    {
        return r.dry;
    }
    if (r.dry)
    {
        r.got = agHas(p);
        if (r.got)
        {
            r.shot = agSwingNow(g, p);
        }
        return true;
    }
    if (!agHas(p))
    {
        r.have = false;
        return false;
    }
    const int         ent = NUM_FOR_EDICT(g);
    agpose::SwingPose now = agSwingNow(g, p);
    AgSwingMem&       m   = agSwingMemFor(ent);
    if (m.ent != ent)
    {
        m     = AgSwingMem{};
        m.ent = ent;
    }
    const float time = agTime(), yaw = g->v.angles[1];
    const float actAt = AF(g, vr_ag_act) != 0.f ? AF(g, vr_ag_act_at) : -1.f;
    // (a new act: it starts from the weapon as it was last sent. Seen here, not before the pose: an act can begin
    // inside the pose, after the ends would have been made, and that frame's pose was the act's own start: the
    // weapon flicked there for a frame. Not the Rig Studio's subject: its playhead shows the act as posed.)
    const bool swing = agSwingFromLast && agSwingStraight(g, p) && rigstudio::strikeQuery(ent).z == 0.f;
    if (swing && (actAt - m.lastActAt > 1e-4f || m.lastActAt - actAt > 1e-4f) && time - m.lastAt > 0.f &&
        time - m.lastAt < 0.1f && time - actAt < 0.1f)
    {
        m.hasStart   = true;
        m.startActAt = actAt;
        m.startYaw   = m.lastYaw;
        m.start      = m.last;
    }
    const bool fromLast = swing && m.hasStart && m.startActAt == actAt;
    const bool ends     = r.have && r.ent == ent;
    if (ends || (fromLast && time - actAt <= agSwingStartIn))
    {
        agBody(g);
        agpose::SwingPose to = now;
        if (ends)
        {
            // (the act's first stretch: from the weapon the act began with, turned with the humanoid since, to the
            // first key, as far as the act's own blend has come from its start to that key: the key is met on time)
            r.from        = r.first && fromLast ? agSwingYawed(m.start, yaw - m.startYaw) : r.a;
            const float u = agpose::swingShare(r.a, r.b, now, agSwingReach);
            to            = agpose::swingAt(r.from, r.b, u);
        }
        else
        {
            to = agSwingYawed(m.start, yaw - m.startYaw); // (the act began inside this pose: the weapon stays a frame)
        }
        AGSET(vr_agp_v, AGV(vr_agp_v) + agToLocal(agV(to.pos - now.pos)));
        AGSET(vr_agp_fw, agV(to.fw));
        AGSET(vr_agp_up, agV(to.up));
        const AgV a = agAxeStickAngles(AGV(vr_agp_fw), AGV(vr_agp_up));
        agStore(p->v.v_angle, a);
        agStore(p->v.angles, a);
        p->v.angles[0] = agNeg(a.x);
        agStore(AFP(p, vr_ag_pfw), AGV(vr_agp_fw));
        agStore(AFP(p, vr_ag_pup), AGV(vr_agp_up));
        agSetOrigin(p, agOrigin(g) + agV(to.pos));
        now = to;
    }
    r.have      = false;
    m.last      = now;
    m.lastAt    = time;
    m.lastYaw   = yaw;
    m.lastActAt = actAt;
    return false;
}

// vr_swingpath_cost's meter: one pose of the builtin, begun at `t0`, its two ends made by `t1`, done at `t2` (seconds).
// A server frame's poses are summed and closed by the next frame's first pose.
void agSwingCostNote(edict_t* g, edict_t* p, double t0, double t1, double t2)
{
    agpose::SwingCost& c = agpose::swingCost();
    if (const float now = agTime(); now != c.lastTime)
    {
        if (c.lastTime >= 0.f && c.frameN > 0)
        {
            c.frames++;
            c.n += c.frameN;
            c.swings += c.frameSwings;
            c.pose += c.framePose;
            c.ends += c.frameEnds;
            c.most = za::max(c.most, c.frameSwings);
            if (c.frameSwings == c.want)
            {
                c.fullFrames++;
                c.fullPose += c.framePose;
                c.fullEnds += c.frameEnds;
            }
            if (--c.left <= 0)
            {
                const double f = 1000. / za::max(1, c.frames), ff = 1000. / za::max(1, c.fullFrames);
                Con_Printf(
                    "swingcost: old %d: %d frames, %.1f poses a frame, %.2f inside a swing (most %d); the "
                    "pose builtin %.4f ms a frame, of it the two ends %.4f ms (%.2f us a swinging humanoid)\n",
                    agpose::swingOld() ? 1 : 0,
                    c.frames,
                    static_cast<double>(c.n) / za::max(1, c.frames),
                    static_cast<double>(c.swings) / za::max(1, c.frames),
                    c.most,
                    c.pose * f,
                    c.ends * f,
                    c.ends * 1e6 / za::max(1, c.swings));
                Con_Printf(
                    "swingcost: old %d: frames with %d inside a swing: %d: the pose builtin %.4f ms a frame, "
                    "of it the two ends %.4f ms\n",
                    agpose::swingOld() ? 1 : 0,
                    c.want,
                    c.fullFrames,
                    c.fullPose * ff,
                    c.fullEnds * ff);
                Con_Printf("swingcost: done\n");
                c.left = 0;
            }
        }
        c.lastTime = now;
        c.frameN = c.frameSwings = 0;
        c.framePose = c.frameEnds = 0.;
        if (c.left <= 0)
        {
            return;
        }
    }
    c.frameN++;
    c.framePose += t2 - t0;
    c.frameEnds += t1 - t0;
    if (agHas(g) && agHas(p) && AF(g, vr_ag_act) == agSwing && g->v.health > 0 &&
        agClass(p->v.weapon) == VR_AG_CLASS_MELEE && p->v.weapon != WID_CHAINSAW)
    {
        c.frameSwings++;
    }
}

// The answer recorded (agposecache: vr_agposerec.hpp; vr_agrunt_test 282), with where the pose came from.
void agposeRecord(edict_t* g, edict_t* p)
{
    namespace rec = agposerec;
    if (!agpBound())
    {
        rec::agpose(g, agHas(p) ? p : nullptr, -1, -1, G_FLOAT(OFS_RETURN));
        return;
    }
    const float act    = AF(g, vr_ag_act);
    const int   source = g->v.health <= 0              ? rec::Dead
                         : AF(g, vr_knockdown) != 0.f  ? rec::Knockdown
                         : AF(g, vr_ag_took_at) > 0    ? rec::Pickup
                         : agHas(AFE(g, vr_ag_tug_pl)) ? rec::Tugged
                         : act != 0.f                  ? rec::Act
                         : AF(g, vr_ag_aimw) > 0       ? rec::Aim
                         : AF(g, vr_agp_runw) > 0      ? rec::Run
                                                       : rec::Idle;
    const int   klass  = !agHas(p) ? 0 : agClass(p->v.weapon) == VR_AG_CLASS_MELEE ? 1 : 2;
    rec::agpose(g, agHas(p) ? p : nullptr, source, klass, G_FLOAT(OFS_RETURN));
}

// The game's pose code's (VR_AGP_PoseQC, VR_AGP_TorsoNow: its poses by QuakeC's lines) calls of the saw in one hand
// (VR_QC_AgOneSaw, VR_QC_AgOneSawTorso).
[[nodiscard]] bool agOneSawPose(edict_t* g, edict_t* p, edict_t* gun)
{
    if (!agpBound() || !agOneSaw(g, p))
    {
        return false;
    }
    agSawOne(g, gun);
    return true;
}
[[nodiscard]] bool agOneSawBody(edict_t* g)
{
    return agpBound() && agOneSawTorso(g);
}

// float(entity g, entity p) agpose: VR_AGP_Pose by the engine. FALSE: not done (VR_AGP_PoseQC's to do: the cases listed
// at the top of this file).
void PF_agpose()
{
    edict_t* g = G_EDICT(OFS_PARM0);
    edict_t* p = G_EDICT(OFS_PARM1);
    // (the dazzle shield's set for this pose, the engine's or QuakeC's: a melee weapon its kind's melee set,
    // dazzletweak; ROUND26.md "dazzle4"; PF_agposesend puts it back. Its right weapon a melee one: its pose class
    // Sword, Axe, Hammer, Melee2, Pole, Saw or Two Melee, agkClass, as the Dazzle Studio picks the set it edits)
    dazzledata::setMeleeHint(agHas(g) && agHas(p) && agClass(p->v.weapon) == VR_AG_CLASS_MELEE);
    // (and its gun hand's tweak its weapon class's: dazzle6)
    dazzledata::setGunClassHint(agHas(g) && agpBound() ? static_cast<int>(agkClass(g, p)) : -1);
#ifndef QVR_NO_TESTS
    const bool   timed = agpose::swingCost().left > 0 && agpBound() && !agSwingRun.dry; // (vr_swingpath_cost)
    const double t0    = timed ? Sys_DoubleTime() : 0.;
#else
    constexpr bool   timed = false;
    constexpr double t0    = 0.;
#endif
    if (agpBound() && !agSwingRun.dry)
    {
        agSwingPrepare(g, p); // (a swing between two keys: their poses, for the weapon's straight way: agSwingSend)
    }
    const double t1     = timed ? Sys_DoubleTime() : 0.;
    G_FLOAT(OFS_RETURN) = agpBound() && agPose(g, p) ? 1.f : 0.f;
    if (timed)
    {
        agSwingCostNote(g, p, t0, t1, Sys_DoubleTime());
    }
    if (agposerec::on())
    {
        agposeRecord(g, p);
    }
}

#undef AF
#undef AFP
#undef AFV
#undef AFE
#undef AG
#undef AGV
#undef AGSET
#undef ACV
