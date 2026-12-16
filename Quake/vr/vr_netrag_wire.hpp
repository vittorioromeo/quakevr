#pragma once
#include "common.h"
#include "console.h"
#include "vr_netquat.hpp"
#include "vr_ragdoll.hpp"
#include <glm/gtc/quaternion.hpp>
namespace qvr::netrag
{
constexpr float posScale = 8.f;         // the parts' places: eighths of a unit
static_assert(ragdoll::maxBones <= 24); // three mask bytes at most
constexpr int maskBytes(int bones)
{
    return (bones + 7) / 8;
}
// Header (10), optional cut and scale (8), root (16), child mask and at most ten bytes per
// child, then at most two hands in absolute coordinates.
constexpr int   recordMost     = 34 + maskBytes(ragdoll::maxBones) + 10 * (ragdoll::maxBones - 1) + 24;
constexpr float childByteScale = 3.f;

inline void writeQuat(sizebuf_t* m, const glm::quat& q)
{
    MSG_WriteLong(m, static_cast<int>(netquat::pack(q)));
}

[[nodiscard]] inline glm::quat readQuat()
{
    return netquat::unpack(static_cast<za::U32>(MSG_ReadLong()));
}

inline void printPart(const char* side, double t, int num, int b, const glm::vec3& p, const glm::quat& q, const char* src)
{
    Con_Printf("mp_bp: side=%s t=%.4f n=%d b=%d p=%.2f,%.2f,%.2f q=%.5f,%.5f,%.5f,%.5f src=%s\n",
               side,
               t,
               num,
               b,
               p.x,
               p.y,
               p.z,
               q.w,
               q.x,
               q.y,
               q.z,
               src);
}

// The ragdoll pose `p` (world: a point p_rest at rot * (scale * p_rest) + pos): each part's joint (its pivot) and turn.
inline void printPose(const char*         side,
                      double              t,
                      int                 num,
                      const ragdoll::Rig& rig,
                      int                 bodies,
                      const glm::quat*    rot,
                      const glm::vec3*    pos,
                      float               scale)
{
    for (int b = 0; b < bodies && b < rig.numBones; b++)
    {
        printPart(side, t, num, b, rot[b] * (scale * rig.bones[b].pivot) + pos[b], rot[b], "rag");
    }
}

[[nodiscard]] inline bool near(const float* a, const float* b, float r)
{
    const float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
    return dx * dx + dy * dy + dz * dz <= r * r;
}


struct BodyLog
{
    double seconds{0.0}; // (0: off) the log's length in its side's game time ...
    double start{-1.0};  // ... from its first frame's
    float  radius{400.f};
    double lastClock{-1.0};
    void   begin(double duration, float range, const char* side)
    {
        seconds = duration;
        radius  = range;
        start = lastClock = -1.0;
        Con_Printf("mp_bodylog: seconds=%.1f radius=%.0f side=%s\n", seconds, radius, side);
    }
    bool sample(double time, double minStep)
    {
        if (time < 0 || seconds <= 0 || time <= lastClock || time - lastClock < minStep)
            return false;
        if (start < 0)
            start = time;
        if (time - start > seconds)
        {
            seconds = 0;
            Con_Printf("mp_bodylog: done\n");
            return false;
        }
        lastClock = time;
        return true;
    }
};
// Listen-server request from the selected local seat. Dedicated commands name a player explicitly.
void startHostedLog(int seat, double seconds, float radius);
} // namespace qvr::netrag
