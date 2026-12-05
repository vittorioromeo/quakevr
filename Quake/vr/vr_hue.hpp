// vr_hue.hpp -- the player's colours: one colour for everything that is the player's own.
//
// vr_player_hue, vr_player_saturation and vr_player_lightness (fxhsl) colour the player's effects alike: the wrist
// gadget's screen and light, the weapons' ammo screens, the wrist log and the other screen text, the iron sights, the
// force grab (its aiming line, the tendril, the target's glow, the sparkles), the teleport arc, the crosshair and the
// menu's laser; and, sent to the other players, his marker, his shirt and trousers (vr_playercolour.hpp). Each effect
// has its own hue setting too: -1 (any negative value) follows the player's, 0..360 is its own (vr_gadget_screen_hue,
// vr_sight_hue, vr_forcegrab_hue, vr_teleport_hue, vr_crosshair_hue, vr_menu_laser_hue). The sights and the force grab
// have their own saturation too (vr_sight_saturation, vr_forcegrab_saturation), times the player's while their hue
// follows it. The player's saturation and lightness apply only while an effect's hue follows his.
//
// Every one of them goes through shade(): the one function that makes an effect's colour of the player's three numbers
// (the game, the menu's colour pickers and swatches, the markers of the other players).

#pragma once

#include "cvar_type.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "q_defs.h"
#include "cvar.h"
#include "vr_color.hpp"
#include "cvars/vr_cvars_player.hpp"

#include "Zancle/Math/Clamp.hpp"


namespace qvr::hue
{

// The player's lightness as made (vr_player_lightness's default): his effects exactly as they were before it.
inline constexpr float lightnessAsMade = 0.5f;

// THE player's colour of an effect made in hue `h` (degrees) at HSV saturation `s` and value `v` (its own look):
// saturation times `k` (the player's saturation, times the effect's own if it has one; 1 as made), and lightness `l`
// (0 black, 0.5 as made, 1 white): below 0.5 its value scaled down to black, above it its saturation down to white at
// its own brightness (a dark screen background stays dark). k 1 and l 0.5 give hsv(h, s, v) exactly.
[[nodiscard]] inline glm::vec3 shade(const float h, const float s, const float v, const float k, const float l)
{
    const float lc = za::clamp(l, 0.f, 1.f);
    return hsv(h, za::clamp(s * k, 0.f, 1.f) * (lc > 0.5f ? 2.f - 2.f * lc : 1.f), v * (lc < 0.5f ? 2.f * lc : 1.f));
}

} // namespace qvr::hue

namespace qvr::playercolour
{
// clothhue: in a team game the current seat's team's colour (vr_playercolour.cpp), else false (his own).
[[nodiscard]] bool ownTeamHsl(float& h, float& s, float& l);
} // namespace qvr::playercolour

namespace qvr::hue
{

// The player's hue (degrees), saturation (0..2, 1 as made) and lightness (0..1, 0.5 as made): the current seat's, his
// team's in a team game (clothhue: vr_playercolour.hpp; his own settings kept).
[[nodiscard]] inline float playerHue()
{
    float h = 0.f, s = 1.f, l = lightnessAsMade;
    return playercolour::ownTeamHsl(h, s, l) ? h : vr_player_hue.value;
}

[[nodiscard]] inline float playerSaturation()
{
    float h = 0.f, s = 1.f, l = lightnessAsMade;
    return za::clamp(playercolour::ownTeamHsl(h, s, l) ? s : vr_player_saturation.value, 0.f, 2.f);
}

[[nodiscard]] inline float playerLightness()
{
    float h = 0.f, s = 1.f, l = lightnessAsMade;
    return za::clamp(playercolour::ownTeamHsl(h, s, l) ? l : vr_player_lightness.value, 0.f, 1.f);
}

// Whether an effect's hue setting follows the player's.
[[nodiscard]] inline bool follows(const cvar_t& own)
{
    return own.value < 0.f;
}

// The hue (degrees) an effect takes from its own setting.
[[nodiscard]] inline float of(const cvar_t& own)
{
    return follows(own) ? playerHue() : own.value;
}

// The lightness an effect takes: the player's while its hue follows his, else as made.
[[nodiscard]] inline float lightness(const cvar_t& own)
{
    return follows(own) ? playerLightness() : lightnessAsMade;
}

// An effect's saturation `s` (its own look), scaled by vr_player_saturation when it follows the
// player's hue (0: white, 1: as made, up to 2).
[[nodiscard]] inline float saturation(const cvar_t& own, float s)
{
    return follows(own) ? za::clamp(s * playerSaturation(), 0.f, 1.f) : s;
}

// An effect's colour: its hue (own or the player's), saturation `s` and value `v` (and the player's
// saturation and lightness while it follows his hue).
[[nodiscard]] inline glm::vec3 color(const cvar_t& own, float s, float v)
{
    return follows(own) ? shade(playerHue(), s, v, playerSaturation(), playerLightness()) : hsv(own.value, s, v);
}

// As color(), with an alpha.
[[nodiscard]] inline glm::vec4 color(const cvar_t& own, float s, float v, float alpha)
{
    return glm::vec4{color(own, s, v), alpha};
}

// An effect with its own saturation setting too (`ownSaturation`: 1 as made, 0 white, up to 2):
// its multiplier, times vr_player_saturation while the hue follows the player's (vr_forcegrab_saturation).
[[nodiscard]] inline float saturationScale(const cvar_t& own, const cvar_t& ownSaturation)
{
    return za::clamp(ownSaturation.value, 0.f, 2.f) * (follows(own) ? playerSaturation() : 1.f);
}

[[nodiscard]] inline float saturation(const cvar_t& own, const cvar_t& ownSaturation, float s)
{
    return za::clamp(s * saturationScale(own, ownSaturation), 0.f, 1.f);
}

[[nodiscard]] inline glm::vec3 color(const cvar_t& own, const cvar_t& ownSaturation, float s, float v)
{
    return shade(of(own), s, v, saturationScale(own, ownSaturation), lightness(own));
}

} // namespace qvr::hue
