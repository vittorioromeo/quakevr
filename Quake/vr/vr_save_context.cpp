#include "vr_save_context.hpp"
#include "vr_api_content.h"
#include "common.h"
#include "vr_files.hpp"
#include "vr_mapindex.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
namespace qvr::saves
{
// Line `n` (0: the version) of a save, into `out`.
void saveLine(const char* text, int n, char* out, za::SizeT size)
{
    const char* p = text;
    for (int i = 0; i < n && p; ++i)
    {
        p = ZA_STRCHR(p, '\n');
        if (p)
        {
            ++p;
        }
    }
    out[0] = 0;
    if (!p)
    {
        return;
    }
    const za::SizeT len = ZA_STRCSPN(p, "\r\n");
    q_strlcpy(out, p, za::min(size, len + 1));
}

// A context line's value ("// <key> <value>": "" when nothing follows the key); false when the save has no such line.
bool contextLine(const char* text, const char* key, char* out, za::SizeT size)
{
    char needle[64];
    q_snprintf(needle, sizeof(needle), "\n// %s", key);
    const za::SizeT n = ZA_STRLEN(needle);
    for (const char* p = ZA_STRSTR(text, needle); p; p = ZA_STRSTR(p + 1, needle))
    {
        const char* v = p + n;
        if (*v != ' ' && *v != '\r' && *v != '\n' && *v != 0)
        {
            continue;
        } // (another key that starts the same)
        if (*v == ' ')
        {
            ++v;
        }
        const za::SizeT len = ZA_STRCSPN(v, "\r\n");
        q_strlcpy(out, v, za::min(size, len + 1));
        for (za::SizeT e = ZA_STRLEN(out); e > 0 && out[e - 1] == ' '; --e)
        {
            out[e - 1] = 0;
        }
        return true;
    }
    out[0] = 0;
    return false;
}

// A map package's title as the map index has it now ("" when the index doesn't know it).
void packageTitleNow(const char* sha, char* out, za::SizeT size)
{
    out[0] = 0;
    if (!sha[0])
    {
        return;
    }
    const qvr::mapindex::Entry* e = qvr::mapindex::find(za::String{sha});
    if (e)
    {
        q_strlcpy(out, qvr::mapindex::index().field(e->title), size);
    }
}

// What a save says it was played as, from its text (and its path: the <save>.addon of a save older than the package
// line). A save older than the campaign line needs its globals in `text` for its campaign.
void readContext(const char* text, const char* path, SaveContext& ctx)
{
    ctx = SaveContext{};
    saveLine(text, 19, ctx.map, sizeof(ctx.map)); // (after the version, the comment, 16 spawn parms and the skill)
    char line[128];
    if (contextLine(text, "qvr_campaign", line, sizeof(line)))
    {
        ctx.campaign = Q_atoi(line);
    }
    else if (const char* g = ZA_STRSTR(text, "\"vr_save_campaign\""))
    {
        g += ZA_STRLEN("\"vr_save_campaign\"");
        while (*g == ' ' || *g == '\t' || *g == '"')
        {
            ++g;
        }
        if (*g >= '0' && *g <= '9')
        {
            ctx.campaign = Q_atoi(g);
        }
    }
    if (contextLine(text, "qvr_package", ctx.package, sizeof(ctx.package)))
    {
        ctx.packageKnown = true;
    }
    else if (path)
    {
        za::String sha;
        if (qvr::files::readText((za::String{path} + ".addon").cStr(), sha))
        {
            while (sha.size() && (sha.back() == '\n' || sha.back() == '\r' || sha.back() == ' '))
            {
                sha.popBack();
            }
            q_strlcpy(ctx.package, sha.cStr(), sizeof(ctx.package));
            ctx.packageKnown = true;
        }
    }
    if (ctx.package[0])
    {
        packageTitleNow(ctx.package, ctx.packageTitle, sizeof(ctx.packageTitle));
        if (!ctx.packageTitle[0])
        {
            contextLine(text, "qvr_package_title", ctx.packageTitle, sizeof(ctx.packageTitle));
        }
        q_snprintf(ctx.packageId, sizeof(ctx.packageId), "%.8s", ctx.package);
        if (!ctx.packageTitle[0])
        {
            q_snprintf(ctx.packageTitle, sizeof(ctx.packageTitle), "map package %s", ctx.packageId);
        }
    }
    if (!contextLine(text, "qvr_map_title", ctx.mapTitle, sizeof(ctx.mapTitle)) || !ctx.mapTitle[0])
    {
        // The comment's first 22 characters ('_' for ' ': SaveData_Fill), the level's title cut short.
        saveLine(text, 1, line, sizeof(line));
        line[za::min<za::SizeT>(22, sizeof(line) - 1)] = 0;
        for (char* p = line; *p; ++p)
        {
            if (*p == '_')
            {
                *p = ' ';
            }
        }
        for (za::SizeT n = ZA_STRLEN(line); n > 0 && line[n - 1] == ' '; --n)
        {
            line[n - 1] = 0;
        }
        q_strlcpy(ctx.mapTitle, line[0] ? line : ctx.map, sizeof(ctx.mapTitle));
    }
}

// What a save was played as, for the player: its map package's title, else its campaign's.
// Its map package named after "the map package" in a sentence: its title, else its id (not "the map package map
// package <id>").
const char* packageName(const SaveContext& ctx)
{
    return ZA_STRNCMP(ctx.packageTitle, "map package ", 12) ? ctx.packageTitle : ctx.packageId;
}

} // namespace qvr::saves
extern "C" int VR_SavePackage(const char* text, const char* savepath, char* sha, za::SizeT size)
{
    qvr::saves::SaveContext ctx;
    readContext(text, savepath, ctx);
    q_strlcpy(sha, ctx.package, size);
    return ctx.packageKnown ? 1 : 0;
}
