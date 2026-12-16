#pragma once
#include "vr_lightfixtures.hpp"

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
};
void                              attachMaterials(const MaterialView& view);
[[nodiscard]] const MaterialView* materialView();
} // namespace qvr::brushes
