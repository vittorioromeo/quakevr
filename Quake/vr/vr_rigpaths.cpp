// Shared file naming for authored skeletons and animation tracks.
#include "vr_rigpaths.hpp"
#include "q_types.h"
#include "cvars/vr_cvars_misc_r.hpp"
#include "common.h"
#include "strl_fn.h"
#include "vr_api_content.h"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/Base/SizeT.hpp"

namespace qvr::rigdata
{
// A name for the files: letters, digits, '_', '-', '.' (anything else '_'); "" -> "unnamed".
void cleanName(const char* in, char* out, int size)
{
    int n = 0;
    for (const char* p = in; *p && n < size - 1; p++)
    {
        const char c  = *p;
        const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' ||
                        c == '-' || c == '.';
        out[n++]      = ok ? c : '_';
    }
    out[n] = 0;
    if (n == 0)
    {
        q_strlcpy(out, "unnamed", static_cast<za::SizeT>(size));
    }
}

void baseName(const char* model, char* out, int size)
{
    const char* slash = ZA_STRRCHR(model, '/');
    const char* b     = slash ? slash + 1 : model;
    char        tmp[64];
    q_strlcpy(tmp, b, sizeof(tmp));
    char* dot = ZA_STRRCHR(tmp, '.');
    if (dot)
    {
        *dot = 0;
    }
    cleanName(tmp, out, size);
}

void rootDir(char* out, int size)
{
    // (Quake VR's folder, also under a mod: "-game quakevr -game <mod>", ROUND26 "nogamedir")
    char game[MAX_OSPATH];
    VR_QuakeVRGameDir(game, sizeof(game));
    if (vr_rigdata_dir.string[0])
    {
        char clean[64];
        cleanName(vr_rigdata_dir.string, clean, sizeof(clean));
        q_snprintf(out, static_cast<za::SizeT>(size), "%s/%s", game, clean);
    }
    else
    {
        q_snprintf(out, static_cast<za::SizeT>(size), "%s", game);
    }
}

} // namespace qvr::rigdata
