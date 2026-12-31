// Shared geometry can be published either as a remote model or as part
// of the running server's world. Only the server can bind its edicts.
#pragma once
#include <glm/vec3.hpp>
namespace qvr::brushview
{
struct Uploads;
[[nodiscard]] const Uploads* current();
} // namespace qvr::brushview
namespace qvr::brushes
{
struct Brush;
class Prebuilt;
namespace detail
{
struct Entry;
struct Group;
struct Authority
{
    void (*placeGroup)(Group&, int index);
    bool (*placeBrush)(Entry&, const char* modelName);
    void (*freeEntity)(int num);
    void (*made)(const Brush&, const glm::vec3* mins, const glm::vec3* maxs);
    void (*removing)(const Brush&);
};
#if !defined(QVR_CLIENT_TU)
[[nodiscard]] bool groupable(const Brush& brush);
void               attachAuthority(const Authority& callbacks);
void               rebuild(Entry& e, bool empty, bool texturesOnly = false, Prebuilt* pre = nullptr);
bool               placeEntity(Entry& e);
int                installBrush(const Brush& brush, int wantId, bool hidden, int adopt, Prebuilt* pre = nullptr);
#endif
} // namespace detail
} // namespace qvr::brushes
