#pragma once
#include "vr_lightfixtures.hpp"

namespace qvr::brushes
{
// Optional main-thread resources for drawing runtime brushes. The worker uses its immutable
// TextureTable. Neither the saved face names nor collision depend on the presence of a view.
struct MaterialView
{
    texture_s* (*generated)(const char*);
    const za::Vector<lightfixtures::Dark>& (*dark)();
    texture_s* (*unlit)(texture_s*);
};
void                              attachMaterials(const MaterialView& view);
[[nodiscard]] const MaterialView* materialView();
} // namespace qvr::brushes
