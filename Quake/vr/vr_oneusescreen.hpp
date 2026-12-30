// vr_oneusescreen.hpp -- the One-Use ammo screen (ROUND28 "oneusescreen"): the screen of a gun that is never reloaded
// (the grunts' burst rifle, the enforcers' laser rifle, AD's soldiers' guns and the crossbow, the flare gun; the
// chainsaw's and the drill's fuel), with the weapons' CRT look (vr_weapon_screen_crt) on its amber
// seven-segment digits (rounds left, or the fuel's percentage) between two columns of tick bars that empty with it, on
// dark glass. When spent, a steady red X fills the glass. It sits in a small riveted metal bezel of its own,
// made here (not baked into the gun's model) and lit by the world's light as the gun is, its place, turn and size
// tweakable apart from the glass's (Weapon Offsets > Ammo Screen: weapons.txt's wpntxt_style, wpntxt_full, wpntxt_fuel,
// wpnbez_*; vr_weapons.inc). Drawn in each eye's opaque scene with the ammo screens (VR_DrawSceneOpaque), with their
// motion (text3d::otherScreenMotion) and the flatscreen model FOV; the guns in hands, in holsters, lying about and in
// other players' hands alike (the callers: vr_view_weapon.cpp queueWeaponText, vr_view.cpp idleAttachments).

#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace qvr::oneusescreen
{

// Weapon `slot`'s ammo screen is the One-Use style (wpntxt_style 1).
[[nodiscard]] bool styled(int slot);

// Queued for this frame: weapon `slot`'s One-Use screen, its glass's centre at `pos` facing `angles` (as its CRT screen
// would be: the weapon's wpntxt_* place, turn and scale), `count` its rounds or fuel left (-1: not known), `mirrored`
// the model drawn mirrored (the left hand: the bezel's offset and turn mirrored as the glass's), `hand` the hand
// holding it (HAND_MAIN, HAND_OFF; -1 none: holstered, lying, another player's). In the seat whose code queued it.
void queue(int slot, const glm::vec3& pos, const glm::vec3& angles, bool mirrored, int count, int hand = -1);

// What a hand's One-Use screen showed last (vr_oneuse_screen_test): the host frame it was queued in (-1 never), its
// count, its full count, the number shown (the count, or the fuel's percentage; -1: "--"), the tick bars lit (of 5
// each side), and whether it is spent (red, the X).
struct Shown
{
    int   frame{-1};
    int   slot{-1};
    int   count{0};
    int   full{0};
    int   shown{0};
    int   ticks{0};
    bool  fuel{false};
    bool  spent{false};
    bool  crt{false}; // the glass actually drawn through the CRT shader
    float glitch{0.f};
};

// Each eye's opaque scene (VR_DrawSceneOpaque, not through a portal): this seat's queued screens.
void drawOpaque(const glm::mat4& viewProjection);

// Once per frame, after the views (text3d::clear).
void clear();

// The test command (VR_ClientInit).
void init();

} // namespace qvr::oneusescreen
