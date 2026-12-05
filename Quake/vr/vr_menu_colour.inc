// vr_menu_colour.inc -- the colour picker rows (included by vr_menu.cpp; ROUND26.md, "colorpick"): every colour
// setting's slider drawn as a strip of the colours it gives (a hue strip, a saturation or lightness bar, a red, green
// or blue channel), its thumb filled with the colour it picks, and a swatch of the colour the game makes of it now,
// before its number. Still a slider underneath: its cvar, steps, menu paths, Search, Reset, the keys, the gamepad, a
// mouse drag and the laser as any slider's; the cvar stores what it always stored (old configs load unchanged; a
// player's colours sync to the others as they did).
//
// A colour setting is one line of `colourRows` (its cvar, the function that makes the game's colour of it, what it
// stores): wherever a row shows that cvar (its page, Search, Changed Settings) it is drawn as a picker. A setting that
// stores a hue alone gets the game's own saturation and value (or lightness) for it, so the strip and the swatch show
// the real result; settings of one colour together (Glove Hue, Saturation, Lightness) each strip the others' current
// values, as an HSL picker's bars.

namespace
{

namespace mpc = qvr::menupaint::colors;

// The colour a setting would give with `changed` at `value` (none: as every setting is now): the strips' colours.
struct ColourProbe
{
    const cvar_t* changed{nullptr};
    float         value{0.f};

    [[nodiscard]] float of(const cvar_t& c) const
    {
        return &c == changed ? value : c.value;
    }
};

using ColourOf = glm::vec3 (*)(const ColourProbe&);

struct ColourRow
{
    cvar_t*     cvar;
    ColourOf    colour;
    const char* stores; // what the cvar holds (the test's list; ROUND26.md)
};

// An effect's colour as vr_hue.hpp makes it: its own hue (negative: the player's), saturation `s` (times its own
// saturation setting, and times the player's while it follows his hue) and value `v`.
[[nodiscard]] glm::vec3 effectColour(const ColourProbe& p, const cvar_t& own, float s, float v, const cvar_t* ownSat = nullptr)
{
    const float hue     = p.of(own);
    const bool  follows = hue < 0.f;
    float       k       = ownSat ? CLAMP(0.f, p.of(*ownSat), 2.f) : 1.f;
    if (follows)
    {
        k *= CLAMP(0.f, p.of(vr_player_saturation), 2.f);
    }
    return qvr::hue::shade(follows ? p.of(vr_player_hue) : hue, s, v, k, follows ? p.of(vr_player_lightness) : qvr::hue::lightnessAsMade);
}

// The player's colour (Player Effects Hue, Saturation and Lightness, fxhsl): his effects follow it, each at its own
// saturation and value; shown at their fullest (a full colour, as his marker and shirt take it), as hue::shade makes
// it: an HSL picker's strips (the hue's vivid at the defaults; lightness black, colour, white).
[[nodiscard]] glm::vec3 playerColour(const ColourProbe& p)
{
    return qvr::hue::shade(p.of(vr_player_hue), 1.f, 1.f, CLAMP(0.f, p.of(vr_player_saturation), 2.f), p.of(vr_player_lightness));
}

[[nodiscard]] glm::vec3 gadgetScreenColour(const ColourProbe& p)
{
    return effectColour(p, vr_gadget_screen_hue, 0.55f, 1.f); // (vr_text3d.cpp's screen text)
}

// The wrist gadget's casing: its olive drab lit, times the tint (vr_view.cpp: a mix to the hue's colour times 1.4).
[[nodiscard]] glm::vec3 gadgetCasingColour(const ColourProbe& p)
{
    const float     tint = CLAMP(0.f, p.of(vr_gadget_tint), 1.f);
    const glm::vec3 mod  = glm::mix(glm::vec3{1.f}, hsv(p.of(vr_gadget_tint_hue), 1.f, 1.f) * 1.4f, tint);
    return glm::min(glm::vec3{0.50f, 0.52f, 0.33f} * mod, glm::vec3{1.f});
}

// The iron sights (vr_sights.cpp): their orange texels turned to the hue, their saturation (about 0.9) times the
// setting's (and the player's while following his hue). `shift`: the front post's turn.
[[nodiscard]] glm::vec3 sightColour(const ColourProbe& p, float shift)
{
    const float hue     = p.of(vr_sight_hue);
    const bool  follows = hue < 0.f;
    const float k       = CLAMP(0.f, p.of(vr_sight_saturation), 2.f) *
                          (follows ? CLAMP(0.f, p.of(vr_player_saturation), 2.f) : 1.f);
    return qvr::hue::shade((follows ? p.of(vr_player_hue) : hue) + shift,
                           0.9f,
                           1.f,
                           k,
                           follows ? p.of(vr_player_lightness) : qvr::hue::lightnessAsMade);
}

[[nodiscard]] glm::vec3 sightRearColour(const ColourProbe& p)
{
    return sightColour(p, 0.f);
}

[[nodiscard]] glm::vec3 sightFrontColour(const ColourProbe& p)
{
    return sightColour(p, p.of(vr_sight_front_hue_shift));
}

[[nodiscard]] glm::vec3 forceGrabColour(const ColourProbe& p)
{
    return effectColour(p, vr_forcegrab_hue, 0.75f, 1.f, &vr_forcegrab_saturation); // (vr_particles.cpp's sparkles)
}

[[nodiscard]] glm::vec3 teleportColour(const ColourProbe& p)
{
    return effectColour(p, vr_teleport_hue, 0.8f, 1.f); // (vr_teleport.cpp: where it can land)
}

[[nodiscard]] glm::vec3 crosshairColour(const ColourProbe& p)
{
    return effectColour(p, vr_crosshair_hue, 1.f, 1.f);
}

[[nodiscard]] glm::vec3 menuLaserColour(const ColourProbe& p)
{
    return effectColour(p, vr_menu_laser_hue, 0.5f, 1.f); // (vr_menuui.cpp: the laser's beam)
}

[[nodiscard]] glm::vec3 flashlightColour(const ColourProbe& p)
{
    return effectColour(p, vr_flashlight_hue, CLAMP(0.f, vr_flashlight_saturation.value, 1.f), 1.f);
}

// Blood Red Menus' hue (vr_menubrand.cpp): the player's while negative, at full saturation.
[[nodiscard]] glm::vec3 menuRecolourColour(const ColourProbe& p)
{
    const float hue = p.of(vr_menu_recolor_hue);
    return hsv(hue < 0.f ? p.of(vr_player_hue) : hue, 1.f, 1.f);
}

[[nodiscard]] glm::vec3 worldTextColour(const ColourProbe& p)
{
    return hsv(p.of(vr_worldtext_hue), 0.6f, 1.f); // (vr_text3d.cpp: the boards' text)
}

// A low-ammo colour (vr_view_weapon.cpp ammoWarnColor): "r g b" (0..1) as typed in the console, else a hue.
[[nodiscard]] glm::vec3 ammoWarnColour(const ColourProbe& p, const cvar_t& cvar)
{
    float r = 0.f, g = 0.f, b = 0.f;
    if (p.changed != &cvar && sscanf(cvar.string, "%f %f %f", &r, &g, &b) == 3)
    {
        return glm::clamp(glm::vec3{r, g, b}, glm::vec3{0.f}, glm::vec3{1.f});
    }
    return hsv(p.of(cvar), 1.f, 1.f);
}

[[nodiscard]] glm::vec3 ammoLowColour(const ColourProbe& p)
{
    return ammoWarnColour(p, vr_ammo_color_low);
}

[[nodiscard]] glm::vec3 ammoEmptyColour(const ColourProbe& p)
{
    return ammoWarnColour(p, vr_ammo_color_empty);
}

[[nodiscard]] glm::vec3 gloveColour(const ColourProbe& p)
{
    return hsl(p.of(vr_glove_hue), CLAMP(0.f, p.of(vr_glove_saturation), 1.f), CLAMP(0.f, p.of(vr_glove_lightness), 1.f));
}

[[nodiscard]] glm::vec3 nailColour(const ColourProbe& p)
{
    return hsl(p.of(vr_nail_hue), CLAMP(0.f, p.of(vr_nail_saturation), 1.f), CLAMP(0.f, p.of(vr_nail_lightness), 1.f));
}

// Skin Tone (vr_view.cpp skinTone): the painted skin (about this colour) darkened or lightened.
[[nodiscard]] glm::vec3 skinColour(const ColourProbe& p)
{
    const float     amount = CLAMP(-1.f, p.of(vr_skin_tone), 1.f);
    const glm::vec3 k      = amount < 0.f ? glm::mix(glm::vec3{1.f}, glm::vec3{0.22f, 0.15f, 0.12f}, -amount)
                                          : glm::mix(glm::vec3{1.f}, glm::vec3{1.4f, 1.35f, 1.3f}, amount);
    return glm::min(glm::vec3{0.72f, 0.53f, 0.42f} * k, glm::vec3{1.f});
}

// The Texture Studio's dye (Debug; vr_humstudio.cpp): red, green and blue, 0..1 each.
[[nodiscard]] glm::vec3 humStudioColour(const ColourProbe& p)
{
    return glm::clamp(glm::vec3{p.of(vr_humstudio_r), p.of(vr_humstudio_g), p.of(vr_humstudio_b)},
                      glm::vec3{0.f},
                      glm::vec3{1.f});
}

// clang-format off
const ColourRow colourRows[] = {
    {&vr_player_hue,            playerColour,       "hue 0..355 (hue::shade: HSV, full saturation x Player Effects Saturation; each effect at its own); MP: sent whole, and as the shirt and trousers' palette row"},
    {&vr_player_saturation,     playerColour,       "saturation 0..2 (1 as made)"},
    {&vr_player_lightness,      playerColour,       "lightness 0..1 (0.5 as made, 0 black, 1 white)"},
    {&vr_gadget_screen_hue,     gadgetScreenColour, "hue, -1 the player's (HSV, saturation 0.55)"},
    {&vr_gadget_tint,           gadgetCasingColour, "tint strength 0..1 over the olive drab casing"},
    {&vr_gadget_tint_hue,       gadgetCasingColour, "hue (HSV 1, 1, times 1.4, mixed by Casing Tint)"},
    {&vr_sight_hue,             sightRearColour,    "hue, -1 the player's (the sights' orange turned to it)"},
    {&vr_sight_saturation,      sightRearColour,    "saturation 0..2 (1 their own)"},
    {&vr_sight_front_hue_shift, sightFrontColour,   "hue shift 0..355 from the rear notches'"},
    {&vr_forcegrab_hue,         forceGrabColour,    "hue, -1 the player's (HSV, saturation 0.75)"},
    {&vr_forcegrab_saturation,  forceGrabColour,    "saturation 0..2 (1 as made)"},
    {&vr_teleport_hue,          teleportColour,     "hue, -1 the player's (HSV, saturation 0.8)"},
    {&vr_crosshair_hue,         crosshairColour,    "hue, -1 the player's (HSV, saturation 1)"},
    {&vr_menu_laser_hue,        menuLaserColour,    "hue, -1 the player's (HSV, saturation 0.5)"},
    {&vr_flashlight_hue,        flashlightColour,   "hue, -1 the player's (HSV, saturation vr_flashlight_saturation)"},
    {&vr_menu_recolor_hue,      menuRecolourColour, "hue, -1 the player's (full saturation)"},
    {&vr_worldtext_hue,         worldTextColour,    "hue (HSV, saturation 0.6)"},
    {&vr_ammo_color_low,        ammoLowColour,      "hue, or \"r g b\" 0..1 from the console (kept until the picker moves)"},
    {&vr_ammo_color_empty,      ammoEmptyColour,    "hue, or \"r g b\" 0..1 from the console (kept until the picker moves)"},
    {&vr_glove_hue,             gloveColour,        "HSL hue 0..360"},
    {&vr_glove_saturation,      gloveColour,        "HSL saturation 0..1"},
    {&vr_glove_lightness,       gloveColour,        "HSL lightness 0..1"},
    {&vr_nail_hue,              nailColour,         "HSL hue 0..360"},
    {&vr_nail_saturation,       nailColour,         "HSL saturation 0..1"},
    {&vr_nail_lightness,        nailColour,         "HSL lightness 0..1"},
    {&vr_skin_tone,             skinColour,         "darker -1 .. lighter 1 of the painted skin"},
    {&vr_humstudio_r,           humStudioColour,    "RGB red 0..1"},
    {&vr_humstudio_g,           humStudioColour,    "RGB green 0..1"},
    {&vr_humstudio_b,           humStudioColour,    "RGB blue 0..1"},
};
// clang-format on

// The colour picker of a row's setting: null for none.
[[nodiscard]] const ColourRow* colourRowOf(const cvar_t* cvar)
{
    if (!cvar)
    {
        return nullptr;
    }
    for (const ColourRow& c : colourRows)
    {
        if (c.cvar == cvar)
        {
            return &c;
        }
    }
    return nullptr;
}

// The value at `frac` along a slider's bar, on its steps (the mouse's: setSliderAt).
[[nodiscard]] float colourStripValue(const Item& item, float frac)
{
    const float v = item.min + (item.max - item.min) * CLAMP(0.f, frac, 1.f);
    return item.step > 0.f ? item.min + za::round((v - item.min) / item.step) * item.step : v;
}

// The picker's text starts this far right of its bar (the swatch between them).
constexpr int colourTextOffset = 108;

// A colour row's widget at x (midPos), y (its 8 pixels' top): the strip of the colours its steps give from x to x + 80
// (the thumb's middle from x + 4 to x + 76, as a slider's: the mouse and laser set it there), the thumb filled with
// the colour picked; the swatch of the game's colour now; its value's text (the numeric readout). The VR style's
// rounded track and thumb; the classic style's Quake slider ends and thumb (characters 128, 130, 131).
void drawColourSlider(const Item& item, const ColourRow& c, int x, int y, float value, const char* text)
{
    const qvr::menupaint::Painter p;
    const float                   yc     = static_cast<float>(y) + 4.f;
    const float                   fx     = static_cast<float>(x);
    const float                   range  = CLAMP(0.f, (value - item.min) / za::fmax(item.max - item.min, 1e-6f), 1.f);
    const bool                    styled = menuui::active() && glcanvas.type == CANVAS_MENU;
    const glm::vec3               now    = c.colour(ColourProbe{});
    const auto                    rgba   = [](const glm::vec3& v) { return glm::vec4{v, 1.f}; };
    if (styled)
    {
        p.rounded(fx - 2.f, fx + 82.f, yc, 4.f, 2.f, mpc::track);
    }
    else
    {
        M_DrawCharacter(x - 8, y, 128);
        M_DrawCharacter(x + 80, y, 130);
    }
    // The colours themselves as they are: never turned by Blood Red Menus (vr_menu_recolor; the frames and text are).
    const qboolean recolor = Draw_SetMenuRecolor(false);
    const float    half    = styled ? 2.75f : 3.f;
    for (float cx = styled ? fx - 1.f : fx; cx < fx + (styled ? 81.f : 80.f); cx += 1.f)
    {
        const float v = colourStripValue(item, (cx + 0.5f - fx - 4.f) / 72.f);
        p.rect(cx, cx + 1.f, yc, half, rgba(c.colour(ColourProbe{item.cvar, v})));
    }
    Draw_SetMenuRecolor(recolor);
    const float thumb = fx + 4.f + 72.f * range;
    if (styled)
    {
        p.disc(thumb, yc, 4.75f, glm::vec4{0.06f, 0.05f, 0.04f, 1.f});
        p.disc(thumb, yc, 4.f, mpc::thumb);
        Draw_SetMenuRecolor(false);
        p.disc(thumb, yc, 2.75f, rgba(c.colour(ColourProbe{item.cvar, value})));
        Draw_SetMenuRecolor(recolor);
    }
    else
    {
        Draw_CharacterEx(fx + 72.f * range, static_cast<float>(y), 8.f, 8.f, 131);
    }
    // The swatch: the colour the game makes of the settings now (its frame the style's).
    p.rounded(fx + 87.f, fx + 102.f, yc, 5.25f, 1.5f, styled ? mpc::boxBorder : glm::vec4{0.35f, 0.35f, 0.35f, 1.f});
    Draw_SetMenuRecolor(false);
    p.rect(fx + 88.f, fx + 101.f, yc, 4.25f, rgba(now));
    Draw_SetMenuRecolor(recolor);
    M_Print(x + colourTextOffset, y, text);
}

} // namespace
