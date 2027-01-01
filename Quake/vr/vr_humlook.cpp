#include "vr_actor_tools.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_svstatus.hpp"
#include "vr_seat_observations.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_humlook_hosted.hpp"
// vr_humlook.cpp -- see vr_humlook.hpp.

#include "vr_humlook.hpp"
#include "q_types.h"

#include "vr_agarmor.hpp"
#include "vr_arm_models.hpp"
#include "vr_color.hpp"
#include "vr_api_host.h"
#include "vr_api_render.h"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_test.hpp"
#include "q_defs.h"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "zone.h"
#include "image.h"
#include "vr_engine_render.hpp"
#include "vr_files.hpp"
#include "vr_protocol.hpp"
#include "vr_monster_voices.hpp"
#include "vr_soundmix.hpp"
#include "q_sound.h"
#include "vr_testkit.hpp"
#include "tunables/vr_tunables_elite.hpp"
#include "tunables/vr_tunables_misc_c.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_mem.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <cstdio>
#include <cstdlib>

extern "C" byte* VR_AdArmedModelFile(const char* name, unsigned int* path_id); // (vr_monstermods.cpp)

namespace qvr::humlook
{
namespace
{
// The table's names: the rows (QC VR_AM_* order) and the categories (QC VR_HUM_CAT_*; 0 none).
// (dguard, dcrossbow: AD's death guard and crossbow knight, rows 4 and 5; archive/ROUND26.md, "texstudio")
constexpr const char* kindNames[] = {"grunt", "enforcer", "knight", "dknight", "dguard", "dcrossbow", "ogre"};
static_assert(countof(kindNames) == countof(hitreact_detail::armedRigs));
static_assert(countof(kindNames) == keyPack && countof(kindNames) <= maxKinds);
constexpr const char* categoryNames[] = {
    "none",
    "explosive",
    "energy",
    "flame",
    "poison",
    "shells",
    "nails",
    "melee",
    "own",
    "9",
    "10",
    "11",
    "12",
    "13",
    "14",
    "elite", // (catElite: an elite's clothes, whatever it holds; vr_humlook.hpp eliteBit)
};
static_assert(countof(categoryNames) == maxCategories && catElite == maxCategories - 1);
constexpr const char* partNames[] = {"clothes", "pack"};
// The masks' keys: a kind's body, or a worn pack (any kind's), or a player's body (clothhue).
constexpr const char* keyNames[] = {"grunt", "enforcer", "knight", "dknight", "dguard", "dcrossbow", "ogre", "pack", "player"};
static_assert(countof(keyNames) == numKeys);
// A texel's class names (Paint values; a palette row's class: none, clothes or pack).
constexpr const char* classNames[] = {"none", "clothes", "pack", "never"};

constexpr int bufferWords = 1 << 17; // the masks' buffer (512 KB: an enforcer's 576x384 skin takes 13824 words)

struct Table
{
    Spec specs[maxKinds][maxCategories][2];
    bool loaded{false};
    int  rows{0};
};
// seat-shared: the looks' table, loaded once
Table table;

struct MaskSet
{
    unsigned char rows[numKeys][16]{}; // each key's palette rows' classes (ClassNone, ClassClothes, ClassPack)
    // Flesh: its rows (never dyed by any class), and a texel of a dyed row left as it is where at least `nearShare` of
    // the texels within `nearRadius` are flesh (the highlights of arms and faces share the uniforms' tans: a grunt's).
    bool  flesh[16]{};
    float nearShare{0.35f};
    int   nearRadius{2};
    bool  loaded{false};
};

// The flesh round each texel (Skin::nearFlesh): its texels within the radius on the flesh's rows, over their count.
void markNearFlesh(Skin& s, const MaskSet& m)
{
    const int w = s.w, h = s.h, r = za::clamp(m.nearRadius, 0, 8);
    s.nearFlesh.clear();
    s.nearFlesh.resize(static_cast<za::SizeT>(w * h), 0);
    if (m.nearShare <= 0.f || m.nearShare > 1.f)
    {
        return;
    }
    // (a summed-area table of the flesh texels: each window counted in four reads)
    za::Vector<int> sum;
    sum.resize(static_cast<za::SizeT>((w + 1) * (h + 1)), 0);
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            const int f = m.flesh[s.texels[static_cast<za::SizeT>(y * w + x)] >> 4] ? 1 : 0;
            sum[static_cast<za::SizeT>((y + 1) * (w + 1) + x + 1)] = f + sum[static_cast<za::SizeT>(y * (w + 1) + x + 1)] +
                                                                     sum[static_cast<za::SizeT>((y + 1) * (w + 1) + x)] -
                                                                     sum[static_cast<za::SizeT>(y * (w + 1) + x)];
        }
    }
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            const int x0 = za::max(x - r, 0), x1 = za::min(x + r + 1, w), y0 = za::max(y - r, 0),
                      y1 = za::min(y + r + 1, h);
            const int n = sum[static_cast<za::SizeT>(y1 * (w + 1) + x1)] - sum[static_cast<za::SizeT>(y0 * (w + 1) + x1)] -
                          sum[static_cast<za::SizeT>(y1 * (w + 1) + x0)] + sum[static_cast<za::SizeT>(y0 * (w + 1) + x0)];
            s.nearFlesh[static_cast<za::SizeT>(
                y * w + x)] = static_cast<float>(n) >= m.nearShare * static_cast<float>((x1 - x0) * (y1 - y0)) ? 1 : 0;
        }
    }
}
// seat-shared: the masks' file, loaded once
MaskSet maskSet;
// seat-shared: the masks known (assets)
za::Vector<Skin> skins; // the masks known: read from the masks' file, or made for a drawn skin

// seat-shared: the GPU's copy of the masks
qvk_buffer buffer{};
// seat-shared: with buffer
int bufferUsed = 0;
// seat-shared: scratch text
char pathText[MAX_OSPATH];

// The client's: per entity, its elite marker as last drawn (eliteGlow with its light): the light it was drawn in and
// its strength's share by it (vr_humlook_info prints them; the tests' dark-against-lit check).
struct DrawnMarker
{
    float level{-1.f}; // (-1: not drawn with a light yet)
    float share{1.f};
};
// The client's: per entity, when its look's deadBit arrived (client time; its elite effects fade from then: eliteFade).
struct Death
{
    bool   dead{false};
    double at{0.0}; // (cl.time it arrived; a large negative: dead on arrival, faded already)
};

struct Appearance
{
    za::Vector<unsigned short> looks;
    za::Vector<DrawnMarker>    drawnMarkers;
    za::Vector<Death>          deaths;
    int                        numLooks{};
};
seat::PerSeat<Appearance, seat::Lifetime::Client, seat::Replication::Replicated> perView{"humanoid appearances"};
Appearance&                                                                      appearance()
{
    return perView.get(seat::currentCtx({}));
}

// vr_humlook_fadetest's state (the client frame steps it: testFrame).
struct FadeTest
{
    int            seat{};
    int            step{0};               // 0 idle, 1 waiting for three elites, 2 settling, 3 killed: sampling, 4 done
    int            elites[3]{};           // the bodies: [0] killed, [1] overkilled, [2] left alive
    double         t0{0.0};               // the client time of the step's start
    double         killedAt{0.0};         // the client time the two were killed
    float          full{0.f};             // a living elite's marker (its glow's brightest channel; pulse off)
    float          last[2]{};             // the two dead ones' last sample
    float          maxStep[2]{};          // ... the largest drop in one frame
    float          atHalf[2]{-1.f, -1.f}; // ... the sample nearest half the fade
    double         zeroAt[2]{-1.0, -1.0}; // ... the client time it first read 0 (after the kill)
    bool           rose[2]{};             // ... it rose again at some frame
    bool           aliveSteady{true};     // the living one at full throughout
    int            frames{0};
    int            plates{0}, platesLit{0}; // the killed one's plate entities, lit after its fade
    float          prevRows[2][4][4]{};     // the killed one's and the living one's dye rows, the frame before
    testkit::Tally tally;
};
FadeTest fadeTest; // seat-shared: one console test at a time, on the host's client

[[nodiscard]] int nameIndex(const char* name, const char* const* names, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (!q_strcasecmp(name, names[i]))
        {
            return i;
        }
    }
    char*      end = nullptr;
    const long v   = strtol(name, &end, 10); // (a number: a row or category the names don't have yet)
    return end && end != name && *end == '\0' ? static_cast<int>(v) : -1;
}

// The next line of `text` (cut there, its comment gone), or nullptr at the end.
[[nodiscard]] char* nextLine(char*& text)
{
    if (!text || !*text)
    {
        return nullptr;
    }
    char* line = text;
    char* next = ZA_STRCHR(line, '\n');
    if (next)
    {
        *next++ = '\0';
    }
    text       = next;
    char* hash = ZA_STRCHR(line, '#');
    if (hash)
    {
        *hash = '\0';
    }
    return line;
}

void loadTable()
{
    table        = Table{};
    table.loaded = true;
    char* data   = reinterpret_cast<char*>(COM_LoadMallocFile(tableName(), nullptr));
    if (!data)
    {
        Con_DPrintf("humlook: no %s (no recolours)\n", tableName());
        return;
    }
    char* cursor = data;
    int   lineNo = 0;
    while (char* line = nextLine(cursor))
    {
        lineNo++;
        char  kind[32], cat[32], part[32];
        float v[6];
        const int
            got = sscanf(line, "%31s %31s %31s %f %f %f %f %f %f", kind, cat, part, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]);
        if (got <= 0)
        {
            continue;
        }
        const int k = nameIndex(kind, kindNames, static_cast<int>(countof(kindNames)));
        const int c = nameIndex(cat, categoryNames, static_cast<int>(countof(categoryNames)));
        const int p = nameIndex(part, partNames, static_cast<int>(countof(partNames)));
        if (got != 9 || k < 0 || k >= maxKinds || c <= 0 || c >= maxCategories || p < 0 || p > 1)
        {
            Con_Warning("%s:%d: not a row (<type> <category> <part> r g b strength light tint)\n", tableName(), lineNo);
            continue;
        }
        Spec& s = table.specs[k][c][p];
        s.set   = true;
        for (int i = 0; i < 3; i++)
        {
            s.rgb[i] = za::clamp(v[i], 0.f, 1.f);
        }
        s.strength = za::clamp(v[3], 0.f, 1.f);
        s.light    = za::clamp(v[4], 0.f, 4.f);
        s.tint     = za::clamp(v[5], 0.f, 1.f);
        table.rows++;
    }
    free(data);
    Con_DPrintf("humlook: %d rows from %s\n", table.rows, tableName());
}

// "a-b" or "a": texel ranges into `paint` as `klass`.
void readRanges(const char* text, Skin& s, unsigned char klass)
{
    const int   n = s.w * s.h;
    const char* p = text;
    while (*p)
    {
        char*      end = nullptr;
        const long a   = strtol(p, &end, 10);
        if (end == p)
        {
            p++;
            continue;
        }
        long b = a;
        p      = end;
        if (*p == '-')
        {
            b = strtol(p + 1, &end, 10);
            p = end;
        }
        for (long t = za::max(a, 0L); t <= b && t < n; t++)
        {
            s.paint[static_cast<za::SizeT>(t)] = klass;
        }
    }
}

[[nodiscard]] Skin* findSkin(const char* model, int skin, int key)
{
    for (Skin& s : skins)
    {
        if (s.skin == skin && s.key == key && !q_strcasecmp(s.model.cStr(), model))
        {
            return &s;
        }
    }
    return nullptr;
}

[[nodiscard]] Skin& addSkin(const char* model, int skin, int key)
{
    Skin* s = findSkin(model, skin, key);
    if (s)
    {
        return *s;
    }
    skins.pushBack(Skin{});
    Skin& made = skins.back();
    made.model = za::String{model};
    made.skin  = skin;
    made.key   = key;
    return made;
}

void loadMasks()
{
    maskSet          = MaskSet{};
    maskSet.loaded   = true;
    maskSet.flesh[7] = true; // (Quake's peach row; a `flesh` line says otherwise)
    // (clothhue: a player's clothes, the colour map's shirt and trousers rows; a `rows player` line says otherwise)
    maskSet.rows[keyPlayer][1] = ClassClothes;
    maskSet.rows[keyPlayer][6] = ClassClothes;
    bool fleshRead             = false;
    skins.clear();
    if (buffer.id && qvk_buffer_used_this_frame(buffer))
    {
        qvk_buffer_destroy(&buffer);
    }
    bufferUsed = 0;
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(masksName(), nullptr));
    if (!data)
    {
        Con_DPrintf("humlook: no %s (no masks: nothing recoloured)\n", masksName());
        return;
    }
    char* cursor = data;
    int   lineNo = 0;
    while (char* line = nextLine(cursor))
    {
        lineNo++;
        char      what[16], a[MAX_QPATH], b[32] = "", c[32], d[32];
        int       used = 0;
        const int got  = sscanf(line, "%15s %63s %31s%n", what, a, b, &used);
        if (got < 2 || (got < 3 && q_strcasecmp(what, "flesh")))
        {
            continue;
        }
        if (!q_strcasecmp(what, "rows")) // rows <key> <class> <row>...: a key's palette rows of that class
        {
            const int key   = nameIndex(a, keyNames, numKeys);
            const int klass = nameIndex(b, classNames, 3);
            if (key < 0 || key >= numKeys || klass < 0)
            {
                Con_Warning("%s:%d: rows <grunt|enforcer|knight|dknight|pack> <none|clothes|pack> <row>...\n",
                            masksName(),
                            lineNo);
                continue;
            }
            for (const char* p = line + used; *p;)
            {
                char*      end = nullptr;
                const long r   = strtol(p, &end, 10);
                if (end == p)
                {
                    break;
                }
                p = end;
                if (r >= 0 && r < 16)
                {
                    maskSet.rows[key][r] = static_cast<unsigned char>(klass);
                }
            }
            continue;
        }
        // skinrows <model> <skin> <key> <class> <row>... / paint <model> <skin> <key> <w> <h> <class> <ranges>...
        int used2 = 0;
        if (!q_strcasecmp(what, "skinrows") && sscanf(line + used, "%31s %31s%n", c, d, &used2) == 2)
        {
            const int key   = nameIndex(c, keyNames, numKeys);
            const int klass = nameIndex(d, classNames, 3);
            if (key < 0 || key >= numKeys || klass < 0)
            {
                Con_Warning("%s:%d: skinrows <model> <skin> <key> <class> <row>...\n", masksName(), lineNo);
                continue;
            }
            Skin& s = addSkin(a, atoi(b), key);
            if (!s.ownRows)
            {
                s.ownRows = true;
                ZA_MEMSET(s.rows, 0, sizeof(s.rows));
            }
            for (const char* p = line + used + used2; *p;)
            {
                char*      end = nullptr;
                const long r   = strtol(p, &end, 10);
                if (end == p)
                {
                    break;
                }
                p = end;
                if (r >= 0 && r < 16)
                {
                    s.rows[r] = static_cast<unsigned char>(klass);
                }
            }
            continue;
        }
        char klassName[32];
        int  w = 0, h = 0;
        if (!q_strcasecmp(what, "paint") && sscanf(line + used, "%31s %d %d %31s%n", c, &w, &h, klassName, &used2) == 4)
        {
            const int key   = nameIndex(c, keyNames, numKeys);
            const int klass = nameIndex(klassName, classNames, 4);
            if (key < 0 || key >= numKeys || klass <= 0 || w <= 0 || h <= 0 || w * h > bufferWords * 8)
            {
                Con_Warning("%s:%d: paint <model> <skin> <key> <w> <h> <clothes|pack|never> <texel ranges>...\n",
                            masksName(),
                            lineNo);
                continue;
            }
            Skin& s = addSkin(a, atoi(b), key);
            if (s.paint.empty() || s.w != w || s.h != h)
            {
                s.w = w;
                s.h = h;
                s.paint.clear();
                s.paint.resize(static_cast<za::SizeT>(w * h), 0);
            }
            readRanges(line + used + used2, s, static_cast<unsigned char>(klass));
            continue;
        }
        if (!q_strcasecmp(what, "flesh")) // flesh <row>...: the flesh's rows
        {
            if (!fleshRead)
            {
                ZA_MEMSET(maskSet.flesh, 0, sizeof(maskSet.flesh));
                fleshRead = true;
            }
            for (const char* p = line + ZA_STRLEN(what) + 1; *p;)
            {
                char*      end = nullptr;
                const long r   = strtol(p, &end, 10);
                if (end == p)
                {
                    break;
                }
                p                                                    = end;
                maskSet.flesh[za::clamp(static_cast<int>(r), 0, 15)] = true;
            }
            continue;
        }
        if (!q_strcasecmp(what, "fleshnear")) // fleshnear <share> <radius>
        {
            maskSet.nearShare  = static_cast<float>(atof(a));
            maskSet.nearRadius = atoi(b);
            continue;
        }
        Con_Warning("%s:%d: not a line (rows, skinrows, paint, flesh, fleshnear)\n", masksName(), lineNo);
    }
    free(data);
    Con_DPrintf("humlook: masks from %s: %d skins of our own\n", masksName(), static_cast<int>(skins.size()));
}

void ensureLoaded()
{
    if (!table.loaded)
    {
        loadTable();
    }
    if (!maskSet.loaded)
    {
        loadMasks();
    }
}

// clothhue: Quake VR's body (progs/vrbody*: its skins progs/vrbody_NN_00, painted texel by texel in Quake's palette by
// make_vrbody.py, the same for every build) has no 8-bit skin of its own: its texels are its image's colours as palette
// indices (a colour not the palette's: 0), at half its size (each 2 x 2 a clothes texel where two or more are; the
// buffer holds a mask a quarter the size), its head's block (the hair, the ranger's head) and its boots' (the laces)
// left out: rows 1 (the vest, shirt) and 6 (the trousers) are its clothes, as on id's player.mdl.
constexpr const char* bodySkins = "progs/vrbody";

[[nodiscard]] bool readBodyTexels(Skin& s)
{
    const int      mark = Hunk_LowMark();
    int            w = 0, h = 0;
    enum srcformat fmt;
    const byte*    data = Image_LoadImage(va("%s_%02d_00", bodySkins, za::clamp(s.skin, 0, 3)), &w, &h, &fmt);
    if (!data || fmt != SRC_RGBA || w < 2 || h < 2 || (w / 2) * (h / 2) > bufferWords * 8)
    {
        Hunk_FreeToLowMark(mark);
        return false;
    }
    // (the palette's clothes and flesh colours: rows 1, 6 and 7)
    za::U32 colours[48];
    int     indices[48];
    int     n = 0;
    for (const int row : {1, 6, 7})
    {
        for (int i = row * 16; i < row * 16 + 16; i++)
        {
            colours[n]   = d_8to24table[i] & 0xffffffu;
            indices[n++] = i;
        }
    }
    // deeppc2: the colours looked up in a small open-addressed table (the first of equal colours kept, as the list's
    // scan found it), not by scanning the 48 for each of the image's texels: the body's mask was ~10 ms of the first
    // frame drawn (and of the first frame in each new armour's skin); the same indices.
    constexpr int     slotBits = 7, slotCount = 1 << slotBits;
    constexpr za::U32 emptySlot = 0xffffffffu; // (never a colour: 24 bits)
    za::U32           slotColour[slotCount];
    int               slotIndex[slotCount];
    for (int k = 0; k < slotCount; k++)
    {
        slotColour[k] = emptySlot;
        slotIndex[k]  = 0;
    }
    const auto slotOf = [](za::U32 c) { return static_cast<int>((c * 2654435761u) >> (32 - slotBits)); };
    for (int k = 0; k < n; k++)
    {
        int j = slotOf(colours[k]);
        while (slotColour[j] != emptySlot && slotColour[j] != colours[k])
        {
            j = (j + 1) & (slotCount - 1);
        }
        if (slotColour[j] == emptySlot)
        {
            slotColour[j] = colours[k];
            slotIndex[j]  = indices[k];
        }
    }
    const auto indexAt = [&](int x, int y)
    {
        const byte* p = data + (static_cast<za::SizeT>(y) * static_cast<za::SizeT>(w) + static_cast<za::SizeT>(x)) * 4;
        const za::U32 c = static_cast<za::U32>(p[0]) | (static_cast<za::U32>(p[1]) << 8) |
                          (static_cast<za::U32>(p[2]) << 16);
        for (int j = slotOf(c); slotColour[j] != emptySlot; j = (j + 1) & (slotCount - 1))
        {
            if (slotColour[j] == c)
            {
                return slotIndex[j];
            }
        }
        return 0;
    };
    const int hw = w / 2, hh = h / 2;
    s.w = hw;
    s.h = hh;
    s.texels.clear();
    s.texels.resize(static_cast<za::SizeT>(hw * hh), 0);
    for (int y = 0; y < hh; y++)
    {
        for (int x = 0; x < hw; x++)
        {
            const float u = (static_cast<float>(x) + 0.5f) / static_cast<float>(hw);
            const float v = (static_cast<float>(y) + 0.5f) / static_cast<float>(hh);
            // (its head's block, u < 0.5, v 0.4 .. 0.5; its bracers', boots' and their shafts', u >= 0.5, v >= 0.5:
            // make_vrbody.py BLOCKS; the bracers' leather is painted in row 1's olive browns too)
            if ((u < 0.5f && v >= 0.4f && v < 0.5f) || (u >= 0.5f && v >= 0.5f))
            {
                continue;
            }
            int clothes = 0, first = 0, other = 0;
            for (int k = 0; k < 4; k++)
            {
                const int i   = indexAt(x * 2 + (k & 1), y * 2 + (k >> 1));
                const int row = i >> 4;
                clothes += (row == 1 || row == 6) && i ? 1 : 0;
                first = first ? first : (row == 1 || row == 6) && i ? i : 0;
                other = other ? other : row == 7 ? i : 0;
            }
            s.texels[static_cast<za::SizeT>(y * hw + x)] = static_cast<unsigned char>(clothes >= 2 ? first : other);
        }
    }
    // (clothhue2: its colours at the mask's size, the Texture Studio's flat view: each 2 x 2's first texel)
    s.colour.clear();
    s.colour.resize(static_cast<za::SizeT>(hw * hh * 3), 0);
    for (int t = 0; t < hw * hh; t++)
    {
        const byte* p = data + (static_cast<za::SizeT>((t / hw) * 2) * static_cast<za::SizeT>(w) +
                                static_cast<za::SizeT>((t % hw) * 2)) *
                                   4;
        for (int k = 0; k < 3; k++)
        {
            s.colour[static_cast<za::SizeT>(t * 3 + k)] = p[k];
        }
    }
    Hunk_FreeToLowMark(mark);
    // (clothhue2: its texels painted in the masks' file kept, if of this size: the Texture Studio's Player Body)
    if (s.paint.size() != static_cast<za::SizeT>(hw * hh))
    {
        s.paint.clear();
        s.paint.resize(static_cast<za::SizeT>(hw * hh), 0);
    }
    markNearFlesh(s, maskSet);
    return true;
}

// The skin's 8-bit texels from its model's file (an MDL: the skins' block; a group's first picture), or false.
[[nodiscard]] bool readTexels(Skin& s)
{
    s.read = true;
    if (!ZA_STRCMP(s.model.cStr(), bodySkins))
    {
        return readBodyTexels(s);
    }
    int size = 0;
    // (AD's armed death guard and crossbow knight: made as they load, from AD's files, AD's skins kept; never on disk)
    byte* data = VR_AdArmedModelFile(s.model.cStr(), nullptr);
    data       = data ? data : COM_LoadMallocFile(s.model.cStr(), nullptr);
    size       = data ? com_filesize : 0;
    if (!data)
    {
        return false;
    }
    bool ok = false;
    if (size >= 84 && !ZA_MEMCMP(data, "IDPO", 4))
    {
        const int numskins = LittleLong(*reinterpret_cast<const int*>(data + 48));
        const int w        = LittleLong(*reinterpret_cast<const int*>(data + 52));
        const int h        = LittleLong(*reinterpret_cast<const int*>(data + 56));
        int       p        = 84;
        const int want     = za::clamp(s.skin, 0, za::max(numskins - 1, 0));
        for (int i = 0; i < numskins && w > 0 && h > 0 && w * h <= bufferWords * 8; i++)
        {
            if (p + 4 > size)
            {
                break;
            }
            const int type = LittleLong(*reinterpret_cast<const int*>(data + p));
            p += 4;
            int pics = 1;
            if (type != 0)
            {
                pics = p + 4 <= size ? LittleLong(*reinterpret_cast<const int*>(data + p)) : 0;
                p += 4 + 4 * za::max(pics, 0);
            }
            if (i == want && pics > 0 && p + w * h <= size)
            {
                if (!s.paint.empty() && (s.w != w || s.h != h))
                {
                    Con_Warning("humlook: %s skin %d is %dx%d, its painted mask %dx%d (dropped)\n",
                                s.model.cStr(),
                                s.skin,
                                w,
                                h,
                                s.w,
                                s.h);
                    s.paint.clear();
                }
                s.w = w;
                s.h = h;
                s.texels.clear();
                s.texels.resize(static_cast<za::SizeT>(w * h), 0);
                ZA_MEMCPY(s.texels.data(), data + p, static_cast<za::SizeT>(w * h));
                if (s.paint.empty())
                {
                    s.paint.resize(static_cast<za::SizeT>(w * h), 0);
                }
                markNearFlesh(s, maskSet);
                ok = true;
                break;
            }
            p += w * h * za::max(pics, 0);
        }
    }
    free(data);
    if (!ok)
    {
        Con_DPrintf("humlook: %s skin %d: no 8-bit skin (not recoloured)\n", s.model.cStr(), s.skin);
    }
    return ok;
}

// The mask's words: each texel's class (painted, else its palette row's), 2 bits each; the Texture Studio's brush
// cursor 3 (the shader shows it yellow).
void build(Skin& s, za::Vector<za::U32>& words)
{
    const int n = s.w * s.h;
    words.clear();
    words.resize(static_cast<za::SizeT>((n + 15) / 16), 0u);
    for (int t = 0; t < n; t++)
    {
        const unsigned klass = classAt(s, t);
        words[static_cast<za::SizeT>(t >> 4)] |= klass << ((t & 15) * 2);
    }
    for (const int t : s.cursor)
    {
        if (t >= 0 && t < n)
        {
            words[static_cast<za::SizeT>(t >> 4)] |= 3u << ((t & 15) * 2);
        }
    }
}

// Its mask in the buffer (written again when changed): its first word, or -1.
[[nodiscard]] int upload(Skin& s)
{
    if (!s.read)
    {
        (void)readTexels(s);
    }
    if (s.texels.empty())
    {
        return -1;
    }
    const int words = (s.w * s.h + 15) / 16;
    if (words > bufferWords)
    {
        return -1;
    }
    // A studio edit after an earlier view used this mask appends a fresh copy.
    if (s.dirty && s.first >= 0 && qvk_buffer_used_this_frame(buffer))
    {
        s.first = -1;
    }
    if (s.first < 0)
    {
        if (bufferUsed + words >
            bufferWords) // (full: another buffer, the others written again when next drawn: what this frame has drawn reads the old one)
        {
            qvk_buffer_destroy(&buffer);
            bufferUsed = 0;
            for (Skin& other : skins)
            {
                other.first = -1;
            }
        }
        s.first = bufferUsed;
        bufferUsed += words;
        s.dirty = true;
    }
    if (!buffer.id)
    {
        buffer = qvk_buffer_create("vr humlook masks", sizeof(za::U32) * bufferWords, nullptr);
    }
    if (s.dirty)
    {
        za::Vector<za::U32> bits;
        build(s, bits);
        qvk_buffer_write(buffer,
                         static_cast<uint32_t>(s.first) * sizeof(za::U32),
                         bits.data(),
                         static_cast<uint32_t>(words) * sizeof(za::U32));
        s.dirty = false;
    }
    return s.first;
}

void describe(int look)
{
    const int  part  = (look & partPack) ? 1 : 0;
    const int  body  = look & (partPack - 1);
    const int  kind  = body / maxCategories;
    const int  cat   = body % maxCategories;
    const bool elite = (look & eliteBit) != 0;
    Con_Printf("  look %d: %s %s %s%s",
               look,
               kind < static_cast<int>(countof(kindNames)) ? kindNames[kind] : "?",
               cat < static_cast<int>(countof(categoryNames)) ? categoryNames[cat] : "?",
               partNames[part],
               elite ? " elite" : "");
    if (elite && !part && !vr_elite_eyes.value)
    {
        const Spec* e = kind < maxKinds ? spec(kind, catElite, 0) : nullptr;
        Con_Printf(e && e->set ? ": elite colour %g %g %g strength %g light %g tint %g\n" : ": no elite row (as it is)\n",
                   e ? e->rgb[0] : 0.f,
                   e ? e->rgb[1] : 0.f,
                   e ? e->rgb[2] : 0.f,
                   e ? e->strength : 0.f,
                   e ? e->light : 0.f,
                   e ? e->tint : 0.f);
        return;
    }
    const Spec* s = kind < maxKinds && cat > 0 ? spec(kind, cat, part) : nullptr;
    if (!s || !s->set)
    {
        Con_Printf(": no row (as it is)\n");
        return;
    }
    Con_Printf(": colour %g %g %g strength %g light %g tint %g\n", s->rgb[0], s->rgb[1], s->rgb[2], s->strength, s->light, s->tint);
}

entity_t* selectedActor(HostedLook& result)
{
    if (!localpose::host().actors.look(CL_SeatIndex(), Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : -1, result))
        return nullptr;
    return cl_entities && result.num > 0 && result.num < cl_max_edicts ? &cl_entities[result.num] : nullptr;
}

// A posed copy wears the source model's skin. A gib can inherit a body's look briefly.
const char* faceName(const entity_t& e, char (&source)[MAX_QPATH])
{
    if (!e.model || e.model->type != mod_alias)
        return "";
    return modelmeta::sourceName(e.model->name, source, sizeof(source)) ? source : e.model->name;
}

struct JawPose
{
    int   kind{-1};
    float open{};
};

JawPose jawPose(const entity_t& e, int num)
{
    const float open = vr_humlook_mouth.value ? soundmix::mouthOpen(num) : 0.f;
    if (open > 0.05f)
    {
        char source[MAX_QPATH];
        if (const int kind = mouthKind(faceName(e, source)); kind >= 0)
            return {kind, open};
    }
    return {};
}

// vr_humlook_info [entity]: the table, the client's looks, and the nearest humanoid (or that one).
void info_f()
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    ensureLoaded();
    int elites = 0; // (the client's elites' bodies: the MP test reads it)
    for (const unsigned short l : looks)
    {
        elites += (l & eliteBit) && !(l & partPack) ? 1 : 0;
    }
    Con_Printf("humlook: %d rows from %s, %d skins' masks, %d looks known by the client, %d elites, vr_humlook %g\n",
               table.rows,
               tableName(),
               static_cast<int>(skins.size()),
               numLooks,
               elites,
               vr_humlook.value);
    // The client's elites as they are drawn: each one's instance's clothes row (the elite dye, pulsing), a remote client's too.
    for (int i = 0; i < static_cast<int>(looks.size()) && cl_entities && i < cl_max_edicts; i++)
    {
        const int look = looks[static_cast<za::SizeT>(i)];
        if ((look & eliteBit) && !(look & partPack) && cl_entities[i].model)
        {
            float rows[4][4];
            instanceRows(&cl_entities[i], rows);
            float glow[4];
            eliteGlow(&cl_entities[i], glow);
            const DrawnMarker dm = i < static_cast<int>(drawnMarkers.size()) ? drawnMarkers[static_cast<za::SizeT>(i)]
                                                                             : DrawnMarker{};
            Con_Printf(
                "  client elite %d (%s, look %d): clothes %.2f %.2f %.2f strength %.2f light %.2f, mask %s, marker %.2f "
                "(eyes %d, rim %.1f, fill %.2f), drawn x%.2f in light %.2f%s x%.2f\n",
                i,
                cl_entities[i].model->name,
                look,
                rows[0][0],
                rows[0][1],
                rows[0][2],
                rows[0][3],
                rows[2][0],
                rows[3][0] > 0.f ? "yes" : "no",
                za::max(glow[0], za::max(glow[1], glow[2])),
                glow[3] < 0.f ? static_cast<int>(-glow[3]) : 0,
                eliteGlowRim(glow),
                eliteGlowFill(glow),
                dm.share,
                dm.level,
                (look & deadBit) ? ", dead: faded to" : ", alive",
                eliteFade(i));
        }
    }
    for (const Skin& s : skins)
    {
        int count[4] = {};
        for (int t = 0; t < s.w * s.h && !s.texels.empty(); t++)
        {
            count[classAt(s, t)]++;
        }
        Con_Printf("  mask %s skin %d (%s): %dx%d, %s, clothes %d pack %d texels\n",
                   s.model.cStr(),
                   s.skin,
                   keyNames[s.key],
                   s.w,
                   s.h,
                   s.texels.empty() ? "not read"
                   : s.ownRows      ? "its own rows"
                                    : "its kind's rows",
                   count[1],
                   count[2]);
    }

    HostedLook      result;
    const entity_t* actor = selectedActor(result);
    if (!actor)
        return;
    const int look = lookOf(result.num);
    Con_Printf("  entity %d (%s), the client's look %d, voice %.2f, mouth %.2f:\n",
               result.num,
               result.name,
               look,
               soundmix::mouthOpen(result.num),
               jawPose(*actor, result.num).open);
    if (result.look)
        describe(result.look);
    else
        Con_Printf("  no weapon colour\n");
}

// Preview a pain call without damaging the actor or unfreezing the lineup.
void voice_f()
{
    HostedLook result;
    entity_t*  actor = selectedActor(result);
    if (!actor)
        return;
    char        source[MAX_QPATH];
    const int   kind = result.look ? keyOf(result.look) : mouthKind(faceName(*actor, source));
    const auto* set  = monstervoice::forClass(result.name);
    if (kind < 0 || kind >= numKinds || !set)
    {
        Con_Printf("  entity %d has no humanoid voice preview\n", result.num);
        return;
    }
    const char* pain = set->samples[0];
    if (sfx_t* sfx = S_PrecacheSound(pain))
    {
        S_StartSound(result.num, 2, sfx, actor->origin, 1.f, 1.f);
        Con_Printf("humlook voice: %d %s\n", result.num, pain);
    }
}

// The shader's HumDye (shaders/alias/alias.frag) on the CPU: `c` dyed by the row `col` (rgb, strength) at light/tint `lt`.
void humDye(const float c[3], const float col[4], const float lt[2], float out[3])
{
    const auto  lum    = [](const float* v) { return v[0] * 0.299f + v[1] * 0.587f + v[2] * 0.114f; };
    const float l      = lum(c) * lt[0];
    const float colLum = za::max(lum(col), 0.02f);
    const float cm     = za::max(za::max(col[0], col[1]), za::max(col[2], 0.02f));
    for (int i = 0; i < 3; i++)
    {
        const float dyed   = za::min(col[i] * (l / colLum), 1.f);
        const float tinted = za::min(c[i] * lt[0] * col[i] / cm, 1.f);
        const float d      = dyed + (tinted - dyed) * lt[1];
        out[i]             = c[i] + (d - c[i]) * col[3];
    }
}

// `e`'s (look `look`) masked texels of class `part` (1 clothes, 2 pack) as drawn: its skin's texture read back (an
// external or retro one too; the mask's texel at its place), their mean colour before and after its instance rows' dye
// (the shader's on the CPU; the clothes' row for 1, the pack's for 2). Returns how many (0: none, or no mask uploaded).
int drawnMeans(const entity_t* e, int look, const float rows[4][4], unsigned part, double before[3], double after[3])
{
    Skin*                     s   = skinFor(e->model, e->skinnum, keyOf(look));
    const auto*               hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    const int                 sk  = hdr && e->skinnum >= 0 && e->skinnum < hdr->numskins ? e->skinnum : 0;
    gltexture_t*              tex = hdr ? hdr->gltextures[sk][0] : nullptr;
    int                       tw = 0, th = 0;
    za::Vector<unsigned char> px;
    if (tex && tex->image.id)
    {
        const qvk_image_desc* info = qvk_image_info(tex->image);
        tw                         = info->width;
        th                         = info->height;
        px.resize(static_cast<za::SizeT>(tw) * static_cast<za::SizeT>(th) * 4, 0);
        if (!qvk_read(tex->image, 0, 0, {0, 0, tw, th}, QVK_RGBA8, px.data()))
        {
            px.clear();
        }
    }
    const float* col = rows[part == 2u ? 1 : 0];
    const float  lt[2]{rows[2][part == 2u ? 2 : 0], rows[2][part == 2u ? 3 : 1]};
    int          n = 0;
    for (int k = 0; k < 3; k++)
    {
        before[k] = after[k] = 0.0;
    }
    for (int t = 0; s && !px.empty() && rows[3][0] > 0.f && t < s->w * s->h; t++)
    {
        if (classAt(*s, t) != part)
        {
            continue;
        }
        const int            x = (t % s->w) * tw / s->w, y = (t / s->w) * th / s->h;
        const unsigned char* p    = &px[static_cast<za::SizeT>((y * tw + x) * 4)];
        const float          c[3] = {p[0] / 255.f, p[1] / 255.f, p[2] / 255.f};
        float                d[3];
        humDye(c, col, lt, d);
        for (int k = 0; k < 3; k++)
        {
            before[k] += c[k];
            after[k] += d[k];
        }
        n++;
    }
    for (int k = 0; k < 3 && n > 0; k++)
    {
        before[k] /= n;
        after[k] /= n;
    }
    return n;
}

// The weapon schemes (nailgrey, his 2026-12-04: "shotgun -> regular, nails -> grey, cells -> blue, rockets -> red,
// poison -> green, flame -> orange"): a category's scheme, and the scheme a part's mean colour reads as after its dye.
enum Scheme
{
    SchemeRegular,
    SchemeGrey,
    SchemeRed,
    SchemeOrange,
    SchemeGreen,
    SchemeBlue,
};
constexpr const char* schemeNames[] = {"regular", "grey", "red", "orange", "green", "blue"};

Scheme schemeOfCategory(int cat)
{
    switch (cat)
    {
        case 1:
            return SchemeRed; // explosive (rockets, grenades)
        case 2:
            return SchemeBlue; // energy (cells: lightning, plasma, lasers)
        case 3:
            return SchemeOrange; // flame
        case 4:
            return SchemeGreen; // poison
        case 6:
            return SchemeGrey; // nails
        default:
            return SchemeRegular; // shells, melee, its own gun
    }
}

// The scheme a dye reads as, by its mean colour before and after: unchanged regular; its saturation well down grey; else
// the channel whose share of the sum rose most (red: green's share falls more than blue's; orange: blue's falls more).
Scheme schemeOfDye(const double before[3], const double after[3], double sat[2])
{
    double moved = 0.0;
    for (int k = 0; k < 3; k++)
    {
        moved = za::max(moved, za::abs(after[k] - before[k]));
    }
    const auto satOf = [](const double* c)
    {
        const double hi = za::max(za::max(c[0], c[1]), c[2]), lo = za::min(za::min(c[0], c[1]), c[2]);
        return hi > 1e-6 ? (hi - lo) / hi : 0.0;
    };
    sat[0] = satOf(before);
    sat[1] = satOf(after);
    if (moved < 0.01)
    {
        return SchemeRegular;
    }
    // (grey: under 0.12, a third of what it was. His knights' blue, tint 0.7 at strength 0.43, is a pale blue of 0.17)
    if (sat[1] < 0.12 && sat[1] < sat[0] * 0.6)
    {
        return SchemeGrey;
    }
    const double sb = za::max(before[0] + before[1] + before[2], 1e-6), sa = za::max(after[0] + after[1] + after[2], 1e-6);
    double d[3];
    for (int k = 0; k < 3; k++)
    {
        d[k] = after[k] / sa - before[k] / sb;
    }
    if (d[2] >= d[0] && d[2] >= d[1])
    {
        return SchemeBlue;
    }
    if (d[1] >= d[0])
    {
        return SchemeGreen;
    }
    return d[1] < d[2] ? SchemeRed : SchemeOrange;
}

// vr_humlook_schemetest [n]: the weapon schemes as drawn: each of the client's armed humanoids (grunt .. death knight)
// and worn packs with a look, its clothes' texels (a worn pack's, or the pack in an enforcer's skin: its pack's)
// through its instance rows against its weapon category's scheme (schemeOfCategory). Omit clothes dyed with the
// gold style's elite row. Ends on `humlook schemetest: P passed, F failed` (fewer than n checked: a
// failure); vr_test_humlook_scheme its failures (vr_humscheme_test.cpp, vr_agrunt_test 276). archive/ROUND26.md, "nailgrey".
void schemeTest_f()
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    ensureLoaded();
    const int      want = Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 0;
    testkit::Tally tally;
    for (int i = 0; i < static_cast<int>(looks.size()) && cl_entities && i < cl_max_edicts; i++)
    {
        const int       look = looks[static_cast<za::SizeT>(i)];
        const entity_t* e    = &cl_entities[i];
        const int       body = look & (partPack - 1);
        const int       kind = body / maxCategories, cat = body % maxCategories;
        if (look <= 0 || !e->model || keyOf(look) < 0 || kind >= numKinds || kind == 4 || kind == 5)
        {
            continue; // AD skins are outside the base game's scheme check.
        }
        float rows[4][4];
        instanceRows(e, rows);
        const bool   isPack = (look & partPack) != 0;
        const Scheme wantS  = schemeOfCategory(cat);
        for (unsigned part = 1u; part <= 2u; part++)
        {
            if ((part == 1u && (isPack || ((look & eliteBit) && !vr_elite_eyes.value))) ||
                (part == 2u && !isPack && kind != 1))
            {
                continue; // (a pack's own texels are pack; a body's pack texels: the enforcer's baked pack)
            }
            const float strength = rows[part == 2u ? 1 : 0][3];
            double      before[3], after[3], sat[2] = {};
            const int   n   = drawnMeans(e, look, rows, part, before, after);
            Scheme      got = SchemeRegular;
            if (strength > 0.f)
            {
                got = n > 0 ? schemeOfDye(before, after, sat) : SchemeRegular;
            }
            const bool ok = got == wantS && (wantS == SchemeRegular || n > 0);
            tally.check(ok);
            Con_Printf(
                "humlook schemetest: %s entity %d (%s %s %s, look %d): want %s, reads %s: %d texels, mean %.3f %.3f "
                "%.3f -> %.3f %.3f %.3f (saturation %.2f -> %.2f)\n",
                ok ? "PASS" : "FAIL",
                i,
                kindNames[kind],
                cat < static_cast<int>(countof(categoryNames)) ? categoryNames[cat] : "?",
                isPack       ? "worn pack"
                : part == 2u ? "skin's pack"
                             : "clothes",
                look,
                schemeNames[wantS],
                schemeNames[got],
                n,
                n > 0 ? before[0] : 0.0,
                n > 0 ? before[1] : 0.0,
                n > 0 ? before[2] : 0.0,
                n > 0 ? after[0] : 0.0,
                n > 0 ? after[1] : 0.0,
                n > 0 ? after[2] : 0.0,
                sat[0],
                sat[1]);
        }
    }
    const int checked = tally.passed + tally.failed;
    tally.check(checked >= want, "humlook schemetest", "fewer parts checked than wanted");
    tally.verdict("humlook schemetest");
    Cvar_SetValueQuick(&vr_test_humlook_scheme, static_cast<float>(tally.failed)); // (test 276 reads it)
}

// vr_humlook_dyetest [n]: eyes keep the weapon dye. The original style moves the skin's mean colour towards gold.
// Ends on `humlook dyetest: P passed, F failed` (fewer than n elites: a failure each).
// archive/ROUND26.md, "elitedye".
void dyeTest_f()
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    ensureLoaded();
    const int      want = Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 0;
    testkit::Tally tally;
    for (int i = 0; i < static_cast<int>(looks.size()) && cl_entities && i < cl_max_edicts; i++)
    {
        const int       look = looks[static_cast<za::SizeT>(i)];
        const entity_t* e    = &cl_entities[i];
        if (!(look & eliteBit) || (look & partPack) || !e->model || keyOf(look) < 0)
        {
            continue;
        }
        float rows[4][4];
        instanceRows(e, rows);
        const int kind = (look & (partPack - 1)) / maxCategories;
        if (vr_elite_eyes.value)
        {
            // In eye mode both the colour and lightness should stay at the weapon row's values.
            const Spec* dye  = spec(kind, look & (maxCategories - 1), 0);
            const bool  dyed = vr_humlook.value && dye && dye->set;
            const bool  ok   = dyed ? rows[3][0] > 0.f && rows[0][3] == dye->strength && rows[2][0] == dye->light &&
                                          ZA_MEMCMP(rows[0], dye->rgb, sizeof(dye->rgb)) == 0
                                    : rows[0][3] == 0.f;
            tally.check(ok, "humlook dyetest", va("entity %d: unexpected elite dye", i));
            continue;
        }
        double    before[3] = {}, after[3] = {};
        const int n = drawnMeans(e, look, rows, 1u, before, after);
        // (by hue, not lightness: the elite rows darken; each colour's channels' shares of its sum. Gold's blue share
        // is 0.1: the dyed clothes' blue share down by 0.05 or more, red over green)
        const double sb    = za::max(before[0] + before[1] + before[2], 1e-6),
                     sa    = za::max(after[0] + after[1] + after[2], 1e-6);
        double       moved = 0.0;
        for (int k = 0; k < 3; k++)
        {
            moved = za::max(moved, za::abs(after[k] / sa - before[k] / sb));
        }
        const double warmer = before[2] / sb - after[2] / sa;
        bool         ok     = n > 0 && moved > 0.04 && warmer > 0.05 && after[0] > after[1];
        if (kind == 6)
        {
            // The ogre's brown shirt already has a blue share near gold's (even below it
            // at peak pulse). Check how far it moved towards the current gold instead.
            const double sum     = za::max(1.e-6, static_cast<double>(rows[0][0] + rows[0][1] + rows[0][2]));
            double       initial = 0.0, remaining = 0.0;
            for (int k = 0; k < 3; k++)
            {
                const double target = rows[0][k] / sum;
                initial             = za::max(initial, za::abs(before[k] / sb - target));
                remaining           = za::max(remaining, za::abs(after[k] / sa - target));
            }
            ok = n > 0 && rows[0][3] > 0.f && after[0] > after[1] && after[1] > 2.0 * after[2] && remaining < 0.4 * initial;
        }
        tally.check(ok);
        Con_Printf(
            "humlook dyetest: %s entity %d (%s %s, look %d): %d clothes texels, mean %.3f %.3f %.3f -> %.3f %.3f %.3f "
            "(moved %.3f, warmer %.3f)\n",
            ok ? "PASS" : "FAIL",
            i,
            kind < static_cast<int>(countof(kindNames)) ? kindNames[kind] : "?",
            e->model->name,
            look,
            n,
            before[0],
            before[1],
            before[2],
            after[0],
            after[1],
            after[2],
            moved,
            warmer);
    }
    const int drawn = tally.passed + tally.failed;
    tally.check(drawn >= want, "humlook dyetest", "fewer elites drawn than wanted");
    tally.verdict("humlook dyetest");
    Cvar_SetValueQuick(&vr_test_humlook_dye, static_cast<float>(tally.failed)); // (test 234's QC check reads it)
}

// vr_humlook_glowtest [elites] [plates]: the elite marker (vr_elite_glow) as the last frame drew it: each drawn armed
// humanoid's body and each armour plate or joints' leather entity on one (agarmor::sourceOf), its instance's glow
// (eliteGlow) matches the style (eyes leave the plates dark). At least `elites` elite bodies and `plates` plate entities on
// elites drawn. Ends on `humlook glowtest: P passed, F failed` (vr_test_humlook_glow: its failures; test 234 reads it).
void glowTest_f()
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    const int      want                           = Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 0;
    const int      wantPlates                     = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 0;
    testkit::Tally tally;
    int            bodies[2] = {}, plates[2] = {}; // (ordinary, elite)
    float          shareSum = 0.f, levelSum = 0.f; // (the elite bodies' marker as last drawn: its share by their light)
    int            shared = 0;
    // Undrawn frames (vr_mock_fast 2, the test lanes: VR_SkipScreen) light no model, so no marker was drawn with its
    // light and the share would stay unknown: reckon each elite body's light here as a drawn frame does (the light
    // styles as of now, then R_SetupAliasLighting) and its marker with it (elitefix, 2026-11-28).
    const bool undrawn = VR_SkipScreen() != 0;
    if (undrawn)
    {
        R_AnimateLight();
    }
    for (int v = 0; v < cl_numvisedicts && cl_entities; v++)
    {
        const entity_t* e    = cl_visedicts[v];
        const bool      own  = e && e >= cl_entities && e < cl_entities + cl_max_edicts;
        const entity_t* src  = own ? e : (e ? agarmor::sourceOf(e) : nullptr);
        const int       num  = src ? static_cast<int>(src - cl_entities) : -1;
        const int       look = num >= 0 ? lookOf(num) : 0;
        if (!e || !e->model || look <= 0 || (look & partPack))
        {
            continue; // (armed humanoids' bodies and what they wear; their packs and the rest left out)
        }
        float g[4];
        eliteGlow(e, g);
        const int  elite    = (look & eliteBit) ? 1 : 0;
        const bool eyes     = vr_elite_eyes.value != 0.f;
        const bool wanted   = elite && (own || !eyes) && vr_elite_glow.value > 0.f && vr_elite_glow_on.value != 0.f &&
                              eliteFade(num) > 0.f;
        bool       markerOk = wanted ? g[3] > 0.f : g[3] == 0.f;
        if (wanted && eyes)
        {
            const glm::vec3 hue    = hsv(vr_elite_eye_hue.value, 0.97f, 1.f);
            const float     peak   = za::max(g[0], za::max(g[1], g[2]));
            const int       kind   = keyOf(look);
            const int       layout = static_cast<int>(-g[3]);
            const bool      flames = -g[3] > static_cast<float>(layout);
            markerOk = kind >= 0 && layout == eyeLayout(kind) + 1 && flames == (vr_elite_eye_flames.value != 0.f) &&
                       peak > 0.f;
            for (int c = 0; c < 3; ++c)
            {
                markerOk = markerOk && za::abs(g[c] - peak * hue[c]) < 0.001f;
            }
        }
        (own ? bodies : plates)[elite]++;
        if (own && elite && undrawn)
        {
            R_SetupAliasLighting(&cl_entities[num]);
            float drawnGlow[4];
            eliteGlow(&cl_entities[num], drawnGlow, lightcolor); // (records its drawnMarkers entry, as VR_AliasInstance would)
        }
        if (own && elite && num < static_cast<int>(drawnMarkers.size()) &&
            drawnMarkers[static_cast<za::SizeT>(num)].level >= 0.f)
        {
            const DrawnMarker& dm = drawnMarkers[static_cast<za::SizeT>(num)];
            shareSum += dm.share;
            levelSum += dm.level;
            shared++;
        }
        // (a plate entity's skin: an elite's the gold-trimmed nine, 9..17, an ordinary one's 0..8; the leather's its own 0..2)
        const auto* ahdr = !own && e->model->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(e->model))
                                                               : nullptr;
        const bool  trimmable = ahdr && ahdr->numskins >= 18 && !ZA_STRSTR(e->model->name, "#bridge");
        const bool  trimOk    = !trimmable || (e->skinnum >= 9) == (elite && !eyes && vr_elite_trim.value != 0.f);
        tally.check(markerOk && trimOk);
        if (!markerOk || !trimOk)
        {
            Con_Printf("humlook glowtest: FAIL entity %d %s (%s skin %d, look %d): glow %.2f %.2f %.2f fill %.2f\n",
                       num,
                       own ? "body" : "plates",
                       e->model->name,
                       e->skinnum,
                       look,
                       g[0],
                       g[1],
                       g[2],
                       eliteGlowFill(g));
        }
    }
    Con_Printf(
        "humlook glowtest: bodies %d elite (lit), %d ordinary (dark); plate entities %d on elites, %d on ordinary ones; "
        "vr_elite_glow %g\n",
        bodies[1],
        bodies[0],
        plates[1],
        plates[0],
        vr_elite_glow.value);
    const float share = shared > 0 ? shareSum / static_cast<float>(shared) : -1.f;
    Con_Printf(
        "humlook glowtest: the elites' marker drawn at x%.2f of its strength by their light (mean light %.2f, %d drawn; "
        "vr_elite_glow_light_adapt %g, floor %g%s)\n",
        share,
        shared > 0 ? levelSum / static_cast<float>(shared) : -1.f,
        shared,
        vr_elite_glow_light_adapt.value,
        vr_elite_glow_light_floor.value,
        undrawn ? "; undrawn: its light reckoned here" : "");
    Cvar_SetValueQuick(&vr_test_humlook_glow_share, share);
    tally.check(bodies[1] >= want, "humlook glowtest", "fewer elites drawn than wanted");
    tally.check(plates[1] >= wantPlates, "humlook glowtest", "fewer plates drawn on elites than wanted");
    tally.verdict("humlook glowtest");
    Cvar_SetValueQuick(&vr_test_humlook_glow, static_cast<float>(tally.failed));
}

// vr_humlook_fadetest: dead elites lose their marker smoothly (his note 2026-11-30; archive/ROUND26.md "elitefade").
// Run on a scene with three armed humanoids (quakevr/scenarios/elite_marker.txt: one elite, the others made elite
// here): one is killed, one overkilled (400 a hit, its corpse hit twice more), one left alive; their marker sampled
// every client frame (its pulse taken out). The dead ones' must ease from full to 0 within vr_elite_death_fade (no
// jump, never rising), the living one's stay full, the dead one's dye pulse stop and its gold trim stay. Ends on
// `humlook fadetest: P passed, F failed` (the client frame steps it: testFrame). The marker's pulse on entity `num` now
// (the dye's, on the same phase: brightest as the dye is; eliteGlow).
[[nodiscard]] float markerPulse(int num)
{
    const bool eyes = vr_elite_eyes.value != 0.f;
    const float depth = eyes ? za::clamp(vr_elite_eye_pulse.value, 0.f, 0.4f) : za::clamp(vr_elite_pulse.value, 0.f, 1.f);
    if (depth <= 0.f)
    {
        return 1.f;
    }
    const float hz    = eyes ? 0.85f : vr_elite_pulse_hz.value;
    const float phase = static_cast<float>(cl.time) * hz * 6.2831853f + static_cast<float>(num) * 1.7f;
    return 1.f + depth * za::sin(phase);
}

// Its marker's brightest channel with its pulse taken out (the fade alone).
[[nodiscard]] float markerOf(int num)
{
    float g[4];
    eliteGlow(&cl_entities[num], g);
    const float pulse = markerPulse(num);
    return pulse > 0.01f ? za::max(g[0], za::max(g[1], g[2])) / pulse : 0.f;
}

void fadeTest_f()
{
    fadeTest      = FadeTest{}; // (a game loading is waited for: `vr_scenario elite_marker;vr_humlook_fadetest`)
    fadeTest.seat = CL_SeatIndex();
    fadeTest.step = 1;
    Con_Printf("humlook fadetest: waiting for three living elites on the client (vr_elite_death_fade %g s)\n",
               vr_elite_death_fade.value);
}

// Where a file of quakevr/ is written: quakevr/ in the last base folder that has one (as vr_armourdata.cpp's).
[[nodiscard]] const char* writePath(const char* name)
{
    return files::quakevrWritePath(name, pathText, sizeof(pathText));
}

constexpr const char* tableHead =
    "# humlook.txt: the armed humanoids' recolours by the weapon they spawned with (docs/vr-port/ARMED_MONSTERS.md,\n"
    "# \"Recolours by weapon\"; the engine's vr_humlook.cpp, the shader's QVR_ALIAS_FS_RECOLOR). Read at load; vr_humlook_reload\n"
    "# reads it again, vr_humlook_info prints what the nearest armed humanoid wears. The Texture Studio (Debug > Tools) writes it.\n"
    "#\n"
    "# A row: <type> <category> <part> r g b strength light tint\n"
    "#   type      grunt, enforcer, knight, dknight, dguard, dcrossbow, ogre (the armed monsters' rows, QC VR_AM_*)\n"
    "#   category  explosive (rockets, grenades), energy (lightning, plasma, lasers), flame, poison, nails (the nailguns, the\n"
    "#             nail pistol: grey, a grey colour with tint 0 desaturates by its strength); the others (shells, melee, the\n"
    "#             monster's own gun) have no row. The elite row applies to clothes with vr_elite_eyes 0. Packs keep\n"
    "#             their weapon colour when available. With glowing eyes on, clothes also keep their weapon colour.\n"
    "#   part      clothes (its body's masked texels), pack (its worn backpack, and a pack in its body's skin)\n"
    "# Which texels: humlook_masks.txt (their palette rows; a few painted by hand). Faces and flesh are never changed.\n"
    "#   r g b     the colour (0..1) the texels are dyed: each keeps its own lightness (its shading), in that colour\n"
    "#   strength  how much of the dye (0 none, 1 all)\n"
    "#   light     the texels' lightness times this\n"
    "#   tint      0: the dye (the colour at the texel's lightness); 1: the texel's own colour times the colour (keeps more\n"
    "#             of its detail, less of the colour); between: a mix\n"
    "#\n"
    "# type     category  part        r     g     b    strength light  tint\n";

constexpr const char* masksHead =
    "# humlook_masks.txt: which texels of the armed humanoids' skins the recolours dye (humlook.txt; vr_humlook.cpp).\n"
    "# Made from each skin's 8-bit palette rows as the model loads: no texture is changed or copied. The Texture Studio\n"
    "# (Debug > Tools) writes it.\n"
    "#   rows <key> <class> <row>...      a key's palette rows (0..15: index / 16) of that class; the others: none\n"
    "#        key: grunt, enforcer, knight, dknight, dguard, dcrossbow, ogre (their bodies), pack (a worn backpack); class: clothes,\n"
    "#        pack, none\n"
    "#   skinrows <model> <skin> <key> <class> <row>...   one skin's own rows instead of its key's\n"
    "#   paint <model> <skin> <key> <w> <h> <class> <texels>...   texels painted by hand (y * w + x, ranges a-b): clothes,\n"
    "#        pack, or never (left as it is whatever its row); only on a skin of that size\n"
    "#   flesh <row>...                  the flesh's rows: never dyed (default 7)\n"
    "#   fleshnear <share> <radius>      a dyed row's texel left as it is where this share of the texels within the radius\n"
    "#        are flesh (an arm's or a face's highlights on the uniforms' tans; 0: off)\n"
    "# Their palette rows (scratch analysis, ROUND25 \"humrepl2\"): the uniforms and leather are rows 1 and 10 (browns, tans),\n"
    "# flesh row 7 (peach), blood row 4 (reds): rows keep faces and flesh out where a hue band could not.\n";

} // namespace

const char* tableName()
{
    return vr_humlook_file.string && vr_humlook_file.string[0] ? vr_humlook_file.string : "humlook.txt";
}

const char* masksName()
{
    return vr_humlook_masks_file.string && vr_humlook_masks_file.string[0] ? vr_humlook_masks_file.string : "humlook_masks.txt";
}

Spec* spec(int kind, int cat, int part)
{
    ensureLoaded();
    if (kind < 0 || kind >= maxKinds || cat <= 0 || cat >= maxCategories || part < 0 || part > 1)
    {
        return nullptr;
    }
    return &table.specs[kind][cat][part];
}

unsigned char* keyRows(int key)
{
    ensureLoaded();
    return key >= 0 && key < numKeys ? maskSet.rows[key] : nullptr;
}

unsigned classAt(const Skin& s, int t)
{
    const unsigned char p = t >= 0 && t < static_cast<int>(s.paint.size()) ? s.paint[static_cast<za::SizeT>(t)] : 0;
    if (p != ClassNone)
    {
        return p == ClassNever ? 0u : p;
    }
    return madeClassAt(s, t);
}

unsigned madeClassAt(const Skin& s, int t)
{
    if (t < 0 || t >= static_cast<int>(s.texels.size()))
    {
        return 0u;
    }
    const int row = s.texels[static_cast<za::SizeT>(t)] >> 4;
    if (maskSet.flesh[row] || (t < static_cast<int>(s.nearFlesh.size()) && s.nearFlesh[static_cast<za::SizeT>(t)]))
    {
        return 0u; // (flesh, and a dyed row's texel amid it)
    }
    return s.ownRows ? s.rows[row] : maskSet.rows[s.key][row];
}

Skin* skinFor(const qmodel_t* model, int skinnum, int key)
{
    ensureLoaded();
    if (!model || model->type != mod_alias || key < 0 || key >= numKeys)
    {
        return nullptr;
    }
    char name[MAX_QPATH]; // (its file: a derived model's name without its "#rig2" and the like)
    q_strlcpy(name, model->name, sizeof(name));
    char* hash = ZA_STRCHR(name, '#');
    if (hash)
    {
        *hash = '\0';
    }
    Skin& s = addSkin(name, za::max(skinnum, 0), key);
    if (!s.read)
    {
        (void)readTexels(s);
    }
    return s.texels.empty() ? nullptr : &s;
}

int keyOf(int look)
{
    if (look <= 0)
    {
        return -1;
    }
    if (look & partPack)
    {
        return keyPack;
    }
    const int kind = (look & (partPack - 1)) / maxCategories;
    return kind >= 0 && kind < keyPack ? kind : -1;
}

int lookOf(int num)
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    return num >= 0 && num < static_cast<int>(looks.size()) ? looks[static_cast<za::SizeT>(num)] : 0;
}

namespace
{
int liveEliteKind(const Appearance& view, int num)
{
    const auto& looks = view.looks;
    if (num < 0 || num >= static_cast<int>(looks.size()))
    {
        return -1;
    }
    const int look = looks[static_cast<za::SizeT>(num)];
    return (look & (eliteBit | partPack | deadBit)) == eliteBit ? keyOf(look) : -1;
}
} // namespace

int liveEliteKind(const SeatCtx& ctx, int num)
{
    return liveEliteKind(perView.get(ctx), num);
}

za::Vector<Skin>& allSkins()
{
    ensureLoaded();
    return skins;
}

Skin* playerSkin(int skin)
{
    ensureLoaded();
    Skin& s = addSkin(bodySkins, za::clamp(skin, 0, 3), keyPlayer);
    if (!s.read)
    {
        (void)readTexels(s);
    }
    return s.texels.empty() ? nullptr : &s;
}

void preparePlayerSkin(int skin)
{
    if (Skin* s = playerSkin(skin))
    {
        (void)upload(*s);
    }
}

void reload()
{
    loadTable();
    loadMasks();
}

bool saveTable()
{
    ensureLoaded();
    za::String out{tableHead};
    char       line[256];
    for (int k = 0; k < static_cast<int>(countof(kindNames)); k++)
    {
        for (int c = 1; c < static_cast<int>(countof(categoryNames)); c++)
        {
            for (int p = 0; p < 2; p++)
            {
                const Spec& s = table.specs[k][c][p];
                if (s.set)
                {
                    q_snprintf(line,
                               sizeof(line),
                               "%-10s %-9s %-8s %5.2f %5.2f %5.2f   %5.2f  %5.2f  %5.2f\n",
                               kindNames[k],
                               categoryNames[c],
                               partNames[p],
                               s.rgb[0],
                               s.rgb[1],
                               s.rgb[2],
                               s.strength,
                               s.light,
                               s.tint);
                    out += line;
                }
            }
        }
    }
    return files::writeBytes(writePath(tableName()),
                             out.cStr(),
                             out.size()); // (LF, as shipped: a save of an unchanged file the same bytes; clothhue2)
}

bool saveMasks()
{
    ensureLoaded();
    za::String out{masksHead};
    char       line[512];
    q_strlcpy(line, "flesh", sizeof(line));
    for (int r = 0; r < 16; r++)
    {
        if (maskSet.flesh[r])
        {
            q_strlcat(line, va(" %d", r), sizeof(line));
        }
    }
    out += line;
    out += va("\nfleshnear %g %d\n", maskSet.nearShare, maskSet.nearRadius);
    for (int key = 0; key < numKeys; key++)
    {
        // (clothhue2: the player key's rows only when they differ from the built-in ones, rows 1 and 6: a file saved
        // without them reads the same, and his file stays as it was)
        if (key == keyPlayer && []
        {
            for (int r = 0; r < 16; r++)
            {
                if (maskSet.rows[keyPlayer][r] != ((r == 1 || r == 6) ? ClassClothes : ClassNone))
                {
                    return false;
                }
            }
            return true;
        }())
        {
            continue;
        }
        for (int klass = key == keyPlayer ? ClassNone : ClassClothes; klass <= ClassPack;
             klass++) // (the player's none too: rows 1, 6 default clothes)
        {
            q_snprintf(line, sizeof(line), "rows %-8s %-7s", keyNames[key], classNames[klass]);
            bool any = false;
            for (int r = 0; r < 16; r++)
            {
                if (maskSet.rows[key][r] == klass)
                {
                    q_strlcat(line, va(" %d", r), sizeof(line));
                    any = true;
                }
            }
            if (any)
            {
                out += line;
                out += "\n";
            }
        }
    }
    for (const Skin& s : skins)
    {
        if (s.ownRows)
        {
            q_snprintf(line, sizeof(line), "skinrows %s %d %s none\n", s.model.cStr(), s.skin, keyNames[s.key]);
            out += line;
            for (int klass = ClassClothes; klass <= ClassPack; klass++)
            {
                q_snprintf(line, sizeof(line), "skinrows %s %d %s %s", s.model.cStr(), s.skin, keyNames[s.key], classNames[klass]);
                for (int r = 0; r < 16; r++)
                {
                    if (s.rows[r] == klass)
                    {
                        q_strlcat(line, va(" %d", r), sizeof(line));
                    }
                }
                out += line;
                out += "\n";
            }
        }
        for (int klass = ClassClothes; klass <= ClassNever; klass++)
        {
            // (the texels in runs, a line every 24 runs)
            int       runs = 0;
            const int n    = static_cast<int>(s.paint.size());
            for (int t = 0; t < n;)
            {
                if (s.paint[static_cast<za::SizeT>(t)] != klass)
                {
                    t++;
                    continue;
                }
                int e = t;
                while (e + 1 < n && s.paint[static_cast<za::SizeT>(e + 1)] == klass)
                {
                    e++;
                }
                if (runs % 24 == 0)
                {
                    q_snprintf(line,
                               sizeof(line),
                               "%spaint %s %d %s %d %d %s",
                               runs ? "\n" : "",
                               s.model.cStr(),
                               s.skin,
                               keyNames[s.key],
                               s.w,
                               s.h,
                               classNames[klass]);
                    out += line;
                }
                out += e > t ? va(" %d-%d", t, e) : va(" %d", t);
                runs++;
                t = e + 1;
            }
            if (runs)
            {
                out += "\n";
            }
        }
    }
    return files::writeBytes(writePath(masksName()), out.cStr(), out.size()); // (LF, as shipped)
}

void parseEvent()
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    const int            num                      = MSG_ReadShort();
    const unsigned short look                     = static_cast<unsigned short>(MSG_ReadShort() & 0xffff);
    if (num < 0)
    {
        looks.clear();
        deaths.clear();
        drawnMarkers.clear();
        numLooks = 0;
    }
    else
    {
        if (num >= static_cast<int>(looks.size()))
        {
            looks.resize(static_cast<za::SizeT>(num + 1), 0);
            deaths.resize(static_cast<za::SizeT>(num + 1));
        }
        unsigned short& l = looks[static_cast<za::SizeT>(num)];
        numLooks += (look != 0 ? 1 : 0) - (l != 0 ? 1 : 0);
        l = look;
        // Its death: the fade starts as the dead bit arrives; one dead as you come in (a connect, a load) is faded already.
        Death&     d    = deaths[static_cast<za::SizeT>(num)];
        const bool dead = (look & deadBit) != 0;
        if (dead && !d.dead)
        {
            d.at = cls.signon == SIGNONS ? seat::currentCtx({}).client().time : -1.0e9;
        }
        d.dead = dead;
    }
    if (vr_humlook_known.value != static_cast<float>(numLooks))
    {
        Cvar_SetROM(vr_humlook_known.name, va("%d", numLooks)); // (read-only: the tests read it)
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_humlook_reload",
                   []
    {
        reload();
        Con_Printf("humlook: %d rows from %s, masks from %s\n", table.rows, tableName(), masksName());
    });
    Cmd_AddCommand("vr_humlook_info", info_f);
    Cmd_AddCommand("vr_humlook_voice", voice_f);
    Cmd_AddCommand("vr_humlook_dyetest", dyeTest_f);
    Cmd_AddCommand("vr_humlook_schemetest", schemeTest_f);
    Cmd_AddCommand("vr_humlook_glowtest", glowTest_f);
    Cmd_AddCommand("vr_humlook_fadetest", fadeTest_f);
    studioInit();
}

void humHue(const float c[3], const float p[4], const float q[2], float out[3])
{
    const float mx = za::max(c[0], za::max(c[1], c[2])), mn = za::min(c[0], za::min(c[1], c[2]));
    float       l      = (mx + mn) * 0.5f;
    float       s      = (mx - mn) / za::max(1.f - za::abs(2.f * l - 1.f), 1e-4f);
    s                  = za::clamp(p[3] + (1.f - p[3]) * za::clamp(s, 0.f, 1.f), 0.f, 1.f);
    s                  = za::clamp(s * p[1], 0.f, 1.f);
    const float k      = za::clamp(p[2] * 2.f - 1.f, -1.f, 1.f) * clothesLightReach;
    l                  = za::clamp((k >= 0.f ? l + (1.f - l) * k : l * (1.f + k)) * q[1], 0.f, 1.f);
    const float chroma = (1.f - za::abs(2.f * l - 1.f)) * s;
    for (int i = 0; i < 3; i++)
    {
        const float off  = i == 0 ? 0.f : i == 1 ? 4.f : 2.f; // (GLSL mod: never negative here, hue 0..1)
        float       m    = za::fmod(p[0] * 6.f + off, 6.f);
        m                = m < 0.f ? m + 6.f : m;
        const float h    = za::clamp(za::abs(m - 3.f) - 1.f, 0.f, 1.f);
        const float dyed = l + chroma * (h - 0.5f);
        out[i]           = c[i] + (dyed - c[i]) * q[0];
    }
}

bool playerRows(const entity_t* e, const float rgb[3], const float hsl[3], float rows[4][4], int* texels)
{
    if (!e || !e->model || e->model->type != mod_alias)
    {
        return false;
    }
    const char* name = e->model->name;
    Skin*       s    = nullptr;
    if (!ZA_STRNCMP(name, bodySkins, ZA_STRLEN(bodySkins)))
    {
        s = playerSkin(e->skinnum);
    }
    else if (!ZA_STRCMP(name, "progs/player.mdl"))
    {
        s = skinFor(e->model, e->skinnum, keyPlayer);
    }
    const int first = s ? upload(*s) : -1;
    if (first < 0)
    {
        return false;
    }
    if (texels)
    {
        *texels = 0;
        for (int t = 0; t < s->w * s->h; t++)
        {
            *texels += classAt(*s, t) == ClassClothes ? 1 : 0;
        }
    }
    ZA_MEMSET(rows, 0, sizeof(float) * 16);
    rows[0][0] = rgb[0];
    rows[0][1] = rgb[1];
    rows[0][2] = rgb[2];
    rows[0][3] = 1.f; // (all of it: the clothes' hue his; row 0's colour his at its fullest, for the readers)
    // (clothhue2: a hue shift, row 1 its parameters: his hue 0..1, saturation factor, lightness, the floor)
    float h    = za::fmod(hsl[0], 360.f);
    rows[1][0] = (h < 0.f ? h + 360.f : h) / 360.f;
    rows[1][1] = za::clamp(hsl[1], 0.f, 2.f) * za::clamp(vr_clothes_saturation.value, 0.f, 4.f); // (his tunables on top)
    rows[1][2] = za::clamp(hsl[2], 0.f, 1.f);
    rows[1][3] = za::clamp(vr_clothes_sat_floor.value, 0.f, 1.f);
    rows[2][0] = za::clamp(vr_clothes_lightness.value, 0.f, 4.f);
    rows[2][1] = -1.f; // (the hue shift's flag: the shader's HumHue)
    rows[3][0] = static_cast<float>(1 + first);
    rows[3][1] = static_cast<float>(s->w);
    rows[3][2] = static_cast<float>(s->h);
    rows[3][3] = studioOverlay() ? 1.f : 0.f; // (the Texture Studio's Show the Masks: clothhue2)
    return true;
}

bool playerMaskStats(const int  skin,
                     int        clothes[playerMaskBlocks],
                     int        all[playerMaskBlocks],
                     int        armour[2],
                     int        flesh[2],
                     const bool made)
{
    Skin* const sp = playerSkin(skin);
    if (!sp)
    {
        return false;
    }
    Skin&      s       = *sp;
    const auto blockOf = [](const float u, const float v)
    {
        return u < 0.5f ? (v < 0.4f ? 0 : v < 0.5f ? 1 : 3) : (v < 0.5f ? 2 : v < 0.65f ? 5 : 4);
    };
    for (int b = 0; b < playerMaskBlocks; b++)
    {
        clothes[b] = all[b] = 0;
    }
    for (int y = 0; y < s.h; y++)
    {
        for (int x = 0; x < s.w; x++)
        {
            const int b = blockOf((static_cast<float>(x) + 0.5f) / static_cast<float>(s.w),
                                  (static_cast<float>(y) + 0.5f) / static_cast<float>(s.h));
            all[b]++;
            clothes[b] += (made ? madeClassAt(s, y * s.w + x) : classAt(s, y * s.w + x)) == ClassClothes ? 1 : 0;
        }
    }
    // (the skin's own texels: its armour's and its flesh's colours, under a dyed mask texel or not)
    armour[0] = armour[1] = flesh[0] = flesh[1] = 0;
    const int      mark                         = Hunk_LowMark();
    int            w = 0, h = 0;
    enum srcformat fmt;
    const byte*    data = Image_LoadImage(va("%s_%02d_00", bodySkins, za::clamp(skin, 0, 3)), &w, &h, &fmt);
    if (!data || fmt != SRC_RGBA || w != 2 * s.w || h != 2 * s.h) // (exactly twice: gemrev2, an odd one's last column)
    {
        Hunk_FreeToLowMark(mark);
        return false;
    }
    za::U32 armourRgb[30], fleshRgb[16];
    int     n = 0;
    for (const int first : {180, 198, 67})
    {
        for (int i = first; i < first + 10; i++)
        {
            armourRgb[n++] = d_8to24table[i] & 0xffffffu;
        }
    }
    for (int i = 0; i < 16; i++)
    {
        fleshRgb[i] = d_8to24table[112 + i] & 0xffffffu;
    }
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            const byte* p = data + (static_cast<za::SizeT>(y) * static_cast<za::SizeT>(w) + static_cast<za::SizeT>(x)) * 4;
            const za::U32 c    = static_cast<za::U32>(p[0]) | (static_cast<za::U32>(p[1]) << 8) |
                                 (static_cast<za::U32>(p[2]) << 16);
            const int     t    = (y / 2) * s.w + x / 2;
            const bool    dyed = (made ? madeClassAt(s, t) : classAt(s, t)) == ClassClothes;
            for (const za::U32 a : armourRgb)
            {
                if (a == c)
                {
                    armour[1]++;
                    armour[0] += dyed ? 1 : 0;
                    break;
                }
            }
            for (const za::U32 f : fleshRgb)
            {
                if (f == c)
                {
                    flesh[1]++;
                    flesh[0] += dyed ? 1 : 0;
                    break;
                }
            }
        }
    }
    Hunk_FreeToLowMark(mark);
    return true;
}

static bool hasFace(const entity_t* e, int kind)
{
    if (kind < 0 || kind >= numKinds)
        return false;
    char source[MAX_QPATH];
    return !q_strcasecmp(faceName(*e, source), modelmeta::path(hitreact_detail::armedRigs[kind].model));
}

void instanceRows(const entity_t* e, float rows[4][4])
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    ZA_MEMSET(rows, 0, sizeof(float) * 16);
    if (!cl_entities || e < cl_entities || e >= cl_entities + cl_max_edicts)
    {
        return;
    }
    const int num = static_cast<int>(e - cl_entities);
    if (const JawPose jaw = jawPose(*e, num); jaw.kind >= 0)
    {
        // A negative overlay encodes the face layout and jaw opening (alias.frag).
        rows[3][3] = -1.f - static_cast<float>(eyeLayout(jaw.kind)) - jaw.open * 0.5f;
    }
    if (numLooks <= 0 || !vr_humlook.value)
        return;
    const int look = lookOf(num);
    const int key  = keyOf(look);
    if (key < 0)
    {
        return;
    }
    const int  part  = key == keyPack ? 1 : 0;
    const int  body  = look & (partPack - 1);
    const bool elite = (look & eliteBit) && !vr_elite_eyes.value;
    // The gold style alone overrides weapon colours.
    const Spec* clothes = part ? nullptr : spec(body / maxCategories, elite ? catElite : body % maxCategories, 0);
    const Spec* pack    = spec(body / maxCategories, body % maxCategories, 1);
    clothes             = clothes && clothes->set ? clothes : nullptr;
    pack                = pack && pack->set ? pack : nullptr;
    if (elite && !pack)
    {
        pack = spec(body / maxCategories, catElite, 1);
        pack = pack && pack->set ? pack : nullptr;
    }
    const bool overlay = studioOverlay();
    if (!clothes && !pack && !overlay && !studioCursorOn())
    {
        return;
    }
    Skin*     s     = skinFor(e->model, e->skinnum, key);
    const int first = s ? upload(*s) : -1;
    if (first < 0)
    {
        return;
    }
    if (clothes)
    {
        rows[0][0] = clothes->rgb[0];
        rows[0][1] = clothes->rgb[1];
        rows[0][2] = clothes->rgb[2];
        rows[0][3] = clothes->strength;
        rows[2][0] = clothes->light;
        rows[2][1] = clothes->tint;
        if (elite && vr_elite_pulse.value > 0.f)
        {
            // (the elite's pulse: its dark gold row glows towards bright gold and back, brighter as it does; each one
            // on its own phase by its number. The MP test reads the row at rest: rows[0] is the table's colour at t 0.)
            const float phase = static_cast<float>(cl.time) * vr_elite_pulse_hz.value * 6.2831853f +
                                static_cast<float>(num) * 1.7f;
            // (dead: the pulse fades out with the marker, eliteFade; the elite dye itself stays)
            const float t = za::clamp(vr_elite_pulse.value, 0.f, 1.f) * (0.5f + 0.5f * za::sin(phase)) * eliteFade(num);
            constexpr float gold[3] = {1.f, 0.85f, 0.35f};
            for (int c = 0; c < 3; c++)
            {
                rows[0][c] = clothes->rgb[c] + (gold[c] - clothes->rgb[c]) * t;
            }
            rows[2][0] = clothes->light * (1.f + t);
        }
    }
    if (pack)
    {
        rows[1][0] = pack->rgb[0];
        rows[1][1] = pack->rgb[1];
        rows[1][2] = pack->rgb[2];
        rows[1][3] = pack->strength;
        rows[2][2] = pack->light;
        rows[2][3] = pack->tint;
    }
    rows[3][0] = static_cast<float>(first + 1);
    rows[3][1] = static_cast<float>(s->w);
    rows[3][2] = static_cast<float>(s->h);
    if (overlay)
        rows[3][3] = 1.f;
}

bool isElite(int num)
{
    return (lookOf(num) & eliteBit) != 0;
}

float eliteFade(int num)
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    if (num < 0 || num >= static_cast<int>(deaths.size()) || !deaths[static_cast<za::SizeT>(num)].dead)
    {
        return 1.f;
    }
    const float  span  = vr_elite_death_fade.value;
    const double since = cl.time - deaths[static_cast<za::SizeT>(num)].at;
    if (span <= 0.f || since >= static_cast<double>(span))
    {
        return 0.f;
    }
    // (smoothstep: eases out of full and into nothing, no step at either end)
    const float x = za::clamp(static_cast<float>(since) / span, 0.f, 1.f);
    return 1.f - x * x * (3.f - 2.f * x);
}

namespace
{
// The light `e` is drawn in (1: a lightmap's full 128, as the shader shows it): R_AliasLightFinish's colour `light`
// (overbright models' doubled by the shader), and the dynamic lights the shader adds per pixel reckoned at its origin
// as Quake's flat model light did (the frame's few lights: a loop on the CPU, once an elite's instance).
[[nodiscard]] float eliteLightLevel(const entity_t* e, const float light[3])
{
    const auto luma  = [](const float* c) { return 0.3f * c[0] + 0.59f * c[1] + 0.11f * c[2]; };
    float      level = luma(light) * (gl_overbright_models.value != 0.f ? 2.f : 1.f);
    if (VR_ModelDlightsPerPixel())
    {
        float dyn = 0.f;
        for (int i = 0; i < r_framedata.numlights; i++)
        {
            const gpulight_t* l = &r_lightbuffer.lights[i];
            if (l->shadow[3] != 0.f) // (a map light's shadow entry)
            {
                continue;
            }
            const float d[3] = {e->origin[0] - l->pos[0], e->origin[1] - l->pos[1], e->origin[2] - l->pos[2]};
            const float dist = za::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
            if (dist < l->radius)
            {
                dyn += (l->radius - dist) * VR_SpotCone(l, e->origin) * luma(l->color);
            }
        }
        level += dyn * (1.f / 128.f);
    }
    return level;
}
} // namespace

// Creatures have no clothing mask. Use its two unused rows for eye coordinates in the
// source skin, so posed models follow their animation without any new instance data.
namespace
{
struct CreatureEyes
{
    ankerl::unordered_dense::map<const qmodel_t*, int> byModel;
};
mem::Cache<CreatureEyes> creatureEyeCache{"creature eye faces", mem::ModelSlots | mem::GameDirChange};
} // namespace

static bool creatureEyes(const entity_t& e, float (*rows)[4])
{
    if (!e.model || e.model->type != mod_alias)
        return false;
    struct Face
    {
        const char* name;
        float       width, height, x, y, separation, rx, ry;
    };
    static constexpr Face faces[] = {
        {"progs/dog.mdl", 256, 256, 44.5f, 23.5f, 0, 2.4f, 1.65f},
        {"progs/mon_dog.mdl", 256, 256, 44.5f, 23.5f, 0, 2.4f, 1.65f},
        {"progs/zombie.mdl", 256, 256, 64, 24, 6, 2.8f, 2},
        {"progs/wizard.mdl", 256, 256, 66, 14, 4, 2.4f, 1.4f},
        {"progs/demon.mdl", 308, 177, 75, 29, 11, 3.2f, 1.7f},
        {"progs/mon_demon.mdl", 308, 177, 75, 29, 11, 3.2f, 1.7f},
        {"progs/shalrath.mdl", 448, 224, 109, 15, 8, 3, 1.6f},
        {"progs/shambler.mdl", 256, 256, 64, 137, 9, 3.8f, 1.9f},
        {"progs/mon_shambler.mdl", 256, 256, 64, 137, 9, 3.8f, 1.9f},
        {"progs/grem.mdl", 308, 169, 75, 33, 8, 3.4f, 1.75f},
        {"progs/scor.mdl", 308, 156, 106, 91, 10, 3, 2},
        {"progs/mummy.mdl", 168, 194, 41, 16, 4, 2, 1.2f},
        {"progs/mon_zombie.mdl", 168, 194, 41, 16, 4, 2, 1.2f},
        {"progs/wrath.mdl", 248, 194, 62.5f, 170.5f, 23, 9, 7},
        {"progs/mon_wraith.mdl", 248, 194, 62.5f, 170.5f, 23, 9, 7},
        {"progs/s_wrath.mdl", 308, 186, 77, 22, 5, 2.5f, 1.8f},
        {"progs/morph_az.mdl", 276, 195, 82, 20, 4, 2.2f, 1.4f},
        {"progs/morph_eg.mdl", 276, 195, 82, 20, 4, 2.2f, 1.4f},
        {"progs/morph_gr.mdl", 276, 195, 82, 20, 4, 2.2f, 1.4f},
        {"progs/lavaman.mdl", 300, 194, 54, 20.5f, 5.5f, 2.6f, 1.6f},
        {"owned/mg3/progs/lavaman.mdl", 300, 194, 54, 20.5f, 5.5f, 2.6f, 1.6f},
        {"progs/e2/mon_brute.mdl", 512, 256, 45, 64, 15, 5, 2.2f},
        {"progs/mon_knight.mdl", 272, 150, 69, 16, 4, 2.3f, 1.3f},
        {"progs/mon_hknight.mdl", 308, 154, 87, 15, 4, 2.3f, 1.3f},
        {"progs/mon_dguardq.mdl", 308, 154, 87, 15, 4, 2.3f, 1.3f},
        {"progs/mon_dlord.mdl", 308, 154, 87, 15, 4, 2.3f, 1.3f},
        {"progs/mon_dprince.mdl", 320, 160, 67.5f, 19.5f, 4, 1.8f, 1},
        {"progs/mon_dcrossbow.mdl", 320, 160, 67.5f, 19.5f, 4, 1.8f, 1},
        {"progs/mon_dsergeant.mdl", 320, 160, 67.5f, 19.5f, 4, 1.8f, 1},
        {"progs/mon_justice.mdl", 256, 256, 78, 33, 6, 4.2f, 1.35f},
        {"progs/mon_judge.mdl", 256, 256, 78, 33, 6, 4.2f, 1.35f},
        {"progs/mon_dguard.mdl", 320, 160, 67.5f, 19.5f, 4, 1.8f, 1},
        {"progs/mon_dknight.mdl", 320, 160, 67.5f, 19.5f, 4, 1.8f, 1},
        {"progs/mon_dfury.mdl", 320, 160, 67.5f, 19.5f, 4, 1.8f, 1},
        {"progs/mon_spiderb.mdl", 204, 151, 68, 19, 4, 2, 1.4f},
        {"progs/mon_spiderg.mdl", 204, 151, 68, 19, 4, 2, 1.4f},
        {"progs/mon_skullwiz.mdl", 544, 206, 112, 26, 3, 1.9f, 1.6f},
        {"progs/mon_lostsoul.mdl", 128, 128, 19, 36, 8, 3.5f, 2},
        {"progs/mon_gaunt.mdl", 340, 192, 86, 13, 3, 2, 1.3f},
        {"progs/mon_gargoyle.mdl", 356, 211, 115, 77, 0, 3, 2},
        {"progs/mon_minotaur.mdl", 260, 256, 74, 40, 0, 3.2f, 2},
        {"progs/mon_voreling.mdl", 128, 128, 31, 16, 3, 1.8f, 1.2f},
        {"progs/mon_vorelingp.mdl", 128, 128, 31, 16, 3, 1.8f, 1.2f},
        {"progs/mon_centurion.mdl", 604, 195, 62, 19, 0, 8, 1.8f},
        {"progs/mon_zombiek.mdl", 160, 160, 44, 17, 4, 2, 1.3f},
        {"progs/mon_shalrath.mdl", 212, 195, 54, 22, 4, 2, 1.3f},
        {"progs/mon_wizard.mdl", 216, 195, 56, 13, 4, 2, 1.2f},
    };
    int        index = -1;
    const auto it    = creatureEyeCache.byModel.find(e.model);
    if (it != creatureEyeCache.byModel.end())
    {
        index = it->second;
    }
    else
    {
        char        source[MAX_QPATH];
        const char* path = faceName(e, source);
        for (int i = 0; i < static_cast<int>(countof(faces)); ++i)
        {
            if (!q_strcasecmp(path, faces[i].name))
            {
                index = i;
                break;
            }
        }
        creatureEyeCache.byModel.emplace(e.model, index);
    }
    if (index < 0)
        return false;
    if (rows)
    {
        const auto& f = faces[index];
        rows[0][0]    = f.width;
        rows[0][1]    = f.height;
        rows[0][2]    = f.x;
        rows[0][3]    = f.y;
        rows[1][0]    = f.separation;
        rows[1][1]    = f.rx;
        rows[1][2]    = f.ry;
        rows[1][3]    = 0.15f;
    }
    return true;
}

void eliteGlow(const entity_t* e, float out[4], const float* light, float (*rows)[4])
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    ZA_MEMSET(out, 0, sizeof(float) * 4);
    if (vr_elite_glow.value <= 0.f || vr_elite_glow_on.value == 0.f || !cl_entities || !e)
    {
        return;
    }
    const entity_t* drawn = e;
    const bool      worn  = e < cl_entities || e >= cl_entities + cl_max_edicts;
    const bool      eyes  = vr_elite_eyes.value != 0.f;
    if (worn)
    {
        if (eyes)
        {
            return;
        }
        e = agarmor::sourceOf(e); // (an armour's plates or its joints' leather: its wearer's)
        if (!e || e < cl_entities || e >= cl_entities + cl_max_edicts)
        {
            return;
        }
    }
    const int num  = static_cast<int>(e - cl_entities);
    const int look = lookOf(num);
    if (!(look & eliteBit) || (eyes && (look & partPack)))
    {
        return;
    }
    // Dead: fading out over vr_elite_death_fade, then none (his note 2026-11-30); its plates' outline with it (sourceOf).
    const float fade = eliteFade(num);
    if (fade <= 0.f)
    {
        return;
    }
    float strength = za::clamp(vr_elite_glow.value, 0.f, 4.f) * fade * markerPulse(num);
    // Weaker in the dark (vr_elite_glow_light_adapt; his note 2026-11-28: too strong in dark areas): by its light's
    // share of vr_elite_glow_light_ref, never under vr_elite_glow_light_floor. (No light given: a test's read, full.)
    const float adapt = eyes ? 0.f : za::clamp(vr_elite_glow_light_adapt.value, 0.f, 1.f);
    if (light)
    {
        const float level = eliteLightLevel(drawn, light);
        const float share = za::clamp(level / za::max(vr_elite_glow_light_ref.value, 0.01f), 0.f, 1.f);
        const float by = adapt > 0.f
                             ? za::max(1.f - adapt * (1.f - share), za::clamp(vr_elite_glow_light_floor.value, 0.f, 1.f))
                             : 1.f;
        strength *= by;
        if (!worn) // (its body's: vr_humlook_info)
        {
            if (static_cast<int>(drawnMarkers.size()) <= num)
            {
                drawnMarkers.resize(static_cast<za::SizeT>(num + 1));
            }
            drawnMarkers[static_cast<za::SizeT>(num)] = DrawnMarker{level, by};
        }
    }
    if (eyes)
    {
        const int  kind     = keyOf(look);
        const bool creature = (look & (partPack - 1)) == 15 * 16;
        if (creature ? !creatureEyes(*e, rows) : !hasFace(e, kind))
        {
            return;
        }
        const glm::vec3 rgb = hsv(vr_elite_eye_hue.value, 0.97f, 3.5f * strength);
        out[0]              = rgb.r;
        out[1]              = rgb.g;
        out[2]              = rgb.b;
        out[3]              = creature ? -7.f : -1.f - static_cast<float>(eyeLayout(kind));
        if (vr_elite_eye_flames.value)
        {
            // A stable phase per actor. Reserve a zero fraction for trails off.
            out[3] -= static_cast<float>(1 + (num * 79 % 127)) / 128.f;
        }
        return;
    }
    const float colour[3] = {za::clamp(vr_elite_glow_r.value, 0.f, 1.f),
                             za::clamp(vr_elite_glow_g.value, 0.f, 1.f),
                             za::clamp(vr_elite_glow_b.value, 0.f, 1.f)};
    for (int c = 0; c < 3; c++)
    {
        out[c] = colour[c] * strength;
    }
    // w: its rim's power and its fill packed (eliteGlowRim, eliteGlowFill; the shader's EliteMarker): the power's
    // halves as the whole part (1 .. 16: 0.5 .. 8, kept small for a half-float's precision), half its fill as the
    // fraction; never 0 while lit. (The plates: their outline alone, no fill over their faces: the tier's colour stays
    // clearly read under the gold trim.)
    const float power  = 2.f / za::clamp(vr_elite_glow_width.value, 0.25f, 4.f);
    const float halves = za::clamp(static_cast<float>(static_cast<int>(power * 2.f + 0.5f)), 1.f, 16.f);
    out[3]             = halves + 0.5f * (worn ? 0.f : za::clamp(vr_elite_glow_fill.value, 0.f, 1.f));
}

float eliteGlowFill(const float glow[4])
{
    return glow[3] > 0.f ? (glow[3] - static_cast<float>(static_cast<int>(glow[3]))) * 2.f : 0.f;
}

float eliteGlowRim(const float glow[4])
{
    return static_cast<float>(static_cast<int>(za::max(glow[3], 0.f))) * 0.5f;
}

void testFrame()
{
    auto& [looks, drawnMarkers, deaths, numLooks] = appearance();
    FadeTest& t                                   = fadeTest;
    if (t.step == 0 || t.seat != CL_SeatIndex())
    {
        return;
    }
    constexpr const char* name = "humlook fadetest";
    t.frames++;
    const bool playing = svstatus::local().active && cl_entities && cls.signon == SIGNONS;
    if (t.step == 1 && !playing && t.frames <= 72 * 15)
    {
        return; // (its game still loading)
    }
    if (!playing)
    {
        t.tally.check(false,
                      name,
                      t.step == 1 ? "timed out: no game (vr_scenario elite_marker first)" : "the game ended mid-test");
        t.tally.verdict(name);
        t.step = 0;
        return;
    }
    const float span = za::max(vr_elite_death_fade.value, 0.f);
    if (t.step == 1) // three living elite bodies on the client (the ordinary armed ones made elite once)
    {
        int found = 0, ordinary[3] = {}, ordinaries = 0;
        for (int i = svstatus::local().capacity + 1; i < static_cast<int>(looks.size()) && i < cl_max_edicts; i++)
        {
            const int look = looks[static_cast<za::SizeT>(i)];
            if (look <= 0 || (look & partPack) || (look & deadBit) || !cl_entities[i].model)
            {
                continue;
            }
            if ((look & eliteBit) && found < 3)
            {
                t.elites[found++] = i;
            }
            else if (!(look & eliteBit) && ordinaries < 3)
            {
                ordinary[ordinaries++] = i;
            }
        }
        if (found >= 3)
        {
            t.step   = 2;
            t.frames = 0;
        }
        else if (t.frames == 1 || t.frames % 36 == 0)
        {
            for (int k = 0; k < ordinaries && k < 3 - found; k++)
            {
                Cbuf_AddText(va("vr_attr_set elite 1 %d\n", ordinary[k]));
            }
        }
        if (t.step == 1 && t.frames > 72 * 15)
        {
            t.tally.check(false, name, "timed out: three living elites never seen (vr_scenario elite_marker first)");
            t.tally.verdict(name);
            t.step = 0;
        }
        return;
    }
    if (t.step == 2) // settled: all three at full, then two killed on the server
    {
        if (t.frames < 3)
        {
            return;
        }
        t.full    = markerOf(t.elites[2]);
        bool same = t.full > 0.f;
        for (int k = 0; k < 3; k++)
        {
            same = same && za::abs(markerOf(t.elites[k]) - t.full) < 1e-4f && eliteFade(t.elites[k]) == 1.f;
        }
        Con_Printf("humlook fadetest: elites %d (to kill), %d (to overkill), %d (left alive); marker %.3f\n",
                   t.elites[0],
                   t.elites[1],
                   t.elites[2],
                   t.full);
        t.tally.check(same, name, "the three living elites' marker not all at full before the kill");
        const float h0 = localpose::host().actors.hurtToDeath(t.elites[0], 0.f, 0); // (just past its health: a corpse or a ragdoll)
        const float h1 = localpose::host().actors.hurtToDeath(t.elites[1], 400.f, 2); // (400 a hit, its corpse hit twice more: overkilled)
        Con_Printf("humlook fadetest: killed %d (health %.0f, %s), overkilled %d (health %.0f, %s)\n",
                   t.elites[0],
                   h0,
                   cl_entities[t.elites[0]].model ? cl_entities[t.elites[0]].model->name : "-",
                   t.elites[1],
                   h1,
                   cl_entities[t.elites[1]].model ? cl_entities[t.elites[1]].model->name : "-");
        t.tally.check(h0 <= 0.f && h1 <= 0.f, name, "the two elites not killed");
        t.killedAt = cl.time;
        t.last[0] = t.last[1] = t.full;
        t.step                = 3;
        t.frames              = 0;
        return;
    }
    // step 3: sampled each frame from the kill
    const double since = cl.time - t.killedAt;
    float        g[3];
    for (int k = 0; k < 3; k++)
    {
        g[k] = markerOf(t.elites[k]);
    }
    for (int k = 0; k < 2; k++)
    {
        t.maxStep[k] = za::max(t.maxStep[k], t.last[k] - g[k]);
        t.rose[k]    = t.rose[k] || g[k] > t.last[k] + 1e-4f;
        if (g[k] <= 0.f && t.zeroAt[k] < 0.0)
        {
            t.zeroAt[k] = since;
        }
        if (t.atHalf[k] < 0.f && since >= static_cast<double>(span) * 0.5)
        {
            t.atHalf[k] = g[k] / t.full;
        }
        t.last[k] = g[k];
    }
    t.aliveSteady = t.aliveSteady && za::abs(g[2] - t.full) < 1e-4f;
    if (t.frames % 18 == 1)
    {
        Con_Printf("humlook fadetest: t %.2f s: killed %.3f, overkilled %.3f, alive %.3f\n", since, g[0], g[1], g[2]);
    }
    // (the dye's rows, the killed one's and the living one's, this frame and the last: a pulse changes them each frame)
    const int pulseOf[2] = {t.elites[0], t.elites[2]};
    float     rows[2][4][4];
    for (int k = 0; k < 2; k++)
    {
        instanceRows(&cl_entities[pulseOf[k]], rows[k]);
    }
    const bool finished = since >= static_cast<double>(span) + 0.5 || t.frames >= 72 * 30;
    if (!finished)
    {
        ZA_MEMCPY(t.prevRows, rows, sizeof(rows));
        return;
    }
    // Its plates are dark. Only a living gold elite can still pulse.
    for (int v = 0; v < cl_numvisedicts; v++)
    {
        const entity_t* e = cl_visedicts[v];
        if (e && (e < cl_entities || e >= cl_entities + cl_max_edicts) && agarmor::sourceOf(e) == &cl_entities[t.elites[0]])
        {
            float pg[4];
            eliteGlow(e, pg);
            t.plates++;
            t.platesLit += pg[3] != 0.f ? 1 : 0;
        }
    }
    const bool  deadSteady = ZA_MEMCMP(rows[0], t.prevRows[0], sizeof(rows[0])) == 0;
    const bool  pulsing    = !vr_elite_eyes.value && vr_elite_pulse.value > 0.f;
    const bool  aliveWaves = ZA_MEMCMP(rows[1], t.prevRows[1], sizeof(rows[1])) != 0;
    const char* what[2]    = {"killed", "overkilled"};
    for (int k = 0; k < 2; k++)
    {
        Con_Printf(
            "humlook fadetest: %s: 0 at %.3f s (span %.2f), at half the span x%.2f, largest drop in a frame %.4f (x%.3f "
            "of full)%s\n",
            what[k],
            t.zeroAt[k],
            span,
            t.atHalf[k],
            t.maxStep[k],
            t.maxStep[k] / t.full,
            t.rose[k] ? ", ROSE" : "");
        // (the dead bit arrives a server frame after the kill: a frame or two late)
        t.tally.check(t.zeroAt[k] >= 0.0 && t.zeroAt[k] <= static_cast<double>(span) + 0.1,
                      name,
                      va("%s: not 0 within the span", what[k]));
        t.tally.check(t.zeroAt[k] >= static_cast<double>(span) - 0.1,
                      name,
                      va("%s: gone before the span (not a fade)", what[k]));
        t.tally.check(t.maxStep[k] <= 0.03f * t.full && !t.rose[k], name, va("%s: not smooth (a jump, or rising)", what[k]));
        t.tally.check(t.atHalf[k] > 0.3f && t.atHalf[k] < 0.7f, name, va("%s: not about half way at half the span", what[k]));
        t.tally.check(t.last[k] == 0.f, name, va("%s: not off at the end", what[k]));
    }
    Con_Printf("humlook fadetest: alive %s; killed one's plates %d, lit %d; its dye pulse %s, the living one's %s; elite flag kept %s\n",
               t.aliveSteady ? "steady" : "CHANGED",
               t.plates,
               t.platesLit,
               deadSteady ? "stopped" : "ON",
               aliveWaves ? "on" : "off",
               isElite(t.elites[0]) ? "yes" : "no");
    t.tally.check(t.aliveSteady, name, "the living elite's marker changed");
    t.tally.check(t.platesLit == 0, name, "the killed elite's plates still glow");
    t.tally.check(deadSteady, name, "the killed elite's dye still pulses");
    t.tally.check(aliveWaves == pulsing, name, "unexpected living elite dye pulse");
    t.tally.check(isElite(t.elites[0]), name, "the killed elite lost its elite flag");
    const auto& view = appearance();
    t.tally.check(liveEliteKind(view, t.elites[0]) < 0 && liveEliteKind(view, t.elites[1]) < 0 &&
                      liveEliteKind(view, t.elites[2]) >= 0,
                  name,
                  "wrong ember sources after death");
    t.tally.verdict(name);
    t.step = 0;
}

} // namespace qvr::humlook

extern "C" qvk_range VR_HumlookWords(void)
{
    // (what is used so far: the masks of the models drawn next are written behind it)
    return {qvr::humlook::buffer, 0, static_cast<uint32_t>(qvr::humlook::bufferUsed * static_cast<int>(sizeof(za::U32)))};
}
