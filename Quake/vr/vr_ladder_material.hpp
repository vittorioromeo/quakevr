#pragma once
struct texture_s;
namespace qvr::ladders
{
const char* textureName(bool metal);
const char* sourceName(bool metal);
const char* textureKey(bool metal);
bool        texturedLook(bool metal);
void        forgetLookFailures();
// CPU texture and its indexed pixels. The optional key is used only by the renderer.
[[nodiscard]] texture_s* material(const char* name, const char** key = nullptr);
} // namespace qvr::ladders
