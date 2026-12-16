#pragma once
#include "Zancle/Base/IntTypes.hpp"
struct texture_s;
namespace qvr::ambmoss
{
enum class Kind : za::U8
{
    Auto,
    Moss,
    Roots,
    Both,
    Never,
};
constexpr const char* KIND_NAMES[5] = {"auto", "moss", "roots", "both", "never"};

// A line of quakevr/ambient_moss.txt: a texture name or pattern ('*' any run, '?' one character), its kind and scales.
struct Mark
{
    char  pattern[32]{};
    Kind  kind{Kind::Auto};
    float density{1.f};
    float length{1.f};
};

// A texture's kind as this map resolved it.
struct TextureKind
{
    const texture_s* tex{nullptr};
    bool             grows{false};
    float            rootShare{0.f};
    float            density{1.f};
    float            length{1.f};
    const char*      why{""};
    za::U32          faces{0};
};

[[nodiscard]] const Mark* markFor(const char* tex);
[[nodiscard]] TextureKind resolveKind(const texture_s*);
[[nodiscard]] const char* marksFile();
[[nodiscard]] int         marksCount();
[[nodiscard]] int         marksGeneration();
void                      marksLoad();
} // namespace qvr::ambmoss
