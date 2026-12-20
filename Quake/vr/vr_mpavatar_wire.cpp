// Calibration fields shared by network decoding and local input.
#include "vr_mpavatar_cal.hpp"
#include "vr_units_bot.hpp"
#include "vr_move.hpp"
#include "console.h"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::mpavatar
{
float calibration::bodyScale(const Calibration* c, bool flat)
{
    if (!c)
        return units::defaultWorldScale();
    const int   height = c->v[flat ? calFlatHeight : calHeight];
    const float scale  = (static_cast<float>(c->v[calScale]) / 1000.f) * (static_cast<float>(height) / 1000.f) /
                         units::modelEyeHeight;
    return za::clamp(scale, 0.5f, 2.f);
}

bool Calibration::operator==(const Calibration& o) const
{
    for (int i = 0; i < numCalFields; i++)
    {
        if (v[i] != o.v[i])
        {
            return false;
        }
    }
    return true;
}

void calibration::printVec(const char* name, const glm::vec3& v)
{
    Con_Printf(" %s=%.1f %.1f %.1f", name, v.x, v.y, v.z);
}

void calibration::printCurls(const char* name, const VrDrawnHand& h)
{
    Con_Printf(" %s=", name);
    for (const auto& finger : h.curl)
    {
        for (const float c : finger)
        {
            Con_Printf("%.3f ", c);
        }
    }
    Con_Printf("%.3f %.3f %.3f", h.thumb.x, h.thumb.y, h.thumb.z);
}


namespace calibration
{
const Field calFields[] = {
#define QVR_CAL(name, scale, lo, hi, input) {name, scale, lo, hi}
#include "vr_avatar_fields.inc"
#undef QVR_CAL
};
[[nodiscard]] int clampValue(int field, int v)
{
    return za::clamp(v, calFields[field].lo, calFields[field].hi);
}

void print(const char* what, int ent, const Calibration& c)
{
    Con_Printf("%s: ent=%d", what, ent);
    for (int i = 0; i < numCalFields; i++)
    {
        Con_Printf(" %s=%d", calFields[i].name, c.v[i]);
    }
    Con_Printf("\n");
}


} // namespace calibration
} // namespace qvr::mpavatar
