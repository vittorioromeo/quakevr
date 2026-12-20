#pragma once
#include "vr_armour_outline.hpp"
#include "vr_beastarmour.hpp"
struct qmodel_s;
namespace qvr::armourstudio
{
// The subject's model's animations: its frames grouped by name ("stand1".."stand8": stand).
constexpr int maxAnims = 64;
struct Anim
{
    char name[16];
    int  first, frames;
};
struct Anims
{
    const qmodel_s* model{nullptr}; // (the model they were read from)
    Anim            list[maxAnims]{};
    int             count{0};
    int             group{-1}; // the one playing
    double          pos{0.0};  // frames into it
};


struct Placement
{
    float placed[3]{}; // where it was put, and the way from you to it (flat): vr_armourstudio_subject_* move it from there
    float placedFwd[2]{1.f, 0.f};
};
namespace hosted
{
struct Subject
{
    bool (&give)(int seat, int num, int type, int pieces);
    int (&pieces)(int num);
    void (&debug)(const agarmor::detail::StudioView&, bool all, ArmourTriangle* emit);
    bool (&armourFrame)(const agarmor::detail::StudioView&, glm::vec3&, glm::mat3&);
    int (&spawn)(int seat, int qcKind, int beast, Placement& placement);
    void (&clear)(int seat);
    void (&pose)(int seat, int subject, const Placement& placement, Anims& anims);
    int (&frame)(int subject);
    const char* (&model)(int subject);
    bool (&valid)(int subject);
    void (&kill)(int seat, int subject);
    beastarmour::JunctionCheck (&checkJunction)(int subject, int slot, int pieces);
    void (&plateWhere)(int subject, int code, int what, float* out);
    bool (&partFrame)(int subject, int pieces, int part, glm::vec3& centre, glm::mat3& parent);
    int (&cuirassGroup)(int subject);
};
} // namespace hosted
} // namespace qvr::armourstudio
