// vr_tips.cpp -- see vr_tips.hpp.

#include "vr_signs_wire.hpp"
#include "vr_tips.hpp"
#include "q_types.h"
#include "keys_seat.h"
#include "vr_api_phys.h" // (VR_ClientCarvedLine)
#include "vr_cvars.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "edict.h"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "world.h"
#include "keys.h"
#include "host.h"
#include "vr_files.hpp"
#include "vr_flatplay.hpp"
#include "vr_gadget.hpp"
#include "vr_hands.hpp"
#include "vr_mem.hpp"
#include "vr_msgtokens.hpp"
#include "vr_ctrlicons.hpp"
#include "vr_protocol.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include "vr_walltorch.hpp"
#include "vr_worldtext.hpp"
#include "vr_worldui.hpp"
#include "vr_geom.hpp"
#include "vr_entlists.hpp"

#include "Zancle/Algorithm/LowerBound.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"


using namespace qvr::protocol;

namespace qvr::tips
{
using namespace qvr::signs;
namespace
{

struct Tip
{
    const char* name; // its key in tips_seen.txt
    const char* text; // its lines (the panel's and the hologram's)
    bool (*about)(const entity_t& e);
};

[[nodiscard]] bool wallTorch(const entity_t& e)
{
    return walltorch::onWall(e);
}

constexpr Tip tips[] = {
    {"walltorch",
     "Wall torches can be taken:\ngrip one and pull it\noff its wall. Hit enemies\nwith it or throw it to\nset them on fire."
     "{flat}Wall torches can be taken: press\n{key:vr_flat_key_grab} at one. Hit enemies with it or\n"
     "throw it ({key:vr_flat_key_throw}) to set them on fire.",
     wallTorch},
};
constexpr int tipCount = static_cast<int>(sizeof(tips) / sizeof(tips[0]));

za::Vector<MapTip> mapTips;

struct TipsScratch
{
    za::String seenKey; // a map tip's key in tips_seen.txt (seenKeyOf)
    auto       members()
    {
        return mem::list(seenKey);
    }
};
mem::Scratch<TipsScratch> tipsScratch{"tips"};

// The tip waiting to show: what it is about has been near and seen since `since`.
struct Candidate
{
    int    tip{-1};
    int    ent{0};
    double since{0.0};
};
Candidate candidate;

// The tip showing as a floating panel.
struct Showing
{
    int       tip{-1};
    int       ent{0};
    double    start{0.0};
    double    until{0.0};
    glm::vec3 panel{0.f};    // its place, following what it is about smoothly
    glm::vec3 dir{0.f};      // the way to it from the eyes, kept while what it is about is out of view
    bool      unread{false}; // to be remembered as seen once up for vr_tips_read_time (cut short before: it comes back)
    glm::vec3 lastTarget{0.f}; // retained while its entity disappears and the panel fades
    bool      placed{false};
    double    lastFrame{0.0};
    bool      held{false};   // out of the way of a centre print or a menu panel (viewTaken)
    glm::vec4 share{0.f};    // a flat screen's: the part of the view it was drawn in (placedAt)
    double    lastEnd{-1e9}; // when the last tip went (flat-screen play: vr_tips_flat_gap)
};
Showing showing;
int     pendingTest = -1; // vr_tips_test's tip, shown once back in the game (the menu or the console closed)
int     firedTip   = -1; // the map tip last let out of its wait (fired, or its thing taken in a hand): considered first
bool    centerHeld = false; // new tips held back by a centre print (frame(); for its dev messages)

// The tips, in the order they are considered: the built-in ones, then the map's. `t` indexes both.
[[nodiscard]] int tipTotal()
{
    return tipCount + static_cast<int>(mapTips.size());
}

[[nodiscard]] MapTip* mapTipOf(int t)
{
    return t >= tipCount && t < tipTotal() ? &mapTips[static_cast<za::SizeT>(t - tipCount)] : nullptr;
}

// A tip's text as shown (vr_msgtokens.hpp: the mode's wording, the player's keys), kept until its tip, text or the
// binds change (the panel draws it every frame; the text queued for it points into this).
struct ShownText
{
    int        tip{-1};
    unsigned   signature{0};
    za::String from;
    za::String text;
};
ShownText shownText;
za::String hologramText; // seat-shared: scratch, used at once; a tip's text in the gadget's hologram: its control icons dropped (ctrlicons)

[[nodiscard]] const char* tipText(int t)
{
    const MapTip* mt = mapTipOf(t);
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): t < tipTotal: built-in when not a map tip
    const char* raw = mt ? mt->text.cStr() : tips[t].text;
    if (!msgtokens::has(raw))
    {
        return raw;
    }
    const unsigned sig = msgtokens::signature();
    if (shownText.tip != t || shownText.signature != sig || shownText.from != za::String{raw})
    {
        shownText.tip       = t;
        shownText.signature = sig;
        shownText.from      = raw;
        shownText.text      = msgtokens::expand(raw);
    }
    return shownText.text.cStr();
}

[[nodiscard]] const char* tipName(int t)
{
    const MapTip* mt = mapTipOf(t);
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): t < tipTotal: built-in when not a map tip
    return mt ? (mt->name.empty() ? "<unnamed>" : mt->name.cStr()) : tips[t].name;
}

// A tip's key in tips_seen.txt: a built-in tip's is its name; a map tip's is its map and name, so the same name in
// two maps is two tips, and an unnamed one is keyed by its place in the map's list.
[[nodiscard]] const char* seenKeyOf(int t)
{
    const MapTip* mt = mapTipOf(t);
    if (!mt)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): t < tipTotal: built-in when not a map tip
        return tips[t].name;
    }
    za::String& key = tipsScratch.seenKey;
    key             = za::String{cl.mapname[0] ? cl.mapname : "map"};
    if (!mt->name.empty())
    {
        key += ':';
        // A key is a word (tips_seen.txt is read split at spaces and line ends; it was vr_tips_seen, in the config in
        // quotes): a name's spaces, quotes and semicolons become '_' (else its key never matches, and the tip shows
        // again and again).
        for (const char c : za::StringView{mt->name.cStr()})
        {
            key += static_cast<unsigned char>(c) <= ' ' || c == '"' || c == ';' ? '_' : c;
        }
    }
    else
    {
        key += va("#%d", t - tipCount);
    }
    return key.cStr();
}

// The tips shown already: their keys (seenKeyOf), sorted, as in <gamedir>/tips_seen.txt (one a line). Read from the
// file the first time they are asked for in a game folder; written whole through a temporary file as one is added.
struct SeenList
{
    za::String             dir; // the game folder they were read from (another one: read again)
    bool                   loaded{false};
    za::Vector<za::String> keys;
};
SeenList seenList;

[[nodiscard]] za::String seenPath()
{
    return za::String{com_gamedir} + "/tips_seen.txt";
}

[[nodiscard]] bool keyLess(const za::String& a, const za::StringView& b)
{
    return za::StringView{a.cStr()} < b;
}

[[nodiscard]] bool hasKey(za::StringView key)
{
    const za::String* it = za::lowerBound(seenList.keys.begin(), seenList.keys.end(), key, keyLess);
    return it != seenList.keys.end() && za::StringView{it->cStr()} == key;
}

// False: it was there already.
bool addKey(za::StringView key)
{
    if (key.empty())
    {
        return false;
    }
    const za::String* it = za::lowerBound(seenList.keys.begin(), seenList.keys.end(), key, keyLess);
    if (it != seenList.keys.end() && za::StringView{it->cStr()} == key)
    {
        return false;
    }
    seenList.keys.insert(it, za::String{key});
    return true;
}

// Each key of a list split at spaces, tabs and line ends; the number new.
[[nodiscard]] int addKeys(za::StringView list)
{
    int added = 0;
    for (za::SizeT i = 0; i < list.size();)
    {
        while (i < list.size() && static_cast<unsigned char>(list[i]) <= ' ')
        {
            i++;
        }
        za::SizeT j = i;
        while (j < list.size() && static_cast<unsigned char>(list[j]) > ' ')
        {
            j++;
        }
        const za::StringView key = list.substrByPosLen(i, j - i);
        added += addKey(key) ? 1 : 0;
        i = j;
    }
    return added;
}

void saveSeen()
{
    za::String text;
    for (const za::String& key : seenList.keys)
    {
        text += key;
        text += '\n';
    }
    const za::String path = seenPath();
    const za::String tmp  = path + ".tmp";
    if (!files::writeBytes(tmp.cStr(), text.data(), text.size()) || !files::rename(tmp.cStr(), path.cStr()))
    {
        files::remove(tmp.cStr());
        Con_Printf("VR: could not write %s\n", path.cStr());
    }
}

// The list as it is in this game folder: read from its file (vr_tips_seen, the config's list before 2026-10-07, is
// retired: an older config's tips show once more).
void loadSeen()
{
    if (!seenList.loaded || seenList.dir != za::StringView{com_gamedir})
    {
        seenList.keys.clear();
        seenList.dir    = za::String{com_gamedir};
        seenList.loaded = true;
        za::String text;
        if (files::readText(seenPath().cStr(), text))
        {
            (void)addKeys(za::StringView{text.cStr()});
        }
    }
}

[[nodiscard]] bool seen(const char* key)
{
    loadSeen();
    return hasKey(za::StringView{key});
}

void markSeen(const char* key)
{
    loadSeen();
    if (addKey(za::StringView{key}))
    {
        saveSeen();
    }
}

// Where the line from the panel points: the middle of what the tip is about (its model's box, turned with it: a wall
// torch's origin is in its wall).
[[nodiscard]] glm::vec3 targetPoint(const entity_t& e)
{
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    if (!e.model)
    {
        return origin;
    }
    const glm::vec3 c = (geom::vec(e.model->mins) + geom::vec(e.model->maxs)) * 0.5f;
    glm::vec3       f, r, u;
    hands::angleVectors(geom::vec(e.angles), f, r, u);
    return origin + f * c.x - r * c.y + u * c.z; // (a model's y is its left)
}

[[nodiscard]] bool connected()
{
    return cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel;
}

// Playing: no menu or console open, no intermission (a tip showing waits meanwhile).
[[nodiscard]] bool inGame()
{
    return connected() && !cl.intermission && key_dest == key_game && hands::current().valid;
}

// Flat-screen play holds a tip in one place of the view (text3d::TipPlace), a centre print's: out of the way while one
// is up, and while a map's menu panel (the hub's, the settings room's) is pointed at.
[[nodiscard]] bool viewTaken()
{
    return flatplay::active() && (SCR_CenterPrintShowing() || worldtext::viewMessageShowing() || worldui::pointing());
}

// Whether entity `i` is there this frame (in the last message).
[[nodiscard]] const entity_t* liveEntity(int i)
{
    if (i <= 0 || i >= cl.num_entities || i == cl.viewentity)
    {
        return nullptr;
    }
    const entity_t& e = cl_entities[i];
    return e.model && e.msgtime == cl.mtime[0] ? &e : nullptr;
}

// Whether entity `i` is there this frame (in the last message) and what `tip` is about.
[[nodiscard]] const entity_t* entityFor(const Tip& tip, int i)
{
    const entity_t* e = liveEntity(i);
    return e && tip.about(*e) ? e : nullptr;
}

// Nothing of the world between the eyes and `at`, pulled a few units towards them (what is on a wall is partly in it).
[[nodiscard]] bool clearTo(const glm::vec3& eye, const glm::vec3& at)
{
    const glm::vec3 toEye = eye - at;
    const float     d     = glm::length(toEye);
    if (d < 1.f)
    {
        return true;
    }
    const glm::vec3 endpoint = at + toEye / d * za::min(8.f, d);
    vec3_t          start{eye.x, eye.y, eye.z}, end{endpoint.x, endpoint.y, endpoint.z};
    trace_t         trace;
    ZA_MEMSET(&trace, 0, sizeof trace);
    trace.fraction = 1.f;
    if (!VR_ClientCarvedLine(start, end, &trace)) // (geomodtraces: a tip seen through a carve's hole)
    {
        SV_RecursiveHullCheck(cl.worldmodel->hulls, 0, 0.f, 1.f, start, end, &trace);
    }
    return trace.fraction >= 1.f && !trace.allsolid;
}

// Whether the eyes see `at`: its middle, or the top of what it is on (a torch's flame over a ledge).
[[nodiscard]] bool inSight(const glm::vec3& eye, const glm::vec3& at, const entity_t* e)
{
    if (clearTo(eye, at))
    {
        return true;
    }
    return e && e->model && clearTo(eye, glm::vec3{e->origin[0], e->origin[1], e->origin[2] + e->model->maxs[2] + 8.f});
}

// How well `at` is placed for a tip now: near enough, in view and in sight (else -1); the nearer the better. `e` (may
// be null: a point in the map) is what the tip is about, for the test to its top. `distance` 0: vr_tips_distance;
// AnyAngle: the view angle and the line of sight are not tested; `anyDistance`: neither is nearness (vr_tips_test).
[[nodiscard]] float rangeOf(float distance)
{
    return distance > 0.f ? distance : za::max(vr_tips_distance.value, 1.f);
}

[[nodiscard]] float placing(const glm::vec3& at, const entity_t* e, float distance, int flags, bool anyDistance)
{
    const hands::State& s  = hands::current();
    const glm::vec3     to = at - s.head;
    const float         d  = glm::length(to);
    if (d < 1e-3f || (!anyDistance && d > rangeOf(distance)))
    {
        return -1.f;
    }
    const bool  anyAngle = (flags & AnyAngle) != 0;
    const float maxAngle = vr_tips_view_angle.value;
    if (!anyAngle && maxAngle > 0.f && maxAngle < 180.f)
    {
        const float cosine = glm::dot(to / d, hands::forward(s.headAngles));
        if (cosine < glm::cos(glm::radians(maxAngle)))
        {
            return -1.f;
        }
    }
    if (!anyAngle && vr_tips_line_of_sight.value != 0.f && !inSight(s.head, at, e))
    {
        return -1.f;
    }
    return d;
}

// What a tip is about, found now: the entity it follows, or the point it is at.
struct Subject
{
    const entity_t* e{nullptr}; // what it is on (null: a point in the map, or its entity is gone)
    int             ent{0};     // its index (0: none)
    glm::vec3       point{0.f}; // where the panel points
};

// The subject `tip` is best shown on now (false: none). `anyDistance`: nearness is not required (vr_tips_test).
[[nodiscard]] bool bestFor(int tip, bool anyDistance, Subject& out)
{
    if (MapTip* mt = mapTipOf(tip))
    {
        if ((mt->flags & Waiting) != 0)
        {
            return false; // a TRIGGERED tip not yet used
        }
        if (mt->ent == goneEntity)
        {
            return false; // its entity is gone for good (the server said so)
        }
        if (mt->ent >= 0)
        {
            const entity_t* e = liveEntity(mt->ent);
            if (!e)
            {
                return false; // its entity is not in this frame's message
            }
            const glm::vec3 at = targetPoint(*e);
            const float     d  = placing(at, e, mt->distance, mt->flags, anyDistance);
            if (d < 0.f)
            {
                return false;
            }
            out = {e, mt->ent, at};
            return true;
        }
        const float d = placing(mt->pos, nullptr, mt->distance, mt->flags, anyDistance);
        if (d < 0.f)
        {
            return false;
        }
        out = {nullptr, 0, mt->pos};
        return true;
    }

    // A built-in tip: the nearest of what it is about.
    int       best         = 0;
    float     bestDistance = 1e9f;
    glm::vec3 bestPoint{0.f};
    for (const int i : entlists::here(ENTLIST_MODEL))
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): t < tipTotal: built-in when not a map tip
        if (const entity_t* e = entityFor(tips[tip], i))
        {
            const glm::vec3 at = targetPoint(*e);
            const float     d  = placing(at, e, 0.f, 0, anyDistance);
            if (d >= 0.f && d < bestDistance)
            {
                best         = i;
                bestDistance = d;
                bestPoint    = at;
            }
        }
    }
    if (best == 0)
    {
        return false;
    }
    out = {liveEntity(best), best, bestPoint};
    return true;
}

// A Repeat tip shows again once the player has gone out of its range, by this much more than the range (so standing at
// its edge does not show it again and again).
constexpr float repeatRearm = 1.25f;

// Whether the player has gone out of a Repeat tip's range since it showed (its entity out of the message counts).
[[nodiscard]] bool outOfRange(const MapTip& mt)
{
    const entity_t* e = mt.ent >= 0 ? liveEntity(mt.ent) : nullptr;
    if (mt.ent >= 0 && !e)
    {
        return true;
    }
    const glm::vec3 at = e ? targetPoint(*e) : mt.pos;
    return glm::distance(at, hands::current().head) > rangeOf(mt.distance) * repeatRearm;
}

// How long a tip must have been near and seen before it shows, and how big its screen's text is. A fired tip's own delay
// runs from its firing (firedYet), not from being looked at: nobody stares at a spot for 10 s in a fight (tuttips).
[[nodiscard]] float tipDelay(const MapTip* mt)
{
    const float settle = za::max(vr_tips_delay.value, 0.f);
    if (!mt || mt->delay < 0.f)
    {
        return settle;
    }
    return mt->firedAt >= 0.0 ? za::min(mt->delay, settle) : mt->delay;
}

// A tip that never comes by itself here (its OFF flag; HEADSET, in flat-screen play).
[[nodiscard]] bool silent(const MapTip* mt)
{
    return mt && ((mt->flags & Off) != 0 || ((mt->flags & VrOnly) != 0 && flatplay::active()));
}

// Whether a fired tip's delay since its firing is over (any other tip: yes).
[[nodiscard]] bool firedYet(const MapTip* mt)
{
    return !mt || mt->firedAt < 0.0 || realtime - mt->firedAt >= static_cast<double>(mt->delay);
}

[[nodiscard]] float tipSize(const MapTip* mt)
{
    return mt && mt->size > 0.f ? mt->size : vr_tips_size.value;
}

// Shows tip `t` on `s`: in the gadget's hologram (a map tip's Hologram flag; a built-in tip's vr_tips 2, if there is
// one), else as the floating panel.
void show(int t, const Subject& s, bool count)
{
    MapTip*     mt   = mapTipOf(t);
    const char* text = tipText(t);
    const float time = za::max(vr_tips_time.value, 1.f);
    const bool  once = count && !(mt && (mt->flags & Repeat) != 0);
    if (count && !once)
    {
        mt->shownNear = true; // not remembered: it shows again once he has gone away and come back
    }
    const bool hologram = mt ? (mt->flags & Hologram) != 0 : vr_tips.value >= 2.f;
    if (ctrlicons::has(text)) // (the hologram has no control icons: the text alone)
    {
        ctrlicons::plain(text, hologramText);
        text = hologramText.cStr();
    }
    if (hologram && gadget::tip(text, time))
    {
        Con_DPrintf("tips: \"%s\" in the gadget's hologram\n", tipName(t));
        showing.tip = -1;
        if (once)
        {
            markSeen(seenKeyOf(t));
        }
        return;
    }
    Con_DPrintf("tips: \"%s\" %s\n",
                tipName(t),
                s.ent ? va("by entity %d", s.ent) : va("at %.0f %.0f %.0f", s.point.x, s.point.y, s.point.z));
    if (t == firedTip)
    {
        firedTip = -1;
    }
    showing.tip        = t;
    showing.ent        = s.ent;
    showing.start      = realtime;
    showing.until      = realtime + time;
    showing.placed     = false;
    showing.unread     = once;
    showing.lastTarget = s.point;
    showing.lastFrame  = realtime;
}

// `dir` no further than `maxAngle` degrees from `fwd`: turned back to that cone's edge.
[[nodiscard]] glm::vec3 keptInView(const glm::vec3& dir, const glm::vec3& fwd, const glm::vec3& right, float maxAngle)
{
    const float c = glm::cos(glm::radians(maxAngle));
    const float d = glm::dot(dir, fwd);
    if (d >= c)
    {
        return dir;
    }
    const glm::vec3 off    = dir - fwd * d;
    const float     offLen = glm::length(off);
    return fwd * c + (offLen > 1e-3f ? off / offLen : right) * glm::sin(glm::radians(maxAngle));
}

// The floating panel this frame: by what it is about, a little below and to the right of it as seen, facing the eyes,
// with a line to it; fading in and out. What it is about out of view (walked past, or an ANYANGLE tip's behind a wall):
// the panel stays in the view, at its edge once the head turns from it, without the line.
void drawShowing()
{
    const MapTip*   mt = mapTipOf(showing.tip);
    const entity_t* e  = showing.ent ? liveEntity(showing.ent) : nullptr;
    if (!e && showing.ent && showing.until > realtime + 0.4)
    {
        showing.until = realtime + 0.4; // taken (or gone): it fades now
        Con_DPrintf("tips: \"%s\": its entity gone, it fades\n", tipName(showing.tip));
        if (showing.unread)
        {
            markSeen(seenKeyOf(showing.tip)); // (he has done what it says)
            showing.unread = false;
        }
    }
    if (showing.unread && realtime - showing.start >= static_cast<double>(vr_tips_read_time.value))
    {
        markSeen(seenKeyOf(showing.tip));
        showing.unread = false;
    }
    if (realtime >= showing.until)
    {
        showing.tip     = -1;
        showing.lastEnd = realtime;
        return;
    }
    const hands::State& s  = hands::current();
    const glm::vec3 target = e ? targetPoint(*e)
                               : (mt && !showing.ent ? mt->pos : showing.lastTarget); // (a point in the map stays put)
    showing.lastTarget     = target;

    glm::vec3 fwd, right, up;
    hands::angleVectors(s.headAngles, fwd, right, up);
    const float     m2u           = units::metresToUnits();
    const glm::vec3 to            = target - s.head;
    const float     d             = za::max(glm::length(to), 1.f);
    const float     panelDistance = CLAMP(0.5f * m2u, d * 0.75f, 1.2f * m2u);
    const bool      inView        = glm::dot(to / d, fwd) > glm::cos(glm::radians(vr_tips_line_angle.value)) &&
                                    inSight(s.head, target, e);
    if (inView || !showing.placed)
    {
        const glm::vec3 about = inView ? to / d : fwd;
        const glm::vec3 level = glm::cross(about, glm::vec3{0.f, 0.f, 1.f});
        const glm::vec3 side  = glm::length(level) > 1e-3f ? glm::normalize(level) : right; // the eyes' right, level
        showing.dir           = glm::normalize(about + side * 0.32f - glm::vec3{0.f, 0.f, 0.2f});
    }
    showing.dir            = keptInView(showing.dir, fwd, right, vr_tips_keep_angle.value);
    const glm::vec3 wanted = s.head + showing.dir * panelDistance;
    const float     dt     = static_cast<float>(za::min(realtime - showing.lastFrame, 0.1));
    showing.lastFrame      = realtime;
    showing.panel          = showing.placed ? glm::mix(showing.panel, wanted, 1.f - glm::exp(-8.f * dt)) : wanted;
    showing.placed         = true;

    const float fadeIn  = CLAMP(0.f, static_cast<float>(realtime - showing.start) / 0.3f, 1.f);
    const float fadeOut = CLAMP(0.f, static_cast<float>(showing.until - realtime) / 0.6f, 1.f);
    const float alpha   = fadeIn * fadeOut;

    const float charSize = glm::distance(s.head, showing.panel) * 0.026f * CLAMP(0.25f, tipSize(mt), 4.f);
    // Its plane: turned towards the eyes, level (vr_tips_facing 0), or square to the view, as the head is turned
    // (1: flat in front of you, however you tilt your head).
    glm::vec3 panelRight, panelUp;
    if (vr_tips_facing.value != 0.f)
    {
        glm::vec3 f;
        hands::angleVectors(s.headAngles, f, panelRight, panelUp);
    }
    else
    {
        const glm::vec3 look  = glm::normalize(showing.panel - s.head);
        const glm::vec3 level = glm::cross(look, glm::vec3{0.f, 0.f, 1.f});
        panelRight            = glm::length(level) > 1e-4f ? glm::normalize(level) : right;
        panelUp               = glm::cross(panelRight, look);
    }
    // A CRT screen as the map boards', with a cable of the same screen to what it is about.
    text3d::queueOverlayScreen(tipText(showing.tip),
                               showing.panel,
                               panelRight,
                               panelUp,
                               charSize,
                               alpha,
                               s.head,
                               inView ? &target : nullptr,
                               0.0022f);
}

// ----------------------------------------------------------------------------
// The server's list, and the client's mirror (vr_worldtext.cpp's pattern)

[[nodiscard]] MapTip& clientTip(int handle)
{
    if (handle < 0 || handle >= maxMapTips)
    {
        Host_Error("svc_quakevr: bad tip handle %d", handle);
    }

    if (handle >= static_cast<int>(mapTips.size()))
    {
        mapTips.resize(static_cast<za::SizeT>(handle) + 1);
    }

    return mapTips[static_cast<za::SizeT>(handle)];
}

} // namespace
void clearLocalHistoryImpl(const char* mapName)
{
    loadSeen();
    const za::String       prefix = za::String{mapName}; // (the key's map is cl.mapname, the same name: seenKeyOf)
    const za::SizeT        before = seenList.keys.size();
    za::Vector<za::String> kept;
    for (const za::String& key : seenList.keys)
    {
        const za::StringView k{key.cStr()};
        const bool ofMap = k.size() > prefix.size() && k.substrByPosLen(0, prefix.size()) == za::StringView{prefix.cStr()} &&
                           (k[prefix.size()] == ':' || k[prefix.size()] == '#');
        if (!ofMap)
        {
            kept.emplaceBack(key);
        }
    }
    if (kept.size() == before)
    {
        return;
    }
    seenList.keys = ZA_MOVE(kept);
    saveSeen();
    Con_DPrintf("VR: %s's tips will show again (%d forgotten: _vr_tips_reset_on_start)\n",
                mapName,
                static_cast<int>(before - seenList.keys.size()));
}

void clientWriteAll(sizebuf_t* msg)
{
    writeAll(msg, mapTips, cl.protocolflags);
}

void clientReset()
{
    mapTips.clear();
    showing.tip   = -1;
    candidate.tip = -1;
    pendingTest   = -1;
    firedTip      = -1;
}

namespace
{
// Forgotten with the client's map (vr_mem.hpp's resets), not with each seat's client: the list and the tip showing are
// one for all, so a player joining in would take the tip another is reading.
mem::Reset tipsClientStateReset{"tips", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientReset};
} // namespace

// Map tip `handle` let out of its wait (a TRIGGERED tip fired, a GRABBED one's thing taken in a hand: QC, vr_tips.qc):
// it is about what just happened, so it comes first, and the tip showing (another) fades now to make way for it. Not
// when it has been shown already (once-only): nothing would take its place.
void fired(int handle)
{
    const int     t  = tipCount + handle;
    const MapTip& mt = mapTips[static_cast<za::SizeT>(handle)];
    if (silent(&mt) || ((mt.flags & Repeat) == 0 && seen(seenKeyOf(t))))
    {
        return;
    }
    firedTip = t;
    if (showing.tip >= 0 && showing.tip != t && showing.until > realtime + 0.4)
    {
        Con_DPrintf("tips: \"%s\" makes way for \"%s\"\n", tipName(showing.tip), tipName(t));
        showing.until = realtime + 0.4;
    }
}

void clientParse(int subcmd)
{
    const int handle = MSG_ReadShort();
    MapTip&   mt     = clientTip(handle);

    switch (subcmd)
    {
        case QVR_SVC_TIP_MAKE:
            mt = MapTip{};
            break;
        case QVR_SVC_TIP_NAME:
            mt.name = MSG_ReadString();
            break;
        case QVR_SVC_TIP_TEXT:
            mt.text = MSG_ReadString();
            break;
        case QVR_SVC_TIP_POS:
            for (int i = 0; i < 3; i++)
            {
                mt.pos[i] = MSG_ReadCoord(cl.protocolflags);
            }
            break;
        case QVR_SVC_TIP_ENT:
            mt.ent = MSG_ReadShort();
            break;
        case QVR_SVC_TIP_DISTANCE:
            mt.distance = MSG_ReadFloat();
            break;
        case QVR_SVC_TIP_SIZE:
            mt.size = MSG_ReadFloat();
            break;
        case QVR_SVC_TIP_DELAY:
            mt.delay = MSG_ReadFloat();
            break;
        case QVR_SVC_TIP_FLAGS:
        {
            const bool wasWaiting = (mt.flags & Waiting) != 0;
            mt.flags              = MSG_ReadByte();
            if (wasWaiting && (mt.flags & Waiting) == 0)
            {
                mt.firedAt = realtime;
                fired(handle);
            }
            break;
        }
        default:
            Host_Error("svc_quakevr: bad tip command %d", subcmd);
    }
}

void placedAt(const glm::vec4& share)
{
    if (share.z > share.x)
    {
        showing.share = share;
    }
}

void frame()
{
    bool demo = false; // (the first seat's: only it has tips)
    seat::withLocalSeat(0, [&demo](const SeatCtx& ctx) { demo = !ctx.receivingLiveUpdates(); });
    // (Recording mode: no tips. Nor over a demo played back: they would count as seen.)
    if (vr_tips.value == 0.f || !connected() || recordingClean() || demo)
    {
        showing.tip   = -1;
        candidate.tip = -1;
        return;
    }
    const bool held = showing.tip >= 0 && viewTaken();
    if (held != za::exchange(showing.held, held) && showing.tip >= 0)
    {
        Con_DPrintf("tips: \"%s\" %s\n", tipName(showing.tip), held ? "out of the way" : "back");
    }
    if (!inGame() || held)
    {
        candidate.tip = -1;
        showing.start += realtime - showing.lastFrame; // (its time stands still meanwhile)
        showing.until += realtime - showing.lastFrame;
        showing.lastFrame = realtime;
        return;
    }
    if (pendingTest >= 0)
    {
        const int t = pendingTest;
        pendingTest = -1;
        Subject subject;
        if (t >= tipTotal())
        {
            return; // its map changed
        }
        if (bestFor(t, true, subject))
        {
            show(t, subject, false);
        }
        else
        {
            Con_Printf("vr_tips_test: nothing for \"%s\" in view\n", tipName(t));
        }
    }
    if (showing.tip >= 0)
    {
        drawShowing();
        return;
    }
    // A centre print up (the tutorial's welcome, a trigger's message): no new tip until it is gone, its delay counted
    // from then (the two never on show at once; the author, 2026-10-10). A view message (target_vr_message's, in the
    // middle of the view: vr_worldtext.cpp) likewise.
    if (SCR_CenterPrintShowing() || worldtext::viewMessageShowing())
    {
        if (!centerHeld)
        {
            Con_DPrintf("tips: held while a centre print is up (at %.1f)\n", cl.time);
        }
        centerHeld    = true;
        candidate.tip = -1;
        return;
    }
    if (centerHeld)
    {
        Con_DPrintf("tips: the centre print gone (at %.1f)\n", cl.time);
        centerHeld = false;
    }
    // Flat-screen play: not while a menu panel is used, and not one straight after another (a level's start); a fired
    // one is about what just happened.
    if (flatplay::active() &&
        (worldui::pointing() || (firedTip < 0 && realtime - showing.lastEnd < vr_tips_flat_gap.value)))
    {
        candidate.tip = -1;
        return;
    }
    // The first tip not shown yet whose subject is near and seen (a tip just fired before the others: fired()); it
    // shows once it has been so for its delay.
    if (firedTip >= tipTotal())
    {
        firedTip = -1; // (its map changed)
    }
    for (int k = -1; k < tipTotal(); k++)
    {
        const int t = k < 0 ? firedTip : k;
        if (t < 0 || (k >= 0 && t == firedTip))
        {
            continue;
        }
        MapTip* mt = mapTipOf(t);
        if (silent(mt))
        {
            continue;
        }
        if (mt && (mt->flags & Repeat) != 0)
        {
            if (mt->shownNear)
            {
                mt->shownNear = !outOfRange(*mt);
                continue;
            }
        }
        else if (seen(seenKeyOf(t)))
        {
            continue;
        }
        Subject subject;
        if (!firedYet(mt) || !bestFor(t, false, subject))
        {
            continue; // (a fired tip still in its delay holds no other back)
        }
        if (candidate.tip != t || candidate.ent != subject.ent)
        {
            candidate = {t, subject.ent, realtime};
        }
        if (realtime - candidate.since >= static_cast<double>(tipDelay(mt)))
        {
            candidate.tip = -1;
            show(t, subject, true);
        }
        return;
    }
    candidate.tip = -1;
}

void reset_f()
{
    loadSeen();
    seenList.keys.clear();
    saveSeen();
    showing.tip   = -1;
    candidate.tip = -1;
    Con_Printf("VR: every tip will show again\n");
}

// The tips named on the command line: a built-in one, or a map tip's tipname.
[[nodiscard]] int findTip(const char* name)
{
    for (int i = 0; i < tipCount; i++)
    {
        if (!q_strcasecmp(tips[i].name, name))
        {
            return i;
        }
    }
    for (int i = 0; i < tipTotal(); i++)
    {
        const MapTip* mt = mapTipOf(i);
        if (mt && !mt->name.empty() && !q_strcasecmp(mt->name.cStr(), name))
        {
            return i;
        }
    }
    if (name[0] == '#' && name[1] >= '0' && name[1] <= '9') // an unnamed map tip, by its place in the map's list
    {
        const int i = tipCount + Q_atoi(name + 1);
        return i < tipTotal() ? i : -1;
    }
    return -1;
}

// vr_tips_test list (Options > Tips > List This Map's Tips): every tip here, what it is about, and how it shows.
void listTips()
{
    Con_Printf("vr_tips_test: the tips here (vr_tips_test <name> shows one now):\n");
    for (int i = 0; i < tipCount; i++)
    {
        Con_Printf("  %s: built-in%s\n", tips[i].name, seen(seenKeyOf(i)) ? ", seen" : "");
    }
    for (int i = tipCount; i < tipTotal(); i++)
    {
        const MapTip& mt    = *mapTipOf(i);
        const char*   about = mt.ent == goneEntity ? "its entity is gone"
                              : mt.ent >= 0        ? va("follows entity %d", mt.ent)
                                                   : va("at %.0f %.0f %.0f", mt.pos.x, mt.pos.y, mt.pos.z);
        const char*   shown = (mt.flags & Repeat) != 0 ? ", repeats" : seen(seenKeyOf(i)) ? ", seen" : "";
        const char* delay = mt.delay >= 0.f ? va(", delay %g s", static_cast<double>(mt.delay)) : ""; // (its tip_delay)
        Con_Printf("  %s: %s, range %.0f%s%s%s%s%s%s%s\n",
                   mt.name.empty() ? va("#%d", i - tipCount) : mt.name.cStr(),
                   about,
                   rangeOf(mt.distance),
                   delay,
                   (mt.flags & Hologram) != 0 ? ", hologram" : "",
                   (mt.flags & AnyAngle) != 0 ? ", any angle" : "",
                   shown,
                   (mt.flags & Waiting) != 0 ? ", waiting for its trigger" : "",
                   (mt.flags & Off) != 0 ? ", off" : "",
                   (mt.flags & VrOnly) != 0 ? ", headset only" : "");
    }
}

// vr_tips_test shown: the tip up now and where its screen is: degrees from the middle of the view, or on a flat screen
// the part of the view it takes (tutorial_steps_test.sh).
void printShown()
{
    if (showing.tip < 0)
    {
        Con_Printf("tips: none up\n");
        return;
    }
    if (flatplay::active())
    {
        const glm::vec4 r = showing.share * 100.f;
        Con_Printf("tips: \"%s\" %s, %.0f to %.0f%% across and %.0f to %.0f%% down the view, %.1f s more%s\n",
                   tipName(showing.tip),
                   showing.held ? "out of the way" : "up",
                   r.x,
                   r.z,
                   r.y,
                   r.w,
                   showing.until - realtime,
                   showing.unread ? ", not yet counted as seen" : "");
        return;
    }
    const hands::State& s   = hands::current();
    const glm::vec3     to  = glm::normalize(showing.panel - s.head);
    const float         off = glm::degrees(glm::acos(CLAMP(-1.f, glm::dot(to, hands::forward(s.headAngles)), 1.f)));
    Con_Printf("tips: \"%s\" up, %.0f degrees from the view's middle, %.1f s more%s\n",
               tipName(showing.tip),
               off,
               showing.until - realtime,
               showing.unread ? ", not yet counted as seen" : "");
}

void test_f()
{
    int t = 0;
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shown"))
    {
        printShown();
        return;
    }
    if (Cmd_Argc() > 1)
    {
        t = findTip(Cmd_Argv(1));
        if (t < 0)
        {
            if (q_strcasecmp(Cmd_Argv(1), "list") != 0)
            {
                Con_Printf("vr_tips_test: no tip \"%s\"\n", Cmd_Argv(1));
            }
            listTips();
            return;
        }
    }
    if (!connected())
    {
        Con_Printf("vr_tips_test: in a game\n");
        return;
    }
    // What it is about, and how it stands against the settings now.
    const hands::State& head = hands::current();
    struct Near
    {
        int       ent;
        float     d;
        glm::vec3 point;
    };
    za::Vector<Near> nearby;
    if (MapTip* mt = mapTipOf(t))
    {
        if (mt->ent == goneEntity)
        {
            Con_Printf("vr_tips_test: %s followed an entity that is gone\n", tipName(t));
            return;
        }
        if (mt->ent >= 0)
        {
            const entity_t* e = liveEntity(mt->ent);
            if (!e)
            {
                Con_Printf("vr_tips_test: %s follows entity %d, which is not there\n", tipName(t), mt->ent);
                return;
            }
            nearby.pushBack({mt->ent, glm::distance(targetPoint(*e), head.head), targetPoint(*e)});
        }
        else
        {
            nearby.pushBack({0, glm::distance(mt->pos, head.head), mt->pos});
        }
    }
    else
    {
        for (int i = 1; i < cl.num_entities; i++)
        {
            // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): t < tipTotal: built-in when not a map tip
            if (const entity_t* e = entityFor(tips[t], i))
            {
                nearby.pushBack({i, glm::distance(targetPoint(*e), head.head), targetPoint(*e)});
            }
        }
    }
    za::stableSort(nearby.begin(), nearby.end(), [](const Near& a, const Near& b) { return a.d < b.d; });
    const float limit = rangeOf(mapTipOf(t) ? mapTipOf(t)->distance : 0.f);
    for (za::SizeT i = 0; i < nearby.size() && i < 3; i++)
    {
        const entity_t* e  = nearby[i].ent ? liveEntity(nearby[i].ent) : nullptr;
        const glm::vec3 to = glm::normalize(nearby[i].point - head.head);
        const float angle  = glm::degrees(glm::acos(CLAMP(-1.f, glm::dot(to, hands::forward(head.headAngles)), 1.f)));
        Con_Printf("vr_tips_test: %s %s: %.0f units (%s), %.0f degrees from the view (%s), %s\n",
                   tipName(t),
                   nearby[i].ent ? va("entity %d", nearby[i].ent) : "point",
                   nearby[i].d,
                   nearby[i].d <= limit ? "near enough" : "too far",
                   angle,
                   vr_tips_view_angle.value <= 0.f || angle <= vr_tips_view_angle.value ? "in view" : "out of view",
                   inSight(head.head, nearby[i].point, e) ? "in sight" : "hidden");
    }
    pendingTest = t; // (as the menu or the console closes)
    showing.tip = -1;
}

za::String shownTextOf(const char* name)
{
    for (int t = tipCount; t < tipTotal(); t++)
    {
        if (!q_strcasecmp(tipName(t), name))
        {
            return za::String{tipText(t)};
        }
    }
    return za::String{};
}

} // namespace qvr::tips
