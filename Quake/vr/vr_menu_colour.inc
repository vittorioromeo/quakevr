// vr_menu_colour.inc -- the colour rows (included by vr_menu.cpp; ROUND26.md, "colorpick", "colorrow"): one row a
// colour (Glove Colour: the gloves' hue, saturation and lightness together), drawn as a swatch of the colour the game
// makes of its settings now and their values as text ("H 40, S 0.25, L 0.45"); Enter / A, a click or the laser's
// trigger on it opens the colour pop-up (vr_menu_colourpop.inc) on all its settings' strips. The row is its first
// setting's slider underneath (its cvar: menu paths, Search, menu_vr; left and right change nothing), its changed mark
// and Reset This Page every setting of the colour (rowCvars); the cvars store what they always stored (old configs load
// unchanged; a player's colours sync to the others as they did).
//
// A colour setting is one line of `colourRows` (its cvar, the function that makes the game's colour of it, its strip's
// name and its short tag in the row's text, what it stores); the lines sharing a colour function are one colour, in the
// table's order (Hue, Saturation, Lightness; Red, Green, Blue). A setting that stores a hue alone gets the game's own
// saturation and value (or lightness) for it, so the strips and the swatch show the real result.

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
    const char* name;    // its strip's name in the pop-up (Hue, Saturation, Tint...)
    const char* tag;     // ... and its value's in the row's text ("H 40")
    bool        degrees; // its value whole degrees ("H 40"; a negative hue: "Player's"), else two decimals ("S 0.25")
    const char* stores;  // what the cvar holds (the test's list; ROUND26.md)
    ColourOf strip{nullptr}; // its strip's colours when not the colour's own (the front sight's shift: the front post's)

    [[nodiscard]] ColourOf stripColour() const
    {
        return strip ? strip : colour;
    }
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

[[nodiscard]] glm::vec3 eliteEyeColour(const ColourProbe& p)
{
    return hsv(p.of(vr_elite_eye_hue), 0.97f, 1.f);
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
constexpr ColourRow colourRows[] = {
    {&vr_player_hue,            playerColour,       "Hue",         "H",     true,  "hue 0..355 (hue::shade: HSV, full saturation x Player Effects Saturation; each effect at its own); MP: sent whole, and as the shirt and trousers' palette row"},
    {&vr_player_saturation,     playerColour,       "Saturation",  "S",     false, "saturation 0..2 (1 as made)"},
    {&vr_player_lightness,      playerColour,       "Lightness",   "L",     false, "lightness 0..1 (0.5 as made, 0 black, 1 white)"},
    {&vr_gadget_screen_hue,     gadgetScreenColour, "Hue",         "H",     true,  "hue, -1 the player's (HSV, saturation 0.55)"},
    {&vr_gadget_tint,           gadgetCasingColour, "Tint",        "Tint",  false, "tint strength 0..1 over the olive drab casing"},
    {&vr_gadget_tint_hue,       gadgetCasingColour, "Hue",         "H",     true,  "hue (HSV 1, 1, times 1.4, mixed by Casing Tint)"},
    {&vr_sight_hue,             sightRearColour,    "Hue",         "H",     true,  "hue, -1 the player's (the sights' orange turned to it)"},
    {&vr_sight_saturation,      sightRearColour,    "Saturation",  "S",     false, "saturation 0..2 (1 their own)"},
    {&vr_sight_front_hue_shift, sightRearColour,    "Front Shift", "Front", true,  "hue shift 0..355 of the front post from the rear notches'", sightFrontColour},
    {&vr_forcegrab_hue,         forceGrabColour,    "Hue",         "H",     true,  "hue, -1 the player's (HSV, saturation 0.75)"},
    {&vr_forcegrab_saturation,  forceGrabColour,    "Saturation",  "S",     false, "saturation 0..2 (1 as made)"},
    {&vr_teleport_hue,          teleportColour,     "Hue",         "H",     true,  "hue, -1 the player's (HSV, saturation 0.8)"},
    {&vr_crosshair_hue,         crosshairColour,    "Hue",         "H",     true,  "hue, -1 the player's (HSV, saturation 1)"},
    {&vr_menu_laser_hue,        menuLaserColour,    "Hue",         "H",     true,  "hue, -1 the player's (HSV, saturation 0.5)"},
    {&vr_flashlight_hue,        flashlightColour,   "Hue",         "H",     true,  "hue, -1 the player's (HSV, saturation vr_flashlight_saturation)"},
    {&vr_menu_recolor_hue,      menuRecolourColour, "Hue",         "H",     true,  "hue, -1 the player's (full saturation)"},
    {&vr_worldtext_hue,         worldTextColour,    "Hue",         "H",     true,  "hue (HSV, saturation 0.6)"},
    {&vr_elite_eye_hue,         eliteEyeColour,     "Hue",         "H",     true,  "hue (HSV, saturation 0.97)"},
    {&vr_ammo_color_low,        ammoLowColour,      "Hue",         "H",     true,  "hue, or \"r g b\" 0..1 from the console (kept until the picker moves)"},
    {&vr_ammo_color_empty,      ammoEmptyColour,    "Hue",         "H",     true,  "hue, or \"r g b\" 0..1 from the console (kept until the picker moves)"},
    {&vr_glove_hue,             gloveColour,        "Hue",         "H",     true,  "HSL hue 0..360"},
    {&vr_glove_saturation,      gloveColour,        "Saturation",  "S",     false, "HSL saturation 0..1"},
    {&vr_glove_lightness,       gloveColour,        "Lightness",   "L",     false, "HSL lightness 0..1"},
    {&vr_nail_hue,              nailColour,         "Hue",         "H",     true,  "HSL hue 0..360"},
    {&vr_nail_saturation,       nailColour,         "Saturation",  "S",     false, "HSL saturation 0..1"},
    {&vr_nail_lightness,        nailColour,         "Lightness",   "L",     false, "HSL lightness 0..1"},
    {&vr_skin_tone,             skinColour,         "Tone",        "Tone",  false, "darker -1 .. lighter 1 of the painted skin"},
    {&vr_humstudio_r,           humStudioColour,    "Red",         "R",     false, "RGB red 0..1"},
    {&vr_humstudio_g,           humStudioColour,    "Green",       "G",     false, "RGB green 0..1"},
    {&vr_humstudio_b,           humStudioColour,    "Blue",        "B",     false, "RGB blue 0..1"},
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

// The settings of `c`'s colour (the lines sharing its colour function), in the table's order: how many.
[[nodiscard]] int colourGroup(const ColourRow& c, const ColourRow* (&out)[3])
{
    int n = 0;
    for (const ColourRow& r : colourRows)
    {
        if (r.colour == c.colour && n < 3)
        {
            out[n++] = &r;
        }
    }
    return n;
}

// A colour's row's settings (rowCvars: its changed mark, Reset This Page): `cvar` first, then the others of its colour.
[[nodiscard]] int colourSettings(const cvar_t* cvar, cvar_t** out, int most)
{
    const ColourRow* c = colourRowOf(cvar);
    if (!c)
    {
        return 0;
    }
    const ColourRow* group[3];
    const int        n     = colourGroup(*c, group);
    int              count = 0;
    out[count++]           = c->cvar;
    for (int i = 0; i < n && count < most; i++)
    {
        if (group[i] != c)
        {
            out[count++] = group[i]->cvar;
        }
    }
    return count;
}

// A low-ammo colour typed in the console as "r g b" (kept until the picker moves it): true, and its channels.
[[nodiscard]] bool colourTypedRgb(const cvar_t& cvar, float& r, float& g, float& b)
{
    return (&cvar == &vr_ammo_color_low || &cvar == &vr_ammo_color_empty) &&
           sscanf(cvar.string, "%f %f %f", &r, &g, &b) == 3;
}

// One setting's part of a colour row's text: "H 40" (whole degrees; a negative hue "Player's"), "S 0.25".
void colourChannelText(const ColourRow& r, float value, char* out, za::SizeT size)
{
    if (r.degrees && value < 0.f)
    {
        q_strlcpy(out, "Player's", size);
    }
    else if (r.degrees)
    {
        q_snprintf(out, size, "%s %d", r.tag, static_cast<int>(za::round(value)));
    }
    else
    {
        q_snprintf(out, size, "%s %.2f", r.tag, value);
    }
}

// A colour row's text: its settings' values, "H 40, S 0.25, L 0.45" (a hue alone "H 220"; a tint "Tint 0.40, H 120"; an
// RGB dye "R 1.00, G 0.50, B 0.25"; a low-ammo colour typed as "r g b" those three).
void colourRowText(const ColourRow& c, char* out, za::SizeT size)
{
    out[0]  = '\0';
    float r = 0.f, g = 0.f, b = 0.f;
    if (colourTypedRgb(*c.cvar, r, g, b))
    {
        q_snprintf(out, size, "R %.2f, G %.2f, B %.2f", r, g, b);
        return;
    }
    const ColourRow* group[3];
    const int        n = colourGroup(c, group);
    for (int i = 0; i < n; i++)
    {
        char part[24];
        colourChannelText(*group[i], group[i]->cvar->value, part, sizeof(part));
        if (i > 0)
        {
            q_strlcat(out, ", ", size);
        }
        q_strlcat(out, part, size);
    }
}

// The row's text at its widest (its row's extent, so it does not move as the values change): each value at its
// longest ("H 355", "Tone -0.25").
[[nodiscard]] int colourRowTextWidest(const ColourRow& c)
{
    const ColourRow* group[3];
    const int        n     = colourGroup(c, group);
    int              chars = 0;
    for (int i = 0; i < n; i++)
    {
        char part[24];
        colourChannelText(*group[i], group[i]->degrees ? 355.f : -1.f, part, sizeof(part));
        chars += static_cast<int>(ZA_STRLEN(part)) + (i > 0 ? 2 : 0);
    }
    return chars;
}

constexpr int colourSwatchW  = 24;                // the row's swatch
constexpr int colourRowTextX = colourSwatchW + 8; // its text, right of the swatch

// A colour row's value at x (midPos), y (its 8 pixels' top): the swatch of the colour the game makes of its settings
// now (never turned by Blood Red Menus: the colour as it is; its frame the style's), then its settings' values.
void drawColourRow(const ColourRow& c, int x, int y, const char* text)
{
    const qvr::menupaint::Painter p;
    const float                   yc     = static_cast<float>(y) + 4.f;
    const float                   fx     = static_cast<float>(x);
    const bool                    styled = menuui::active() && glcanvas.type == CANVAS_MENU;
    const glm::vec3               now    = c.colour(ColourProbe{});
    p.rounded(fx - 1.f, fx + colourSwatchW + 1.f, yc, 5.25f, 1.5f, styled ? mpc::boxBorder : glm::vec4{0.35f, 0.35f, 0.35f, 1.f});
    const qboolean recolor = Draw_SetMenuRecolor(false);
    p.rect(fx, fx + colourSwatchW, yc, 4.25f, glm::vec4{now, 1.f});
    Draw_SetMenuRecolor(recolor);
    M_Print(x + colourRowTextX, y, text);
}

} // namespace
