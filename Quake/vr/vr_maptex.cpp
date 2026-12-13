// vr_maptex.cpp -- a map's textures that carry no pixels, filled from the player's own Quake maps (yardmaps;
// docs/vr-port/MAPPING.md "id's textures by name"). A shipped map built with id's textures keeps each texture's name
// and size in its file and nothing of its picture (Misc/quakevr/maps/bsp_strip_textures.py: the pixels zeroed, the
// miptex's offsets 0). Mod_LoadTextures asks here for each such texture: the same name and size is looked up in the
// maps the game can load (id1's pak0 and pak1, the rerelease's, a mission pack's: the "maps" list), their texture
// directories read one map at a time until it is found and remembered for the session, and its pixels read from that
// map's file. One not found anywhere is a plain two-tone check, said once a map on the console.
//
// Everything after this is as with an embedded texture: the pixels are in the model's texture_t, so the uploads, the
// fullbrights, the replacements by name, the made normal maps, the rubble's and a door's pieces' skins are the same.
// A dedicated server never asks (it uploads nothing); a map's checksum is its file's, the same on every machine.

#include "q_types.h"
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "console.h"
#include "sys.h"
#include "cmd.h"
#include "filelist.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_api_render.h"
#include "vr_maptex.hpp"

namespace qvr::maptex
{
namespace
{

constexpr int  nameSize   = 16; // a miptex's name
constexpr int  headerSize = 40; // a miptex's header: its name, width, height, four offsets
constexpr int  texLump    = 2;  // the textures' lump in a BSP's header
constexpr int  lumpCount  = 15;
constexpr int  mostTex    = 4096;      // a map's textures at most (a sane file)
constexpr int  mostSide   = 4096;      // a texture's side at most
constexpr int  checkShift = 4;         // the stand-in's squares: 16 texels
constexpr byte checkA = 3, checkB = 6; // ... two of the palette's dark greys

struct Entry
{
    char name[nameSize + 1];
    char map[MAX_QPATH]; // the map it is in ("e1m1")
    int  width, height;
    int  at; // its pixels' offset in that map's file
};

struct State
{
    za::Vector<Entry> known;          // the textures met in the maps read so far (the first map's wins)
    filelist_item_t*  next{nullptr};  // the next map to read; null: all read
    int               generation{-1}; // extralevels_generation when `next` was taken
    int               mapsRead{0};
    int               filled{0}, missing{0}; // for the map loading now
    double            seconds{0.0};          // ... spent here (the maps' directories read, the pixels read)
    char              loading[MAX_QPATH]{};  // ... its name
    char              firstMissing[nameSize + 1]{};
};
State state; // seat-shared: the one file system's maps, read by the one loader

[[nodiscard]] int readInt(const byte* p)
{
    int v;
    memcpy(&v, p, sizeof(v));
    return LittleLong(v);
}

[[nodiscard]] const Entry* find(const char* name, int width, int height)
{
    for (const Entry& e : state.known)
    {
        if (e.width == width && e.height == height && !q_strcasecmp(e.name, name))
        {
            return &e;
        }
    }
    return nullptr;
}

// The textures of map `map` that have their pixels, remembered (a name and size already known stays the first's).
void readMap(const char* map)
{
    char path[MAX_QPATH];
    q_snprintf(path, sizeof(path), "maps/%s.bsp", map);
    FILE*     f   = nullptr;
    const int len = COM_FOpenFile(path, &f, nullptr);
    if (!f)
    {
        return;
    }
    state.mapsRead++;
    const long start = ftell(f); // (inside a pak: the file's own start)
    byte       header[4 + lumpCount * 8];
    byte       count[4];
    if (len < static_cast<int>(sizeof(header)) || fread(header, 1, sizeof(header), f) != sizeof(header))
    {
        fclose(f);
        return;
    }
    const int lumpAt = readInt(header + 4 + texLump * 8), lumpLen = readInt(header + 4 + texLump * 8 + 4);
    if (lumpAt <= 0 || lumpLen < 4 || lumpAt + lumpLen > len || fseek(f, start + lumpAt, SEEK_SET) != 0 ||
        fread(count, 1, 4, f) != 4)
    {
        fclose(f);
        return;
    }
    const int n = readInt(count);
    if (n <= 0 || n > mostTex || 4 + n * 4 > lumpLen)
    {
        fclose(f);
        return;
    }
    za::Vector<byte> offsets;
    offsets.resize(static_cast<za::SizeT>(n) * 4);
    if (fread(offsets.data(), 1, offsets.size(), f) != offsets.size())
    {
        fclose(f);
        return;
    }
    for (int i = 0; i < n; i++)
    {
        const int ofs = readInt(offsets.data() + i * 4);
        byte      mt[headerSize];
        if (ofs < 0 || ofs + headerSize > lumpLen || fseek(f, start + lumpAt + ofs, SEEK_SET) != 0 ||
            fread(mt, 1, headerSize, f) != headerSize)
        {
            continue;
        }
        Entry e{};
        memcpy(e.name, mt, nameSize);
        e.width           = readInt(mt + nameSize);
        e.height          = readInt(mt + nameSize + 4);
        const int  pixels = readInt(mt + nameSize + 8);
        const bool inFile = pixels >= headerSize && e.width > 0 && e.height > 0 && e.width <= mostSide &&
                            e.height <= mostSide && ofs + pixels + e.width * e.height <= lumpLen;
        if (!e.name[0] || !inFile || find(e.name, e.width, e.height))
        {
            continue; // (no pixels there either: a map of ours; or known from an earlier map)
        }
        q_strlcpy(e.map, map, sizeof(e.map));
        e.at = lumpAt + ofs + pixels;
        state.known.pushBack(e);
    }
    fclose(f);
}

[[nodiscard]] bool readPixels(const Entry& e, byte* out)
{
    char path[MAX_QPATH];
    q_snprintf(path, sizeof(path), "maps/%s.bsp", e.map);
    FILE*        f     = nullptr;
    const int    len   = COM_FOpenFile(path, &f, nullptr);
    const size_t count = static_cast<size_t>(e.width) * static_cast<size_t>(e.height);
    if (!f)
    {
        return false;
    }
    const bool ok = e.at + static_cast<int>(count) <= len && fseek(f, e.at, SEEK_CUR) == 0 &&
                    fread(out, 1, count, f) == count;
    fclose(f);
    return ok;
}

void info_f()
{
    Con_Printf("maptex: %s: %d textures filled from your Quake maps, %d not found%s%s in %.1f ms; %d textures known from %d maps read\n",
               state.loading[0] ? state.loading : "no map",
               state.filled,
               state.missing,
               state.missing ? ", the first " : "",
               state.firstMissing,
               state.seconds * 1000.0,
               static_cast<int>(state.known.size()),
               state.mapsRead);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_maptex", info_f);
}

} // namespace qvr::maptex

extern "C" int VR_MapTexFill(const char* model, const char* name, int width, int height, unsigned char* out)
{
    using namespace qvr::maptex;
    if (state.generation != extralevels_generation)
    {
        // the maps' list was made again (the game folders changed): what was known may be another game's
        state.known.clear();
        state.next       = extralevels;
        state.generation = extralevels_generation;
        state.mapsRead   = 0;
    }
    if (strcmp(state.loading, model) != 0)
    {
        q_strlcpy(state.loading, model, sizeof(state.loading));
        state.filled = state.missing = 0;
        state.seconds                = 0.0;
        state.firstMissing[0]        = '\0';
    }
    const double began = Sys_DoubleTime();
    char         clean[nameSize + 1];
    q_strlcpy(clean, name, sizeof(clean));
    const Entry* e = find(clean, width, height);
    while (!e && state.next)
    {
        const filelist_item_t* item = state.next;
        state.next                  = item->next;
        if (strncmp(model, "maps/", 5) != 0 || q_strncasecmp(model + 5, item->name, strlen(item->name)) != 0 ||
            model[5 + strlen(item->name)] != '.')
        {
            readMap(item->name); // (not the map loading now: it has none of them)
        }
        e = find(clean, width, height);
    }
    if (e && readPixels(*e, out))
    {
        state.filled++;
        state.seconds += Sys_DoubleTime() - began;
        return 1;
    }
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            out[y * width + x] = (((x >> checkShift) ^ (y >> checkShift)) & 1) != 0 ? checkA : checkB;
        }
    }
    if (state.missing++ == 0)
    {
        q_strlcpy(state.firstMissing, clean, sizeof(state.firstMissing));
        Con_Printf(
            "%s: the texture %s (%d x %d) is in none of your Quake maps: a plain check is drawn for it and any "
            "other not found (vr_maptex counts them)\n",
            model,
            clean,
            width,
            height);
    }
    return 0;
}
