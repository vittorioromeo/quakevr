// vr_climbrope_touch.inc -- included by vr_climbrope.cpp, in its anonymous namespace (after the hands' gathering,
// before disturb). (ropepush, his VR note 2026-12-03 01:06: "your hand, any small prop, big prop weapon body should be
// able to push the rope around like any other physics prop") What touches a rope pushes it by its real shape along its
// pieces, not only at its points (a sword, a small prop or a hand passed between two points 16 units apart): the hands'
// spheres, and Box3D's bodies (box3d::ropeTouchers: the props, what a hand carries, the corpses and chunks, the hands'
// reach bodies: the open hand or fist, the held weapon's drawn hull). A swing faster than the rope is thick is caught
// too: the piece cast from where it stood against the shape before the frame's move, and carried ahead of it from where
// it met it. (ropecut, 01:07) A bladed weapon's sharp part meeting a rope fast enough asks for a cut there (cutAsks:
// cut after the frame's ropes, vr_climbrope_cut.inc).

constexpr int   mostTouchPoints = 64;  // a shape's points looked at (box3d::ropeTouchers gives 48 at most)
constexpr float cutEndLeast     = 8.f; // units: a cut leaves at least this much rope each side
// QVR_VRBITS0's grab bits (vr_climb.cpp grabBit): a hand's grip pressed (a loose rope's carry)
constexpr int   carryGrabBit[2] = {1 << 1, 1 << 3};
constexpr float carryReach      = 6.f; // units round a loose rope's point a grip takes it from (past its surface)
// (ropephys, his VR note 2026-12-04: "the pose for grabbing them doesn't seem to put the rope in the middle of the hand
// [...] The part of the rope that you grabbed should sit straight in the middle of the hand") Where a carried loose
// rope's point is held: the middle of the closed fist (the drawn hand's grip channel, where a climbed rope runs through
// it: vr_view_hands.cpp ropeGrip), off the hand's point in its own frame (metres: forward, right, up; hands::redirect;
// the off hand's mirrored), as vr_rope_touch_test measures it on the drawn hand.
constexpr glm::vec3 carrySeat{-0.0453f, 0.f, -0.0744f};

// Where player `pl`'s hand `hand` holds a loose rope: the middle of its fist (carrySeat), or its point without its turn.
[[nodiscard]] glm::vec3 carrySeatAt(edict_t* pl, int hand)
{
    const progs::HandFields& hf = progs::handFields(hand);
    const glm::vec3          at = progs::fieldVec(pl, hf.pos);
    if (hf.rot < 0)
    {
        return at;
    }
    const glm::vec3 local{carrySeat.x, hand == 0 ? -carrySeat.y : carrySeat.y, carrySeat.z};
    return at + hands::redirect(local * units::metresToUnits(), progs::fieldVec(pl, hf.rot));
}

// (ropephys2, his VR note 2026-12-04: a loose piece held as a climbed rope is) The way through the closed fist: the
// drawn hand's grip channel (forward, right, up in the hand's frame; the off hand's mirrored), as vr_rope_touch_test
// measures it on the drawn hand. A carried piece's points either side of the carried one lie along it.
constexpr glm::vec3 carryChannel{0.06f, -0.10f, 0.99f};

// The way a loose rope runs through player `pl`'s hand `hand` (unit; its up without its turn).
[[nodiscard]] glm::vec3 carryChannelAt(edict_t* pl, int hand)
{
    const progs::HandFields& hf = progs::handFields(hand);
    if (hf.rot < 0)
    {
        return glm::vec3{0.f, 0.f, 1.f};
    }
    const glm::vec3 local{carryChannel.x, hand == 0 ? -carryChannel.y : carryChannel.y, carryChannel.z};
    return glm::normalize(hands::redirect(local, progs::fieldVec(pl, hf.rot)));
}

// A cut asked for this frame (done after the frame's ropes: cutRopes).
struct CutAsk
{
    int       rope{0};
    int       piece{0};
    float     t{0.f};
    glm::vec3 at{0.f};
    glm::vec3 vel{0.f};  // the blade's there (units/s)
    int       player{0}; // client + 1
    int       hand{0};
    glm::vec3 edge{0.f}; // (ropefray) the blade's line, its grip to its tip (unit; zero: unknown): the cut face's slant
};
struct TouchScratch
{
    za::Vector<CutAsk> cuts;
    auto               members()
    {
        return qvr::mem::list(cuts);
    }
};
// seat-shared: scratch (the server's frame)
mem::Scratch<TouchScratch> touchScratch{"climbrope touch"};
// seat-shared: the server's frame's touchers of the rope being stepped (box3d::ropeTouchers fills it)
box3d::RopeTouchers ropeTouchersNow;
// seat-shared: the server's: each player's grips as last seen (a loose rope taken on a press)
bool carryGripWas[MAX_SCOREBOARD][2]{};
// seat-shared: vr_rope_cut_test's made-up touchers this frame (a blade swept through a rope), with Box3D's
box3d::RopeTouchers testTouchers;

[[nodiscard]] b3Vec3 b3Of(const glm::vec3& v)
{
    return b3Vec3{v.x, v.y, v.z};
}
[[nodiscard]] glm::vec3 glmOf(const b3Vec3& v)
{
    return glm::vec3{v.x, v.y, v.z};
}

[[nodiscard]] glm::vec3 touchVelocity(const box3d::RopeToucher& t, const glm::vec3& p)
{
    return t.linear + glm::cross(t.spin, p - t.origin);
}

// Where `p` is along a..b (0 a .. 1 b, clamped).
[[nodiscard]] float segmentShare(const glm::vec3& a, const glm::vec3& b, const glm::vec3& p)
{
    const glm::vec3 ab   = b - a;
    const float     len2 = glm::dot(ab, ab);
    return len2 > 1e-6f ? za::clamp(glm::dot(p - a, ab) / len2, 0.f, 1.f) : 0.5f;
}

// The piece a..b of a rope `rad` thick (its half) against the convex shape of `count` points `pts` (world units) and
// `round` round them, which moved `motion` units at the piece over the frame: the push that puts the piece out of it
// (ahead of it, where it went through), and where along the piece it meets it (`t`). False: they don't meet.
[[nodiscard]] bool pieceTouch(
    const glm::vec3* pts,
    int              count,
    float            round,
    const glm::vec3& a,
    const glm::vec3& b,
    float            rad,
    const glm::vec3& motion,
    glm::vec3&       push,
    float&           t)
{
    count = za::min(count, mostTouchPoints);
    if (count < 1)
    {
        return false;
    }
    const glm::vec3                    o = 0.5f * (a + b); // (about the piece: the queries' precision)
    za::Array<b3Vec3, mostTouchPoints> local{};
    glm::vec3                          mid{0.f};
    for (int i = 0; i < count; i++)
    {
        local[static_cast<za::SizeT>(i)] = b3Of(pts[i] - o);
        mid += pts[i];
    }
    mid /= static_cast<float>(count);
    const b3Vec3       seg[2] = {b3Of(a - o), b3Of(b - o)};
    const b3ShapeProxy shape{local.data(), count, round};
    b3DistanceInput    in{};
    in.proxyA    = shape;
    in.proxyB    = b3ShapeProxy{seg, 2, 0.f};
    in.transform = b3Transform_identity;
    in.useRadii  = true;
    b3SimplexCache         cache{};
    const b3DistanceOutput d = b3ShapeDistance(&in, &cache, nullptr, 0);
    // The piece cast against the shape from `from` (off where it is, in the shape's frame) back to where it is: met on
    // the way, it is carried to where it met it.
    const auto castFrom = [&](const glm::vec3& from) -> bool
    {
        const b3Vec3         start[2] = {b3Of(a - o + from), b3Of(b - o + from)};
        b3ShapeCastPairInput c{};
        c.proxyA               = shape;
        c.proxyB               = b3ShapeProxy{start, 2, rad};
        c.transform            = b3Transform_identity;
        c.translationB         = b3Of(-from);
        c.maxFraction          = 1.f;
        c.canEncroach          = false;
        const b3CastOutput out = b3ShapeCast(&c);
        if (!out.hit || out.fraction <= 0.f || out.fraction >= 1.f)
        {
            return false;
        }
        push = from * (1.f - out.fraction);
        t    = segmentShare(a, b, glmOf(out.point) + o);
        return true;
    };
    // Met on the frame's move (from where the piece stood against it before it, out of it then): carried ahead of it
    // (a slow push and a swing through it alike).
    const float moved = glm::length(motion);
    if (moved > 1e-3f && castFrom(motion))
    {
        return true;
    }
    if (d.distance >= rad)
    {
        return false;
    }
    const glm::vec3 normal = glmOf(d.normal);
    if (d.distance > 1e-4f && (moved <= rad || glm::dot(normal, motion) >= 0.f))
    {
        push = normal * (rad - d.distance);
        t    = segmentShare(a, b, glmOf(d.pointB) + o);
        return true;
    }
    // In it (or its core passed): out ahead of its move, or (still) the shortest way across from the shape's middle.
    const glm::vec3 ab  = b - a;
    const float     len = glm::length(ab);
    const glm::vec3 dir = len > 1e-4f ? ab / len : glm::vec3{0.f, 0.f, 1.f};
    glm::vec3       u   = moved > 1e-3f ? motion : (a + ab * segmentShare(a, b, mid)) - mid;
    u -= dir * glm::dot(u, dir);
    if (glm::length(u) < 1e-3f)
    {
        u = glm::cross(dir, za::fabs(dir.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f});
    }
    u            = glm::normalize(u);
    float extent = 0.f;
    for (int i = 0; i < count; i++)
    {
        extent = za::max(extent, glm::distance(pts[i], mid));
    }
    if (castFrom(u * (2.f * (extent + round + rad) + 1.f)))
    {
        return true;
    }
    push = u * rad;
    t    = 0.5f;
    return true;
}

// Piece `j` of `r` moved by `push` where `t` along it meets what pushes it (its two points shared as their nearness: the
// meeting point moved by the push), each free one taking the pusher's speed `vel` along the push (`h`: the last step).
void pushPiece(Rope& r, za::SizeT j, float t, const glm::vec3& push, const glm::vec3& vel, float h)
{
    const float w[2] = {r.pinned[j] ? 0.f : 1.f - t, r.pinned[j + 1] ? 0.f : t};
    const float den  = w[0] * w[0] + w[1] * w[1];
    const float len  = glm::length(push);
    if (den < 1e-6f || len < 1e-5f || h <= 0.f)
    {
        return;
    }
    const glm::vec3 n    = push / len;
    const float     vn   = glm::dot(vel, n);
    const float     most = za::max(w[0], w[1]);
    for (za::SizeT k = 0; k < 2; k++)
    {
        if (w[k] <= 0.f)
        {
            continue;
        }
        const za::SizeT i = j + k;
        glm::vec3       v = (r.p[i] - r.prev[i]) / h;
        r.p[i] += push * za::min(w[k] / den, 2.f);
        if (glm::dot(v, n) < vn)
        {
            v += n * ((vn - glm::dot(v, n)) * (w[k] / most));
        }
        r.prev[i] = r.p[i] - v * h;
    }
}

// Whether the held weapon `model` in `player`'s (client + 1) hand `hand` is sharp at `at` (ropecut): a pointed
// blade's (weapons.txt embed 1: the swords, the dagger, the lance) past its blade's start (Blade From, else the sword
// kind's), an edged one's (embed 2: the axes) on its head (past 55% of the line from the hand to its tip), the
// chainsaw's bar (past 30%), a gun's bayonet or dagger (past 85%). Blunt weapons (the hammers, the maces, the crowbar,
// the guns) never.
[[nodiscard]] bool sharpAt(int player, int hand, const qmodel_t* model, const glm::vec3& at)
{
    if (player < 1 || player > svs.maxclients || hand < 0 || hand > 1 || !model)
    {
        return false;
    }
    edict_t*                 pl   = EDICT_NUM(player);
    const progs::HandFields& hf   = progs::handFields(hand);
    const int                slot = weapons::slotForModel(model);
    if (hf.pos < 0 || hf.muzzle < 0 || slot < 0)
    {
        return false;
    }
    const glm::vec3 grip = progs::fieldVec(pl, hf.pos), tip = progs::fieldVec(pl, hf.muzzle);
    const glm::vec3 line = tip - grip;
    const float     len2 = glm::dot(line, line);
    if (len2 < 1.f)
    {
        return false;
    }
    const float share   = glm::dot(at - grip, line) / len2;
    const int   instOfs = hand ? progs::fields().weaponinst : progs::fields().weaponinst2;
    const int   kind    = instOfs >= 0 ? attach::kindOfRef(pl, instOfs) : static_cast<int>(attach::None);
    const int   embed   = static_cast<int>(weapons::value(slot, weapons::Key::Embed));
    float       from    = 2.f; // (none)
    if (embed == 1)
    {
        const blade::Shape s = blade::shape(slot);
        from                 = blade::hasFrom(s) ? s.from : blade::swordKindFrom;
    }
    else if (embed == 2)
    {
        from = 0.55f;
    }
    else if (modelmeta::get(model).is(modelmeta::Id::VChainsaw)) // (sysauditB2: by its identity, not its name's text)
    {
        from = 0.3f;
    }
    else if (kind == attach::Bayonet || kind == attach::Dagger)
    {
        from = 0.85f;
    }
    if (vr_rope_debug.value >= 2.f)
    {
        Con_Printf("ropecut: %s hand's blade (slot %d, embed %d, %.0f long) met it %.2f along, sharp from %.2f\n",
                   hand ? "main" : "off",
                   slot,
                   embed,
                   za::sqrt(len2),
                   share,
                   from);
    }
    return share >= from;
}

// A held weapon, or a blade on its own (a thrown or carried one: sysauditB2, axestick::sharpAt, its own way fast enough
// too: one lying about doesn't cut a rope swung into it), met piece `j` of rope `r` (entity `self`) at `at` (`t` along
// it) going at `vel`: a cut asked for there if its sharp part met it fast enough across it
// (vr_rope_cut_speed). A rope's, not a chain's nor a pole's.
void cutCheck(const Rope&               r,
              int                       self,
              za::SizeT                 j,
              float                     t,
              const glm::vec3&          at,
              const glm::vec3&          vel,
              float                     dt,
              const box3d::RopeToucher& tc)
{
    if (r.params.pole || r.params.chain || dt <= 0.f)
    {
        return;
    }
    const glm::vec3 ab  = r.p[j + 1] - r.p[j];
    const float     len = glm::length(ab);
    if (len < 1e-3f)
    {
        return;
    }
    const glm::vec3 dir   = ab / len;
    const glm::vec3 ropeV = glm::mix(r.p[j] - r.from[j], r.p[j + 1] - r.from[j + 1], t) / dt;
    glm::vec3       rel   = vel - ropeV;
    rel -= dir * glm::dot(rel, dir);
    const float across = glm::length(rel);
    const float least  = za::max(vr_rope_cut_speed.value, 1.f);
    if (vr_rope_debug.value >= 2.f)
    {
        Con_Printf("ropecut: rope %d piece %d met by %d's %s hand (entity %d) at %.0f units/s across\n",
                   self,
                   static_cast<int>(j),
                   tc.player,
                   tc.hand ? "main" : "off",
                   tc.num,
                   across);
    }
    glm::vec3  edge{0.f};
    const bool loose = !tc.weapon;
    if (across < least || (loose ? tc.num <= 0 || glm::length(vel) < least || !axestick::sharpAt(EDICT_NUM(tc.num), at, edge)
                                 : !sharpAt(tc.player, tc.hand, tc.model, at)))
    {
        return;
    }
    for (const CutAsk& c : touchScratch.cuts)
    {
        if (c.rope == self)
        {
            return; // (one cut a rope a frame)
        }
    }
    // (ropefray) The blade's line, its hand's grip to its tip: the cut face is the plane it swept (its line and its
    // way). A loose blade's: its own (sharpAt's).
    if (!loose)
    {
        const progs::HandFields& hf   = progs::handFields(tc.hand);
        edict_t*                 pl   = EDICT_NUM(tc.player);
        const glm::vec3          line = progs::fieldVec(pl, hf.muzzle) - progs::fieldVec(pl, hf.pos);
        edge                          = glm::length(line) > 1.f ? glm::normalize(line) : glm::vec3{0.f};
    }
    touchScratch.cuts.pushBack(CutAsk{self, static_cast<int>(j), t, at, vel, tc.player, tc.hand, edge});
}

// (ropes3, his flat note 2026-12-03: "completely unable to cut a rope while I'm climbing it") A flat-screen rider's own
// blades against the rope he rides, swept: each hand's weapon line (its grip to its tip, the server's hand fields) from
// the last frame to this one, its far part's points' ways against the pieces. The flat side chop at his own rope
// (vr_flatplay.cpp ropeSwingAim) crosses it a hand's width from his face within two frames, where the reach body's
// shape, a frame behind, met it only after the strike, too slowly to cut. What meets it goes to cutCheck (its speed
// across, its sharp part: sharpAt), as Box3D's touchers do. `bladeWas`: each player's hands' lines, this frame's and
// the last's (seat-shared: the server's).
// The segments p0..p1 and q0..q1's nearest points (`sp`, `sq`: their shares along them): the way from q's to p's.
[[nodiscard]] glm::vec3 segmentsClosest(
    const glm::vec3& p0,
    const glm::vec3& p1,
    const glm::vec3& q0,
    const glm::vec3& q1,
    float&           sp,
    float&           sq)
{
    const glm::vec3 d1 = p1 - p0, d2 = q1 - q0, w = p0 - q0;
    const float     a = glm::dot(d1, d1), e = glm::dot(d2, d2), f = glm::dot(d2, w);
    if (a < 1e-6f && e < 1e-6f)
    {
        sp = sq = 0.f;
        return w;
    }
    if (a < 1e-6f)
    {
        sp = 0.f;
        sq = za::clamp(f / e, 0.f, 1.f);
    }
    else
    {
        const float cc = glm::dot(d1, w);
        if (e < 1e-6f)
        {
            sq = 0.f;
            sp = za::clamp(-cc / a, 0.f, 1.f);
        }
        else
        {
            const float bb  = glm::dot(d1, d2);
            const float den = a * e - bb * bb;
            sp              = den > 1e-6f ? za::clamp((bb * f - cc * e) / den, 0.f, 1.f) : 0.f;
            sq              = (bb * sp + f) / e;
            if (sq < 0.f)
            {
                sq = 0.f;
                sp = za::clamp(-cc / a, 0.f, 1.f);
            }
            else if (sq > 1.f)
            {
                sq = 1.f;
                sp = za::clamp((bb - cc) / a, 0.f, 1.f);
            }
        }
    }
    return (p0 + d1 * sp) - (q0 + d2 * sq);
}

struct BladeLine
{
    glm::vec3 grip[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // [0] the last frame's, [1] this one's
    glm::vec3 tip[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    at{-1.0}; // sv.qcvm.time of [1]
    bool      both{false};
};
// seat-shared: the server's, every player's
BladeLine       bladeWas[MAX_SCOREBOARD][2];
constexpr float bladeSweepFrom  = 0.5f; // the share of the line from its grip the sweep starts (sharpAt decides)
constexpr int   bladeSweepSteps = 6;    // points along it
constexpr float bladeSweepRound = 3.f;  // units round each (a blade's head is as wide)
void            riderBlades(const Rope& r, float dt)
{
    const int c = r.rider.client;
    if (c < 0 || c >= svs.maxclients || !svs.clients[c].active || dt <= 0.f)
    {
        return;
    }
    edict_t* pl = svs.clients[c].edict;
    if (!hull::isFlat(pl))
    {
        return;
    }
    const za::SizeT n   = r.p.size();
    const float     rad = r.params.thickness * 0.5f + bladeSweepRound;
    for (int h = 0; h < 2; h++)
    {
        const progs::HandFields& hf = progs::handFields(h);
        const float weapon = h ? pl->v.weapon
                               : (progs::fields().weapon2 >= 0 ? progs::fieldFloat(pl, progs::fields().weapon2) : 0.f);
        BladeLine&  b      = bladeWas[c][h];
        if (weapon == 0.f || hf.pos < 0 || hf.muzzle < 0)
        {
            b.both = false;
            b.at   = -1.0;
            continue;
        }
        if (b.at != sv.qcvm.time)
        {
            b.both    = b.at >= 0.0 && sv.qcvm.time > b.at && sv.qcvm.time - b.at < 0.1; // (the frame before only)
            b.grip[0] = b.grip[1];
            b.tip[0]  = b.tip[1];
            b.grip[1] = progs::fieldVec(pl, hf.pos);
            b.tip[1]  = progs::fieldVec(pl, hf.muzzle);
            b.at      = sv.qcvm.time;
        }
        if (!b.both)
        {
            continue;
        }
        const char*     name  = h ? PR_GetString(pl->v.weaponmodel)
                                  : (progs::fields().weaponmodel2 >= 0
                                         ? PR_GetString(progs::fieldInt(pl, progs::fields().weaponmodel2))
                                         : "");
        const int       index = name && *name ? SV_ModelIndex(name) : 0;
        const qmodel_t* model = index > 0 ? sv.models[index] : nullptr;
        if (!model)
        {
            continue;
        }
        for (int k = 0; k <= bladeSweepSteps; k++)
        {
            const float     s  = bladeSweepFrom + (1.f - bladeSweepFrom) * static_cast<float>(k) / bladeSweepSteps;
            const glm::vec3 p0 = glm::mix(b.grip[0], b.tip[0], s), p1 = glm::mix(b.grip[1], b.tip[1], s);
            for (za::SizeT j = 0; j + 1 < n; j++)
            {
                float           sp = 0.f, sq = 0.f;
                const glm::vec3 d = segmentsClosest(p0, p1, r.p[j], r.p[j + 1], sp, sq);
                if (glm::length(d) > rad)
                {
                    continue;
                }
                box3d::RopeToucher tc;
                tc.player = c + 1;
                tc.hand   = h;
                tc.weapon = true;
                tc.model  = model;
                cutCheck(r, r.self, j, sq, glm::mix(r.p[j], r.p[j + 1], sq), (p1 - p0) / dt, dt, tc);
                break;
            }
        }
    }
}

// What touches `r` (its points' box `lo` .. `hi`) this frame pushes it (`h` the last step, `dt` the frame): the hands'
// spheres (vr_rope_hands) and Box3D's bodies by their shapes (box3d::ropeTouchers). A climber's empty hands hold it,
// not push it; this rope's rider's and carrier's own weapons cut it, not push it.
void touchRope(Rope& r, float h, float dt, const glm::vec3& lo, const glm::vec3& hi)
{
    const za::SizeT n = r.p.size();
    // (ropephys, his VR note 2026-12-04: "there shouldn't be a minimum velocity for the hand or anything else to
    // interact with the rope, but the rope hitbox should be smaller and more accurate") Everything touches the rope at
    // its drawn surface and a skin (touchSkin), at any speed: the hands by their reach bodies' real shapes (the open
    // hand's or fist's box) as the weapons by their hulls, a hand's sphere only where it has none (box3d::handReaches).
    const float rad = r.params.thickness * 0.5f + touchSkin;
    glm::vec3   push{0.f};
    float       t = 0.f;
    for (const Pusher& hand : scratch.hands)
    {
        if (box3d::handReaches(hand.player, hand.hand) || climb::ropeLetGoPass(EDICT_NUM(hand.player), r.self))
        {
            continue; // (its reach body's shape touches it: below; ropephys2: let go of a moment ago, as his body)
        }
        const float grow = handRadius + glm::length(hand.vel) * dt;
        if (hand.at.x < lo.x - grow || hand.at.x > hi.x + grow || hand.at.y < lo.y - grow || hand.at.y > hi.y + grow ||
            hand.at.z < lo.z - grow || hand.at.z > hi.z + grow)
        {
            continue;
        }
        for (za::SizeT j = 0; j + 1 < n; j++)
        {
            if (pieceTouch(&hand.at, 1, handRadius, r.p[j], r.p[j + 1], rad, hand.vel * dt, push, t))
            {
                pushPiece(r, j, t, push, hand.vel, h);
            }
        }
    }
    const float reach = maxHandSpeed * dt + 8.f;
    box3d::ropeTouchers(lo - glm::vec3{reach}, hi + glm::vec3{reach}, ropeTouchersNow);
    for (const box3d::RopeToucher& tt : testTouchers.list)
    {
        box3d::RopeToucher made = tt;
        made.first              = static_cast<int>(ropeTouchersNow.points.size());
        for (int i = 0; i < tt.count; i++)
        {
            ropeTouchersNow.points.pushBack(testTouchers.points[static_cast<za::SizeT>(tt.first + i)]);
        }
        ropeTouchersNow.list.pushBack(made);
    }
    for (const box3d::RopeToucher& tc : ropeTouchersNow.list)
    {
        bool pushes = true;
        if (vr_rope_debug.value >= 3.f)
        {
            float near = 1e9f;
            for (za::SizeT j = 0; j < n; j++)
            {
                for (int i = 0; i < tc.count; i++)
                {
                    near = za::min(near,
                                   glm::distance(r.p[j], ropeTouchersNow.points[static_cast<za::SizeT>(tc.first + i)]));
                }
            }
            Con_Printf("ropetouch: rope %d near %.1f pl %d hand %d wpn %d ent %d n %d at %.0f %.0f %.0f v %.0f\n",
                       r.self,
                       near,
                       tc.player,
                       tc.hand,
                       tc.weapon ? 1 : 0,
                       tc.num,
                       tc.count,
                       tc.origin.x,
                       tc.origin.y,
                       tc.origin.z,
                       glm::length(tc.linear));
        }
        if (tc.player > 0)
        {
            edict_t* pl = EDICT_NUM(tc.player);
            // (ropephys2: a climber's hands hold the rope, not push it; nor, as his body, the rope he let go of a
            // moment ago: rope_climb_test monkey_jump's hands shoved it as he jumped off)
            if (!tc.weapon && (vr_rope_hands.value <= 0.f || climb::ropeHands(pl) > 0 || climb::ropeLetGoPass(pl, r.self)))
            {
                continue;
            }
            pushes = r.rider.client != tc.player - 1 && !(r.carryClient == tc.player - 1 && r.carryHand == tc.hand);
        }
        const glm::vec3* pts = &ropeTouchersNow.points[static_cast<za::SizeT>(tc.first)];
        glm::vec3        tlo{1e9f}, thi{-1e9f};
        float            far = 0.f;
        for (int i = 0; i < tc.count; i++)
        {
            tlo = glm::min(tlo, pts[i]);
            thi = glm::max(thi, pts[i]);
            far = za::max(far, glm::distance(pts[i], tc.origin));
        }
        // (ropephys: the weapons' path is the reference, as it was: no skin, their cuts as before; its pieces' search
        // box too)
        const float meet = tc.weapon ? r.params.thickness * 0.5f : rad;
        const float grow = tc.radius + meet + (glm::length(tc.linear) + glm::length(tc.spin) * far) * dt + 1.f;
        tlo -= glm::vec3{grow};
        thi += glm::vec3{grow};
        for (za::SizeT j = 0; j + 1 < n; j++)
        {
            const glm::vec3 plo = glm::min(r.p[j], r.p[j + 1]), phi = glm::max(r.p[j], r.p[j + 1]);
            if (phi.x < tlo.x || plo.x > thi.x || phi.y < tlo.y || plo.y > thi.y || phi.z < tlo.z || plo.z > thi.z)
            {
                continue;
            }
            const glm::vec3 mid = 0.5f * (r.p[j] + r.p[j + 1]);
            if (!pieceTouch(pts, tc.count, tc.radius, r.p[j], r.p[j + 1], meet, touchVelocity(tc, mid) * dt, push, t))
            {
                continue;
            }
            const glm::vec3 at  = glm::mix(r.p[j], r.p[j + 1], t);
            const glm::vec3 vel = touchVelocity(tc, at);
            if (tc.weapon || (tc.player == 0 && tc.num > 0))
            {
                cutCheck(r, r.self, j, t, at, vel, dt, tc);
            }
            if (pushes)
            {
                pushPiece(r, j, t, push, vel, h);
            }
        }
    }
    riderBlades(r, dt); // (ropes3)
}

// (ropepush) Whether a Box3D body within a frame's reach (maxHandSpeed's) of the box `lo` .. `hi` moves faster than a
// rope at rest (a sleeping rope it could reach: woken, untouched).
[[nodiscard]] bool touchersMoving(const glm::vec3& lo, const glm::vec3& hi)
{
    const float reach = maxHandSpeed / 72.f + 8.f;
    box3d::ropeTouchers(lo - glm::vec3{reach}, hi + glm::vec3{reach}, ropeTouchersNow);
    for (const box3d::RopeToucher& tc : ropeTouchersNow.list)
    {
        if (glm::length(tc.linear) + glm::length(tc.spin) * 16.f > sleepSpeed)
        {
            return true;
        }
    }
    return false;
}

// (ropecut) A loose rope's carrying hand this frame: true and its point's way from `from` (where it is) to `to` (the
// hand), `axis` the way it runs through the fist (carryChannelAt); false: none (or let go: the grip released, the
// player gone or dead).
[[nodiscard]] bool carryHold(Rope& r, glm::vec3& from, glm::vec3& to, glm::vec3& axis)
{
    if (r.carryClient < 0)
    {
        return false;
    }
    const int     c    = r.carryClient;
    edict_t*      pl   = c < svs.maxclients && svs.clients[c].active ? svs.clients[c].edict : nullptr;
    const VrMove* move = pl && pl->v.health > 0.f ? server::clientMove(pl) : nullptr;
    const int     ofs  = progs::handFields(r.carryHand).pos;
    glm::vec3     gripAt{0.f};
    if (!r.loose || !move || hull::isFlat(pl) || !(move->vrBits0 & carryGrabBit[r.carryHand]) ||
        !climb::handFree(pl, r.carryHand, false) || climb::gripHold(pl, r.carryHand, gripAt) || ofs < 0 ||
        r.carryPoint < 0 || r.carryPoint >= static_cast<int>(r.p.size()))
    {
        r.carryClient = -1;
        r.sent.clear(); // (send QVR_SVC_ROPECARRY slot=0 immediately so the client drops carrySlot)
        return false;
    }
    to   = carrySeatAt(pl, r.carryHand); // (ropephys: in the fist's middle)
    axis = carryChannelAt(pl, r.carryHand);
    from = r.p[static_cast<za::SizeT>(r.carryPoint)];
    if (glm::distance(from, to) > 64.f)
    {
        from = to; // (a teleport: no fling)
    }
    return true;
}
