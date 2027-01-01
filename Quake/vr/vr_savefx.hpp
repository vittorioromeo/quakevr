// vr_savefx.hpp -- client gear and world marks kept in saved games (savefx, his request 2026-12-05; ROUND26 "savefx"):
// the grass's burn and cut map (vr_grassburn.cpp), the hanging moss's burns and cuts (vr_amb_moss.cpp) and the cobwebs'
// damage (vr_amb_webs.cpp), the trees' boughs' (vr_treeboughs.cpp). Before, a loaded game showed them all fresh.
//
// They ride in the save as comment lines after its header, as the permanent decals do (COM_Parse skips them):
// "// qvrfx 1 map <map> time <cl.time> n <bytes>", then "// qvrf <base64>" lines of a blob of sections (a tag, a length,
// the section's bytes; an unknown tag skipped). The grass's cell layers are PackBits run-length coded (a burnt or cut
// chunk is mostly zeros and full cells). A save without the lines (an older build's) loads as before: everything fresh.
//
// Read with the save (VR_ReadSaveInfo: staged), confirmed by the load (VR_OnLoadGame), armed at the client's next
// clear (its new serverinfo: the loaded map) and applied there: the grass and webs at once (after their own clears),
// the moss and trees when indexed. These world marks belong to the host's view.
// Each player's controls and gear have a separate PlayerSnapshot sent privately at signon.
#pragma once
#include "vr_player_snapshot.hpp"
struct sizebuf_s;

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr
{
class SeatCtx;
}
namespace qvr::savefx
{

// Stable tags shared with the legacy world blob. Append new player tags before Count.
// vr_savefx.cpp requires exactly one gear or control registration for each player tag.
enum class Section : za::U8
{
    PlayerField = 0,
    Grass       = 1, // vr_grassburn.cpp: the burn map's burnt and cut chunks
    Moss        = 2, // vr_amb_moss.cpp: the burns kept for the map and the strands cut
    Webs        = 3, // vr_amb_webs.cpp: the damaged webs, by key
    Boughs      = 4, // vr_treeboughs.cpp: the trees' boughs cut and burnt, by number
    Lighter     = 5,
    Lamp        = 6,
    Prone       = 7,
    Lean        = 8,
    Aim         = 9,
    Crouch      = 10,
    BulletTime  = 11,
    GearLights  = 12,
    Sprint      = 13,
    SawCord     = 14,
    Rubble      = 15, // vr_rubble.cpp: the host's settled pieces and their supports
    Count
};

// A section being written: little-endian values, PackBits runs.
struct Writer
{
    za::Vector<za::U8>& out;

    void u8(za::U8 v);
    void u16(za::U16 v);
    void u32(za::U32 v);
    void u64(za::U64 v);
    void i32(za::I32 v);
    void f32(float v);
    void packed(const za::U8* data, za::SizeT n); // PackBits: n bytes in runs and literals
};

// A section being read: `ok` false once anything ran past its end (the rest reads as zeros; the caller drops it).
struct Reader
{
    const za::U8* p{nullptr};
    const za::U8* end{nullptr};
    bool          ok{false};

    [[nodiscard]] za::U8  u8();
    [[nodiscard]] za::U16 u16();
    [[nodiscard]] za::U32 u32();
    [[nodiscard]] za::U64 u64();
    [[nodiscard]] za::I32 i32();
    [[nodiscard]] float   f32();
    bool                  packed(za::U8* out, za::SizeT n); // false: cut short or longer than n
};

// The armed save's section for `map` (cl.mapname's form: "e1m3"), taken once; ok false if none. `shift`: what to add
// to a saved cl.time to be the loaded game's (the load's server time less the save's client time).
[[nodiscard]] Reader take(Section s, const char* map, float& shift);

void readSaveLines(const char* text); // VR_ReadSaveInfo: the loading save's lines staged (none: nothing restored)
void onLoadGame();                    // VR_OnLoadGame: the staged lines are the loaded game's (armed at the next clear)
bool capturePlayer(int seat, PlayerSnapshot& out);
void readPlayer(const SeatCtx& ctx);
void sendPlayer(const SeatCtx& ctx, sizebuf_s& reliable);
void restoreControls();               // before sampling input on the first frame after signon
void restoreGear(const SeatCtx& ctx); // once the loaded player's hands are available

void init(); // its commands (vr_savefx_info, vr_savefx_test)
void testFrame();

} // namespace qvr::savefx
