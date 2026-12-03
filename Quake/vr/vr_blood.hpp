// Peripheral damage feedback. Uses svc_damage and local STAT_HEALTH; cosmetic only.
#pragma once
namespace qvr::blood
{
void               clear();
void               registerCommands();
void               onDamage(int armor, int blood, const float* from);
void               parseDamageFrom(); // QVR_SVC_DAMAGEFROM's body: the next onDamage's point
[[nodiscard]] bool active();
// bloodseat: a hit's blood on the current seat's screen now (its own player's hits; vr_seat_local_test's "hit").
[[nodiscard]] bool hitShown();
void               bind();
} // namespace qvr::blood
