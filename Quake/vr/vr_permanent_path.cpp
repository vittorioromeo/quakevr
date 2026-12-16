#include "vr_permanent_path.hpp"
#include "vr_api_content.h"
#include "common.h"
#include "strl_fn.h"
#include "cvars/vr_cvars_toolgun.hpp"
#include "Zancle/Base/Strstr.hpp"
namespace qvr::permanent
{
void companionPath(const char* map, char (&path)[MAX_OSPATH], char (&game)[MAX_QPATH])
{
    char bsp[MAX_OSPATH];
    q_snprintf(bsp, sizeof(bsp), "maps/%s.bsp", map);
    if (!VR_MapGameFolder(bsp, game, sizeof(game)) || !game[0])
        q_strlcpy(game, "id1", sizeof(game));
    char root[MAX_OSPATH];
    VR_QuakeVRGameDir(root, sizeof(root));
    const char* dir = vr_toolgun_permanent_dir.string;
    if (!dir || !dir[0] || ZA_STRSTR(dir, ".."))
        dir = "permanent";
    q_snprintf(path, sizeof(path), "%s/%s/%s/%s.ent", root, dir, game, map);
}
void companionPath(const char* map, char (&path)[MAX_OSPATH])
{
    char game[MAX_QPATH];
    companionPath(map, path, game);
}
} // namespace qvr::permanent
