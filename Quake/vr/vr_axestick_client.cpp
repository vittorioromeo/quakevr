#include "vr_axestick_pose.hpp"
#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "client.h"
#include "vr_axestick.hpp"
#include "vr_text3d.hpp"
#include "vr_protocol.hpp"
#include "vr_view.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_host.h"
namespace qvr::axestick
{

Placement drawnPoseImpl(int seat, int hand, const qmodel_s* model, Pose& out)
{
    if (seat < 0 || hand < 0 || hand >= HAND_COUNT || !model)
        return Placement::Missing;
    const auto& dw = view::drawnWeaponOf(seat, hand);
    if (dw.model == model && dw.when >= 0.0 && vr_gametime - dw.when <= 0.5)
    {
        out.inHand = dw.inHand;
        return Placement::Hand;
    }
    return view::drawnWeaponPlaceOf(seat, hand, model, out.origin, out.angles) ? Placement::World : Placement::Missing;
}
// `text`'s lines (split at \n and wrapped) one under another from `at`, facing `eye`; the overlay itself draws one line.
void overlayLinesImpl(const char* text, glm::vec3 at, const glm::vec3& eye, float scale, int wrap, float step)
{
    const glm::vec3 toText = at - eye;
    const glm::vec3 turn{0.f, glm::degrees(za::atan2(toText.y, toText.x)), 0.f};
    char            row[96];
    int             n = 0;
    for (const char* c = text;; c++)
    {
        const bool end = !*c || *c == '\n';
        if (!end)
        {
            row[n++] = *c;
        }
        if (end || n >= za::min(wrap, static_cast<int>(sizeof(row)) - 1))
        {
            row[n] = 0;
            if (n > 0)
            {
                text3d::queueOverlay(row, at, turn, scale);
                at.z -= step;
            }
            n = 0;
        }
        if (!*c)
        {
            return;
        }
    }
}

int heldStat(int hand)
{
    return hand == HAND_MAIN || hand == HAND_OFF
               ? cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_EMBEDMAIN : protocol::STAT_QVR_EMBEDOFF]
               : 0;
}

int heldEnt(int hand)
{
    return heldStat(hand) / 8;
}

bool heldInRagdoll(int hand)
{
    return (heldStat(hand) & 4) != 0;
}

bool handOnBlade(int hand)
{
    return heldStat(hand) > 0;
}

} // namespace qvr::axestick
