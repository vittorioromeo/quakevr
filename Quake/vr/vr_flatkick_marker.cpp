// Debug drawing for one player's sampled kick. No VM pointers survive the sample.
#include "vr_flatkick_marker.hpp"
#include "vr_lines.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::flatkick
{
namespace
{
const glm::vec4 colHit{0.2f, 1.f, 0.3f, 0.95f};
const glm::vec4 colWall{1.f, 0.85f, 0.2f, 0.95f};
const glm::vec4 colMiss{1.f, 0.25f, 0.2f, 0.95f};
const glm::vec4 colStomp{0.2f, 0.9f, 1.f, 0.95f};
const glm::vec4 colHull{1.f, 1.f, 1.f, 0.45f};
const glm::vec4 colPath{0.35f, 0.55f, 1.f, 0.9f};
const glm::vec4 colAim{1.f, 1.f, 1.f, 0.9f};
// stomp2: the stomping foot's axes (its toes, its left, its sole's normal) and the drawn foot's target.
const glm::vec4 colToes{1.f, 0.35f, 0.35f, 0.95f};
const glm::vec4 colSide{0.35f, 1.f, 0.35f, 0.95f};
const glm::vec4 colTarget{0.2f, 0.9f, 1.f, 0.6f};
constexpr float axisLength   = 8.f;
constexpr float markWidth    = 0.8f;
constexpr float hullWidth    = 0.4f;
constexpr int   ballSegments = 16;

struct MarkerLines
{
    int  drawnLines{};
    void line(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& c)
    {
        lines::line(a, b, width, c, c);
        drawnLines++;
    }

    // A ball of radius `r` (three rings) and its cross.
    void ball(const glm::vec3& p, float r, const glm::vec4& c)
    {
        const glm::vec3 ax[3] = {{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}};
        for (int ring = 0; ring < 3; ring++)
        {
            const glm::vec3& u = ax[ring];
            const glm::vec3& v = ax[(ring + 1) % 3];
            for (int i = 0; i < ballSegments; i++)
            {
                const float a0 = glm::radians(360.f * static_cast<float>(i) / ballSegments);
                const float a1 = glm::radians(360.f * static_cast<float>(i + 1) / ballSegments);
                line(p + r * (za::cos(a0) * u + za::sin(a0) * v), p + r * (za::cos(a1) * u + za::sin(a1) * v), markWidth, c);
            }
            line(p - ax[ring] * (r * 1.5f), p + ax[ring] * (r * 1.5f), markWidth, c);
        }
    }

    // The box round `c` with half extents `h` along f, r, u: its 12 edges.
    void orientedBox(const glm::vec3& c,
                     const glm::vec3& f,
                     const glm::vec3& r,
                     const glm::vec3& u,
                     const glm::vec3& h,
                     const glm::vec4& col)
    {
        glm::vec3 k[8];
        for (int i = 0; i < 8; i++)
        {
            k[i] = c + f * ((i & 1) ? h.x : -h.x) + r * ((i & 2) ? h.y : -h.y) + u * ((i & 4) ? h.z : -h.z);
        }
        for (int i = 0; i < 8; i++)
        {
            for (int bit = 1; bit < 8; bit <<= 1)
            {
                if (!(i & bit))
                {
                    line(k[i], k[i | bit], hullWidth, col);
                }
            }
        }
    }

    int draw(const Marker& marker)
    {
        const Spot&     s     = marker.spot;
        const float     footR = za::max(1.f, vr_flat_kick_foot_radius.value);
        const glm::vec3 up{0.f, 0.f, 1.f};
        // stomp2: the running stomp's drawn foot target (a cross on it, its ground's normal up from it) and the foot's
        // axes at the ankle (red its toes, green its left, cyan its sole's normal).
        if (const StompFoot& f = stompFoot(); stomping() && f.drawn)
        {
            const glm::vec3 a = glm::length(glm::vec3{f.axToes.x, f.axToes.y, 0.f}) > 1e-3f
                                    ? glm::normalize(glm::vec3{f.axToes.x, f.axToes.y, 0.f})
                                    : glm::vec3{1.f, 0.f, 0.f};
            const glm::vec3 b{-a.y, a.x, 0.f};
            line(f.target - a * 4.f, f.target + a * 4.f, markWidth, colTarget);
            line(f.target - b * 4.f, f.target + b * 4.f, markWidth, colTarget);
            line(f.target, f.target + f.ground * axisLength, hullWidth, colTarget);
            line(f.at, f.at + f.axToes * axisLength, markWidth, colToes);
            line(f.at, f.at + f.axSide * axisLength, markWidth, colSide);
            line(f.at, f.at + f.axSole * axisLength, markWidth, colStomp);
        }
        if (s.stomp)
        {
            // The stomp: its reach round the spot on his floor, the foot's way down to it.
            const float r = za::clamp(vr_flat_kick_stomp_radius.value, 0.f, 96.f);
            for (int i = 0; i < ballSegments * 2; i++)
            {
                const float a0 = glm::radians(180.f * static_cast<float>(i) / ballSegments);
                const float a1 = glm::radians(180.f * static_cast<float>(i + 1) / ballSegments);
                line(s.pathTo + r * glm::vec3{za::cos(a0), za::sin(a0), 0.f},
                     s.pathTo + r * glm::vec3{za::cos(a1), za::sin(a1), 0.f},
                     hullWidth,
                     colHull);
            }
            line(s.pathFrom, s.point, hullWidth, colPath);
            ball(s.point, footR, s.kind == 4 ? colStomp : colMiss);
            return drawnLines;
        }
        // The sweep's hull: the segment's every step, and the box they and the pad fill.
        const glm::vec3 right = glm::length(s.across) > 1e-3f ? glm::normalize(s.across) : glm::vec3{s.fwd.y, -s.fwd.x, 0.f};
        for (int k = 0; k <= sweepSteps; k++)
        {
            const glm::vec3 off = s.fwd * (s.reach * static_cast<float>(k) / static_cast<float>(sweepSteps));
            line(s.grip - s.across + off, s.grip + s.across + off, hullWidth, colHull);
        }
        orientedBox(s.grip + s.fwd * (0.5f * s.reach),
                    s.fwd,
                    right,
                    up,
                    {sweepAlong + 0.5f * s.reach + s.pad, glm::length(s.across) + s.pad, s.pad},
                    colHull);
        // The foot's path (the drawn leg's: the hip to full extension, aimed vr_flat_kick_aim_up over the sweep).
        line(s.pathFrom, s.pathTo, hullWidth, colPath);
        // The torso aim's height on its target (a cross at its box's middle).
        if (marker.hasAim)
        {
            const auto& at = marker.aim;
            line(at - s.fwd * 6.f, at + s.fwd * 6.f, markWidth, colAim);
            line(at - right * 6.f, at + right * 6.f, markWidth, colAim);
        }
        ball(s.point, footR, s.kind == 1 ? colHit : s.kind == 0 ? colMiss : colWall);
        return drawnLines;
    }
};
} // namespace
int drawMarker(const Marker& marker)
{
    return MarkerLines{}.draw(marker);
}
} // namespace qvr::flatkick
