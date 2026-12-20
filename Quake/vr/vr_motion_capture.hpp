#pragma once
#include "vr_motion_take.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::motion
{
// An entity near the player in a snapshot (POD: the ring is overwritten in place).
struct EntitySnap
{
    double    realtime{0.0};
    double    svTime{0.0};
    int       ent{0};
    char      classname[32]{};
    char      think[32]{}; // its think function: the monster's animation state (army_run3, ogre_smash5, ...)
    char      model[48]{};
    glm::vec3 origin{0.f}, angles{0.f}, velocity{0.f};
    float     health{0.f};
    int       frame{0};
    int       flags{0};
    int       enemy{0};       // its enemy's entity number (0: none)
    float     knockdown{0.f}; // vr_knockdown (1: a ragdoll while alive), vr_corpse, vr_foegrab_hold
    float     corpse{0.f};
    float     held{0.f};
    float     armour{0.f}; // the player's
    float     extra{0.f};  // an armed grunt's weapon id (vr_ag_wid; -1 its fists), the player's ammo (currentammo)
};

using SnapshotSink = za::FunctionRef<void(EntitySnap&)>;
int  playbackTarget();
bool wantsEvents();
void recordEvent(Event&& event);
struct Recorder
{
    za::String (&heldProp)(int seat, int hand);
    bool (&capture)(int seat, bool qcWanted, bool entities, ServerSample& s, SnapshotSink emit);
};
#ifdef QVR_SERVER_TU
za::String heldProp(int seat, int hand);
bool       capture(int seat, bool qcWanted, bool entities, ServerSample& s, SnapshotSink emit);
#endif
} // namespace qvr::motion
