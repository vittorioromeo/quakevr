#pragma once
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "vr_beastarmour.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_agarmor.hpp"
#include "vr_agarmor_internal.hpp"
#include "vr_armourdata.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "vr_hitmodel.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include <glm/common.hpp>
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::beastarmour::layout
{

using armourdata::Override;

constexpr int numSlots = agarmor::NumPieces;
// The slots' pieces, then their parts on other bones (a slot's later lines: the ogre's shins, the scrag's tail); at
// most 6 parts: the leather's 2 bones a junction within rig2::maxBones (32).
constexpr int maxParts   = numSlots + 6;
constexpr int maxAnchors = 10; // a piece's bone's vertices fitted (spread over the bone)
constexpr float shotBack = 64.f; // units: a shot's line from this far before its point (vr_agarmor.cpp shotBack, QC VR_AR_SHOT_BACK)
constexpr float shotOn       = 8.f; // ... to this far past it (past the guns' tolerance) ...
constexpr float shotPastSkin = 1.f; // ... cut this far past where it first crosses the skin
constexpr float pointReach   = 2.f; // units: a point this near a piece's box is on it (pieceAt)
constexpr int   maxEnts      = 256; // the pieces' entities drawn a frame at most
// The leather junctions (each piece's to the piece it joins: joinsOf):
constexpr int junctionCols = 12; // its columns round the line from one piece to the other (a column where both pieces have an edge)
constexpr float rimBand = 0.3f; // a piece's edge facing the other: its vertices this far (of its length along the line) from its end
constexpr float rimTuckIn   = 0.35f;      // units: the leather's ends this far in from the plates' edges ...
constexpr float rimTuckBack = 0.6f;       // ... and this far back under them
constexpr float junctionEnvelope = 0.35f; // its width, thickness and folds at full this far in from each end (of its length)
constexpr float skinFitGap      = 0.25f; // units off the skin: a junction's end where its piece isn't worn (broken off)
constexpr float skinFitLeast    = 0.4f;  // ... its end ring shrunk to at least this share of its size for it
constexpr float joinsTie        = 1.f;   // units: a limb's piece joins the lower slot of two this near alike
constexpr int   maxJunctions    = maxParts;
constexpr int   maxLeatherBones = 2 * maxJunctions; // (a bone each end: the piece's place, or its skin fit)
constexpr int   maxLeather      = 64;               // the junctions' entities drawn a frame at most (one a beast)
constexpr const char* tweakSuffix = "#tweak"; // "<piece model>#tweak": the piece scaled, stood off, tapered (makeModel)
constexpr const char* leatherSuffix = "#bridge"; // "<beast model>#bridge": its junctions (drawn from both sides: VR_AliasTwoSided)
constexpr const char* leatherSkins = "progs/vragarmor.mdl"; // (the humanoids' atlas: its leather block, vr_agarmor_bridge.cpp)

// A piece (k.slot[0, numSlots): slot i's), or a part of one on another bone (k.slot[numSlots, numParts): its `owner`'s;
// worn, hit, tweaked and broken with it).
struct Slot
{
    bool on{false};
    int  owner{-1};
    int  tweakPart{
        -1}; // a part with its own armour.txt part (beastarmour.txt's last word: the scrag's tail, the ogre's shins); -1 its slot's
    // Its bit of the worn mask (QC .vr_ar_mask: its pool, its hits, its break): its slot's, or a part with its own armour.txt
    // part a bit of its own past the ten slots (assignBits: the ogre's shins by side, the scrag's back half, each of his tail's
    // four segments: "scragtail"), worn with its slot (QC VR_AgArmor_Give) and broken alone (archive/ROUND26.md, "armourhits").
    int       bit{-1};
    char      bone[16]{};
    char      model[MAX_QPATH]{};
    glm::vec3 centre{0.f};
    // Its anchors only from its bone's vertices this far along the bone (rest pose: 0 its pivot, 1 its end;
    // beastarmour.txt's `anchors` line after the piece): the ogre's bracers ride the forearm's elbow end, not the
    // wrist's flesh that follows the hand (archive/ROUND26.md, "ogreplates").
    float anchorLo{-1e9f}, anchorHi{1e9f};
    // Resolved on first use (the monster's model and rig loaded): its bone, the bone's vertices fitted (.mdl order) and their
    // rest places; the piece model's triangles (its own space: as made, and with armour.txt's shape tweaks) and box.
    int                   boneIndex{-1};
    int                   numAnchors{0};
    int                   anchor[maxAnchors]{};
    glm::vec3             rest[maxAnchors]{};
    za::Vector<glm::vec3> made; // (as the model has them)
    za::Vector<glm::vec3> tris; // (tweaked: scale, stand-off, taper)
    glm::vec3             lo{0.f}, hi{0.f};
    glm::vec3             along{1.f, 0.f, 0.f}; // its bone's way in the rest pose (the taper's)
    float                 alongLo{0.f}, alongHi{1.f};
    // armour.txt's (refresh): the piece's, its junction's; whether its shape is tweaked (drawn as "<model>#tweak")
    Override                  tw, jt;
    bool                      shaped{false};
    char                      tweakedName[MAX_QPATH]{};
    [[nodiscard]] const char* drawnName() const
    {
        return shaped ? tweakedName : model;
    }
    qmodel_t* drawnModel{nullptr}; // (the tweaked model as last drawn: given back when the tweaks change)
    qmodel_t* cachedDrawn{nullptr};
    bool      cachedShaped{false};
    int       cachedNumSkins{1};
    int       joins{-1}; // the piece its junction joins (-1 none)
};

// A junction's leather, as made in the rest pose (its piece's and the joined piece's tweaks on them).
struct Junction
{
    int       child{-1}, parent{-1};
    int       first{0}, numVerts{0};
    int       firstIndex{0}, numIndexes{0};
    glm::vec3 endMid[2]{};          // its end rings' middles (the child's, the parent's)
    float     skinFit[2]{1.f, 1.f}; // ... shrunk this much round them to sit on the skin
    // (vr_beastarmour_info: its columns, the ends' mean radii, how far apart along the line from the child to the parent)
    int   cols{0};
    int   edges[2]{}; // (the columns each end's piece has an edge in, before `fill`)
    float radius[2]{};
    float along{0.f};
};

struct BeastarmourKind
{
    char                  model[MAX_QPATH]{};
    char                  twin[MAX_QPATH]{}; // (another model of the same vertices that wears it too: the armed ogre's)
    int                   group{0};
    int                   mask{0};
    Slot                  slot[maxParts];
    int                   numParts{numSlots};
    bool                  resolved{false};
    bool                  ok{false};
    za::Vector<glm::vec3> body; // its .mdl's vertices in the rest pose (the skin a broken piece's junction end sits on)
    // armour.txt as applied (refresh)
    int     gen{-1};
    za::U32 sig{0xffffffffu};
    // The junctions (made in refresh): their vertices (rest), normals, the share of the parent's end, which junction,
    // the atlas's place; the triangles.
    Junction                   junction[maxJunctions];
    int                        numJunctions{0};
    za::Vector<glm::vec3>      lp, ln;
    za::Vector<float>          lw, lu, lv;
    za::Vector<za::U8>         lj;
    za::Vector<unsigned short> lidx;
    qmodel_t*                  leather{nullptr}; // ("<model>#bridge" as last drawn)
    char                       leatherName[MAX_QPATH]{};
};

struct Placed
{
    glm::vec3 origin{0.f};
    glm::mat3 axes{1.f};
    float     scale{1.f};
    // The rest pose's places (armour.txt's move and turn on them) carried to now: restRot * x + restT (the junctions' bones)
    glm::mat3 restRot{1.f};
    glm::vec3 restT{0.f};
};


za::Vector<BeastarmourKind>& catalogue();
glm::vec3                    shaped(const Slot&, glm::vec3);
glm::vec3                    restOf(const Slot&, const glm::vec3&);
void                         shapeTris(Slot&);
za::U32                      hashLeather(const BeastarmourKind&);
BeastarmourKind*             kindOf(const char* name);
bool                         resolve(BeastarmourKind& k);
const char*                  debrisModel(BeastarmourKind& k, int code);
bool                         isPart(const BeastarmourKind&, int, int);
int                          splitOf(const BeastarmourKind&, int);
int                          bitOf(const Slot&);
const Slot*                  entryOf(const BeastarmourKind&, int, int);
void                         restPlaced(const Slot&, const glm::vec3&, const float*, float, Placed&);
void                         fitPlaced(const Slot&, const glm::vec3*, float, Placed&);
// The junctions' bones now (2 a junction: its piece's end, the joined piece's), as 3x4 matrices from the rest pose to the
// world less `base`: each end carried as its piece is placed; a piece not worn (broken off), its end shrunk onto the skin
// there; neither worn, or the junctions off, collapsed (not drawn). Returns the junctions drawn.
// `placeFn(slot, placed)`: where a piece is now (place's; placeClient's on a remote client).
template <class PlaceFn>
int junctionBonesBy(const BeastarmourKind& k, int pieces, const glm::vec3& base, float* out, PlaceFn&& placeFn)
{
    ZA_MEMSET(out, 0, sizeof(float) * 12u * static_cast<za::SizeT>(2 * k.numJunctions));
    int drawn = 0;
    for (int j = 0; j < k.numJunctions && vr_beastarmour_leather.value != 0.f; j++)
    {
        const Junction& jn      = k.junction[j];
        const bool      worn[2] = {((pieces >> bitOf(k.slot[jn.child])) & 1) != 0,
                                   ((pieces >> bitOf(k.slot[jn.parent])) & 1) != 0};
        Placed          pl[2];
        if ((!worn[0] && !worn[1]) || !placeFn(k.slot[jn.child], pl[0]) || !placeFn(k.slot[jn.parent], pl[1]))
        {
            continue;
        }
        drawn++;
        for (int e = 0; e < 2; e++)
        {
            // (worn: x -> restRot x + restT; broken off: x -> restRot (m + f (x - m)) + restT)
            const float     f = worn[e] ? 1.f : jn.skinFit[e];
            const glm::mat3 R = pl[e].restRot * f;
            const glm::vec3 t = pl[e].restT + pl[e].restRot * (jn.endMid[e] * (1.f - f)) - base;
            float*          m = out + (2 * j + e) * 12;
            for (int row = 0; row < 3; row++)
            {
                m[row * 4 + 0] = R[0][row];
                m[row * 4 + 1] = R[1][row];
                m[row * 4 + 2] = R[2][row];
                m[row * 4 + 3] = t[row];
            }
        }
    }
    return drawn;
}


// A borrowed placement query, valid only during the visitor. No VM data leaves the server.
struct Hosted;
struct Host
{
    void (&visit)(int num, za::FunctionRef<void(const Hosted*)>);
    BeastarmourKind* (&resolved)(const Hosted&);
    bool (&place)(const Hosted&, const Slot&, Placed&, const hitmodel::DrawnLerp*);
    bool (&beginSample)(int seat, int num, double time);
    void (&sample)(const Hosted&, const BeastarmourKind&, const Slot&, const Placed&, int, const hitmodel::DrawnLerp*);
};
void registerChecks();
} // namespace qvr::beastarmour::layout
