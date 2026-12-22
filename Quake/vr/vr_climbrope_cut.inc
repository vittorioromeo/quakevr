// vr_climbrope_cut.inc -- included by vr_climbrope.cpp, at the end of its first anonymous namespace.
// (ropecut, his VR notes 2026-12-03 01:07-01:09) A rope cut where a blade met it (touchRope's cutAsks; always on): the
// part above the cut stays the rope it was (its entity, shorter, hung from its top); the part past it becomes a rope of
// its own: hung from the old rope's far end if that was held (a strung rope: it swings down from there), else loose
// (falls, carried by a hand that grips it). Both are `cut`: climbable only where they hang (cutClimbable). A climber's
// holds past the cut go with that part (climb::ropeSplit): on a hung part he swings with it (cut a strung rope behind
// you: a Tarzan swing), from a loose one his hand carries it as it falls. A rip and a puff of fibres where it parts.
// A saved game keeps each part as it hangs (its entity's rope_length, its origin; a loose one's rope_pinned -1).

constexpr int cutParticleColor = 20; // Quake's palette: the brown ramp (the rope's fibres)
constexpr int cutParticleCount = 24;
int           cutsDone         = 0; // seat-shared: the server's cuts, ever (tests count the new ones: across loads too)
// (ropecut) vr_rope_wall_test vrropesdemo_cutahead off: a monkey rider kept on the cut rope's first part as before the
// fix (its "before" run: held taut to where the cut left its end)
bool cutKeepsMonkey = false; // seat-shared: the server's ropes'

// Rope entity `e`'s fields set as rope `r` lies now (a saved game makes it again from them: hung from the entity's
// origin as long as it is, or loose).
void cutFields(edict_t* e, const Rope& r)
{
    const progs::FieldOffsets& f   = progs::fields();
    const auto                 set = [e](int ofs, float v)
    {
        if (ofs >= 0)
        {
            progs::fieldFloat(e, ofs) = v;
        }
    };
    set(f.rope_length, r.params.length);
    set(f.rope_thickness, r.params.thickness);
    set(f.rope_segments, static_cast<float>(r.params.pieces));
    set(f.rope_mass, r.params.mass);
    set(f.rope_stiffness, r.params.stiffness);
    set(f.rope_damping, r.params.damping);
    set(f.rope_pinned, r.loose ? -1.f : 0.f);
    set(f.rope_slack, 0.f);
    if (f.rope_cut >= 0) // (ropefray: its cut ends' faces, as slanted from its ends)
    {
        float* v = progs::fieldPtr(e, f.rope_cut);
        v[0]     = faceCode(r.face[0], endOut(r.p, 0));
        v[1]     = faceCode(r.face[1], endOut(r.p, 1));
        v[2]     = r.cut ? 1.f : 0.f;
    }
    if (f.rope_end >= 0)
    {
        float* v = progs::fieldPtr(e, f.rope_end);
        v[0] = v[1] = v[2] = 0.f;
    }
    e->v.target = 0;
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k] = r.p.empty() ? e->v.origin[k] : r.p[0][k];
    }
    SV_LinkEdict(e, false);
}

// The point of `r` nearest `s` units along it from its first.
[[nodiscard]] int pointNearArc(const Rope& r, float s)
{
    float arc = 0.f;
    for (za::SizeT i = 0; i + 1 < r.p.size(); i++)
    {
        if (arc + r.rest[i] * 0.5f >= s)
        {
            return static_cast<int>(i);
        }
        arc += r.rest[i];
    }
    return static_cast<int>(r.p.size()) - 1;
}

// climb::ropeSplit's let-go of a hold on a loose part (`context`: its entity number): that hand carries it (VR only:
// flatscreen synthesizes the grip bits permanently and has no grip trigger to release a carried loose piece).
void cutReleased(int client, int hand, float s, void* context)
{
    Rope* r = ropeOf(*static_cast<const int*>(context));
    if (!r || !r->loose || r->carryClient >= 0 || client < 0 || client >= svs.maxclients || !svs.clients[client].active)
    {
        return;
    }
    edict_t*      pl   = svs.clients[client].edict;
    const VrMove* move = pl && pl->v.health > 0.f ? server::clientMove(pl) : nullptr;
    if (!move || hull::isFlat(pl) || !(move->vrBits0 & carryGrabBit[hand]) || !climb::handFree(pl, hand, false))
    {
        return;
    }
    r->carryClient = client;
    r->carryHand   = hand;
    r->carryPoint  = pointNearArc(*r, s);
}

// Whether piece `j` of cut rope `r` can be climbed (his 01:08: "to be climbable, it always needs to be attached to
// something at at least one of the ends ... depending on its angle"): held (not loose), and hanging: within
// vr_rope_cut_climb_angle of upright, under its top. A rope never cut: as ever.
[[nodiscard]] bool cutClimbable(const Rope& r, za::SizeT j)
{
    if (r.loose || r.carryClient >= 0)
    {
        return false;
    }
    if (!r.cut)
    {
        return true;
    }
    const glm::vec3 ab   = r.p[j + 1] - r.p[j];
    const float     len  = glm::length(ab);
    const float     most = za::clamp(vr_rope_cut_climb_angle.value, 0.f, 90.f);
    return len > 1e-3f && za::fabs(ab.z) >= za::cos(glm::radians(most)) * len - 1e-4f && r.p[j].z < r.top.z;
}

// (ropefray) The face a blade going `vel` along its line `edge` (unit, zero unknown) cuts across a rope going `along`
// (unit) there: the plane it swept, slanted at most cutSlantMost from straight across; its normal along `along`. A
// stab along the blade's own line, or no blade known: straight across.
constexpr float         cutSlantMost = 55.f;
[[nodiscard]] glm::vec3 cutFace(const glm::vec3& vel, const glm::vec3& edge, const glm::vec3& along)
{
    glm::vec3   n   = glm::cross(vel, edge);
    const float len = glm::length(n);
    if (len < 1e-3f || len < 0.2f * glm::length(vel))
    {
        return along;
    }
    n /= len;
    n             = glm::dot(n, along) < 0.f ? -n : n;
    const float c = glm::dot(n, along), most = glm::radians(cutSlantMost);
    if (c < za::cos(most))
    {
        const glm::vec3 side = n - along * c;
        const float     sl   = glm::length(side);
        n                    = sl > 1e-4f ? along * za::cos(most) + side / sl * za::sin(most) : along;
    }
    return n;
}

// Rope `r` (entity `num`) now hung from its top alone (its far end let go: a cut, a blasted anchor): its rider rides
// it as any hung rope, his holds where they were, his swing starting afresh from the bob's (at his hands) speed, so he
// and the rope fall and swing down from the top. `why`: the debug line's tag.
void rehangRider(Rope& r, int num, const char* why)
{
    if (r.rider.client < 0)
    {
        return;
    }
    const Rider     was = r.rider;
    const float     h   = r.lastStep > 0.f ? r.lastStep : longestStep;
    const glm::vec3 vel = was.started ? (was.bob - was.bobPrev) / h : glm::vec3{0.f};
    r.rider             = Rider{};
    r.rider.client      = was.client;
    r.rider.frame       = was.frame;
    r.rider.sHigh       = was.sHigh;
    r.rider.dHigh       = was.dHigh;
    r.rider.sLow        = was.sLow;
    r.rider.dLow        = was.dLow;
    r.rider.grabVel     = was.started ? vel : was.grabVel;
    r.rider.pump        = was.pump;
    if (vr_rope_debug.value > 0.f)
    {
        Con_Printf("%s: rope %d's %srider %d now hangs from its top (holds %.0f .. %.0f along it)\n",
                   why,
                   num,
                   was.monkey ? "monkey " : "",
                   was.client,
                   was.sHigh,
                   was.sLow);
    }
}

// Cut `c`: rope c.rope parted at its piece c.piece, c.t along it. False: not cut (too near an end, no entity left).
bool cutRope(const CutAsk& c)
{
    Rope* rp = ropeOf(c.rope);
    if (!rp || rp->p.size() < 2 || c.piece < 0 || static_cast<za::SizeT>(c.piece) + 1 >= rp->p.size())
    {
        return false;
    }
    const za::SizeT n = rp->p.size(), j = static_cast<za::SizeT>(c.piece);
    const float     t    = za::clamp(c.t, 0.05f, 0.95f);
    float           sCut = 0.f, total = 0.f;
    for (za::SizeT k = 0; k + 1 < n; k++)
    {
        sCut += k < j ? rp->rest[k] : 0.f;
        total += rp->rest[k];
    }
    sCut += rp->rest[j] * t;
    if (sCut < cutEndLeast || total - sCut < cutEndLeast)
    {
        return false;
    }
    const bool      anchored = !rp->loose && rp->params.pinned; // (its far end held: the part hangs from there)
    const glm::vec3 at = glm::mix(rp->p[j], rp->p[j + 1], t), atPrev = glm::mix(rp->prev[j], rp->prev[j + 1], t);
    // (ropefray) The cut face, its normal out of the part above (along the rope there); the part's the other way. The
    // rope's ends cut before stay with the parts that keep them.
    const glm::vec3 piece   = rp->p[j + 1] - rp->p[j];
    const glm::vec3 along   = glm::length(piece) > 1e-4f ? glm::normalize(piece) : glm::vec3{0.f, 0.f, -1.f};
    const glm::vec3 faceUp  = cutFace(c.vel, c.edge, along);
    const glm::vec3 lastWas = rp->face[1];

    // The part past the cut: from the cut to the far end (turned round when it hangs from that end).
    Rope part;
    part.params        = rp->params;
    part.params.pinned = false;
    part.params.length = total - sCut;
    part.params.pieces = static_cast<int>(n - 1 - j);
    part.params.mass   = rp->params.mass * (total - sCut) / total;
    part.cut           = true;
    part.loose         = !anchored;
    part.p.pushBack(at);
    part.prev.pushBack(atPrev);
    part.rest.pushBack(rp->rest[j] * (1.f - t));
    for (za::SizeT k = j + 1; k < n; k++)
    {
        part.p.pushBack(rp->p[k]);
        part.prev.pushBack(rp->prev[k]);
        if (k + 1 < n)
        {
            part.rest.pushBack(rp->rest[k]);
        }
    }
    const za::SizeT m = part.p.size();
    if (anchored)
    {
        for (za::SizeT k = 0; k < m / 2; k++)
        {
            za::genericSwap(part.p[k], part.p[m - 1 - k]);
            za::genericSwap(part.prev[k], part.prev[m - 1 - k]);
        }
        for (za::SizeT k = 0; k < (m - 1) / 2; k++)
        {
            za::genericSwap(part.rest[k], part.rest[m - 2 - k]);
        }
    }
    part.pinned.resize(m);
    part.kick.resize(m);
    for (za::SizeT k = 0; k < m; k++)
    {
        part.pinned[k] = anchored && k == 0 ? 1 : 0;
        part.kick[k]   = glm::vec3{0.f};
    }
    part.from    = part.p;
    part.top     = part.p[0];
    part.bottom  = part.p[m - 1];
    part.face[0] = anchored ? lastWas : -faceUp; // (turned round: its first point the old far end)
    part.face[1] = anchored ? -faceUp : lastWas;
    for (int e = 0; e < 2; e++)
    {
        part.faceDir[e] = endOut(part.p, e);
    }
    part.sentAt = -1e9;
    part.restSent.clear(); // (chainbunch3: its rest lengths sent with its first points)
    edict_t* e = box3d::spawnClass("vr_rope", part.top, glm::vec3{0.f});
    if (!e)
    {
        return false;
    }
    const int num = NUM_FOR_EDICT(e);
    part.self     = num;
    rp            = ropeOf(c.rope); // (spawning may have made ropes: found again)
    if (!rp)
    {
        ED_Free(e); // (rvrope L1: no part made, no edict left behind)
        return false;
    }
    // (rvrope L1: the carried loose rope moves to the part only once the cut is sure: a failed spawn keeps it held)
    if (rp->carryClient >= 0 && static_cast<za::SizeT>(rp->carryPoint) > j)
    {
        const int k      = rp->carryPoint - static_cast<int>(j); // (its index in the part, from the cut)
        part.carryClient = rp->carryClient;
        part.carryHand   = rp->carryHand;
        part.carryPoint  = anchored ? static_cast<int>(m) - 1 - k : k;
        rp->carryClient  = -1;
    }

    // The rope cut: the part above the cut, from its top as before.
    Rope& r = *rp;
    r.p.resize(j + 2);
    r.prev.resize(j + 2);
    r.p[j + 1]    = at;
    r.prev[j + 1] = atPrev;
    r.rest.resize(j + 1);
    r.rest[j] *= t;
    r.pinned.resize(j + 2);
    r.kick.resize(j + 2);
    for (za::SizeT k = 0; k < j + 2; k++)
    {
        r.pinned[k] = k == 0 && !r.loose ? 1 : 0;
    }
    r.from = r.p;
    r.sent.clear();
    // (geomodropes) Each half keeps its own anchor: the far one's top is the rope's old bottom, turned round above.
    part.anchorSurveyed = r.anchorSurveyed;
    part.anchorHeld     = anchored && (r.anchorHeld & 2) ? 1 : 0;
    r.anchorHeld        = static_cast<za::U8>(r.anchorHeld & 1);
    r.params.pinned     = false;
    r.params.length     = sCut;
    r.params.pieces     = static_cast<int>(j + 1);
    r.params.mass       = r.params.mass * sCut / total;
    r.cut               = true;
    r.monkey            = false;
    r.bottom            = at;
    r.face[1]           = faceUp;
    r.faceDir[0]        = endOut(r.p, 0);
    r.faceDir[1]        = endOut(r.p, 1);
    r.asleep            = false;
    r.stillFor          = 0.f;
    if (r.rider.client >= 0 && r.rider.sLow > sCut)
    {
        r.rider = Rider{}; // (his holds past the cut go with the part: his swing starts afresh there)
    }
    else if (r.rider.client >= 0 && r.rider.monkey && !cutKeepsMonkey)
    {
        // (ropecut, his VR note 2026-12-05: hanging under the strung rope, its far side cut, "the side that I'm holding
        // will not fall down, it will still stay straight") A monkey rider's rope was held taut from its top through
        // his bob to its bottom (monkeyHold, layMonkey), and its bottom stayed where the cut left it: a second anchor
        // in the air. Now a rope hung from its top alone: he rides it as any hung rope.
        rehangRider(r, c.rope, "ropecut");
    }
    if (r.carryClient >= 0 && r.carryPoint > static_cast<int>(j + 1))
    {
        r.carryClient = -1;
    }
    cutFields(EDICT_NUM(c.rope), r);
    ropes[num] = static_cast<Rope&&>(part);
    Rope& made = ropes[num];
    cutFields(e, made);

    int partNum = num;
    climb::ropeSplit(c.rope, sCut, num, made.params.length, anchored, !anchored, cutReleased, &partNum);
    physsound::ropeCut(c.rope, at);
    float           org[3] = {at.x, at.y, at.z};
    const glm::vec3 way    = glm::length(c.vel) > 1.f ? glm::normalize(c.vel) * 4.f : glm::vec3{0.f};
    float           dir[3] = {way.x, way.y, way.z};
    SV_StartParticle(org, dir, cutParticleColor, cutParticleCount);
    cutsDone++;
    if (vr_rope_debug.value > 0.f)
    {
        Con_Printf(
            "ropecut: rope %d cut %.0f along (of %.0f), its face slanted %.0f deg, by %d's %s hand: part %d, %.0f "
            "long, %s\n",
            c.rope,
            sCut,
            total,
            faceSlant(faceUp, along),
            c.player,
            c.hand ? "main" : "off",
            num,
            made.params.length,
            anchored ? "hung from the far end" : "loose");
    }
    return true;
}

// (ropefray) Before a save (VR_ClimbRopeBeforeSave): each loose cut rope's points into its entity's rope_shape ("x y z"
// each, tenths of a unit), so that a load makes it again as it lay (make: shapeOf), its cut ends where they were;
// other ropes' cleared (made again as before). A new string each save (the map's strings: freed with it).
void saveShapes()
{
    const int ofs = progs::fields().rope_shape;
    if (ofs < 0)
    {
        return;
    }
    for (const auto& kv : ropes)
    {
        edict_t*    e = EDICT_NUM(kv.first);
        const Rope& r = kv.second;
        if (!r.loose || r.p.size() < 2)
        {
            progs::fieldInt(e, ofs) = 0;
            continue;
        }
        char      text[maxPieces * 40 + 64];
        za::SizeT used = 0;
        text[0]        = '\0';
        for (za::SizeT i = 0; i < r.p.size() && used + 48 < sizeof(text); i++)
        {
            const int n = q_snprintf(text + used,
                                     sizeof(text) - used,
                                     "%s%.1f %.1f %.1f",
                                     i ? " " : "",
                                     r.p[i].x,
                                     r.p[i].y,
                                     r.p[i].z);
            used += n > 0 ? static_cast<za::SizeT>(n) : 0;
        }
        char*     copy = nullptr;
        const int str  = PR_AllocString(static_cast<int>(used) + 1, &copy);
        q_strlcpy(copy, text, used + 1);
        progs::fieldInt(e, ofs) = str;
    }
}

// The frame's cuts (touchRope's asks), after every rope was stepped.
void cutRopes()
{
    for (za::SizeT i = 0; i < touchScratch.cuts.size(); i++)
    {
        (void)cutRope(touchScratch.cuts[i]);
    }
    touchScratch.cuts.clear();
}

// A grip pressed this frame by a free VR hand within reach of a loose rope's point: that hand carries it.
// Flatscreen synthesizes the grip bits permanently and never carries loose rope pieces.
void takeLoose()
{
    for (int c = 0; c < svs.maxclients && c < MAX_SCOREBOARD; c++)
    {
        edict_t*      pl   = svs.clients[c].active ? svs.clients[c].edict : nullptr;
        const VrMove* move = pl && pl->v.health > 0.f && !hull::isFlat(pl) ? server::clientMove(pl) : nullptr;
        for (int h = 0; h < 2; h++)
        {
            const bool pressed = move && (move->vrBits0 & carryGrabBit[h]);
            const bool was     = carryGripWas[c][h];
            carryGripWas[c][h] = pressed;
            const int ofs      = progs::handFields(h).pos;
            glm::vec3 gripAt{0.f};
            if (!pressed || was || ofs < 0 || !climb::handFree(pl, h) || climb::gripHold(pl, h, gripAt))
            {
                continue;
            }
            bool alreadyCarrying = false;
            for (const auto& kv : ropes)
            {
                if (kv.second.carryClient == c && kv.second.carryHand == h)
                {
                    alreadyCarrying = true;
                    break;
                }
            }
            if (alreadyCarrying)
            {
                continue;
            }
            const glm::vec3 hand      = carrySeatAt(pl, h); // (ropephys: the fist's middle takes it)
            Rope*           best      = nullptr;
            int             bestPoint = 0;
            float           bestDist  = 1e9f;
            for (auto& kv : ropes)
            {
                Rope& r = kv.second;
                if (!r.loose || r.carryClient >= 0)
                {
                    continue;
                }
                for (za::SizeT k = 0; k < r.p.size(); k++)
                {
                    const float d = glm::distance(hand, r.p[k]) - r.params.thickness * 0.5f;
                    if (d < bestDist && d <= carryReach)
                    {
                        best      = &r;
                        bestPoint = static_cast<int>(k);
                        bestDist  = d;
                    }
                }
            }
            if (best)
            {
                best->carryClient = c;
                best->carryHand   = h;
                best->carryPoint  = bestPoint;
                best->asleep      = false;
                best->stillFor    = 0.f;
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
#ifndef QVR_DEDICATED
// vr_rope_cut_test (ropepush, ropecut; vrropes, VR or flat): made-up blades swept through made ropes (testTouchers, as
// Box3D's held weapons are given), counted frames each: a thin blade at 600 units/s pushes a hanging rope ahead of it
// (faster than the rope is thick: caught by the sweep) and doesn't cut it (no player's); a gun swept as fast pushes it
// and doesn't cut it (blunt); the axe at 100 units/s pushes it and doesn't cut it (too slow); at 600 it cuts it where
// its head meets it: the part below falls loose (not climbable), the rope above hangs on (climbable). A rope strung
// level, cut near its start: the part past the cut hangs from the far end and swings down (climbable once it hangs);
// one strung just over the floor, cut: the part lying on the floor is not climbable. (ropefray) The axe's blade slanted
// 30 degrees: both parts' cut ends slanted so (Rope::face), kept in their entities (rope_cut) and after a save and
// load. "vr_rope_cut_test shots": close-ups of the axe's two cut ends (screenshots) before the save.
struct CutTest
{
    int                   stage{0}; // 0 off
    int                   frames{0};
    testkit::Tally        tally;
    int                   rope{0};
    int                   cutsAt{0};
    glm::vec3             spot{0.f};
    float                 z0{0.f}, lowest{0.f};
    za::Vector<glm::vec3> was;
    // (ropefray) The axe's cut rope's two parts (the one above, the loose one), the cut ends of all ropes and the
    // world count (hopTest.worlds) when it was saved, the shots asked for (vr_rope_cut_test shots) and their place.
    int       upper{0}, lower{0}, cutEnds{0}, worlds{0};
    bool      shots{false};
    glm::vec3 shotAt{0.f};
};
CutTest               cutTest; // seat-shared: a test's state
constexpr const char* cutTestName   = "vr_rope_cut_test";
constexpr glm::vec3   cutTestSpot   = {-620.f, 180.f, 0.f}; // (vrropes: the west wall's open floor, north of the ledge)
constexpr glm::vec3   cutStrungA    = {-700.f, 260.f, 300.f}; // a level rope strung over it
constexpr glm::vec3   cutStrungB    = {-470.f, 260.f, 300.f};
constexpr glm::vec3   cutLowA       = {-700.f, 330.f, 30.f}; // and one just over the floor
constexpr glm::vec3   cutLowB       = {-470.f, 330.f, 30.f};
constexpr int         cutSettle     = 72;  // frames a made rope settles
constexpr int         cutSweep      = 12;  // frames a sweep lasts (600 units/s: 100 units, past the rope)
constexpr int         cutSlowSweep  = 60;  // ... at 100 units/s
constexpr int         cutSwingWatch = 144; // frames the cut strung rope's swing is watched
constexpr int         cutHangWait   = 432; // frames it then hangs still (its damping) before it is climbed

void cutTestEnd(CutTest& t)
{
    testTouchers.list.clear();
    testTouchers.points.clear();
    t.tally.verdict(cutTestName);
    t.stage = 0;
}

// This frame's blade, swept `speed` units/s along +x across the rope at `spot` (height `z`), `f` frames into the sweep,
// `from` units before it at the start: its line across the rope (along y, the rope 75% of the way from its grip), as
// the player's main hand's (handpos, muzzlepos) holding `model` (null: no player's).
// (ropefray) `rise`: its tip that much higher than its grip (a slanted blade: a slanted cut).
void cutTestBlade(const glm::vec3& spot, float z, float speed, int f, float from, const char* model, float rise = 0.f)
{
    testTouchers.list.clear();
    testTouchers.points.clear();
    const float     x    = spot.x - from + speed * static_cast<float>(f) / 72.f;
    const glm::vec3 grip = {x, spot.y - 30.f, z}, tip = {x, spot.y + 10.f, z + rise};
    testTouchers.points.pushBack(grip);
    testTouchers.points.pushBack(tip);
    box3d::RopeToucher b;
    b.first     = 0;
    b.count     = 2;
    b.radius    = 1.f;
    b.linear    = glm::vec3{speed, 0.f, 0.f};
    b.origin    = grip;
    edict_t* pl = firstPlayer();
    if (model && pl)
    {
        b.player                    = NUM_FOR_EDICT(pl);
        b.hand                      = 1;
        b.weapon                    = true;
        b.model                     = Mod_ForName(model, false);
        const progs::HandFields& hf = progs::handFields(1);
        if (hf.pos >= 0 && hf.muzzle >= 0)
        {
            float* p = progs::fieldPtr(pl, hf.pos);
            float* m = progs::fieldPtr(pl, hf.muzzle);
            for (int k = 0; k < 3; k++)
            {
                p[k] = grip[k];
                m[k] = tip[k];
            }
        }
    }
    testTouchers.list.pushBack(b);
}

// (ropefray) The axe's slanted blade (cutTestBlade's rise: 40 x tan 30 degrees) and the cut face it makes.
constexpr float cutTestRise       = 23.094f;
constexpr float cutTestSlant      = 30.f; // degrees from straight across the rope
constexpr float cutTestSlantSlack = 6.f;  // (the rope pushed a little off straight down before it parts)

// (ropefray) The slant of end `e`'s cut face of `r` from its end's direction (degrees); -1: not cut (or no rope).
[[nodiscard]] float cutTestSlantOf(const Rope* r, int e)
{
    return r && r->face[e] != glm::vec3{0.f} ? faceSlant(r->face[e], endOut(r->p, e)) : -1.f;
}

// (ropefray) ... as rope entity `num`'s rope_cut keeps it for a save (whole degrees); -1: not cut.
[[nodiscard]] float cutTestSavedSlant(int num, int e)
{
    const int ofs = progs::fields().rope_cut;
    if (ofs < 0 || num <= 0)
    {
        return -1.f;
    }
    const float code = progs::fieldPtr(EDICT_NUM(num), ofs)[e];
    return code < 0.5f ? -1.f : static_cast<float>((static_cast<int>(za::lround(code)) - 1) % 90);
}

// (ropefray) The cut ends of all the ropes.
[[nodiscard]] int cutTestEnds()
{
    int n = 0;
    for (const auto& kv : ropes)
    {
        n += (kv.second.face[0] != glm::vec3{0.f} ? 1 : 0) + (kv.second.face[1] != glm::vec3{0.f} ? 1 : 0);
    }
    return n;
}

// (ropefray) Just after the slanted axe's cut: the rope above's bottom and the loose part's top are cut, slanted as the
// blade was, the same cut's faces facing apart, their other ends not; their entities keep them for a save.
void cutTestFaces(CutTest& t, const Rope* loose)
{
    const Rope* r  = ropeOf(t.rope);
    t.upper        = t.rope;
    t.lower        = loose ? loose->self : 0;
    const float up = cutTestSlantOf(r, 1), down = cutTestSlantOf(loose, 0);
    t.tally.check(cutTestSlantOf(r, 0) < 0.f && up >= 0.f && za::fabs(up - cutTestSlant) <= cutTestSlantSlack,
                  cutTestName,
                  va("the rope above: its bottom end cut, the face slanted %.1f (%.0f +-%.0f, the blade's), its top not",
                     up,
                     cutTestSlant,
                     cutTestSlantSlack));
    t.tally.check(cutTestSlantOf(loose, 1) < 0.f && down >= 0.f && za::fabs(down - cutTestSlant) <= cutTestSlantSlack,
                  cutTestName,
                  va("the loose part: its top cut, the face slanted %.1f, its bottom not", down));
    t.tally.check(r && loose && glm::dot(r->face[1], loose->face[0]) < -0.95f,
                  cutTestName,
                  "the two faces are the same cut's, facing apart");
    const float su = cutTestSavedSlant(t.upper, 1), sl = cutTestSavedSlant(t.lower, 0);
    t.tally.check(za::fabs(su - up) <= 1.5f && za::fabs(sl - down) <= 1.5f && cutTestSavedSlant(t.upper, 0) < 0.f &&
                      cutTestSavedSlant(t.lower, 1) < 0.f,
                  cutTestName,
                  va("their entities keep them for a save (rope_cut: %.0f, %.0f)", su, sl));
}

[[nodiscard]] float cutTestPushed(const CutTest& t)
{
    const Rope* r    = ropeOf(t.rope);
    float       most = 0.f;
    for (za::SizeT i = 0; r && i < r->p.size() && i < t.was.size(); i++)
    {
        most = za::max(most, r->p[i].x - t.was[i].x);
    }
    return most;
}

void cutTestFrame()
{
    CutTest& t = cutTest;
    t.frames++;
    edict_t* player = firstPlayer();
    if (!player)
    {
        return;
    }
    const auto next = [&](int stage)
    {
        t.stage  = stage;
        t.frames = 0;
    };
    const auto hang = [&]()
    {
        edict_t* e = box3d::spawnClass("vr_rope", t.spot, glm::vec3{0.f});
        if (e)
        {
            placeWith(e, t.spot, 320.f, 1.5f, 0, 0.f, 1.f, 0.5f, false);
        }
        t.rope = e ? NUM_FOR_EDICT(e) : 0;
    };
    const auto keep = [&]()
    {
        // (ropephys2) Each sweep meets the rope hanging still: the slanted axe's cut face was measured off a rope still
        // swinging from the sweeps before (36.7 degrees, not 30, once a prop's touch had its skin)
        hangStill(t.rope);
        const Rope* r = ropeOf(t.rope);
        t.was         = r ? r->p : za::Vector<glm::vec3>{};
        t.cutsAt      = cutsDone;
        t.lowest      = r && !r->p.empty() ? r->p[r->p.size() / 2].z : 0.f; // (the sweeps' height: its middle)
    };
    const float midZ = t.lowest;
    switch (t.stage)
    {
        case 1: // a hanging rope made
            t.spot = cutTestSpot;
            hang();
            next(t.rope ? 2 : 99);
            break;
        case 2: // settled: a thin blade (no player's) swept through it at 600
            if (t.frames == cutSettle)
            {
                keep();
            }
            if (t.frames > cutSettle)
            {
                cutTestBlade(t.spot, midZ, 600.f, t.frames - cutSettle, 40.f, nullptr);
            }
            if (t.frames == cutSettle + cutSweep)
            {
                testTouchers.list.clear();
                t.tally.check(cutTestPushed(t) > 8.f,
                              cutTestName,
                              va("a fast thin blade pushed the rope %.1f ahead (more than 8)", cutTestPushed(t)));
                t.tally.check(cutsDone == t.cutsAt, cutTestName, "no player's blade cut it");
                next(3);
            }
            break;
        case 3: // a gun swept as fast: pushed, not cut
            if (t.frames == cutSettle)
            {
                keep();
            }
            if (t.frames > cutSettle)
            {
                cutTestBlade(t.spot, midZ, 600.f, t.frames - cutSettle, 40.f, "progs/v_shot.mdl");
            }
            if (t.frames == cutSettle + cutSweep)
            {
                testTouchers.list.clear();
                t.tally.check(cutTestPushed(t) > 8.f,
                              cutTestName,
                              va("the gun pushed the rope %.1f ahead", cutTestPushed(t)));
                t.tally.check(cutsDone == t.cutsAt, cutTestName, "a gun (blunt) didn't cut it");
                next(4);
            }
            break;
        case 4: // the axe at 100: pushed, not cut
            if (t.frames == cutSettle)
            {
                keep();
            }
            if (t.frames > cutSettle)
            {
                cutTestBlade(t.spot, midZ, 100.f, t.frames - cutSettle, 20.f, "progs/v_axe.mdl");
            }
            if (t.frames == cutSettle + cutSlowSweep)
            {
                testTouchers.list.clear();
                t.tally.check(cutTestPushed(t) > 4.f,
                              cutTestName,
                              va("a slow axe pushed the rope %.1f ahead", cutTestPushed(t)));
                t.tally.check(cutsDone == t.cutsAt, cutTestName, "a slow axe didn't cut it");
                next(5);
            }
            break;
        case 5: // the axe at 600: cut
            if (t.frames == cutSettle)
            {
                keep();
            }
            if (t.frames > cutSettle && cutsDone == t.cutsAt)
            {
                // (ropefray) Its blade slanted 30 degrees (its tip up): the cut face slanted so from straight across.
                cutTestBlade(t.spot, midZ, 600.f, t.frames - cutSettle, 40.f, "progs/v_axe.mdl", cutTestRise);
            }
            else if (t.frames > cutSettle && t.upper == 0) // (ropefray: the frame after the cut)
            {
                const Rope* loose = nullptr;
                for (const auto& kv : ropes)
                {
                    loose = kv.second.loose && kv.first != t.rope ? &kv.second : loose;
                }
                cutTestFaces(t, loose);
            }
            if (t.frames == cutSettle + cutSweep)
            {
                testTouchers.list.clear();
                const Rope* r = ropeOf(t.rope);
                t.tally.check(cutsDone == t.cutsAt + 1, cutTestName, "a fast axe cut the rope");
                t.tally.check(r && r->params.length > 120.f && r->params.length < 200.f,
                              cutTestName,
                              va("the rope cut where the axe met it (%.0f of 320 left)", r ? r->params.length : 0.f));
                next(6);
            }
            break;
        case 6: // the loose part fell; it isn't climbed, the rope above is
        {
            Rope* loose = nullptr;
            for (auto& kv : ropes)
            {
                loose = kv.second.loose && kv.first != t.rope ? &kv.second : loose; // (its number maybe a freed lower one)
            }
            if (t.frames == 1)
            {
                t.z0 = loose ? loose->p[0].z : 0.f;
            }
            if (t.frames == cutSettle)
            {
                t.tally.check(loose && t.z0 - loose->p[0].z > 60.f,
                              cutTestName,
                              va("the cut part fell loose (%.0f down)", loose ? t.z0 - loose->p[0].z : 0.f));
                climbrope::Grab g;
                t.tally.check(!loose || !climbrope::findGrab(loose->p[loose->p.size() / 2], 6.f, g, loose->self),
                              cutTestName,
                              "the loose part can't be climbed");
                const Rope* r = ropeOf(t.rope);
                t.tally.check(r && climbrope::findGrab(r->p[r->p.size() / 2], 6.f, g, t.rope),
                              cutTestName,
                              "the rope still hung can be climbed");
                // A rope strung level, cut near its start.
                edict_t* e = box3d::spawnClass("vr_rope", cutStrungA, glm::vec3{0.f});
                if (e)
                {
                    stringBetween(e, cutStrungA, cutStrungB, 0.02f);
                }
                t.rope = e ? NUM_FOR_EDICT(e) : 0;
                next(t.rope ? 7 : 99);
            }
            break;
        }
        case 7: // the strung rope settled, cut 20% along: the part past it hangs from the far end and swings down
            if (t.frames == cutSettle)
            {
                const Rope* r = ropeOf(t.rope);
                t.cutsAt      = cutsDone;
                const bool ok = r && r->p.size() > 4 &&
                                cutRope(
                                    CutAsk{t.rope, static_cast<int>(r->p.size() / 5), 0.5f, glm::vec3{0.f}, glm::vec3{0.f}, 0, 1});
                t.tally.check(ok, cutTestName, "the strung rope cut");
                const int strung = t.rope;
                t.rope           = 0;
                for (auto& kv : ropes)
                {
                    t.rope = kv.second.cut && !kv.second.loose && glm::distance(kv.second.top, cutStrungB) < 4.f
                                 ? kv.first
                                 : t.rope;
                }
                t.tally.check(t.rope != 0, cutTestName, "its part past the cut hangs from the far end (not loose)");
                const Rope* part = ropeOf(t.rope);
                // (ropefray) Cut with no blade known: straight across. The part turned round (hung from the old far
                // end): its cut end is its last; the rope's is its last too.
                const Rope* left = ropeOf(strung);
                const float ps = cutTestSlantOf(part, 1), ls = cutTestSlantOf(left, 1);
                t.tally.check(ps >= 0.f && ps < 1.f && cutTestSlantOf(part, 0) < 0.f && ls >= 0.f && ls < 1.f &&
                                  cutTestSlantOf(left, 0) < 0.f,
                              cutTestName,
                              va("the strung rope's cut ends: the hung part's bottom (slanted %.1f), the rope's end "
                                 "(%.1f), straight across (no blade); their other ends not",
                                 ps,
                                 ls));
                t.z0     = part ? part->p.back().z : 0.f;
                t.lowest = t.z0;
                next(t.rope ? 8 : 99);
            }
            break;
        case 8:
        {
            const Rope* part = ropeOf(t.rope);
            t.lowest         = part ? za::min(t.lowest, part->p.back().z) : t.lowest;
            if (t.frames == cutSwingWatch)
            {
                t.tally.check(t.z0 - t.lowest > 100.f,
                              cutTestName,
                              va("the part swung down from the far end (%.0f down)", t.z0 - t.lowest));
            }
            if (t.frames == cutSwingWatch + cutHangWait)
            {
                climbrope::Grab g;
                t.tally.check(part && climbrope::findGrab(part->p[part->p.size() * 2 / 3], 6.f, g, t.rope),
                              cutTestName,
                              "the swung part, hanging, can be climbed");
                edict_t* e = box3d::spawnClass("vr_rope", cutLowA, glm::vec3{0.f});
                if (e)
                {
                    stringBetween(e, cutLowA, cutLowB, 0.02f);
                }
                t.rope = e ? NUM_FOR_EDICT(e) : 0;
                next(t.rope ? 9 : 99);
            }
            break;
        }
        case 9: // strung just over the floor, cut near its far end: the part left from its start lies on the floor
            if (t.frames == cutSettle)
            {
                const Rope* r = ropeOf(t.rope);
                const bool
                    ok = r && r->p.size() > 4 &&
                         cutRope(
                             CutAsk{t.rope, static_cast<int>(r->p.size() * 4 / 5), 0.5f, glm::vec3{0.f}, glm::vec3{0.f}, 0, 1});
                t.tally.check(ok, cutTestName, "the low rope cut");
            }
            if (t.frames == cutSettle * 3)
            {
                const Rope*     r = ropeOf(t.rope);
                climbrope::Grab g;
                t.tally.check(r && r->p.size() > 3 &&
                                  !climbrope::findGrab(r->p[r->p.size() - 2] + glm::vec3{0.f, 0.f, 2.f}, 4.f, g, t.rope),
                              cutTestName,
                              "the low rope's part lying on the floor can't be climbed");
                next(t.shots ? 12 : 10);
            }
            break;
        case 10: // (ropefray) the game saved and loaded again
            t.cutEnds = cutTestEnds();
            t.worlds  = hopTest.worlds;
            t.was     = ropeOf(t.lower) ? ropeOf(t.lower)->p : za::Vector<glm::vec3>{}; // (the loose part as it lies)
            Cbuf_AddText("save vr_rope_cut_test\nload vr_rope_cut_test\n");
            next(11);
            break;
        case 11: // ... once the loaded world's ropes are made: their cut ends as they were
            if (hopTest.worlds != t.worlds && ropeOf(t.upper) && ropeOf(t.lower))
            {
                const float up = cutTestSlantOf(ropeOf(t.upper), 1), down = cutTestSlantOf(ropeOf(t.lower), 0);
                t.tally.check(cutTestEnds() == t.cutEnds,
                              cutTestName,
                              va("loaded: the ropes' %d cut ends again (%d before the save)", cutTestEnds(), t.cutEnds));
                t.tally.check(za::fabs(up - cutTestSlant) <= cutTestSlantSlack + 1.f &&
                                  za::fabs(down - cutTestSlant) <= cutTestSlantSlack + 1.f &&
                                  cutTestSlantOf(ropeOf(t.upper), 0) < 0.f && cutTestSlantOf(ropeOf(t.lower), 1) < 0.f,
                              cutTestName,
                              va("loaded: the axe's cut faces slanted %.1f and %.1f again, at the same ends", up, down));
                t.tally.check(ropeOf(t.upper)->cut && ropeOf(t.lower)->loose,
                              cutTestName,
                              "loaded: the rope above still cut, the part below still loose");
                // The loose part as it lay (rope_shape), not hung from its first point (squashed onto the floor).
                const Rope* lower = ropeOf(t.lower);
                float       off   = lower->p.size() == t.was.size() && !t.was.empty() ? 0.f : 1e9f;
                for (za::SizeT i = 0; i < t.was.size() && off < 1e9f; i++)
                {
                    off = za::max(off, glm::distance(lower->p[i], t.was[i]));
                }
                const float spread = glm::distance(lower->p.front(), lower->p.back());
                t.tally.check(off <= 1.f && spread > 0.5f * lower->params.length,
                              cutTestName,
                              va("loaded: the loose part lies as it lay (its %d points within %.2f of where they were, its "
                                 "ends %.0f apart, %.0f long)",
                                 static_cast<int>(lower->p.size()),
                                 off,
                                 spread,
                                 lower->params.length));
                next(14);
            }
            break;
        case 14: // ... and the client draws it so, its cut end with it
        {
            const auto  c      = ropeView().replica(t.lower);
            const bool  has    = c != nullptr && c->p.size() > 1;
            const float spread = has ? glm::distance(c->p.front(), c->p.back()) : 0.f;
            if (has && c->face[0] != glm::vec3{0.f} && spread > 0.f)
            {
                const Rope* lower = ropeOf(t.lower);
                t.tally.check(lower && spread > 0.5f * lower->params.length && c->face[1] == glm::vec3{0.f},
                              cutTestName,
                              va("loaded: the client draws the loose part spread out (%.0f), its cut end with its face, "
                                 "%d frames after",
                                 spread,
                                 t.frames));
                cutTestEnd(t);
            }
            break;
        }
        case 12: // (ropefray, vr_rope_cut_test shots: before the save) the axe's cut: the hanging cut end, then the
                 // loose one on the floor, close up
        case 13:
        {
            // The view's eyes `away` from the end (turned round it from +y by `yaw`), `lift` over it, looking at it.
            const Rope* r = ropeOf(t.stage == 12 ? t.upper : t.lower);
            if (!r)
            {
                t.tally.check(false, cutTestName, "shots: the rope gone");
                cutTestEnd(t);
                break;
            }
            const glm::vec3 end  = t.stage == 12 ? r->p.back() : r->p[0];
            const float     away = t.stage == 12 ? 16.f : 18.f, lift = t.stage == 12 ? 0.f : 16.f;
            const float     yaw = t.stage == 12 ? 0.f : 40.f;
            const glm::vec3 eyeAt = end +
                                    glm::vec3{-za::sin(glm::radians(yaw)) * away, za::cos(glm::radians(yaw)) * away, lift};
            // (pitch down positive; 8 degrees higher: the window's picture is the eye's, its middle below the eye's line)
            const float look = glm::degrees(za::atan2(lift, away)) - (lift > 0.f ? 8.f : 0.f);
            const float face = 270.f + yaw;
            if (t.frames == cutSettle * 2 || t.frames == cutSettle * 2 + 2)
            {
                // Placed, then once more by where its eyes came out (the mock head over the origin).
                if (t.frames == cutSettle * 2)
                {
                    t.shotAt = eyeAt - glm::vec3{0.f, 0.f, 40.f};
                }
                else
                {
                    t.shotAt += eyeAt - ropeView().eye();
                }
                Cbuf_AddText(
                    va("setpos %.1f %.1f %.1f 0 %.1f 0\nvr_mock_look %.1f 0\n", t.shotAt.x, t.shotAt.y, t.shotAt.z, face, look));
            }
            if (t.frames == cutSettle * 2 + 12)
            {
                Con_Printf(
                    "%s: shot of the %s cut end at %.0f %.0f %.0f, the eyes %.1f from where asked, looking %.0f %.0f "
                    "(asked %.0f %.0f)\n",
                    cutTestName,
                    t.stage == 12 ? "hanging" : "loose",
                    end.x,
                    end.y,
                    end.z,
                    glm::distance(eyeAt, ropeView().eye()),
                    ropeView().angles()[0],
                    ropeView().angles()[1],
                    look,
                    face);
                const auto drawn = ropeView().replica(t.stage == 12 ? t.upper : t.lower);
                const bool has   = drawn != nullptr && drawn->p.size() > 1;
                Con_Printf(
                    "%s: the client's: %d points from %.0f %.0f %.0f to %.0f %.0f %.0f, %d rings built frame %d "
                    "(now %d), %d drawn %d culled\n",
                    cutTestName,
                    has ? static_cast<int>(drawn->p.size()) : 0,
                    has ? drawn->p[0].x : 0.f,
                    has ? drawn->p[0].y : 0.f,
                    has ? drawn->p[0].z : 0.f,
                    has ? drawn->p.back().x : 0.f,
                    has ? drawn->p.back().y : 0.f,
                    has ? drawn->p.back().z : 0.f,
                    has ? static_cast<int>(ropeView().batchCount(t.stage == 12 ? t.upper : t.lower)) : 0,
                    has ? drawn->builtFrame : 0,
                    host_framecount,
                    ropeView().frameStats().drawn,
                    ropeView().frameStats().culled);
                Cbuf_AddText("screenshot\n");
            }
            if (t.frames == cutSettle * 2 + 16)
            {
                if (t.stage == 12)
                {
                    next(13);
                }
                else
                {
                    Cbuf_AddText("vr_mock_look 0 0\n");
                    next(10);
                }
            }
            break;
        }
        default:
            t.tally.check(false, cutTestName, "a rope not made");
            cutTestEnd(t);
            break;
    }
    if (t.stage != 0 && t.frames > 72 * 30)
    {
        t.tally.check(false, cutTestName, "timed out");
        cutTestEnd(t);
    }
}

void cutTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL usage: vr_rope_cut_test in map vrropes\n", cutTestName);
        testkit::verdict(cutTestName, 0, 1);
        return;
    }
    cutTest       = CutTest{};
    cutTest.stage = 1;
    cutTest.shots = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "shots"); // (ropefray: close-ups of the cut ends)
}

// (ropecutsettle) vr_rope_wall_test vrropesdemo_cut: cuts the 4 Beat 3 doorway cordon ropes in vrropesdemo,
// simulates 8 seconds after the cut, and verifies all 8 cut halves settle cleanly with zero solid penetration.
struct CutSettleTest
{
    int             stage{0};
    int             frames{0};
    float           elapsed{0.f};
    int             nextLogSec{1};
    za::Vector<int> cutRopes;
    int             measured{0};
    int             badFrames{0};
    int             solidPoints{0};
    float           insideMost{0.f};
    glm::vec3       insideAt{0.f};
    float           windowMaxSpeed{0.f};
    float           windowMaxDisp{0.f};
    float           lateMaxSpeed{0.f};
    float           lateMaxDisp{0.f};
    testkit::Tally  tally;
};
CutSettleTest cutSettleTest; // seat-shared: a test's state

void startCutSettleTest()
{
    cutSettleTest       = CutSettleTest{};
    cutSettleTest.stage = 1;
}

void resetCutSettleTest()
{
    cutSettleTest = CutSettleTest{};
}

void cutSettleTestFrame(float dt)
{
    CutSettleTest& t = cutSettleTest;
    t.frames++;
    if (t.stage == 1)
    {
        if (t.frames < 10)
        {
            return;
        }
        // Stand right in front of the Beat 3 doorway (within wakeNear=128) so ropes stay awake,
        // matching a player who just cut them with the dagger and is watching them settle.
        if (edict_t* pl = firstPlayer())
        {
            pl->v.origin[0] = 0.f;
            pl->v.origin[1] = 822.f;
            pl->v.origin[2] = 248.f;
            SV_LinkEdict(pl, false);
        }
        za::Vector<int> doorway;
        for (const auto& kv : ropes)
        {
            const Rope& r = kv.second;
            if (!r.params.pinned || r.params.pole || r.loose)
            {
                continue;
            }
            if (r.top.y >= 872.f && r.top.y <= 904.f && za::fabs(r.top.x) >= 60.f && za::fabs(r.top.x) <= 68.f)
            {
                doorway.pushBack(kv.first);
            }
        }
        t.tally.check(doorway.size() == 4,
                      wallTestName,
                      va("found %d Beat 3 doorway cordon ropes (expected 4)", static_cast<int>(doorway.size())));
        if (doorway.empty())
        {
            t.tally.verdict(wallTestName);
            t.stage = 0;
            return;
        }
        for (const int id : doorway)
        {
            const Rope* r = ropeOf(id);
            if (!r || r->p.size() < 3)
            {
                continue;
            }
            const int piece = static_cast<int>(r->p.size() / 2) - 1;
            if (cutRope(CutAsk{id, piece, 0.5f, glm::vec3{0.f, 0.f, -200.f}, glm::vec3{0.f, 1.f, 0.f}, 0, 1}))
            {
                t.cutRopes.pushBack(id);
            }
        }
        // Collect the newly spawned anchored halves too (y in 872..904, cut == true, !loose).
        for (const auto& kv : ropes)
        {
            const Rope& r = kv.second;
            if (!r.cut || r.loose || r.top.y < 872.f || r.top.y > 904.f)
            {
                continue;
            }
            bool known = false;
            for (const int id : t.cutRopes)
            {
                if (id == kv.first)
                {
                    known = true;
                    break;
                }
            }
            if (!known)
            {
                t.cutRopes.pushBack(kv.first);
            }
        }
        t.tally.check(t.cutRopes.size() == 8,
                      wallTestName,
                      va("cut 4 doorway ropes into %d anchored halves (expected 8)", static_cast<int>(t.cutRopes.size())));
        t.stage   = 2;
        t.frames  = 0;
        t.elapsed = 0.f;
        return;
    }
    if (t.stage == 2)
    {
        t.elapsed += dt;
        t.measured++;
        bool  frameBad   = false;
        float frameSpeed = 0.f;
        float frameDisp  = 0.f;
        for (const int id : t.cutRopes)
        {
            const Rope* r = ropeOf(id);
            if (!r)
            {
                continue;
            }
            int         sp = 0;
            glm::vec3   at{0.f};
            float       arc = 0.f;
            const float ins = ropeInside(*r, sp, at, arc);
            if (ins > t.insideMost)
            {
                t.insideMost = ins;
                t.insideAt   = at;
            }
            t.solidPoints += sp;
            if (ins > wallTestInside || sp > 0)
            {
                frameBad = true;
            }
            float disp = 0.f;
            for (za::SizeT i = 0; i < r->p.size() && i < r->from.size(); i++)
            {
                disp = za::max(disp, glm::length(r->p[i] - r->from[i]));
            }
            frameSpeed = za::max(frameSpeed, r->speed);
            frameDisp  = za::max(frameDisp, disp);
        }
        if (frameBad)
        {
            t.badFrames++;
        }
        if (t.elapsed >= 5.0f)
        {
            t.windowMaxSpeed = za::max(t.windowMaxSpeed, frameSpeed);
            t.windowMaxDisp  = za::max(t.windowMaxDisp, frameDisp);
        }
        if (t.elapsed >= 6.0f)
        {
            t.lateMaxSpeed = za::max(t.lateMaxSpeed, frameSpeed);
            t.lateMaxDisp  = za::max(t.lateMaxDisp, frameDisp);
        }
        if (t.elapsed >= static_cast<float>(t.nextLogSec))
        {
            Con_Printf("%s: t=%.1fs frameMaxSpeed=%.3f u/s frameMaxDisp=%.4f u\n", wallTestName, t.elapsed, frameSpeed, frameDisp);
            for (const int id : t.cutRopes)
            {
                const Rope* r = ropeOf(id);
                if (!r)
                {
                    continue;
                }
                float disp    = 0.f;
                int   onFloor = 0;
                for (za::SizeT i = 0; i < r->p.size() && i < r->from.size(); i++)
                {
                    disp = za::max(disp, glm::length(r->p[i] - r->from[i]));
                    if (r->p[i].z < 226.f)
                    {
                        onFloor++;
                    }
                }
                Con_Printf("  rope %d: top=(%.0f,%.0f,%.0f) endZ=%.1f floorPts=%d/%d speed=%.3f disp=%.4f asleep=%d still=%.2f\n",
                           id,
                           r->top.x,
                           r->top.y,
                           r->top.z,
                           r->p.back().z,
                           onFloor,
                           static_cast<int>(r->p.size()),
                           r->speed,
                           disp,
                           r->asleep ? 1 : 0,
                           r->stillFor);
            }
            t.nextLogSec++;
        }
        if (t.elapsed >= 8.0f)
        {
            const bool noPen = t.insideMost <= wallTestInside && t.solidPoints == 0;
            t.tally.check(noPen,
                          wallTestName,
                          va("no solid penetration across %d frames (badFrames=%d, insideMost=%.2f at %.0f %.0f %.0f, solidPts=%d)",
                             t.measured,
                             t.badFrames,
                             t.insideMost,
                             t.insideAt.x,
                             t.insideAt.y,
                             t.insideAt.z,
                             t.solidPoints));
            const bool settled = t.windowMaxSpeed < 0.2f && t.windowMaxDisp < 0.05f;
            t.tally.check(settled,
                          wallTestName,
                          va("cut halves settled over t=5..8s (maxSpeed=%.3f u/s < 0.2, maxDisp=%.4f u < 0.05; t=6..8s maxSpeed=%.3f maxDisp=%.4f)",
                             t.windowMaxSpeed,
                             t.windowMaxDisp,
                             t.lateMaxSpeed,
                             t.lateMaxDisp));
            t.tally.verdict(wallTestName);
            t.stage = 0;
        }
    }
}

// The Tarzan tests' inputs (+forward, +attack, +jump, the mock hand and grip, the dagger's give), run at once rather
// than queued: a queued one waited behind the script's own waits (ropedemoreg: `vr_rope_wall_test ...;wait3000;quit`
// held every input 3000 frames, so the cut, the jump and the grab never came: tarzan 1/3, swing VR "took rope").
// Lines split on newlines and ';' (none of these commands has a quoted argument). The text is copied first: a va()
// string would be overwritten by the commands' own va() calls.
void sendNow(const char* text)
{
    char all[512];
    q_strlcpy(all, text, sizeof(all));
    char   line[256];
    size_t n = 0;
    for (const char* c = all;; ++c)
    {
        if (*c == '\0' || *c == '\n' || *c == ';')
        {
            line[n] = '\0';
            if (n > 0)
            {
                Cmd_ExecuteString(line, src_command);
            }
            n = 0;
            if (*c == '\0')
            {
                return;
            }
            continue;
        }
        if (n + 1 < sizeof(line) && !(n == 0 && *c == ' '))
        {
            line[n++] = *c;
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_wall_test vrropesdemo_tarzan [shot] (flatcutcarryfix, flat-screen play, map vrropesdemo):
// Reproduces Beat 4 Tarzan cut while climbing -> swing -> jump off onto lower platform -> grab Beat 5 monkey bar.
// Verifies: (1) Tarzan swing works (player stays climbing on anchored half after cut); (2) after jumping off and
// grabbing the Beat 5 monkey bar, NO previously cut rope is carried by or attached to either hand (server carryClient
// < 0, client carriedLine clear, cut/loose ropes far from the player's hands).
struct TarzanCarryTest
{
    int            stage{0}; // 0 off
    int            frames{0};
    bool           shot{false};
    int            tarzanRope{0};
    int            monkeyBar{0};
    int            cutsBefore{0};
    bool           sawCut{false};
    bool           swungAfterCut{false};
    testkit::Tally tally;
};
TarzanCarryTest tarzanCarryTest; // seat-shared: a test's state

void startTarzanCarryTest(bool shot)
{
    tarzanCarryTest       = TarzanCarryTest{};
    tarzanCarryTest.shot  = shot;
    tarzanCarryTest.stage = 1;
}

void resetTarzanCarryTest()
{
    tarzanCarryTest = TarzanCarryTest{};
}

void tarzanCarryTestFrame()
{
    TarzanCarryTest& t = tarzanCarryTest;
    t.frames++;
    edict_t* pl = firstPlayer();
    if (!pl)
    {
        return;
    }
    bool climbing = false;
    (void)climb::flatRopes(pl, climbing);
    auto placeAt = [pl](const glm::vec3& at, float yaw, float pitch)
    {
        pl->v.origin[0]   = at.x;
        pl->v.origin[1]   = at.y;
        pl->v.origin[2]   = at.z;
        pl->v.velocity[0] = 0.f;
        pl->v.velocity[1] = 0.f;
        pl->v.velocity[2] = 0.f;
        pl->v.flags       = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
        ropeView().steer(pitch, yaw);
        ropeView().levelRoll();
        SV_LinkEdict(pl, false);
    };
    switch (t.stage)
    {
        case 1: // wait for map settle, equip dagger, locate Beat 4 Tarzan rope and Beat 5 monkey bar
            if (t.frames == 5)
            {
                sendNow("vr_test_give_wid 13; vr_test_give_flags 3072; impulse 149\n");
            }
            if (t.frames < 20)
            {
                return;
            }
            for (const auto& kv : ropes)
            {
                const Rope& r = kv.second;
                if (!r.params.pole && r.params.pinned && !r.loose && r.top.y >= 1012.f && r.top.y <= 1020.f)
                {
                    t.tarzanRope = kv.first;
                }
                if (r.params.pole && r.top.y >= 2140.f && r.top.x > 0.f)
                {
                    t.monkeyBar = kv.first;
                }
            }
            t.tally.check(t.tarzanRope > 0 && t.monkeyBar > 0,
                          wallTestName,
                          va("found Beat 4 Tarzan rope (%d) and Beat 5 monkey bar (%d)", t.tarzanRope, t.monkeyBar));
            if (t.tarzanRope <= 0 || t.monkeyBar <= 0)
            {
                t.tally.verdict(wallTestName);
                t.stage = 0;
                return;
            }
            placeAt(glm::vec3{0.f, 1092.f, 266.f}, 90.f, -20.f);
            t.stage  = 2;
            t.frames = 0;
            return;
        case 2: // grab Beat 4 Tarzan rope
            ropeView().steer(-20.f, 90.f);
            if (climbing)
            {
                Con_Printf("%s: tarzan: grabbed Beat 4 rope at y=%.1f z=%.1f\n",
                           wallTestName,
                           pl->v.origin[1],
                           pl->v.origin[2]);
                sendNow("+forward\n");
                t.stage  = 3;
                t.frames = 0;
                return;
            }
            if (t.frames > 60)
            {
                t.tally.check(false, wallTestName, "failed to grab Beat 4 Tarzan rope");
                t.tally.verdict(wallTestName);
                t.stage = 0;
            }
            return;
        case 3: // monkey-traverse forward along Beat 4 rope, then swing dagger to cut it while climbing
            ropeView().steer(t.sawCut ? -30.f : 0.f, 90.f);
            if (t.frames == 45)
            {
                sendNow("-forward\n");
                t.cutsBefore = cutsDone;
                sendNow("+attack\n");
                Con_Printf("%s: tarzan: swinging dagger at y=%.1f z=%.1f (cutsBefore=%d)\n",
                           wallTestName,
                           pl->v.origin[1],
                           pl->v.origin[2],
                           t.cutsBefore);
            }
            if (t.frames == 70)
            {
                sendNow("-attack\n");
            }
            if (t.frames == 96)
            {
                sendNow("+attack\n");
            }
            if (t.frames == 125)
            {
                sendNow("-attack\n");
            }
            if (cutsDone > t.cutsBefore && !t.sawCut)
            {
                t.sawCut = true;
                Con_Printf("%s: tarzan: cut detected at frame %d (cutsDone=%d, climbing=%d)\n",
                           wallTestName,
                           t.frames,
                           cutsDone,
                           climbing ? 1 : 0);
                for (const auto& kv : ropes)
                {
                    const Rope& r = kv.second;
                    if (r.cut || r.loose || r.carryClient >= 0)
                    {
                        Con_Printf("  rope %d: cut=%d loose=%d carryClient=%d carryHand=%d rider=%d pts=%d\n",
                                   kv.first,
                                   r.cut ? 1 : 0,
                                   r.loose ? 1 : 0,
                                   r.carryClient,
                                   r.carryHand,
                                   r.rider.client,
                                   static_cast<int>(r.p.size()));
                    }
                }
            }
            if (t.frames == 108 && t.sawCut)
            {
                t.swungAfterCut = climbing;
                t.tally.check(t.swungAfterCut,
                              wallTestName,
                              va("Tarzan swing stayed climbing on anchored half after cut (y=%.1f z=%.1f)",
                                 pl->v.origin[1],
                                 pl->v.origin[2]));
            }
            if (t.frames == 110 && t.sawCut)
            {
                // Second cut on the hanging Tarzan half while still climbing it (e.g. second dagger chop):
                // creates a loose piece and triggers climb::ropeSplit(..., loose=true, cutReleased).
                for (const auto& kv : ropes)
                {
                    const Rope& r = kv.second;
                    if (r.rider.client == 0 && !r.loose && r.p.size() >= 4)
                    {
                        const int piece = za::max(1, static_cast<int>(r.p.size() / 2) - 1);
                        (void)cutRope(
                            CutAsk{kv.first, piece, 0.5f, glm::vec3{200.f, 0.f, 0.f}, glm::vec3{0.f, 0.f, 1.f}, 1, 1});
                        break;
                    }
                }
            }
            if (t.frames >= 145)
            {
                sendNow("-forward\n-attack\n");
                for (const auto& kv : ropes)
                {
                    const Rope& r = kv.second;
                    if (r.cut || r.loose || r.carryClient >= 0)
                    {
                        Con_Printf("  post-swing rope %d: cut=%d loose=%d carryClient=%d carryHand=%d rider=%d pts=%d\n",
                                   kv.first,
                                   r.cut ? 1 : 0,
                                   r.loose ? 1 : 0,
                                   r.carryClient,
                                   r.carryHand,
                                   r.rider.client,
                                   static_cast<int>(r.p.size()));
                    }
                }
                t.swungAfterCut = t.sawCut;
                t.tally.check(t.sawCut,
                              wallTestName,
                              va("cut Beat 4 Tarzan rope while climbing (cuts=%d)", cutsDone - t.cutsBefore));
                sendNow("+jump\n");
                t.stage  = 4;
                t.frames = 0;
            }
            return;
        case 4: // jump off the cut Tarzan rope onto the lower platform
            if (t.frames == 8)
            {
                sendNow("-jump\n");
            }
            if (t.frames >= 45)
            {
                sendNow("-jump\n");
                t.tally.check(!climbing, wallTestName, "released Tarzan rope on jump-off");
                placeAt(glm::vec3{14.4f, 2228.f, -72.f}, 90.f, -20.f);
                t.stage  = 5;
                t.frames = 0;
            }
            return;
        case 5: // grab Beat 5 monkey bar
            ropeView().steer(-20.f, 90.f);
            if (climbing)
            {
                Con_Printf("%s: tarzan: grabbed Beat 5 monkey bar at (%.1f %.1f %.1f)\n",
                           wallTestName,
                           pl->v.origin[0],
                           pl->v.origin[1],
                           pl->v.origin[2]);
                t.stage  = 6;
                t.frames = 0;
                return;
            }
            if (t.frames > 60)
            {
                t.tally.check(false, wallTestName, "failed to grab Beat 5 monkey bar");
                t.tally.verdict(wallTestName);
                t.stage = 0;
            }
            return;
        case 6: // hold Beat 5 monkey bar, verify no cut rope is carried or near hands
            ropeView().steer(0.f, 90.f);
            if (t.frames == 20)
            {
                int             carriedCount = 0;
                int             carriedId    = -1;
                float           minCutDist   = 1e9f;
                const glm::vec3 hand0 = progs::handFields(0).pos >= 0 ? progs::fieldVec(pl, progs::handFields(0).pos)
                                                                      : geom::vec(pl->v.origin);
                const glm::vec3 hand1 = progs::handFields(1).pos >= 0 ? progs::fieldVec(pl, progs::handFields(1).pos)
                                                                      : geom::vec(pl->v.origin);
                for (const auto& kv : ropes)
                {
                    const Rope& r = kv.second;
                    if (r.carryClient >= 0)
                    {
                        carriedCount++;
                        carriedId = kv.first;
                        Con_Printf("%s: tarzan: STRAY CARRY rope %d loose=%d carryClient=%d carryHand=%d carryPoint=%d\n",
                                   wallTestName,
                                   kv.first,
                                   r.loose ? 1 : 0,
                                   r.carryClient,
                                   r.carryHand,
                                   r.carryPoint);
                    }
                    if (r.cut || r.loose)
                    {
                        for (const glm::vec3& pt : r.p)
                        {
                            minCutDist = za::min(minCutDist, glm::distance(pt, hand0));
                            minCutDist = za::min(minCutDist, glm::distance(pt, hand1));
                        }
                    }
                }
                glm::vec3  cat, cup;
                float      cthick        = 0.f;
                const bool clientCarried = ropeView().carriedLine(0, cat, cup, cthick) ||
                                           ropeView().carriedLine(1, cat, cup, cthick);
                t.tally.check(carriedCount == 0,
                              wallTestName,
                              va("no server rope carried while on Beat 5 monkey bar (carried=%d, id=%d)",
                                 carriedCount,
                                 carriedId));
                t.tally.check(!clientCarried,
                              wallTestName,
                              va("client carriedLine clear for both hands on Beat 5 monkey bar"));
                t.tally.check(minCutDist > 64.f,
                              wallTestName,
                              va("all cut/loose rope points far from hands on Beat 5 monkey bar (minDist=%.1f u > 64)",
                                 minCutDist));
                if (t.shot)
                {
                    Cbuf_AddText("screenshot\n");
                }
                t.tally.verdict(wallTestName);
                t.stage = 0;
            }
            return;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_wall_test vrropesdemo_swing (tarzanvr, his VR note 2026-12-04 17:36: "the rope gets sort of stopped in midair
// or its momentum gets blocked by something ... This only happens in VR"; map vrropesdemo, VR (the mock headset) or
// flat-screen play): Beat 4's Tarzan swing measured. One hand takes the high level rope over the chasm (VR: the mock off
// hand put on it, its grip pressed; flat: looking up at it), the rope is cut behind him (cutRope, his main hand's), he
// swings down on the part hung from its far end: each frame the body's speed, the rope's at his hand (the rider's) and
// the gap between them (the body following the rope: `lag`); past the bottom, once the swing has slowed to
// swingReleaseZ (32 over the lower platform; or stopped), the jump lets go; where he lands. Checks: the hold, still on it
// after the cut, the body with the rope (mean lag), its fastest speed against a free pendulum's from the drop
// (swingKeptShare: momentum kept), landed across the chasm (past Y 1912, out of the lava). `tarzanswing:` lines every 6 frames.
struct TarzanSwingTest
{
    int       stage{0}; // 0 off
    int       frames{0};
    int       rope{0};
    glm::vec3 ropeAt{0.f}; // the rope's point over the place he takes it
    glm::vec3 last{0.f};   // the body's place last frame
    float     cutZ{0.f};   // the body's height as the rope was cut
    float     lowZ{1e9f};  // its lowest since
    float     peak{0.f};   // the body's fastest
    float     peakVy{0.f}; // its fastest forward (+Y)
    float     handPeak{0.f};
    float     lagSum{0.f};
    int       lagFrames{0};
    float     lagMost{0.f};
    glm::vec3 releasedAt{0.f};
    float     releaseSpeed{0.f};
    // (ropecut) vrropesdemo_cutahead: the cut ahead of him (towards the far anchor): he stays on the rope's first part,
    // hung from its top alone: it and he fall and swing down. Its cut end's height at the cut and lowest since.
    bool           ahead{false};
    float          endZ{0.f}, endLow{1e9f};
    testkit::Tally tally;
};
TarzanSwingTest tarzanSwingTest;       // seat-shared: a test's state
constexpr int   aheadWatch     = 144;  // frames the cut-ahead rope is watched
constexpr float aheadDropLeast = 24.f; // units his body falls at least, hung from the top alone
constexpr float aheadEndLeast  = 48.f; // units the rope's cut end falls at least

constexpr float swingReleaseZ = -96.f; // let go past the bottom once risen to this (the lower platform's top -128, and 32)
constexpr float swingKeptShare = 0.8f; // the rope's fastest at his hand at least this of a free pendulum's from the drop
constexpr float swingLagMost = 40.f;   // units/s: the body's speed off the rope's at his hand, on average
constexpr float swingTakeY   = 1092.f; // where along Beat 4's rope he takes it (as vrropesdemo_tarzan)

void startTarzanSwingTest(bool ahead, bool off)
{
    tarzanSwingTest       = TarzanSwingTest{};
    tarzanSwingTest.stage = 1;
    tarzanSwingTest.ahead = ahead;
    cutKeepsMonkey        = ahead && off;
}

void resetTarzanSwingTest()
{
    tarzanSwingTest = TarzanSwingTest{};
    cutKeepsMonkey  = false;
}

void tarzanSwingTestFrame()
{
    TarzanSwingTest& t = tarzanSwingTest;
    t.frames++;
    edict_t* pl = firstPlayer();
    if (!pl)
    {
        return;
    }
    const bool  flat     = hull::isFlat(pl);
    const char* mode     = flat ? "flat" : "VR";
    const int   client   = NUM_FOR_EDICT(pl) - 1;
    const bool  climbing = climb::climbing(pl);
    const float dt       = za::max(static_cast<float>(host_frametime), 1e-4f);
    const auto  finish   = []
    {
        sendNow("-jump\n");
        tarzanSwingTest.tally.verdict(wallTestName);
        tarzanSwingTest.stage = 0;
        cutKeepsMonkey        = false;
    };
    switch (t.stage)
    {
        case 1: // the map settled: Beat 4's rope, its point over the take
        {
            if (t.frames < 20)
            {
                return;
            }
            for (const auto& kv : ropes)
            {
                const Rope& r = kv.second;
                if (!r.params.pole && r.params.pinned && !r.loose && r.top.y >= 1012.f && r.top.y <= 1020.f)
                {
                    t.rope = kv.first;
                    for (za::SizeT i = 0; i + 1 < r.p.size(); i++)
                    {
                        if ((r.p[i].y - swingTakeY) * (r.p[i + 1].y - swingTakeY) <= 0.f &&
                            za::abs(r.p[i + 1].y - r.p[i].y) > 1e-3f)
                        {
                            t.ropeAt = glm::mix(r.p[i], r.p[i + 1], (swingTakeY - r.p[i].y) / (r.p[i + 1].y - r.p[i].y));
                        }
                    }
                }
            }
            t.tally.check(t.rope > 0 && t.ropeAt.y > 0.f, wallTestName, va("%s: found Beat 4's rope (%d)", mode, t.rope));
            if (t.rope <= 0 || t.ropeAt.y <= 0.f)
            {
                finish();
                return;
            }
            t.stage  = 2;
            t.frames = 0;
            return;
        }
        case 2: // take it with one hand (held there until he has it)
        {
            if (climbing)
            {
                Con_Printf("%s: tarzanswing %s: took the rope at (%.1f %.1f %.1f), body (%.1f %.1f %.1f)\n",
                           wallTestName,
                           mode,
                           t.ropeAt.x,
                           t.ropeAt.y,
                           t.ropeAt.z,
                           pl->v.origin[0],
                           pl->v.origin[1],
                           pl->v.origin[2]);
                t.stage  = 3;
                t.frames = 0;
                return;
            }
            // (flat: as vrropesdemo_tarzan; VR: the rope 2 m over his feet, the off hand put on it)
            const float z   = flat ? 266.f : t.ropeAt.z - 2.f * units::metresToUnits() - pl->v.mins[2];
            pl->v.origin[0] = t.ropeAt.x;
            pl->v.origin[1] = swingTakeY;
            pl->v.origin[2] = z;
            VectorCopy(vec3_origin, pl->v.velocity);
            pl->v.flags = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
            ropeView().steer(-20.f, 90.f);
            SV_LinkEdict(pl, false);
            if (!flat && t.frames % 4 == 2)
            {
                sendNow(va("vr_mock_hand_to off %.1f %.1f %.1f\n", t.ropeAt.x, t.ropeAt.y, t.ropeAt.z));
            }
            if (!flat && t.frames == 8)
            {
                // (+graboff with it, as crate_grip_test.sh does: the grip's bind is queued behind a script's waits)
                sendNow("vr_mock_button off grip 1\n+graboff\n");
            }
            if (t.frames > 72)
            {
                t.tally.check(false, wallTestName, va("%s: took Beat 4's rope", mode));
                finish();
            }
            return;
        }
        case 3: // hang a moment, then the cut behind him (a hand's breadth or so towards the rope's near end)
        {
            if (t.frames < 36)
            {
                return;
            }
            Rope* r     = ropeOf(t.rope);
            int   piece = -1;
            for (za::SizeT i = 0; r && i + 1 < r->p.size(); i++)
            {
                const float y = swingTakeY + (t.ahead ? 40.f : -40.f); // (ropecut: ahead of him, or behind)
                if ((r->p[i].y - y) * (r->p[i + 1].y - y) <= 0.f)
                {
                    piece = static_cast<int>(i);
                }
            }
            CutAsk ask;
            ask.rope       = t.rope;
            ask.piece      = piece;
            ask.t          = 0.5f;
            ask.at         = r && piece >= 0 ? glm::mix(r->p[piece], r->p[piece + 1], 0.5f) : glm::vec3{0.f};
            ask.vel        = glm::vec3{200.f, 0.f, 0.f};
            ask.player     = client + 1;
            ask.hand       = 1;
            const bool cut = piece >= 0 && cutRope(ask);
            t.tally.check(cut,
                          wallTestName,
                          va("%s: the rope cut %s him (piece %d)", mode, t.ahead ? "ahead of" : "behind", piece));
            if (!cut)
            {
                finish();
                return;
            }
            if (const Rope* left = ropeOf(t.rope); left && !left->p.empty())
            {
                t.endZ = left->p.back().z;
            }
            t.cutZ   = pl->v.origin[2];
            t.last   = vecOf(pl->v.origin);
            t.stage  = 4;
            t.frames = 0;
            return;
        }
        case 4: // the swing: measured; let go past the bottom
        {
            const glm::vec3 at = vecOf(pl->v.origin);
            const glm::vec3 v  = (at - t.last) / dt;
            t.last             = at;
            if (t.frames == 12)
            {
                t.tally.check(climbing, wallTestName, va("%s: still on the rope after the cut", mode));
            }
            if (!climbing)
            {
                t.tally.check(false, wallTestName, va("%s: let go of the rope during the swing (frame %d)", mode, t.frames));
                finish();
                return;
            }
            int         ent = 0;
            glm::vec3   handVel{0.f};
            const bool  riding = climbrope::riding(client, ent, handVel);
            const float speed  = glm::length(v);
            t.lowZ             = za::min(t.lowZ, at.z);
            t.peak             = za::max(t.peak, speed);
            t.peakVy           = za::max(t.peakVy, v.y);
            if (riding && t.frames > 2)
            {
                const float lag = glm::length(v - handVel);
                t.handPeak      = za::max(t.handPeak, glm::length(handVel));
                t.lagSum += lag;
                t.lagFrames++;
                t.lagMost = za::max(t.lagMost, lag);
            }
            if (t.frames % 6 == 0 || t.frames < 6)
            {
                Con_Printf("%s: tarzanswing %s: f %d body (%.0f %.0f %.0f) speed %.0f vy %.0f vz %.0f hand %.0f\n",
                           wallTestName,
                           mode,
                           t.frames,
                           at.x,
                           at.y,
                           at.z,
                           speed,
                           v.y,
                           v.z,
                           glm::length(handVel));
            }
            if (t.ahead)
            {
                // (ropecut) Hung from its top alone: the cut end and he fall, he swings down with it
                const Rope* left = ropeOf(t.rope);
                if (left && !left->p.empty())
                {
                    t.endLow = za::min(t.endLow, left->p.back().z);
                }
                if (t.frames < aheadWatch)
                {
                    return;
                }
                const float drop = t.cutZ - t.lowZ, endDrop = t.endZ - t.endLow;
                Con_Printf("%s: cutahead %s: the body fell %.1f units, the rope's cut end %.1f (in %d frames)%s\n",
                           wallTestName,
                           mode,
                           drop,
                           endDrop,
                           aheadWatch,
                           cutKeepsMonkey ? " (fix off)" : "");
                t.tally.check(drop >= aheadDropLeast,
                              wallTestName,
                              va("%s: cut ahead: he fell with the rope (%.1f units, at least %.0f)", mode, drop, aheadDropLeast));
                t.tally.check(endDrop >= aheadEndLeast,
                              wallTestName,
                              va("%s: cut ahead: the rope he holds hangs from its top (its cut end fell %.1f, at least %.0f)",
                                 mode,
                                 endDrop,
                                 aheadEndLeast));
                sendNow(flat ? "" : "vr_mock_button off grip 0\n-graboff\n");
                finish();
                return;
            }
            const bool rising = t.frames > 24 && t.cutZ - t.lowZ > 32.f && v.z > 0.f &&
                                at.z > t.lowZ + 1.f; // (past the bottom)
            if ((rising && (at.z >= swingReleaseZ || v.y <= 0.f)) || t.frames > 72 * 8)
            {
                t.releasedAt   = at;
                t.releaseSpeed = speed;
                sendNow(flat ? "+jump\n" : "+jump\nvr_mock_button off grip 0\n-graboff\n");
                t.stage  = 5;
                t.frames = 0;
            }
            return;
        }
        case 5: // the fall: where he lands
        {
            if (t.frames == 8)
            {
                sendNow("-jump\n");
            }
            const bool onGround = (static_cast<int>(pl->v.flags) & FL_ONGROUND) != 0;
            if ((!onGround || t.frames < 4) && t.frames < 72 * 5)
            {
                return;
            }
            const float drop  = za::max(0.f, t.cutZ - t.lowZ);
            const float ideal = za::sqrt(2.f * sv_gravity.value * drop);
            const float lag   = t.lagFrames > 0 ? t.lagSum / static_cast<float>(t.lagFrames) : 1e9f;
            Con_Printf(
                "%s: tarzanswing %s: drop %.0f, fastest %.0f (a free pendulum's %.0f), forward %.0f, the rope at "
                "his hand %.0f; lag %.1f on average (%.0f most); let go at (%.0f %.0f %.0f) %.0f u/s; landed at "
                "(%.1f %.1f %.1f)%s\n",
                wallTestName,
                mode,
                drop,
                t.peak,
                ideal,
                t.peakVy,
                t.handPeak,
                lag,
                t.lagMost,
                t.releasedAt.x,
                t.releasedAt.y,
                t.releasedAt.z,
                t.releaseSpeed,
                pl->v.origin[0],
                pl->v.origin[1],
                pl->v.origin[2],
                onGround ? "" : " (not on the ground: timed out)");
            t.tally.check(lag <= swingLagMost,
                          wallTestName,
                          va("%s: the body went with the rope (lag %.1f u/s on average <= %.0f)", mode, lag, swingLagMost));
            t.tally.check(t.handPeak >= swingKeptShare * ideal,
                          wallTestName,
                          va("%s: the swing kept its momentum (the rope at his hand %.0f >= %.2f of %.0f)",
                             mode,
                             t.handPeak,
                             swingKeptShare,
                             ideal));
            // (Across the chasm: past its far edge, Y 1912, out of the lava abyss, z -384. Flat and VR alike land on
            // the Beat 5 trench's far side, ~Y 2440 z 116: over the monkey bars, the map's own matter.)
            t.tally.check(onGround && pl->v.origin[1] >= 1912.f && pl->v.origin[2] > -300.f,
                          wallTestName,
                          va("%s: landed across the chasm (Y %.1f >= 1912, z %.1f out of the lava)",
                             mode,
                             pl->v.origin[1],
                             pl->v.origin[2]));
            finish();
            return;
        }
        default:
            return;
    }
}
#endif
