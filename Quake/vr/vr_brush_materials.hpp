#pragma once
#include "vr_lightfixtures.hpp"
#include "Zancle/Base/IntTypes.hpp"

struct qmodel_s;
namespace qvr::brushes
{
class TextureChoice;
namespace detail
{
[[nodiscard]] int        idFromName(const char* name);
[[nodiscard]] bool       isBrushName(const char* name);
[[nodiscard]] texture_s* worldTexture(const char* name);
} // namespace detail
// Optional main-thread resources for drawing runtime brushes. The worker uses its immutable
// TextureTable. Neither the saved face names nor collision depend on the presence of a view.
struct MaterialView
{
    texture_s* (*generated)(const char*);
    const za::Vector<lightfixtures::Dark>& (*dark)();
    texture_s* (*unlit)(texture_s*);
    bool (*isFlood)(const qmodel_s*);
    TextureChoice* (*editorTexture)(int);
    // Cosmetic skin matching (RGB in the source palette's 0..255 range) and light diagnostics.
    glm::vec3 (*tint)(const texture_s*, const glm::vec3&);
    za::U32 (*settledGeneration)();
    int (*lightAt)(const qmodel_s*, float*);
};
void                              attachMaterials(const MaterialView& view);
[[nodiscard]] const MaterialView* materialView();
} // namespace qvr::brushes
