// vr_barrelmask.cpp -- each gun's barrel mask and its paint mode: see vr_barrelmask.hpp.

#include "vr_barrelmask.hpp"
#include "vr_meshorder.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "keys.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_posing.hpp"
#include "vr_imgui_qvk.hpp"
#include "vr_imgui.hpp"
#include "vr_weaponstudio.hpp"
#include "vr_studio_world.hpp"
#include "vr_seat.hpp"
#include "input.h"
#include "SDL_events.h"
#include "SDL_mouse.h"
#include "vr_backend.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_mem_reset.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_text3d.hpp"
#include "vr_toolpanel.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Container/Array.hpp"
#include "vr_api_render.h"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>


namespace qvr::barrelmask
{
namespace
{

using weapons::Key;
using Bits = za::Vector<za::U32>;

// A model's triangles in their saved .mdl order and its rest pose (pose
// 0) in its units, made once (again for a reloaded model).
struct Geometry
{
    const void*                   hdr{nullptr};
    za::Vector<int>               source; // GPU primitive -> saved triangle, empty for an unchanged mesh
    za::Vector<glm::vec3>         rest;   // per .mdl vertex
    za::Vector<za::Array<int, 3>> tris;   // their .mdl vertices
    za::Vector<glm::vec3>         centre; // each triangle's middle
};
ankerl::unordered_dense::map<const qmodel_t*, Geometry> geometries;

// A part's triangles' counterparts on its gun (the gun's triangle in the same place, -1 none), made once.
struct PartMap
{
    const void*     partHdr{nullptr};
    const void*     gunHdr{nullptr};
    za::Vector<int> gunTri;
};
struct PairKey
{
    const qmodel_t* drawn;
    const qmodel_t* gun;
    int             slot;
    bool            operator==(const PairKey& o) const
    {
        return drawn == o.drawn && gun == o.gun && slot == o.slot;
    }
};
struct PairHash
{
    using is_avalanching = void;
    [[nodiscard]] za::U64 operator()(const PairKey& k) const noexcept
    {
        const auto mix = [](za::U64 h, za::U64 v) { return (h ^ v) * 0x100000001B3ull; };
        return mix(mix(mix(0xCBF29CE484222325ull, reinterpret_cast<za::U64>(k.drawn)), reinterpret_cast<za::U64>(k.gun)),
                   static_cast<za::U64>(k.slot));
    }
};
ankerl::unordered_dense::map<PairKey, PartMap, PairHash> partMaps;

// A drawn model's bits for a slot's mask, written to the GPU buffer at `first` (words).
struct Uploaded
{
    unsigned    generation{0};
    const void* drawnHdr{nullptr};
    int         first{-1}; // -1: no mask
};
ankerl::unordered_dense::map<PairKey, Uploaded, PairHash> uploaded;

void forgetModels()
{
    geometries.clear();
    partMaps.clear();
    uploaded.clear();
}
mem::Reset barrelmaskModelSlotsReset{"barrelmask", mem::ResetEvent::ModelSlots, mem::ResetPhase::State, &forgetModels};

constexpr int bufferWords = 1 << 15; // (128 KB; written from the start again when full)
qvk_buffer    buffer{};
int           bufferUsed = 0;

constexpr char sextets[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

[[nodiscard]] int sextetOf(char c)
{
    const char* at = ZA_STRCHR(sextets, c);
    return c && at ? static_cast<int>(at - sextets) : -1;
}

[[nodiscard]] const aliashdr_t* aliasOf(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return nullptr;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    return hdr && hdr->poseverttype == aliashdr_t::PV_QUAKE1 && !hdr->nextsurface && hdr->numposes > 0 ? hdr : nullptr;
}

[[nodiscard]] const Geometry* geometryOf(const qmodel_t* model)
{
    const aliashdr_t* hdr = aliasOf(model);
    if (!hdr)
    {
        return nullptr;
    }
    Geometry& g = geometries[model];
    if (g.hdr == hdr)
    {
        return &g;
    }
    g                 = Geometry{};
    g.hdr             = hdr;
    const auto* base  = reinterpret_cast<const byte*>(hdr);
    const auto* poses = reinterpret_cast<const trivertx_t*>(base + hdr->vertexes);
    g.rest.reserve(static_cast<za::SizeT>(hdr->numverts));
    g.tris.reserve(static_cast<za::SizeT>(hdr->numindexes / 3));
    g.centre.reserve(static_cast<za::SizeT>(hdr->numindexes / 3));
    for (int v = 0; v < hdr->numverts; v++)
    {
        g.rest.pushBack(glm::vec3{poses[v].v[0] * hdr->scale[0] + hdr->scale_origin[0],
                                  poses[v].v[1] * hdr->scale[1] + hdr->scale_origin[1],
                                  poses[v].v[2] * hdr->scale[2] + hdr->scale_origin[2]});
    }
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    meshorder::sourceTriangles(indexes, hdr->numindexes, hdr->numverts_vbo, g.source);
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        za::Array<int, 3> t{};
        glm::vec3         c{0.f};
        for (int k = 0; k < 3; k++)
        {
            t[k] = za::min(static_cast<int>(mesh[indexes[i + k]].vertindex), hdr->numverts - 1);
            c += g.rest[static_cast<za::SizeT>(t[k])] / 3.f;
        }
        g.tris.pushBack(t);
        g.centre.pushBack(c);
    }
    return &g;
}

// Mask text -> bits (false: none, or for another model: its triangle count differs).
[[nodiscard]] bool barrelmaskParse(const char* text, int numtris, Bits& bits)
{
    const char* colon = text ? ZA_STRCHR(text, ':') : nullptr;
    if (!colon || numtris <= 0 || Q_atoi(text) != numtris)
    {
        return false;
    }
    bits.clear();
    bits.resize(static_cast<za::SizeT>((numtris + 31) / 32), 0u);
    int bit = 0;
    for (const char* c = colon + 1; *c && bit < numtris; c++)
    {
        const int v = sextetOf(*c);
        if (v < 0)
        {
            return false;
        }
        for (int k = 0; k < 6 && bit < numtris; k++, bit++)
        {
            bits[static_cast<za::SizeT>(bit >> 5)] |= (v >> k & 1) ? 1u << (bit & 31) : 0u;
        }
    }
    return true;
}

[[nodiscard]] za::String encode(const Bits& bits, int numtris)
{
    za::String out = va("%d:", numtris);
    for (int bit = 0; bit < numtris; bit += 6)
    {
        int v = 0;
        for (int k = 0; k < 6 && bit + k < numtris; k++)
        {
            v |= (bits[static_cast<za::SizeT>((bit + k) >> 5)] >> ((bit + k) & 31) & 1u) ? 1 << k : 0;
        }
        out += sextets[v];
    }
    return out;
}

[[nodiscard]] bool bitOf(const Bits& bits, int t)
{
    return t >= 0 && (bits[static_cast<za::SizeT>(t >> 5)] >> (t & 31) & 1u) != 0u;
}

void setBit(Bits& bits, int t, bool on)
{
    za::U32& w = bits[static_cast<za::SizeT>(t >> 5)];
    w          = on ? (w | 1u << (t & 31)) : (w & ~(1u << (t & 31)));
}

// The cvar holding slot `slot`'s mask (its owner's, if it inherits it).
[[nodiscard]] cvar_t* maskVar(int slot)
{
    return slot >= 0 ? weapons::cvar(weapons::ownerSlot(slot, Key::GunfxBarrelMask), Key::GunfxBarrelMask) : nullptr;
}

// Slot `slot`'s mask on its gun model `gun` (false: none).
[[nodiscard]] bool slotMask(int slot, const qmodel_t* gun, Bits& bits)
{
    const Geometry* g   = geometryOf(gun);
    const cvar_t*   var = maskVar(slot);
    return g && var && barrelmaskParse(var->string, static_cast<int>(g->tris.size()), bits);
}

// Each of `part`'s triangles' counterpart on `gun` (the gun's triangle whose middle is nearest its middle, within a unit).
[[nodiscard]] const za::Vector<int>* partMap(const qmodel_t* part, const qmodel_t* gun)
{
    const Geometry* p = geometryOf(part);
    const Geometry* g = geometryOf(gun);
    if (!p || !g)
    {
        return nullptr;
    }
    PartMap& m = partMaps[PairKey{part, gun, -1}];
    if (m.partHdr == p->hdr && m.gunHdr == g->hdr)
    {
        return &m.gunTri;
    }
    m = PartMap{p->hdr, g->hdr, {}};
    for (const glm::vec3& c : p->centre)
    {
        int   best  = -1;
        float bestD = 1.f;
        for (za::SizeT t = 0; t < g->centre.size(); t++)
        {
            const glm::vec3 d  = g->centre[t] - c;
            const float     dd = za::fabs(d.x) + za::fabs(d.y) + za::fabs(d.z);
            if (dd < bestD)
            {
                bestD = dd;
                best  = static_cast<int>(t);
                if (dd < 1e-3f)
                {
                    break;
                }
            }
        }
        m.gunTri.pushBack(best);
    }
    return &m.gunTri;
}

// Only the GPU copy uses the cache-optimized order. Part matching, saved masks
// and both editors use the original triangles, independent of the renderer.
Bits drawBits(const Geometry& g, const Bits& gun, const za::Vector<int>* part)
{
    Bits result;
    result.resize((g.tris.size() + 31) / 32, 0u);
    for (za::SizeT i = 0; i < g.tris.size(); ++i)
    {
        const int t = g.source.empty() ? static_cast<int>(i) : g.source[i];
        if (bitOf(gun, part ? (*part)[static_cast<za::SizeT>(t)] : t))
            setBit(result, static_cast<int>(i), true);
    }
    return result;
}

// The paint mode's session.
enum PanelButton
{
    BtnUndo,
    BtnClear,
    BtnPremarked,
    BtnCancel,
    BtnDone,
    BtnCount
};

constexpr float PANEL_DISTANCE = 0.55f; // metres ahead of the eyes
constexpr float PANEL_DROP     = 0.32f; // metres below them
constexpr float BUTTON_WIDTH   = 0.17f; // metres
constexpr float BUTTON_HEIGHT  = 0.055f;
constexpr float BUTTON_GAP     = 0.015f;
constexpr float BUTTON_DEPTH   = 0.08f;
constexpr float BRUSH_MIN      = 0.3f; // model units
constexpr float BRUSH_MAX      = 8.f;
constexpr float BRUSH_DEFAULT  = 1.2f;
constexpr float RAY_REACH      = 120.f; // units: the other hand points at the gun from at most this far
constexpr int   UNDO_MAX       = 48;

struct Preview
{
    qvk_image           tex{};
    za::Vector<int>     face;
    za::Vector<za::U8>  shade;
    za::Vector<za::U32> pixels;
    int                 w{}, h{}, drag{}, radius{}, hover{-1};
    float               yaw{}, pitch{}, zoom{1.f};
    glm::vec2           pan{0.f};
    bool                wire{true}, dirty{true};
    ImVec2              origin{};
};
struct Session
{
    bool             flat{};
    Preview          preview;
    bool             active{false};
    int              world{-1};
    int              returnPage{-1};
    int              hand{HAND_MAIN};
    int              slot{-1};
    const qmodel_t*  gun{nullptr};
    za::String       entry; // the mask's text on entering (Cancel)
    Bits             bits;  // the mask as painted
    int              numtris{0};
    za::Vector<Bits> undo;
    float            brush{BRUSH_DEFAULT};
    bool             hit{false};
    glm::vec3        hitModel{0.f}; // where the ray meets the gun (its model units)
    glm::vec3        hitNormal{0.f};
    int              stroke{0};           // 1 painting (trigger), -1 erasing (grip), 0 neither
    bool             strokeUndone{false}; // (the stroke's undo step taken)
    int              hoverButton[HAND_COUNT]{-1, -1};
    bool             eaten[HAND_COUNT][6]{};
    glm::vec3        panelAt{0.f}, panelRight{0.f}, panelUp{0.f}, panelNormal{0.f};
    float            panelYaw{0.f};
    za::String       feedback;
    double           feedbackUntil{0.0};
};
Session ses;

[[nodiscard]] int otherHand()
{
    return ses.hand == HAND_MAIN ? HAND_OFF : HAND_MAIN;
}

void barrelmaskSay(const za::String& text)
{
    toolpanel::say(ses.feedback, ses.feedbackUntil, "Paint Barrel Mask", text, 3.0);
}

[[nodiscard]] int countBits(const Bits& bits)
{
    int n = 0;
    for (za::U32 w : bits)
    {
        for (; w; w &= w - 1u)
        {
            n++;
        }
    }
    return n;
}

// The painted mask to its key (each change at once: the glow shows it).
void store()
{
    ses.preview.dirty = true;
    if (cvar_t* var = maskVar(ses.slot))
    {
        Cvar_SetQuick(var, encode(ses.bits, ses.numtris).cStr());
    }
}

void pushUndo()
{
    toolpanel::pushUndo(ses.undo, UNDO_MAX, Bits{ses.bits});
}

// The triangles with a corner within the brush of `at` (model units) painted (`on`) or erased; how many changed.
int brushAt(const glm::vec3& at, float radius, bool on)
{
    const Geometry* g = geometryOf(ses.gun);
    if (!g)
    {
        return 0;
    }
    int changed = 0;
    for (za::SizeT t = 0; t < g->tris.size(); t++)
    {
        bool in = false;
        for (int k = 0; k < 3 && !in; k++)
        {
            in = glm::length(g->rest[static_cast<za::SizeT>(g->tris[t][k])] - at) <= radius;
        }
        if (in && bitOf(ses.bits, static_cast<int>(t)) != on)
        {
            setBit(ses.bits, static_cast<int>(t), on);
            changed++;
        }
    }
    return changed;
}

// Where the other hand's ray meets the gun's rest pose (its model units), the nearest triangle hit.
void aimFrame(const hands::State& s)
{
    ses.hit           = false;
    const Geometry* g = geometryOf(ses.gun);
    glm::vec3       o, e;
    const int       other = otherHand();
    const glm::vec3 from = s.pos[other], to = from + hands::forward(s.aimRot[other]) * RAY_REACH;
    if (!g || !view::gunFromWorld(ses.hand, from, o) || !view::gunFromWorld(ses.hand, to, e))
    {
        return;
    }
    const glm::vec3 d    = e - o;
    float           best = 1.f;
    for (za::SizeT t = 0; t < g->tris.size(); t++)
    {
        const glm::vec3 a  = g->rest[static_cast<za::SizeT>(g->tris[t][0])],
                        b  = g->rest[static_cast<za::SizeT>(g->tris[t][1])],
                        c  = g->rest[static_cast<za::SizeT>(g->tris[t][2])];
        const glm::vec3 e1 = b - a, e2 = c - a, p = glm::cross(d, e2);
        const float     det = glm::dot(e1, p);
        if (za::fabs(det) < 1e-9f)
        {
            continue;
        }
        const glm::vec3 q = o - a;
        const float     u = glm::dot(q, p) / det;
        const glm::vec3 r = glm::cross(q, e1);
        const float     v = glm::dot(d, r) / det, k = glm::dot(e2, r) / det;
        if (u < 0.f || v < 0.f || u + v > 1.f || k < 0.f || k >= best)
        {
            continue;
        }
        best          = k;
        ses.hit       = true;
        ses.hitModel  = o + d * k;
        ses.hitNormal = glm::normalize(glm::cross(e1, e2));
    }
}

void strokeFrame()
{
    if (ses.stroke == 0 || !ses.hit)
    {
        return;
    }
    const Bits before{ses.bits};
    if (brushAt(ses.hitModel, ses.brush, ses.stroke > 0) > 0)
    {
        if (!ses.strokeUndone)
        {
            toolpanel::pushUndo(ses.undo, UNDO_MAX, Bits{before});
            ses.strokeUndone = true;
        }
        store();
        haptics::pulse(otherHand(), 0.01f, 0.2f);
    }
}

void undo()
{
    if (ses.undo.empty())
    {
        barrelmaskSay("nothing to undo");
        return;
    }
    ses.bits = ses.undo.back();
    ses.undo.popBack();
    store();
    barrelmaskSay("undone");
}

void clearMask()
{
    pushUndo();
    for (za::U32& w : ses.bits)
    {
        w = 0u;
    }
    store();
    barrelmaskSay("cleared: paint the barrel");
}

// The shipped mask (weapons.txt's: the key's default).
void premarked()
{
    pushUndo();
    const cvar_t* var = maskVar(ses.slot);
    Bits          shipped;
    if (var && barrelmaskParse(var->default_string, ses.numtris, shipped))
    {
        ses.bits = shipped;
        barrelmaskSay("the pre-marked barrel");
    }
    else
    {
        for (za::U32& w : ses.bits)
        {
            w = 0u;
        }
        barrelmaskSay("no pre-marked barrel for this gun: cleared");
    }
    store();
}

void press(int b)
{
    switch (b)
    {
        case BtnUndo:
            undo();
            break;
        case BtnClear:
            clearMask();
            break;
        case BtnPremarked:
            premarked();
            break;
        case BtnCancel:
            finish(false);
            break;
        case BtnDone:
            finish(true);
            break;
        default:
            break;
    }
}

[[nodiscard]] const char* buttonLabel(int b)
{
    switch (b)
    {
        case BtnUndo:
            return "Undo";
        case BtnClear:
            return "Clear";
        case BtnPremarked:
            return "Pre-marked";
        case BtnCancel:
            return "Cancel";
        default:
            return "Done";
    }
}

constexpr toolpanel::Grid buttonGrid{BUTTON_WIDTH, BUTTON_HEIGHT, BUTTON_GAP, BUTTON_DEPTH};

[[nodiscard]] toolpanel::Frame buttonFrame()
{
    return toolpanel::Frame{ses.panelAt, ses.panelRight, ses.panelUp, ses.panelNormal};
}

[[nodiscard]] glm::vec3 buttonAt(int b)
{
    const float col = static_cast<float>(b % 3 - 1), row = static_cast<float>(b / 3);
    return toolpanel::buttonCentre(buttonFrame(), buttonGrid, col, 0.5f - row);
}

[[nodiscard]] int buttonAtHand(const glm::vec3& p)
{
    return toolpanel::buttonUnder(buttonFrame(), buttonGrid, BtnCount, p, buttonAt, [](int) { return true; });
}

void placePanel(const hands::State& s)
{
    const float m2u = units::metresToUnits();
    glm::vec3   fwd, right, up;
    hands::angleVectors({0.f, s.headAngles.y, 0.f}, fwd, right, up);
    ses.panelAt     = s.head + fwd * (PANEL_DISTANCE * m2u) - up * (PANEL_DROP * m2u);
    ses.panelRight  = right;
    ses.panelUp     = up;
    ses.panelNormal = -fwd;
    ses.panelYaw    = s.headAngles.y;
}

void drawPanel()
{
    const float     m2u = units::metresToUnits();
    const glm::vec3 angles{0.f, ses.panelYaw, 0.f};
    for (int b = 0; b < BtnCount; b++)
    {
        const glm::vec3 at      = buttonAt(b);
        const bool      hovered = ses.hoverButton[HAND_OFF] == b || ses.hoverButton[HAND_MAIN] == b;
        const glm::vec4 color   = hovered ? glm::vec4{1.f, 0.85f, 0.15f, 1.f} : glm::vec4{0.5f, 0.7f, 1.f, 0.8f};
        const glm::vec3 r = ses.panelRight * (BUTTON_WIDTH * 0.5f * m2u), u = ses.panelUp * (BUTTON_HEIGHT * 0.5f * m2u);
        const glm::vec3 back = at - ses.panelNormal * 0.15f;
        const glm::vec4 face = hovered ? glm::vec4{0.35f, 0.3f, 0.05f, 0.85f} : glm::vec4{0.04f, 0.06f, 0.1f, 0.8f};
        lines::triangle(back - r - u, back + r - u, back + r + u, face);
        lines::triangle(back - r - u, back + r + u, back - r + u, face);
        const glm::vec3 c[4] = {at - r - u, at + r - u, at + r + u, at - r + u};
        for (int i = 0; i < 4; i++)
        {
            (hovered ? lines::glow : lines::line)(c[i], c[(i + 1) % 4], hovered ? 0.25f : 0.12f, color, color);
        }
        const float scale = za::min(BUTTON_WIDTH * 0.85f * m2u / (8.f * 11.f), BUTTON_HEIGHT * 0.55f * m2u / 8.f);
        text3d::queue(buttonLabel(b), at, angles, text3d::Align::Centre, scale);
    }
    const cvar_t* id   = weapons::cvar(ses.slot, Key::ID);
    za::String    text = va("PAINT BARREL MASK (slot %d: %s)", ses.slot + 1, id ? COM_SkipPath(id->string) : "?");
    text += va("\n%d of %d triangles marked; brush %.1f", countBits(ses.bits), ses.numtris, static_cast<double>(ses.brush));
    text += "\npoint the other hand at the gun:";
    text += "\ntrigger paints, grip erases, stick sizes";
    text += "\nbutton: touch it, pull the trigger";
    text += "\nB/Y: undo     menu button: done";
    int lineCount = 6;
    if (realtime < ses.feedbackUntil)
    {
        text += "\n" + ses.feedback;
        lineCount++;
    }
    constexpr float HINT_SCALE = 0.05f;
    const float     half       = 8.f * HINT_SCALE * (static_cast<float>(lineCount) * 0.5f + 0.4f);
    const float     top        = (BUTTON_HEIGHT * 1.5f + BUTTON_GAP * 0.5f + 0.02f) * m2u;
    text3d::queueOverlay(text, ses.panelAt + ses.panelUp * (top + half), angles, HINT_SCALE);
}

// The ray from the other hand and the brush's ring where it meets the gun (cyan painting, red erasing).
void drawBrush(const hands::State& s)
{
    const int       other  = otherHand();
    const glm::vec4 colour = ses.stroke < 0 ? glm::vec4{1.f, 0.3f, 0.25f, 0.95f} : glm::vec4{0.3f, 0.95f, 1.f, 0.95f};
    glm::vec3       hitWorld;
    if (!ses.hit || !view::gunToWorld(ses.hand, ses.hitModel, hitWorld))
    {
        lines::line(s.pos[other],
                    s.pos[other] + hands::forward(s.aimRot[other]) * 24.f,
                    0.1f,
                    colour,
                    glm::vec4{colour.r, colour.g, colour.b, 0.f});
        return;
    }
    lines::line(s.pos[other], hitWorld, 0.08f, glm::vec4{colour.r, colour.g, colour.b, 0.3f}, colour);
    glm::vec3 u              = glm::cross(ses.hitNormal, glm::vec3{0.f, 0.f, 1.f});
    u                        = glm::length(u) < 1e-3f ? glm::vec3{1.f, 0.f, 0.f} : glm::normalize(u);
    const glm::vec3 v        = glm::cross(ses.hitNormal, u);
    constexpr int   segments = 20;
    glm::vec3       prev{0.f};
    for (int i = 0; i <= segments; i++)
    {
        const float a = static_cast<float>(i) * 6.2831853f / segments;
        glm::vec3   p;
        if (!view::gunToWorld(ses.hand,
                              ses.hitModel + ses.hitNormal * 0.05f + (u * ZA_MATH_COSF(a) + v * ZA_MATH_SINF(a)) * ses.brush,
                              p))
        {
            return;
        }
        if (i > 0)
        {
            lines::line(prev, p, 0.06f, colour, colour);
        }
        prev = p;
    }
}

void hoverFrame(const hands::State& s)
{
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const int b = buttonAtHand(s.pos[h]);
        if (b != ses.hoverButton[h] && b >= 0)
        {
            haptics::pulse(h, 0.015f, 0.25f);
        }
        ses.hoverButton[h] = b;
    }
}

// vr_barrelpaint [main|off]: enters it on that hand's gun (default: the main hand's).
void start_f()
{
    const bool off = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "off");
    (void)start(off ? HAND_OFF : HAND_MAIN, -1);
}

// vr_barrelpaint_press <index>: presses panel button `index` (0 Undo, 1 Clear, 2 Pre-marked, 3 Cancel, 4 Done).
void press_f()
{
    if (ses.active && Cmd_Argc() > 1)
    {
        press(Q_atoi(Cmd_Argv(1)));
    }
}

// vr_barrelpaint_brush <x> <y> <z> <radius> [0: erase]: a brush stroke at that point of the gun (its model units), as
// the trigger (the grip) there (a test aid).
void brush_f()
{
    if (!ses.active || Cmd_Argc() < 5)
    {
        Con_Printf("vr_barrelpaint_brush: not painting (vr_barrelpaint), or: x y z radius [0: erase]\n");
        return;
    }
    const glm::vec3 at{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
    const bool      on = Cmd_Argc() < 6 || Q_atoi(Cmd_Argv(5)) != 0;
    pushUndo();
    const int changed = brushAt(at, static_cast<float>(Q_atof(Cmd_Argv(4))), on);
    store();
    Con_Printf("barrelpaint brush %s %d triangles, %d marked\n", on ? "painted" : "erased", changed, countBits(ses.bits));
}

// vr_barrelmask_report <slot (1..)> [x0 y0 z0 x1 y1 z1 [part <model>]]: the slot's mask on its gun model (its marked
// triangles, their box in the model's units) and of those whose middle is in the box given, how many are marked; and
// likewise of a part drawn in the gun's place, its triangles marked through the gun's.
void barrelmaskReport_f()
{
    const int     slot = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) - 1 : weapons::heldSlot(HAND_MAIN);
    const cvar_t* id   = slot >= 0 ? weapons::cvar(slot, Key::ID) : nullptr;
    za::String    name = id ? id->string : "";
    if (const char* hash = ZA_STRCHR(name.cStr(), '#'))
    {
        name = za::String{name.cStr(), static_cast<za::SizeT>(hash - name.cStr())};
    }
    const qmodel_t* gun = name.empty() ? nullptr : Mod_ForName(name.cStr(), false);
    const Geometry* g   = gun ? geometryOf(gun) : nullptr;
    Bits            bits;
    if (!g)
    {
        Con_Printf("barrelmask slot %d: no gun model\n", slot + 1);
        return;
    }
    const bool has = slotMask(slot, gun, bits);
    if (has)
    {
        const auto* hdr = aliasOf(gun);
        const auto* src = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        za::Vector<unsigned short> gpu;
        gpu.assignRange(src, src + hdr->numindexes);
        VR_MeshOrder(gpu.data(), hdr->numindexes, hdr->numverts_vbo);
        const auto mask  = drawBits(*g, bits, nullptr);
        int        wrong = 0, missed = 0;
        for (za::SizeT i = 0; i < g->tris.size(); ++i)
        {
            const int t        = g->source.empty() ? static_cast<int>(i) : g->source[i];
            bool      mismatch = bitOf(mask, static_cast<int>(i)) != bitOf(bits, t);
            for (int j = 0; j < 3; ++j)
                mismatch |= gpu[3 * i + j] != src[3 * t + j];
            wrong += mismatch ? 1 : 0;
            missed += bitOf(bits, t) && !bitOf(bits, static_cast<int>(i)) ? 1 : 0;
        }
        Con_Printf("barrelmask draw slot %d: %d missed before remap, %d mismatches after\n", slot + 1, missed, wrong);
    }
    glm::vec3 lo{1e9f}, hi{-1e9f};
    int       marked = 0, inBox = 0, inBoxMarked = 0;
    glm::vec3 b0{-1e9f}, b1{1e9f};
    if (Cmd_Argc() >= 8)
    {
        b0 = glm::vec3{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
        b1 = glm::vec3{Q_atof(Cmd_Argv(5)), Q_atof(Cmd_Argv(6)), Q_atof(Cmd_Argv(7))};
    }
    for (za::SizeT t = 0; t < g->tris.size(); t++)
    {
        const bool       on = has && bitOf(bits, static_cast<int>(t));
        const glm::vec3& c  = g->centre[t];
        const bool       in = glm::all(glm::greaterThanEqual(c, b0)) && glm::all(glm::lessThanEqual(c, b1));
        inBox += in ? 1 : 0;
        inBoxMarked += in && on ? 1 : 0;
        if (on)
        {
            marked++;
            lo = glm::min(lo, c);
            hi = glm::max(hi, c);
        }
    }
    Con_Printf("barrelmask slot %d %s tris %d marked %d mask %d x %.1f..%.1f y %.1f..%.1f z %.1f..%.1f box %d marked %d\n",
               slot + 1,
               gun->name,
               static_cast<int>(g->tris.size()),
               marked,
               has ? 1 : 0,
               static_cast<double>(lo.x),
               static_cast<double>(hi.x),
               static_cast<double>(lo.y),
               static_cast<double>(hi.y),
               static_cast<double>(lo.z),
               static_cast<double>(hi.z),
               inBox,
               inBoxMarked);
    // A part drawn in the gun's place: its triangles marked through the gun's.
    const qmodel_t* part = Cmd_Argc() >= 10 && !q_strcasecmp(Cmd_Argv(8), "part") ? Mod_ForName(Cmd_Argv(9), false) : nullptr;
    const za::Vector<int>* map = part && has ? partMap(part, gun) : nullptr;
    if (map)
    {
        const Geometry* pg         = geometryOf(part);
        int             partMarked = 0, partBox = 0, partBoxMarked = 0, unmatched = 0;
        for (za::SizeT t = 0; t < map->size(); t++)
        {
            const bool       on = bitOf(bits, (*map)[t]);
            const glm::vec3& c  = pg->centre[t];
            const bool       in = glm::all(glm::greaterThanEqual(c, b0)) && glm::all(glm::lessThanEqual(c, b1));
            partMarked += on ? 1 : 0;
            partBox += in ? 1 : 0;
            partBoxMarked += in && on ? 1 : 0;
            unmatched += (*map)[t] < 0 ? 1 : 0;
        }
        Con_Printf("barrelmask part %s tris %d marked %d unmatched %d box %d marked %d\n",
                   part->name,
                   static_cast<int>(map->size()),
                   partMarked,
                   unmatched,
                   partBox,
                   partBoxMarked);
    }
}

// Orthographic rest-pose preview. Cache the frontmost triangle at each pixel so picking and
// painting agree even where the barrels overlap. Only camera changes require rasterization.
void rasterize(const Geometry& g, int w, int h)
{
    auto& p         = ses.preview;
    p.w             = w;
    p.h             = h;
    const auto size = static_cast<za::SizeT>(w * h);
    p.face.clear();
    p.face.resize(size, -1);
    p.shade.resize(size);
    p.pixels.resize(size);
    za::Vector<float> depth(size, -1e10f);
    glm::vec3         lo{1e9f}, hi{-1e9f};
    for (const auto& v : g.rest)
    {
        lo = glm::min(lo, v);
        hi = glm::max(hi, v);
    }
    const glm::vec3       right{za::cos(p.yaw), za::sin(p.yaw), 0.f};
    const glm::vec3       up{za::sin(p.yaw) * za::sin(p.pitch), -za::cos(p.yaw) * za::sin(p.pitch), za::cos(p.pitch)};
    const glm::vec3       view  = glm::cross(right, up);
    const float           scale = p.zoom * za::min(0.87f * w, 1.35f * h) / za::max(0.01f, glm::length(hi - lo));
    za::Vector<glm::vec3> screen;
    for (const auto& v : g.rest)
    {
        const auto d = v - (lo + hi) * 0.5f;
        screen.pushBack(glm::vec3{w * 0.5f + p.pan.x + scale * glm::dot(d, right),
                                  h * 0.5f + p.pan.y - scale * glm::dot(d, up),
                                  scale * glm::dot(d, view)});
    }
    for (za::SizeT t = 0; t < g.tris.size(); ++t)
    {
        const auto& tri = g.tris[t];
        const auto  a = screen[tri[0]], b = screen[tri[1]], c = screen[tri[2]];
        const auto  u = b - a, v = c - a, n = glm::cross(u, v);
        if (za::fabs(n.z) < 0.001f)
            continue;
        const auto  low = glm::min(glm::min(a, b), c), high = glm::max(glm::max(a, b), c);
        const int   x0 = za::max(0, static_cast<int>(low.x)), x1 = za::min(w - 1, static_cast<int>(high.x));
        const int   y0 = za::max(0, static_cast<int>(low.y)), y1 = za::min(h - 1, static_cast<int>(high.y));
        const float light = za::fabs(glm::dot(glm::normalize(n), glm::vec3{-0.32f, -0.58f, 0.74f}));
        const float edge  = 0.65f / za::fabs(n.z);
        const glm::vec3 widths = glm::vec3{glm::length(glm::vec2{v}), glm::length(glm::vec2{u}), glm::length(glm::vec2{v - u})} *
                                 edge;
        for (int y = y0; y <= y1; ++y)
            for (int x = x0; x <= x1; ++x)
            {
                const float dx = x + 0.5f - a.x, dy = y + 0.5f - a.y;
                const float r = (dx * v.y - dy * v.x) / n.z, s = (dy * u.x - dx * u.y) / n.z;
                if (r < 0 || s < 0 || r + s > 1.f)
                    continue;
                const auto  i = static_cast<za::SizeT>(y * w + x);
                const float z = a.z + r * u.z + s * v.z;
                if (z <= depth[i])
                    continue;
                depth[i]        = z;
                p.face[i]       = static_cast<int>(t);
                const bool line = p.wire && (r < widths.x || s < widths.y || 1 - r - s < widths.z);
                p.shade[i]      = static_cast<za::U8>((line ? 0.48f : 1.f) * (95.f + 155.f * light));
            }
    }
    p.dirty = true;
}

void paintCanvas(const Geometry& g)
{
    auto&      p   = ses.preview;
    const auto pos = ImGui::GetCursorScreenPos(), avail = ImGui::GetContentRegionAvail();
    const int  w = za::clamp(static_cast<int>(avail.x), 1, 2560), h = za::clamp(static_cast<int>(avail.y), 1, 1440);
    p.origin = pos;
    const ImVec2 end{pos.x + w, pos.y + h};
    ImGui::InvisibleButton("##gun",
                           {static_cast<float>(w), static_cast<float>(h)},
                           ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight |
                               ImGuiButtonFlags_MouseButtonMiddle);
    const auto& io = ImGui::GetIO();
    const int   mx = static_cast<int>(io.MousePos.x - pos.x), my = static_cast<int>(io.MousePos.y - pos.y);
    const bool  over = ImGui::IsItemHovered() && mx >= 0 && my >= 0 && mx < w && my < h;
    if (over && io.MouseWheel != 0.f)
    {
        const float     z = za::clamp(p.zoom * (1.f + 0.15f * io.MouseWheel), 0.25f, 16.f);
        const glm::vec2 mouse{mx - w * 0.5f, my - h * 0.5f};
        p.pan  = mouse + (p.pan - mouse) * (z / p.zoom);
        p.zoom = z;
        p.w    = 0;
    }
    if (ImGui::IsItemActive() && (ImGui::IsMouseClicked(0) || ImGui::IsMouseClicked(1) || ImGui::IsMouseClicked(2)))
    {
        p.drag = io.MouseDown[2] || (io.KeyAlt && io.MouseDown[0]) ? (io.KeyShift ? 3 : 2) : io.MouseDown[1] ? -1 : 1;
        ses.strokeUndone = false;
    }
    if (!ImGui::IsItemActive())
        p.drag = 0;
    if (p.drag >= 2 && (io.MouseDelta.x || io.MouseDelta.y))
    {
        if (p.drag == 3)
            p.pan += glm::vec2{io.MouseDelta.x, io.MouseDelta.y};
        else
        {
            p.yaw -= 0.012f * io.MouseDelta.x;
            p.pitch += 0.012f * io.MouseDelta.y;
        }
        p.w = 0;
    }
    if (p.w != w || p.h != h)
        rasterize(g, w, h);
    const int hit = over ? p.face[static_cast<za::SizeT>(my * w + mx)] : -1;
    if (over && (p.drag == 1 || p.drag == -1))
    {
        const bool on = p.drag > 0;
        const int  r  = p.radius;
        for (int y = za::max(0, my - r); y <= za::min(h - 1, my + r); ++y)
            for (int x = za::max(0, mx - r); x <= za::min(w - 1, mx + r); ++x)
            {
                if ((x - mx) * (x - mx) + (y - my) * (y - my) > r * r)
                    continue;
                const int t = p.face[static_cast<za::SizeT>(y * w + x)];
                if (t < 0 || bitOf(ses.bits, t) == on)
                    continue;
                if (!ses.strokeUndone)
                {
                    pushUndo();
                    ses.strokeUndone = true;
                }
                setBit(ses.bits, t, on);
                p.dirty = true;
            }
        if (p.dirty && ses.strokeUndone)
            store();
    }
    if (p.dirty || p.hover != hit)
    {
        for (za::SizeT i = 0; i < p.face.size(); ++i)
        {
            const int     t = p.face[i];
            const za::U32 s = p.shade[i];
            p.pixels[i]     = t < 0                ? 0xff1e1814u
                              : t == hit           ? 0xff459bffu
                              : bitOf(ses.bits, t) ? 0xff000000u | (s << 16) | (s << 8)
                                                   : 0xff000000u | s * 0x010101u;
        }
        const qvk_image_desc desc{.name = "barrel paint", .format = QVK_RGBA8, .width = w, .height = h};
        qvk_image_ensure(&p.tex, &desc);
        qvk_image_write(p.tex, 0, 0, {0, 0, w, h}, p.pixels.data(), 0);
        p.hover = hit;
        p.dirty = false;
    }
    auto* list = ImGui::GetWindowDrawList();
    list->AddImage(imgui::texture(p.tex), pos, end);
    if (over && p.radius > 0)
        list->AddCircle(io.MousePos, static_cast<float>(p.radius), IM_COL32_WHITE);
    if (hit >= 0)
        list->AddText({pos.x + 8, pos.y + 6},
                      IM_COL32_WHITE,
                      va("Triangle %d   %s", hit, bitOf(ses.bits, hit) ? "marked" : "unmarked"));
}

void flatWindow(const Geometry& g)
{
    auto&      p    = ses.preview;
    const auto size = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowSize({size.x * 0.9f, size.y * 0.86f}, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos({size.x * 0.5f, size.y * 0.5f}, ImGuiCond_FirstUseEver, {0.5f, 0.5f});
    bool open   = true;
    int  action = -1;
    if (ImGui::Begin("Paint Barrel Mask", &open, ImGuiWindowFlags_NoCollapse))
    {
        ImGui::TextColored({0.21f, 0.91f, 0.97f, 1.f},
                           "%s    %d / %d triangles marked",
                           ses.gun->name,
                           countBits(ses.bits),
                           ses.numtris);
        for (int i = 0; i < BtnCount; ++i)
        {
            if (i)
                ImGui::SameLine();
            if (ImGui::Button(buttonLabel(i)))
                action = i;
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset view"))
        {
            p.zoom = 1.f;
            p.yaw = p.pitch = 0.f;
            p.pan           = {};
            p.w             = 0;
        }
        ImGui::SetNextItemWidth(175.f);
        ImGui::SliderInt("Brush", &p.radius, 0, 50, p.radius ? "%d px" : "Single triangle", ImGuiSliderFlags_AlwaysClamp);
        ImGui::SameLine();
        if (ImGui::Checkbox("Edges", &p.wire))
            p.w = 0;
        ImGui::TextWrapped(
            "Left paints, right erases. Middle or Alt+left rotates. Shift+rotate pans. Wheel zooms. Z undoes.");
        paintCanvas(g);
    }
    ImGui::End();
    if (!open || ImGui::IsKeyPressed(ImGuiKey_Escape))
        action = BtnCancel;
    else if (ImGui::IsKeyPressed(ImGuiKey_Z))
        action = BtnUndo;
    if (action >= 0)
        press(action);
}

} // namespace

bool desktop()
{
    return ses.active && ses.flat;
}

static bool lostGun()
{
    return !active() || cls.state != ca_connected || weapons::heldModel(ses.hand) != ses.gun ||
           weapons::heldSlot(ses.hand) != ses.slot;
}

void clientFrame()
{
    if (!desktop())
        return;
    if (lostGun() || vrActive())
    {
        ses.returnPage = -1;
        finish(true);
        return;
    }
    const auto* g = geometryOf(ses.gun);
    if (!g || static_cast<int>(g->tris.size()) != ses.numtris)
    {
        finish(false);
        return;
    }
    imgui::setPanel({}, 0, 0, 1.f);
    imgui::want(true);
    if (!imgui::beginFrame())
        return;
    if (SDL_GetRelativeMouseMode())
        SDL_SetRelativeMouseMode(SDL_FALSE);
    if (SDL_ShowCursor(SDL_QUERY) != SDL_ENABLE)
        SDL_ShowCursor(SDL_ENABLE);
    flatWindow(*g);
}

void init()
{
    Cmd_AddCommand("vr_barrelpaint", start_f);
    Cmd_AddCommand("vr_barrelpaint_done", [] { finish(true); });
    Cmd_AddCommand("vr_barrelpaint_cancel", [] { finish(false); });
    Cmd_AddCommand("vr_barrelpaint_press", press_f);
    Cmd_AddCommand("vr_barrelpaint_brush", brush_f);
    // Feed the next frame a desktop click on a visible triangle, through ImGui like a real stroke.
    Cmd_AddCommand("vr_barrelpaint_mouse",
                   []
    {
        const auto& p = ses.preview;
        if (!desktop() || p.w <= 0 || Cmd_Argc() < 2)
            return;
        const int button = Q_atoi(Cmd_Argv(1));
        for (za::SizeT i = p.face.size() / 2; i < p.face.size(); ++i)
        {
            if (p.face[i] < 0)
                continue;
            const auto pixel = static_cast<int>(i);
            imgui::feedMouse(p.origin.x + pixel % p.w + 0.5f, p.origin.y + pixel / p.w + 0.5f, button == 1, 0.f, button == 2);
            break;
        }
    });
    Cmd_AddCommand("vr_barrelmask_report", barrelmaskReport_f);
}

float gpuMask(const qmodel_t* drawn, const qmodel_t* gun, int slot)
{
    if (!drawn || !gun || slot < 0)
    {
        return 0.f;
    }
    const aliashdr_t* hdr = aliasOf(drawn);
    if (!hdr)
    {
        return 0.f;
    }
    Uploaded& u = uploaded[PairKey{drawn, gun, slot}];
    if (u.generation == weapons::settingsGeneration() && u.drawnHdr == hdr)
    {
        return u.first >= 0 ? static_cast<float>(u.first + 1) : 0.f;
    }
    u.generation = weapons::settingsGeneration();
    u.drawnHdr   = hdr;
    u.first      = -1;
    Bits gunBits;
    if (!slotMask(slot, gun, gunBits))
    {
        return 0.f;
    }
    const auto* map  = drawn == gun ? nullptr : partMap(drawn, gun);
    const auto* geom = geometryOf(drawn);
    if (!geom || (drawn != gun && !map))
        return 0.f;
    const Bits bits  = drawBits(*geom, gunBits, map);
    const int  words = static_cast<int>(bits.size());
    if (words <= 0 || words > bufferWords)
    {
        return 0.f;
    }
    if (bufferUsed + words >
        bufferWords) // (full: another buffer, the others written again when next drawn: what this frame has drawn reads the old one)
    {
        qvk_buffer_destroy(&buffer);
        bufferUsed = 0;
        for (auto& [k, other] : uploaded)
        {
            other.generation = 0;
        }
        u.generation = weapons::settingsGeneration();
    }
    if (!buffer.id)
    {
        buffer = qvk_buffer_create("vr barrel masks", sizeof(za::U32) * bufferWords, nullptr);
    }
    qvk_buffer_write(buffer,
                     static_cast<uint32_t>(bufferUsed) * sizeof(za::U32),
                     bits.data(),
                     static_cast<uint32_t>(words) * sizeof(za::U32));
    u.first = bufferUsed;
    bufferUsed += words;
    return static_cast<float>(u.first + 1);
}

qvk_range words()
{
    // (what is used so far: the masks of the models drawn next are written behind it)
    return {buffer, 0, static_cast<uint32_t>(bufferUsed * static_cast<int>(sizeof(za::U32)))};
}

bool active()
{
    return ses.active && ses.world == worldGeneration();
}

bool painting(int hand)
{
    return active() && hand == ses.hand;
}

bool start(int hand, int returnPage)
{
    const auto refuse = [](const char* why)
    {
        Con_Printf("Paint Barrel Mask: %s\n", why);
        return false;
    };
    if (ses.active)
    {
        return false;
    }
    const bool flat = !vrActive();
    if (flat && (seat::devToolRefused("vr_barrelpaint") || !studio::canOpen("vr_barrelpaint") ||
                 weaponstudio::active() || imgui::wanted() || !imgui::ensure()))
        return refuse("use one desktop editor at a time in a local game");
    if (cls.state != ca_connected || !cl.worldmodel || (!flat && !hands::current().valid))
    {
        return refuse("start a map first");
    }
    const qmodel_t* gun  = weapons::heldModel(hand);
    const int       slot = weapons::heldSlot(hand);
    const Geometry* g    = slot >= 0 && slot != weapons::fistSlot() ? geometryOf(gun) : nullptr;
    if (!g || g->tris.empty())
    {
        return refuse(hand == HAND_MAIN ? "hold a gun in the main hand" : "hold a gun in the off hand");
    }
    if (posing::active())
    {
        posing::stop(false);
    }
    if (key_dest == key_menu)
    {
        menuui::backToGame(HAND_MAIN);
    }
    Cbuf_AddText("-attack\n-offhandattack\n");
    ses               = Session{};
    ses.active        = true;
    ses.world         = worldGeneration();
    ses.returnPage    = returnPage;
    ses.hand          = hand;
    ses.slot          = slot;
    ses.gun           = gun;
    ses.numtris       = static_cast<int>(g->tris.size());
    const cvar_t* var = maskVar(slot);
    ses.entry         = var ? var->string : "0";
    if (!slotMask(slot, gun, ses.bits))
    {
        ses.bits.clear();
        ses.bits.resize(static_cast<za::SizeT>((ses.numtris + 31) / 32), 0u);
    }
    ses.flat = flat;
    if (flat)
    {
        key_dest = key_game;
        IN_Activate();
    }
    else
        placePanel(hands::current());
    const cvar_t* id = weapons::cvar(slot, Key::ID);
    barrelmaskSay(va("started on %s (slot %d): %d triangles marked", id ? id->string : "?", slot + 1, countBits(ses.bits)));
    Con_Printf("Paint Barrel Mask: started on slot %d, %d of %d triangles marked\n", slot + 1, countBits(ses.bits), ses.numtris);
    menuui::uiSound(menuui::UiSound::Adjust);
    return true;
}

void finish(bool keep)
{
    if (!ses.active)
    {
        return;
    }
    if (!keep)
    {
        if (cvar_t* var = maskVar(ses.slot))
        {
            Cvar_SetQuick(var, ses.entry.cStr());
        }
    }
    if (ses.flat)
    {
        imgui::want(false);
        qvk_image_destroy(&ses.preview.tex);
        ses.preview = Preview{};
        IN_Activate();
    }
    const int page = ses.returnPage;
    ses.active     = false;
    ses.undo.clear();
    Con_Printf("Paint Barrel Mask: %s (slot %d: %d of %d triangles marked)\n",
               keep ? "done" : "cancelled, the mask put back",
               ses.slot + 1,
               keep ? countBits(ses.bits) : -1,
               ses.numtris);
    S_LocalSound(keep ? "misc/menu2.wav" : "misc/menu1.wav");
    if (page >= 0)
    {
        menu::reopen(page);
    }
}

bool button(int hand, posing::Button b, bool down)
{
    const int i = static_cast<int>(b);
    if (hand < 0 || hand >= HAND_COUNT || i < 0 || i >= 6)
    {
        return false;
    }
    if (!down)
    {
        const bool mine    = ses.eaten[hand][i];
        ses.eaten[hand][i] = false;
        if (mine && hand == otherHand() && (b == posing::Button::Trigger || b == posing::Button::Grip))
        {
            ses.stroke = 0;
        }
        return mine || (active() && b == posing::Button::Grip);
    }
    if (!active() || key_dest != key_game)
    {
        return false;
    }
    ses.eaten[hand][i] = true;
    switch (b)
    {
        case posing::Button::Trigger:
            if (ses.hoverButton[hand] >= 0)
            {
                haptics::pulse(hand, 0.03f, 0.5f);
                press(ses.hoverButton[hand]);
            }
            else if (hand == otherHand())
            {
                ses.stroke       = 1;
                ses.strokeUndone = false;
            }
            break;
        case posing::Button::Grip:
            if (hand == otherHand())
            {
                ses.stroke       = -1;
                ses.strokeUndone = false;
            }
            break;
        case posing::Button::Secondary:
            undo();
            break;
        case posing::Button::Menu:
            finish(true);
            break;
        default:
            break;
    }
    return true;
}

void sticks(const glm::vec2& off, const glm::vec2& main)
{
    if (!active())
    {
        return;
    }
    const float y = otherHand() == HAND_MAIN ? main.y : off.y;
    if (za::fabs(y) > 0.2f)
    {
        ses.brush = za::clamp(ses.brush * (1.f + y * 1.5f * static_cast<float>(host_frametime)), BRUSH_MIN, BRUSH_MAX);
    }
}

void frame()
{
    if (!ses.active || ses.flat)
    {
        return;
    }
    // Leaving with the map, the game, the headset, the menu opened, the gun gone from the hand (the changes kept).
    if (lostGun() || !vrActive() || key_dest == key_menu)
    {
        ses.returnPage = -1;
        finish(true);
        return;
    }
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return;
    }
    hoverFrame(s);
    aimFrame(s);
    strokeFrame();
    drawBrush(s);
    drawPanel();
}

} // namespace qvr::barrelmask

extern "C" qvk_range VR_BarrelMaskWords(void)
{
    return qvr::barrelmask::words();
}
