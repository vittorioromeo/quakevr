// vr_view_weapon.cpp -- the held weapon's set-up (setupWeapon) and its helpers: magazines' shapes and places, the
// weapon's text, hotspot frames, the drawn weapon's record, animation motion.
// Split from vr_view.cpp (a pure move); what they share is in vr_view_internal.hpp.

#include "vr_revspin.hpp"
#include <stdio.h>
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
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/String/ToString.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "vr_anchor.hpp"
#include "vr_color.hpp"
#include "vr_drawblend.hpp"
#include "vr_emissive.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_handrig.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_lines.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_protocol.hpp"
#include "vr_render.hpp"
#include "vr_screenstyle.hpp"
#include "vr_selfcollide.hpp"
#include "vr_shock.hpp"
#include "vr_text3d.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_view_internal.hpp"
#include "vr_seat.hpp"
#include "vr_adguns.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flycam.hpp"
#include "vr_geom.hpp"
#include "vr_nailslide.hpp"
#include "vr_client.hpp"
#include "vr_cvars.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_host.h"

namespace view_detail
{
namespace
{
// The box round a magazine's vertices in its well (vr_mag_on_<gun>.mdl), along the mount's length; false for a model
// without Quake vertices.
[[nodiscard]] bool magazineShape(const MagMount& mount, qmodel_t* model, MagShape& out)
{
    for (const MagShape& m : magShapeCache.shapes)
    {
        if (m.model == model)
        {
            out = m;
            return true;
        }
    }
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || hdr->numverts <= 0)
    {
        return false;
    }
    MagShape shape;
    shape.model            = model;
    const glm::vec3 up     = glm::normalize(mount.seat - mount.centre);
    glm::vec3       across = glm::cross(up, glm::vec3{0.f, 1.f, 0.f});
    if (glm::length(across) < 0.3f)
    {
        across = glm::cross(up, glm::vec3{1.f, 0.f, 0.f});
    }
    across        = glm::normalize(across);
    shape.axis[0] = up;
    shape.axis[1] = across;
    shape.axis[2] = glm::cross(up, across);
    glm::vec3 lo{1e30f}, hi{-1e30f};
    entity_t  ent{};
    ent.model                   = model;
    za::Vector<glm::vec3>& rest = scratch.magRest;
    za::Vector<glm::vec3>& now  = scratch.magNow;
    if (!anchor::posedVertices(ent, 1.f, rest, now))
    {
        return false;
    }
    for (const glm::vec3& b : rest)
    {
        const glm::vec3 p{b.x * hdr->scale[0] + hdr->scale_origin[0],
                          b.y * hdr->scale[1] + hdr->scale_origin[1],
                          b.z * hdr->scale[2] + hdr->scale_origin[2]};
        for (int i = 0; i < 3; i++)
        {
            const float t = glm::dot(p, shape.axis[i]);
            lo[i]         = za::min(lo[i], t);
            hi[i]         = za::max(hi[i], t);
        }
    }
    for (int i = 0; i < 3; i++)
    {
        shape.half[i] = (hi[i] - lo[i]) * 0.5f;
        shape.centre += shape.axis[i] * ((hi[i] + lo[i]) * 0.5f);
    }
    magShapeCache.shapes.pushBack(shape);
    out = shape;
    return true;
}
} // namespace

glm::vec3 magShapeCentre(const MagMount& mount)
{
    MagShape shape;
    return magazineShape(mount, viewModel(mount.model), shape) ? shape.centre : mount.centre;
}

void place(view::ViewEntity& ve, qmodel_t* model, const glm::vec3& origin, const glm::vec3& angles, int frame, bool mirrored)
{
    entity_t& e = ve.ent;

    if (model != ve.lastModel)
    {
        e.lerpflags |= LERP_RESETANIM;
        ve.lastModel = model;
    }

    e.model    = model;
    e.frame    = frame;
    e.colormap = vid.colormap;
    e.scale    = ENTSCALE_DEFAULT;
    e.alpha    = ENTALPHA_DEFAULT;
    for (int i = 0; i < 3; i++)
    {
        e.origin[i] = origin[i];
        e.angles[i] = angles[i];
    }

    ve.mirrored = mirrored;
    ve.scale    = glm::vec3{1.f};
    ve.visible  = model != nullptr;
}

// Angles `offsets` (in the weapon's frame, as the per-weapon attachment angles are tuned) turned by
// `rot` (a hand pose): composed, not added (added Euler angles only agree while the hand is level).
[[nodiscard]] glm::vec3 composeAngles(const glm::vec3& rot, const glm::vec3& offsets)
{
    const auto axes = [](const glm::vec3& a)
    {
        vec3_t in{a.x, a.y, a.z}, f, r, u;
        AngleVectors(in, f, r, u);
        return glm::mat3{glm::vec3{f[0], f[1], f[2]}, -glm::vec3{r[0], r[1], r[2]}, glm::vec3{u[0], u[1], u[2]}};
    };
    const glm::mat3 m = axes(rot) * axes(offsets);
    return hands::anglesFromVectors(glm::normalize(m[0]), glm::normalize(m[2]));
}
[[nodiscard]] glm::vec3 weaponAngleOffsets(int slot, bool mirrored)
{
    glm::vec3 o = weapons::vec(slot, Key::Pitch, Key::Yaw, Key::Roll);
    o.x += weapons::gunModelPitchBase; // (what the player sets past it turns the hand too: hands::wholeOffset)
    if (mirrored)
    {
        o.y = -o.y;
        o.z = -o.z;
    }
    return o;
}

namespace
{
// Quake angles (not an alias model's) to axes: forward, left, up.
[[nodiscard]] glm::mat3 angleAxes(const glm::vec3& a)
{
    vec3_t in{a.x, a.y, a.z}, f, r, u;
    AngleVectors(in, f, r, u);
    return glm::mat3{glm::vec3{f[0], f[1], f[2]}, -glm::vec3{r[0], r[1], r[2]}, glm::vec3{u[0], u[1], u[2]}};
}
} // namespace

// The angles of an attachment (ammo screen, button: `offsets` as tuned, composed with the hand holding the gun) on a
// weapon drawn at `aliasAngles` without a hand (holstered, lying in the world). A held gun is turned from the hand by
// its angle offsets (weaponAngleOffsets); the hand it would be held by is found by undoing them.
[[nodiscard]] glm::vec3 idleAttachmentAngles(const glm::vec3& aliasAngles, int slot, bool mirrored, const glm::vec3& offsets)
{
    const glm::vec3 o     = weaponAngleOffsets(slot, mirrored);
    const glm::mat3 model = angleAxes({-aliasAngles.x, aliasAngles.y, aliasAngles.z});
    const glm::mat3 hand  = model * glm::transpose(angleAxes({-o.x, o.y, o.z}));
    const glm::mat3 m     = hand * angleAxes(offsets);
    return hands::anglesFromVectors(glm::normalize(m[0]), glm::normalize(m[2]));
}

namespace
{
// The player's ammo for a gun not in a hand, or -1 when it uses none (sysweap, B Dual 14: by its weapons.txt `ammo`,
// the server's ammo id; was a table of model names that left AD's and Dwell's guns out).
constexpr int     ammoStats[] = {-1,
                                 STAT_SHELLS,
                                 STAT_NAILS,
                                 STAT_ROCKETS,
                                 STAT_CELLS,
                                 protocol::STAT_QVR_AMMOLAVA,
                                 protocol::STAT_QVR_AMMOMULTI,
                                 protocol::STAT_QVR_AMMOPLASMA}; // by AID_*
[[nodiscard]] int idleAmmo(const qmodel_t* model)
{
    const int slot = weapons::slotForModel(model);
    const int aid  = slot >= 0 ? static_cast<int>(weapons::value(slot, Key::Ammo)) : 0;
    const int stat = aid > 0 && aid < static_cast<int>(countof(ammoStats)) ? ammoStats[aid] : -1;
    return stat >= 0 ? cl.stats[stat] : -1;
}
} // namespace

// The ammo screen's text of a gun not in a hand: as a held one's (its clip over the ammo when reloading), with what
// is known: the clip of a holstered gun (`clip` >= 0) and its size once seen in a hand, the player's ammo for it
// ("--" unknown).
// `total`: the reserve under the clip (a gun in a holster: the player's); not on a gun lying about, whose screen shows
// its clip and size alone, as the clip's line of a held gun's (the author's note vrfiringrange_2026-10-08_14-18-22).
[[nodiscard]] za::String idleWeaponText(const qmodel_t* model, int clip, int clipSize, bool total)
{
    const int        ammo      = idleAmmo(model);
    const za::String ammoText  = ammo >= 0 ? za::toString(ammo) : za::String{"--"};
    const bool       reloading = cl.stats[protocol::STAT_QVR_RELOADMODE] != 0; // (the server's mode as it applies)
    if (reloading && clip >= 0 && clipSize != 0)
    {
        // (As a held gun's: the magazine's rounds over the total, no "/size": screenGlyphs.)
        return total ? za::toString(clip) + "\n" + ammoText : za::toString(clip);
    }
    return ammoText;
}

namespace
{
// seat-shared: a debug readout (one at a time) (vr_debug_2h_grip 2's print timer, the ammo warning printed once)
double carriedPrintAt[2]{-1.0, -1.0}; // vr_debug_2h_grip 2, per hand: the next print of its weapon's drawn pose

// vr_ammo_color_debug, per hand: the warning last printed ("state loaded capacity"; reprinted when it changes).
// seat-shared: a debug readout (one at a time) (vr_debug_2h_grip 2's print timer, the ammo warning printed once)
za::Array<za::String, 2> ammoWarnPrinted;

// A warning colour setting: a hue in degrees (the menu's slider), or "r g b" (0..1).
[[nodiscard]] glm::vec3 ammoWarnColor(const cvar_t& cvar)
{
    float r = 0.f, g = 0.f, b = 0.f;
    if (sscanf(cvar.string, "%f %f %f", &r, &g, &b) == 3)
    {
        return glm::clamp(glm::vec3{r, g, b}, glm::vec3{0.f}, glm::vec3{1.f});
    }
    return hsv(za::fmod(za::fmod(cvar.value, 360.f) + 360.f, 360.f), 1.f, 1.f);
}

// A gun's ammo warning (vr_ammo_color_warn), the one rule for guns held, holstered and lying: 2 no round loaded, 1 fewer
// than vr_ammo_low_frac of its magazine, 0 none. `clipSize`: the weapon's own magazine size (the server tells it for
// every gun); `clip` its rounds loaded (-1 unknown); `ammo` the ammo it fires from (-1 unknown). Loaded: its magazine's
// rounds when reloading (`clip` of `clipSize`); else `ammo`, against a magazine's worth. A gun with no magazine size (an
// enemy's, the flare gun: their counter is their clip) warns only when empty. Unknown loaded count: none. `tint` is set
// when it warns; `seenCvar`: vr_ammo_color_debug's readout (loaded * 10000 + capacity * 10 + state).
[[nodiscard]] int gunWarning(int clip, int clipSize, int ammo, glm::vec3& tint, int& loaded, const char* seenCvar)
{
    loaded      = 0;
    int warning = 0;
    if (vr_ammo_color_warn.value != 0.f)
    {
        const bool useClip = cl.stats[protocol::STAT_QVR_RELOADMODE] != 0 && clip >= 0 && clipSize != 0;
        loaded             = useClip ? clip : ammo;
        if (loaded >= 0)
        {
            const float frac = CLAMP(0.f, vr_ammo_low_frac.value, 1.f);
            warning          = loaded <= 0 ? 2
                               : clipSize > 0 && static_cast<float>(loaded) < frac * static_cast<float>(clipSize)
                                   ? 1
                                   : 0;
        }
    }
    tint = warning == 2 ? ammoWarnColor(vr_ammo_color_empty) : ammoWarnColor(vr_ammo_color_low);
    if (seenCvar && vr_ammo_color_debug.value != 0.f)
    {
        Cvar_SetValue(seenCvar, static_cast<float>(za::max(loaded, 0) * 10000 + za::clamp(clipSize, 0, 999) * 10 + warning));
    }
    return warning;
}

} // namespace

namespace
{
[[nodiscard]] float digits(int n)
{
    int d = 1;
    for (n = n < 0 ? -n : n; n >= 10; n /= 10)
    {
        d++;
    }
    return static_cast<float>(d);
}
} // namespace

// The ammo screen's text alone resized and moved on its glass (wpntxt_font, wpntxt_tx, wpntxt_ty).
text3d::Glyphs screenGlyphs(int slot, int clip, int clipSize, int ammo)
{
    // (The total under the magazine's rounds, reloading on: vr_ammo_total_scale and _bright.)
    text3d::Glyphs g{weapons::value(slot, Key::WpnTextFont),
                     glm::vec2{weapons::value(slot, Key::WpnTextShiftX), weapons::value(slot, Key::WpnTextShiftY)},
                     vr_ammo_total_scale.value,
                     vr_ammo_total_bright.value};
    // Reloading on, the magazine's rounds over the total fill the glass (vr_ammo_mag_scale), sized once for the gun:
    // its magazine's size's digits (the rounds' if more) over at least three (a full 100 or 200; more if it has more),
    // so the numbers keep their size as they change.
    if (cl.stats[protocol::STAT_QVR_RELOADMODE] != 0 && clip >= 0 && clipSize != 0)
    {
        g.fillCols = {za::max(digits(clipSize), digits(clip)), za::max(3.f, ammo >= 0 ? digits(ammo) : 0.f)};
        g.fill     = vr_ammo_mag_scale.value;
    }
    return g;
}

namespace
{
void queueWeaponText(const glm::vec3& handRot, bool mirrored, int hand, const view::ViewEntity& ve, int slot)
{
    // The view may be set up more than once per frame; queue once.
    int (&queuedFrame)[2] = oncePerFrame().weaponText;
    if (!vr_show_weapon_text.value || !ve.visible || weapons::value(slot, Key::WpnTextMode) == 0.f ||
        queuedFrame[hand] == host_framecount)
    {
        return;
    }
    queuedFrame[hand] = host_framecount;

    const glm::vec3 pos = view::screenPosition(ve,
                                               weapons::anchor(slot, Key::WpnTextAnchor),
                                               weapons::vec(slot, Key::WpnTextX, Key::WpnTextY, Key::WpnTextZ));

    glm::vec3 angles = weapons::vec(slot, Key::WpnTextPitch, Key::WpnTextYaw, Key::WpnTextRoll);
    if (mirrored)
    {
        angles.y = -angles.y; // (mirrored as the gun's own angle offsets are: weaponAngleOffsets)
        angles.z = -angles.z;
    }
    // Read from behind the weapon, along its aim: the weapon's offset turned by the hand (composed,
    // not added: added angles only agree while the hand is level, and a gun pointing up tilted the
    // screen the wrong way).
    angles = composeAngles(handRot, angles);

    const bool main      = hand == HAND_MAIN;
    const int  clip      = cl.stats[main ? STAT_QVR_WEAPONCLIP : STAT_QVR_WEAPONCLIP2];
    const int  clipSize  = cl.stats[main ? STAT_QVR_WEAPONCLIPSIZE : STAT_QVR_WEAPONCLIPSIZE2];
    const int  ammo      = cl.stats[main ? STAT_QVR_AMMOCOUNTER : STAT_QVR_AMMOCOUNTER2];
    const bool reloading = cl.stats[protocol::STAT_QVR_RELOADMODE] != 0; // (the server's mode as it applies)

    char buf[64];
    if (reloading && clipSize != 0)
    {
        // The magazine's rounds big over the total (screenGlyphs: smaller and dimmer); its size not shown, the low and
        // empty colours tell how full it is (the author, 2026-11-09).
        q_snprintf(buf, sizeof(buf), "%d\n%d", clip, ammo);
    }
    else
    {
        q_snprintf(buf, sizeof(buf), "%d", ammo);
    }

    // Its warning colour (vr_ammo_color_warn): low or empty (gunWarning: the rule of every gun).
    int       loaded = 0;
    glm::vec3 tint;
    const int warning = gunWarning(clip, clipSize, ammo, tint, loaded, main ? "vr_ammo_color_seen" : "vr_ammo_color_seen2");
    if (vr_ammo_color_debug.value != 0.f)
    {
        char seen[96];
        q_snprintf(seen,
                   sizeof(seen),
                   "%d %d %d %.2f %.2f %.2f",
                   warning,
                   loaded,
                   clipSize,
                   warning ? tint.x : -1.f,
                   warning ? tint.y : -1.f,
                   warning ? tint.z : -1.f);
        if (ammoWarnPrinted[static_cast<za::SizeT>(hand)] != seen)
        {
            ammoWarnPrinted[static_cast<za::SizeT>(hand)] = seen;
            char text[64], rgb[48];
            q_strlcpy(text, buf, sizeof(text));
            for (char& c : text)
            {
                c = c == '\n' ? '|' : c;
            }
            q_snprintf(rgb, sizeof(rgb), "%.2f %.2f %.2f", tint.x, tint.y, tint.z);
            Con_Printf("ammocolor: %s hand, %s, \"%s\": %s (loaded %d of %d), colour %s\n",
                       main ? "main" : "off",
                       ve.ent.model ? ve.ent.model->name : "?",
                       text,
                       warning == 2   ? "empty"
                       : warning == 1 ? "low"
                                      : "normal",
                       loaded,
                       clipSize,
                       warning ? rgb : "the screen's");
        }
    }

    const screenstyle::Style& style = screenstyle::forModel(ve.ent.model ? ve.ent.model->name : nullptr, mirrored);
    text3d::queue(buf,
                  pos,
                  angles,
                  text3d::Align::Centre,
                  0.1f * weapons::value(slot, Key::WpnTextScale),
                  vr_weapon_screen.value != 0.f,
                  warning ? &tint : nullptr,
                  &style,
                  screenGlyphs(slot, clip, clipSize, ammo));
    // The two reports below: the main hand's screen, the off hand's with vr_debug_screen_offhand.
    const bool debugHand = main == (vr_debug_screen_offhand.value == 0.f);
    if (debugHand && vr_debug_screen_where.value != 0.f)
    {
        // Where the screen is on its model (make_screen_housing_<gun>.py's numbers; Debug > Reports > Ammo Screen on
        // Model): the glass's centre (the style's offset in), its right and up, a font pixel, in the model's own units.
        Cvar_SetValueQuick(&vr_debug_screen_where, 0.f);
        const glm::vec3 o = view::modelPoint(ve, glm::vec3{0.f});
        const glm::mat3 a{view::modelPoint(ve, {1.f, 0.f, 0.f}) - o,
                          view::modelPoint(ve, {0.f, 1.f, 0.f}) - o,
                          view::modelPoint(ve, {0.f, 0.f, 1.f}) - o};
        const glm::mat3 inv = glm::inverse(a);
        vec3_t          av{angles.x, angles.y, angles.z}, f, r, u;
        AngleVectors(av, f, r, u);
        const glm::vec3 right{r[0], r[1], r[2]}, up{u[0], u[1], u[2]};
        const glm::vec3 centre = pos + right * style.offset.x + up * style.offset.y +
                                 glm::normalize(glm::cross(right, up)) * style.offset.z;
        const glm::vec3 c = inv * (centre - o), mr = inv * right, mu = inv * up;
        const float px = 0.1f * weapons::value(slot, Key::WpnTextScale) * style.size * glm::length(mr); // (8 * scale / 8)
        Con_Printf("screenwhere: %s centre %.4f %.4f %.4f right %.4f %.4f %.4f up %.4f %.4f %.4f pixel %.5f%s\n",
                   ve.ent.model ? ve.ent.model->name : "?",
                   c.x,
                   c.y,
                   c.z,
                   mr.x / glm::length(mr),
                   mr.y / glm::length(mr),
                   mr.z / glm::length(mr),
                   mu.x / glm::length(mu),
                   mu.y / glm::length(mu),
                   mu.z / glm::length(mu),
                   px,
                   main       ? ""
                   : mirrored ? " (off hand, mirrored)"
                              : " (off hand)");
    }
    if (debugHand && vr_debug_screen_cam.value > 0.f)
    {
        // The fly camera square in front of the held gun's glass, that many of its font pixels away (Debug > Reports >
        // Look at Ammo Screen; flatscreen play): a straight look at its text for shots of every gun's screen, as a hand
        // turning the gun to read it would hold it.
        const float away = vr_debug_screen_cam.value * 0.1f * weapons::value(slot, Key::WpnTextScale) *
                           (screenstyle::enabled() ? style.size : 1.f);
        Cvar_SetValueQuick(&vr_debug_screen_cam, 0.f);
        vec3_t av{angles.x, angles.y, angles.z}, f, r, u;
        AngleVectors(av, f, r, u);
        const glm::vec3      right{r[0], r[1], r[2]}, up{u[0], u[1], u[2]};
        const glm::vec3      n      = glm::normalize(glm::cross(right, up));
        const glm::vec3      centre = screenstyle::enabled()
                                          ? pos + right * style.offset.x + up * style.offset.y + n * style.offset.z
                                          : pos;
        const text3d::Glyphs g      = screenGlyphs(slot, clip, clipSize, ammo);
        Con_Printf("screencam: %s %s (text \"%d %d %d\", fill for %g over %g characters, %g)\n",
                   ve.ent.model ? ve.ent.model->name : "?",
                   flycam::lookAt(centre + n * away, centre) ? "placed" : "not in flatscreen play",
                   clip,
                   clipSize,
                   ammo,
                   static_cast<double>(g.fillCols.x),
                   static_cast<double>(g.fillCols.y),
                   static_cast<double>(g.fill));
    }
    if (vr_weapon_screen.value != 0.f)
    {
        emissive::weaponScreenLight(hand, pos, angles); // its faint glow (vr_weapon_screen_light)
    }
}
} // namespace

// The warning of a gun not in a hand (a holstered one's, `clip` its own loaded count; a lying one's, its stored clip;
// -1 when not told): gunWarning's rule, with the player's ammo for it (idleAmmo) when it is not reloading. `clipSize`:
// the weapon's own magazine size, sent for every gun.
[[nodiscard]] bool idleAmmoWarning(const qmodel_t* model, int clip, int clipSize, glm::vec3& tint, const char* seenCvar)
{
    int loaded = 0;
    return gunWarning(clip, clipSize, idleAmmo(model), tint, loaded, seenCvar) != 0;
}

// Switching a gun's ammo (its button) swaps its model for the other ammo's (the same gun, another paint and a
// few parts: improve_weapons_alt.py); over vr_weapon_morph_time the old model dissolves where the new one appears,
// a glowing seam sweeping between (the alias shader: VR_AliasMorph). The pairs, and the seam's colour (kind).
[[nodiscard]] int morphKind(const qmodel_t* a, const qmodel_t* b)
{
    static constexpr modelmeta::Id pairs[][2] =
        {{modelmeta::Id::VNail, modelmeta::Id::VLava},
         // clang-format off
        {modelmeta::Id::VNail2, modelmeta::Id::VLava2}, {modelmeta::Id::VRock, modelmeta::Id::VMulti},
        {modelmeta::Id::VRock2, modelmeta::Id::VMulti2}, {modelmeta::Id::VLight, modelmeta::Id::VPlasma},
        {modelmeta::Id::VNailPistol, modelmeta::Id::VNailPistolLava}};
    // clang-format on
    static constexpr int kinds[] = {0, 0, 1, 1, 2, 0}; // lava, multi-rockets, plasma (the nail pistol's lava: nplava)
    if (!a || !b)
    {
        return -1;
    }
    const auto ia = modelmeta::get(a).id, ib = modelmeta::get(b).id;
    for (int i = 0; i < static_cast<int>(za::getArraySize(pairs)); i++)
    {
        const auto x = pairs[i][0];
        const auto y = pairs[i][1];
        if ((ia == x && ib == y) || (ia == y && ib == x))
        {
            return kinds[i];
        }
    }
    return -1;
}

namespace
{
// The morph's progress (0..1; 1 when not morphing), after following the hand's gun model.
[[nodiscard]] float updateMorph(int hand, qmodel_t* model)
{
    Morph&      m    = morphs()[hand];
    const float time = vr_weapon_morph_time.value;
    if (model != m.last)
    {
        const int kind = morphKind(m.last, model);
        m.from         = kind >= 0 && time > 0.f ? const_cast<qmodel_t*>(m.last) : nullptr;
        m.kind         = za::max(kind, 0);
        m.start        = vr_gametime;
        m.last         = model;
    }
    if (!m.from)
    {
        return 1.f;
    }
    const float t = time > 0.f ? static_cast<float>((vr_gametime - m.start) / time) : 1.f;
    if (t >= 1.f || t < 0.f)
    {
        m.from = nullptr;
        return 1.f;
    }
    return t;
}

// The morph's value for the shader (vr_render.cpp VR_AliasMorph): + the model coming in, - the one going out.
[[nodiscard]] float morphValue(float t, int kind, bool incoming)
{
    const float v = 2.f * static_cast<float>(kind) + za::clamp(t, 1e-3f, 1.f);
    return incoming ? v : -v;
}
} // namespace

// Where a lava gun's glow comes from: along its barrels (between the hand and the muzzle), a little over them (a
// light inside the gun would light only the inside of its faces).
[[nodiscard]] glm::vec3 lavaGlowPosition(const entity_t& e, bool mirrored, float zeroBlend, int slot)
{
    const glm::vec3 grip{e.origin[0], e.origin[1], e.origin[2]}; // where the hand holds it (the controller)
    const glm::vec3 muzzle = view::anchorPosition(e,
                                                  mirrored,
                                                  zeroBlend,
                                                  weapons::anchor(slot, Key::MuzzleAnchor),
                                                  weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    const glm::mat3 axes = angleAxes({-e.angles[0], e.angles[1], e.angles[2]});
    return glm::mix(grip, muzzle, 0.55f) + axes[2] * 2.f;
}

namespace
{
// ----------------------------------------------------------------------------
// The weapons' hotspots (round 21, vr_weapons.hpp): where the other hand may hold them.

[[nodiscard]] bool hasGripHotspot(int slot)
{
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        if (weapons::isGripType(weapons::hotspot(slot, i).type))
        {
            return true;
        }
    }
    return false;
}

// Whether a slot has a hotspot of that type (a Grip: a foregrip, as against a Cup).
[[nodiscard]] bool hasHotspotOfType(int slot, weapons::HotspotType type)
{
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        if (weapons::hotspot(slot, i).type == type)
        {
            return true;
        }
    }
    return false;
}
} // namespace

// Where a hotspot's point is drawn: the weapon entity's frame, as its model's vertices before their own scaling.
[[nodiscard]] glm::mat4 hotspotFrame(const entity_t& e, bool mirrored)
{
    float  m[16];
    vec3_t origin, angles;
    VectorCopy(e.origin, origin);
    VectorCopy(e.angles, angles);
    R_EntityMatrix(m, origin, angles, ENTSCALE_DEFAULT);
    if (mirrored)
    {
        ApplyScale(m, 1.f, -1.f, 1.f);
    }
    if (const weapons::ModelTransform t = weapons::modelTransform(e.model); t.active)
    {
        ApplyScale(m, t.k, t.k, t.k);
        ApplyTranslation(m, t.offset.x, t.offset.y, t.offset.z);
    }
    glm::mat4 r;
    for (int c = 0; c < 4; c++)
    {
        for (int row = 0; row < 4; row++)
        {
            r[c][row] = m[c * 4 + row];
        }
    }
    return r;
}

namespace
{
void recordDrawnWeapon(const hands::State& s, int hand)
{
    const view::ViewEntity& ve   = entities().weapon[hand];
    view::DrawnWeapon&      d    = drawnWeapons()[hand];
    const int               slot = weapons::slotForModel(ve.ent.model);
    if (!s.valid || !ve.ent.model || ve.ent.model->type != mod_alias || slot < 0 || slot == weapons::fistSlot())
    {
        d = view::DrawnWeapon{};
        return;
    }
    {
        float  m[16];
        vec3_t origin, angles;
        VectorCopy(ve.ent.origin, origin);
        VectorCopy(ve.ent.angles, angles);
        R_EntityMatrix(m, origin, angles, ENTSCALE_DEFAULT);
        glm::mat4 entity;
        for (int c = 0; c < 4; c++)
        {
            for (int row = 0; row < 4; row++)
            {
                entity[c][row] = m[c * 4 + row];
            }
        }
        glm::mat4 handPose{held::axesFromAngles(&s.rot[hand][0], true)};
        handPose[3] = glm::vec4{s.pos[hand], 1.f};
        d.model     = ve.ent.model;
        d.mirrored  = ve.mirrored;
        d.inHand    = glm::inverse(handPose) * entity;
        d.when      = vr_gametime;
        d.mag       = nullptr; // (magazineBox: its magazine, if one is in)
        if (vr_embed_probe.string[0])
        {
            // (vr_embed_test 29: the gibs on this blade, drawn off their places on it)
            if (const float off = held::skewerDrawnOff(hand, entity, handPose); off >= 0.f)
            {
                Cvar_SetValueQuick(&vr_embed_probe_skew, za::fmax(vr_embed_probe_skew.value, off));
                Cvar_SetValueQuick(&vr_embed_probe_skewn, vr_embed_probe_skewn.value + 1.f);
            }
        }
    }
}
} // namespace

// A turn given as the hands' angles (hands::angleVectors: the columns forward, left, up), and back.
[[nodiscard]] glm::mat3 anglesBasis(const glm::vec3& a)
{
    glm::vec3 f, r, u;
    hands::angleVectors(a, f, r, u);
    return glm::mat3{f, -r, u};
}
[[nodiscard]] glm::vec3 basisAngles(const glm::mat3& b)
{
    return hands::anglesFromVectors(glm::normalize(b[0]), glm::normalize(b[2]));
}

// A held weapon's turn at the holding hand's angles `rot`, as the hands' angles (setupWeapon draws its entity at
// these, the pitch negated). The angle offsets turn it in the hand's own frame (pitched up by o.x, yawed left by o.y
// about the hand's up, rolled by o.z), composed with `rot`: rigid with the hand. (They were added to `rot`'s Euler
// angles, which only agrees with the hand level: rolled, the barrel and sights drifted off the shots, Shot Pitch and
// Yaw being turned in the hand's frame; 2026-11-06, his Show Controller Laser's red and green apart as he rolled.)
[[nodiscard]] glm::vec3 weaponTurn(const glm::vec3& rot, int slot, bool mirrored, float flip)
{
    const glm::vec3 o = weaponAngleOffsets(slot, mirrored);
    return basisAngles(anglesBasis(rot) * reverseTurn(slot, mirrored, flip) * anglesBasis(glm::vec3{-o.x, o.y, o.z}));
}

// The reverse grip (his request 2026-11-13: "daggers and swords can be held 'upside down' easily, while maintaining a
// nice hand pose"; archive/ROUND25.md "revgrip"). One extra turn between the hand and the weapon's angle offsets, so
// everything that goes by the weapon as drawn (its muzzle and blade line for the stabs and swings, its Box3D body, the
// hotspots, an embedded blade's handle hold through handTurnOfWeapon) follows it. The half turn is about the palm's
// normal (the hand's left) made square to the handle (the weapon's forward as its angle offsets lay it): the handle
// stays on its line through the hand's point, the blade goes from the thumb's side to the little finger's, its edges
// swap (edge in, as a reverse grip is held).
namespace
{
// Per slot: its weapon's handle's line in its own frame (x forward, y left, z up, units off its origin:
// view::weaponLocalGeometry's butt to its muzzle) and the point of it nearest the origin (the hand's point): the half
// turn's pivot, so that the handle stays in the fist (turned about the hand's point itself, a handle off it by a little
// went to the other side of it). Learnt from the model whenever a hand holds one or takes one (reverseLearn), again
// when the weapon settings change; until then the weapon's forward through its origin.
struct ReverseGeometry
{
    const qmodel_t* model{nullptr};
    unsigned        generation{0};
    glm::vec3       axis{1.f, 0.f, 0.f};
    glm::vec3       pivot{0.f};
    glm::vec3       middle{0.f}; // the handle's middle (the pivot before flipgrip2; vr_revgrip_pivot 0)
    float           mode{-1.f};  // vr_revgrip_pivot it was learnt with
    float           shift{0.f};  // ... and vr_revgrip_pivot_shift
    bool            palm{false}; // the pivot is the drawn hand's (the jointed hand was there to learn it from)
    bool            rig{false};  // learnt with the jointed hand there (vr_revgrip_pivot 1)
};
// seat-shared: learnt per weapon model (a cache)
ReverseGeometry reverseGeometry[weapons::numSlots];

[[nodiscard]] const ReverseGeometry* reverseGeometryOf(int slot)
{
    return slot >= 0 && slot < weapons::numSlots && reverseGeometry[slot].model ? &reverseGeometry[slot] : nullptr;
}

// The middle of the palm of the jointed hand holding slot `slot`'s weapon upright (the main hand, as canonicalOwnGrip
// poses it: its controller at the origin unturned, its Hand Only offset), in the weapon's own frame (x forward, y left,
// z up, off its origin); false without the jointed hand.
[[nodiscard]] bool palmOnWeapon(int slot, glm::vec3& palm)
{
    if (!handrig::usable(viewModel(handrig::modelName())))
    {
        return false;
    }
    const glm::vec3 zero{0.f};
    glm::vec3       pos{0.f};
    glm::vec3       handRot = attachedTurn(zero, slot, false, weaponAngleOffsets(weapons::fistSlot(), false));
    moveDrawnHand(HAND_MAIN,
                  false,
                  attachedTurn(zero, slot, false, zero),
                  weapons::vec(slot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ),
                  weapons::vec(slot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll),
                  false,
                  pos,
                  handRot);
    const glm::vec3 o = weaponAngleOffsets(slot, false);
    palm              = glm::transpose(anglesBasis(glm::vec3{-o.x, o.y, o.z})) * palmAt(HAND_MAIN, pos, handRot, false);
    return true;
}
} // namespace

void reverseLearn(const qmodel_t* model, int slot)
{
    if (!model || slot < 0 || slot >= weapons::numSlots || !reverseGripAllowed(slot))
    {
        return;
    }
    ReverseGeometry& g      = reverseGeometry[slot];
    const bool       byPalm = vr_revgrip_pivot.value != 0.f;
    const bool       rig    = byPalm && handrig::usable(viewModel(handrig::modelName()));
    // (Again once the jointed hand is there, if it was not: the palm's pivot.)
    if (g.model == model && g.generation == weapons::settingsGeneration() && g.mode == vr_revgrip_pivot.value &&
        g.shift == vr_revgrip_pivot_shift.value && (g.rig || !rig))
    {
        return;
    }
    g       = ReverseGeometry{model, weapons::settingsGeneration()};
    g.mode  = vr_revgrip_pivot.value;
    g.shift = vr_revgrip_pivot_shift.value;
    g.rig   = rig;
    glm::vec3 muzzle, butt, second;
    int       type = 0;
    if (view::weaponLocalGeometry(const_cast<qmodel_t*>(model), muzzle, butt, second, type) &&
        glm::distance(muzzle, butt) > 1e-3f)
    {
        // The handle from its butt to its guard (the blade's start: Blade From's share of the way from the hand to the
        // tip; a sword's own, -1: some 0.15), turned about its middle: it lies in the fist as it did, its butt where
        // its guard was (at the top of the fist, under the thumb: over the pommel), its guard under the little finger.
        g.axis                  = glm::normalize(muzzle - butt);
        const glm::vec3 nearest = butt - g.axis * glm::dot(butt, g.axis);
        const float     from    = weapons::value(slot, Key::BladeFrom);
        const float     guard   = (from > 0.f ? from : 0.15f) * glm::dot(muzzle - nearest, g.axis);
        g.pivot = g.middle = nearest + g.axis * (0.5f * (glm::dot(butt - nearest, g.axis) + guard));
        // flipgrip2 (his note 2026-11-15: the dagger "a little bit off" reversed until he moved it, Reversed X -0.15, Z
        // +1.1): the half turn about the fist's own middle on the handle (the point of the handle's line abreast of the
        // drawn hand's palm), not the handle's: the fist stays where it is on the handle, the guard as far from it on
        // the little finger's side as it was on the thumb's. About the handle's middle a fist off it by d along the
        // handle took the weapon 2d along its line.
        glm::vec3 palm;
        if (rig && palmOnWeapon(slot, palm))
        {
            g.pivot = nearest + g.axis * (glm::dot(palm - nearest, g.axis) + vr_revgrip_pivot_shift.value);
            g.palm  = true;
        }
    }
    Con_DPrintf(
        "revgrip: slot %d's handle line (%.2f %.2f %.2f), pivot (%.2f %.2f %.2f)%s, %.2f from its middle; its butt %.2f and "
        "tip %.2f along it\n",
        slot,
        g.axis.x,
        g.axis.y,
        g.axis.z,
        g.pivot.x,
        g.pivot.y,
        g.pivot.z,
        g.palm ? " (the palm's)" : "",
        glm::dot(g.pivot - g.middle, g.axis),
        glm::dot(butt - g.pivot, g.axis),
        glm::dot(muzzle - g.pivot, g.axis));
    if (g.palm && developer.value)
    {
        // What the palm's pivot does as the Reversed X/Y/Z did (the main hand's frame: x forward, y left, z up).
        const glm::vec3 o  = weaponAngleOffsets(slot, false);
        const glm::mat3 O  = anglesBasis(glm::vec3{-o.x, o.y, o.z});
        const glm::vec3 d  = O * (g.pivot - g.middle);
        const glm::vec3 as = d - reverseTurn(slot, false, 1.f) * d;
        Con_DPrintf(
            "revgrip: slot %d: the palm's pivot moves the reversed weapon by (%.2f %.2f %.2f) in the hand's frame; the handle "
            "(%.2f %.2f %.2f) there\n",
            slot,
            as.x,
            as.y,
            as.z,
            (O * g.axis).x,
            (O * g.axis).y,
            (O * g.axis).z);
        entity_t e{};
        e.model            = const_cast<qmodel_t*>(model);
        e.scale            = ENTSCALE_DEFAULT;
        const glm::mat4 hs = hotspotFrame(e, false);
        for (int i = 0; i < weapons::maxHotspots; i++)
        {
            if (const weapons::Hotspot h = weapons::hotspot(slot, i); weapons::isGripType(h.type))
            {
                const glm::vec3 p     = glm::vec3{hs * glm::vec4{h.pos, 1.f}} - g.pivot;
                const float     along = glm::dot(p, g.axis);
                Con_DPrintf("revgrip: slot %d's hotspot %d: %.2f along the handle from the pivot, %.2f off it\n",
                            slot,
                            i + 1,
                            along,
                            glm::length(p - g.axis * along));
            }
        }
    }
}

bool handleLine(int slot, glm::vec3& axis, glm::vec3& pivot)
{
    const ReverseGeometry* g = reverseGeometryOf(slot);
    if (!g)
    {
        return false;
    }
    axis  = g->axis;
    pivot = g->pivot;
    return true;
}

[[nodiscard]] glm::mat3 reverseTurn(int slot, bool mirrored, float flip)
{
    if (flip <= 0.f || slot < 0)
    {
        return glm::mat3{1.f};
    }
    const float     eased = geom::smooth01(flip);
    const glm::vec3 o     = weaponAngleOffsets(slot, mirrored);
    glm::vec3       along{1.f, 0.f, 0.f};
    if (const ReverseGeometry* g = reverseGeometryOf(slot))
    {
        along = glm::vec3{g->axis.x, mirrored ? -g->axis.y : g->axis.y, g->axis.z};
    }
    const glm::vec3 handle = glm::normalize(anglesBasis(glm::vec3{-o.x, o.y, o.z}) * along);
    glm::vec3       axis   = glm::vec3{0.f, 1.f, 0.f} - handle * handle.y;
    axis                   = glm::length(axis) > 1e-4f ? glm::normalize(axis) : glm::vec3{0.f, 0.f, 1.f};
    const glm::mat3 spin   = glm::mat3_cast(glm::angleAxis(glm::radians(180.f * eased), axis));
    glm::vec3       a      = weapons::vec(slot, Key::RevPitch, Key::RevYaw, Key::RevRoll) * eased;
    if (mirrored)
    {
        a.y = -a.y;
        a.z = -a.z;
    }
    return anglesBasis(glm::vec3{-a.x, a.y, a.z}) * spin;
}

[[nodiscard]] float reverseEased(float flip)
{
    return geom::smooth01(flip);
}

[[nodiscard]] glm::vec3 reverseTweak(int slot, bool mirrored, float flip)
{
    if (flip <= 0.f || slot < 0)
    {
        return glm::vec3{0.f};
    }
    glm::vec3 p = weapons::vec(slot, Key::RevX, Key::RevY, Key::RevZ) * reverseEased(flip);
    if (mirrored)
    {
        p.y = -p.y;
    }
    return p;
}

[[nodiscard]] glm::vec3 reverseShift(int slot, bool mirrored, float flip, const glm::vec3& rot)
{
    if (flip <= 0.f || slot < 0)
    {
        return glm::vec3{0.f};
    }
    glm::vec3 p = reverseTweak(slot, mirrored, flip);
    // Turned about the handle's pivot, not the hand's point (the weapon's origin): the origin moves by (I - G) C, C the
    // pivot in the hand's frame (the weapon's angle offsets lay it there).
    if (const ReverseGeometry* g = reverseGeometryOf(slot))
    {
        const glm::vec3 o = weaponAngleOffsets(slot, mirrored);
        const glm::vec3 pivot{g->pivot.x, mirrored ? -g->pivot.y : g->pivot.y, g->pivot.z};
        const glm::vec3 c = anglesBasis(glm::vec3{-o.x, o.y, o.z}) * pivot;
        p += c - reverseTurn(slot, mirrored, flip) * c;
    }
    return anglesBasis(rot) * p; // (the hand's forward, left, up)
}

[[nodiscard]] bool flipMirrored(int slot, float flip)
{
    return flip > 0.f && slot >= 0 && vr_revgrip_2h_mirror.value != 0.f && reverseGeometryOf(slot) != nullptr;
}

[[nodiscard]] glm::vec3 flipVisualPos(int slot, float flip, const glm::vec3& p)
{
    const ReverseGeometry* g = reverseGeometryOf(slot);
    if (!flipMirrored(slot, flip) || !g || p == glm::vec3{0.f})
    {
        return p;
    }
    const glm::vec3 o = weaponAngleOffsets(slot, false);
    const glm::vec3 a = glm::normalize(anglesBasis(glm::vec3{-o.x, o.y, o.z}) * g->axis);
    return p - (2.f * reverseEased(flip) * glm::dot(p, a)) * a;
}

[[nodiscard]] bool reverseGripAllowed(int slot)
{
    return vr_revgrip.value != 0.f && slot >= 0 && slot != weapons::fistSlot() && weapons::value(slot, Key::RevGrip) >= 0.5f;
}

namespace
{
// Per hand: the reverse grip as drawn (gripFlip), stepped once a frame by setupWeapon.
struct GripFlip
{
    const qmodel_t* model{nullptr}; // the weapon it is of
    double          changed{-1.0};  // when that weapon came into the hand
    double          last{-1.0};
    float           flip{0.f}; // 0 normal .. 1 reversed (eased as drawn: reverseTurn)
    bool   parried{false}; // flatparry2: turned upright by the flat guard (flatplay::parryUnflips), until flipped back
    bool   unflipWas{false}; // (the guard's ask last frame)
    double parriedAt{-1.0};  // (vr_flatplay_debug: when that turn, or the turn back, began)
};

// A seat's drawn weapons' reverse grips (phase 4b)
struct ViewWeaponSeat
{
    GripFlip gripFlips[2];
};

// splitscreen (SPLITSCREEN.md, phase 4b): the current seat's (seat::Part::ViewWeapon)
[[nodiscard]] ViewWeaponSeat& vw()
{
    return seat::part<ViewWeaponSeat>(seat::current(), seat::Part::ViewWeapon);
}

void gripFlipStep(int hand, const qmodel_t* model, int slot)
{
    GripFlip&   g    = vw().gripFlips[hand];
    const float dt   = g.last >= 0.0 ? static_cast<float>(za::clamp(vr_gametime - g.last, 0.0, 0.1)) : 0.f;
    g.last           = vr_gametime;
    const int  flags = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    const bool reversed = reverseGripAllowed(slot) && (flags & weaponFlagRevGrip);
    // (flatparry2, his flat note 2026-11-26: the flat guard draws a flipped grip upright, quickly but smoothly, and
    // flips it back once the guard is down: vr_flat_parry_unflip_time, flatplay::parryUnflips.)
    const bool  unflip = reversed && flatplay::parryUnflips(hand);
    const float target = reversed && !unflip ? 1.f : 0.f;
    reverseLearn(model, slot);
    if (model != g.model)
    {
        g.model   = model;
        g.changed = vr_gametime;
        g.parried = false;
    }
    if (unflip != g.unflipWas && (unflip || (reversed && g.parried)))
    {
        g.parriedAt = vr_gametime;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatparry: %s hand's flipped grip %s (flip %.2f)\n",
                       hand == HAND_MAIN ? "main" : "off",
                       unflip ? "turns upright for the guard" : "flips back after the guard",
                       g.flip);
        }
    }
    g.unflipWas = unflip;
    g.parried   = unflip || (g.parried && reversed && g.flip < target);
    // A weapon new in the hand (a catch, a draw from the holster): as the server says, at once (its flags may come a
    // frame after its model); the same weapon's grip flipped (the eject button): turned over vr_revgrip_flip_time; the
    // guard's turn and the turn back after it over vr_flat_parry_unflip_time.
    const bool  byGuard = g.parried;
    const float time    = byGuard ? za::clamp(vr_flat_parry_unflip_time.value, 0.f, 1.f) : vr_revgrip_flip_time.value;
    const float was     = g.flip;
    if (vr_gametime - g.changed < 0.15 || time <= 0.f)
    {
        g.flip = target;
    }
    else
    {
        const float step = dt / time;
        g.flip           = g.flip < target ? za::min(g.flip + step, target) : za::max(g.flip - step, target);
    }
    if (vr_flatplay_debug.value && byGuard && was != target && g.flip == target)
    {
        Con_Printf("flatparry: %s hand's grip %s, %.3f s after the guard's turn began\n",
                   hand == HAND_MAIN ? "main" : "off",
                   target > 0.5f ? "flipped again" : "upright",
                   vr_gametime - g.parriedAt);
    }
}
} // namespace

[[nodiscard]] float gripFlip(int hand)
{
    return hand >= 0 && hand <= 1 && !otherSubject && vw().gripFlips[hand].model ? vw().gripFlips[hand].flip : 0.f;
}

[[nodiscard]] float drawnFlip(int hand)
{
    return hand >= 0 && hand <= 1 && !weaponCarried()[hand] ? gripFlip(hand) : 0.f;
}

[[nodiscard]] glm::vec3 uprightTurnOf(const glm::vec3& rot, int slot, bool mirrored, float flip)
{
    return flip > 0.f ? basisAngles(anglesBasis(rot) * reverseTurn(slot, mirrored, flip)) : rot;
}

bool reversedHandPoint(const qmodel_t*  model,
                       int              slot,
                       bool             mirrored,
                       const glm::vec3& origin,
                       const glm::vec3& upright,
                       glm::vec3&       point)
{
    if (!model || !reverseGripAllowed(slot))
    {
        return false;
    }
    reverseLearn(model, slot);
    // The hand holding it reversed: R1 Rev = R0 (its upright hand's turn), its point the weapon's origin less the reverse grip's move.
    const glm::vec3 r1 = basisAngles(anglesBasis(upright) * glm::transpose(reverseTurn(slot, mirrored, 1.f)));
    point              = origin - reverseShift(slot, mirrored, 1.f, r1);
    return true;
}

// weaponTurn undone: the holding hand's angles for a weapon turned `wt` (as the hands' angles: its entity's, the pitch
// negated). The one way a hand is put on a weapon's handle from the weapon's pose: a floating pose's (holdFloating), a
// blade left in a body or a crate (embedHandleHand: it took the offsets off the blade's Euler angles, which only agrees
// with weaponTurn for a blade lying level and unrolled with no yaw or roll offset: the hand on an embedded handle sat
// turned on it; his note 2026-11-12).
[[nodiscard]] glm::vec3 handTurnOfWeapon(const glm::vec3& wt, int slot, bool mirrored, float flip)
{
    const glm::vec3 o = weaponAngleOffsets(slot, mirrored);
    return basisAngles(anglesBasis(wt) * glm::transpose(anglesBasis(glm::vec3{-o.x, o.y, o.z})) *
                       glm::transpose(reverseTurn(slot, mirrored, flip)));
}

namespace
{
[[nodiscard]] glm::vec3 heldWeaponTurn(const glm::vec3& rot, int holder, int slot, bool mirrored, float flip = 0.f)
{
    const glm::mat3& r = wholeTurn()[holder];
    if (r == glm::mat3{1.f})
    {
        return weaponTurn(rot, slot, mirrored, flip);
    }
    const glm::vec3 before = basisAngles(glm::transpose(r) * anglesBasis(rot));
    return basisAngles(r * anglesBasis(weaponTurn(before, slot, mirrored, flip)));
}
} // namespace

[[nodiscard]] glm::vec3 attachedTurn(const glm::vec3& rot, int slot, bool mirrored, const glm::vec3& handAt0, int holder, float flip)
{
    const glm::mat3 w = anglesBasis(
        holder >= 0 ? heldWeaponTurn(rot, holder, slot, mirrored, flip) : weaponTurn(rot, slot, mirrored, flip));
    const glm::mat3 w0 = anglesBasis(weaponTurn(glm::vec3{0.f}, slot, mirrored));
    return basisAngles(w * glm::transpose(w0) * anglesBasis(handAt0));
}

glm::mat4 gripMotion(const view::ViewEntity& ve, const weapons::Hotspot& spot, const glm::vec3& at)
{
    return spot.still ? glm::mat4{1.f} : animationMotion(ve, at);
}

// The firing animation's move of a drawn weapon at the world point `at`: the rigid motion (least squares: Kabsch, by
// a polar decomposition) of the model's vertices round `at`, weighted by their distance beyond the nearest one's
// (over 7 cm), from its rest pose (frame 0) to the pose drawn this frame, as a world transform. A hand holding the
// weapon there (its arm, a hand steadying it) moves with it: a hand on a part the animation moves (a pump, a slide)
// goes with that part, as the hand drawn at a vertex of the weapon did before round 21 (the vertices as drawn: the
// models' own kick taken out, vr_kickcancel.cpp, so the body holds still). The identity where the model doesn't move.
[[nodiscard]] glm::mat4 animationMotion(const view::ViewEntity& ve, const glm::vec3& at)
{
    za::Vector<glm::vec3>& rest = scratch.restVerts;
    za::Vector<glm::vec3>& now  = scratch.nowVerts;
    if (!ve.ent.model || ve.ent.model->type != mod_alias || !anchor::posedVertices(ve.ent, ve.zeroBlend, rest, now))
    {
        return glm::mat4{1.f};
    }
    bool moved = false;
    for (za::SizeT i = 0; i < rest.size() && !moved; i++)
    {
        moved = rest[i] != now[i];
    }
    if (!moved)
    {
        return glm::mat4{1.f};
    }

    float m[16];
    render::anchorMatrix(ve, glm::vec3{0.f}, m);
    glm::mat4 a;
    for (int c = 0; c < 16; c++)
    {
        a[c / 4][c % 4] = m[c];
    }
    const float sigma   = 0.07f * units::metresToUnits();
    float       nearest = 1e30f;
    for (glm::vec3& p : rest)
    {
        p       = glm::vec3{a * glm::vec4{p, 1.f}};
        nearest = za::fmin(nearest, glm::distance(p, at));
    }
    double             total = 0.0;
    glm::dvec3         restMid{0.0}, nowMid{0.0};
    za::Vector<float>& weight = scratch.weight;
    weight.resize(rest.size());
    for (za::SizeT i = 0; i < rest.size(); i++)
    {
        now[i]        = glm::vec3{a * glm::vec4{now[i], 1.f}};
        const float d = (glm::distance(rest[i], at) - nearest) / sigma;
        weight[i]     = d < 4.f ? za::exp(-d * d) : 0.f;
        total += weight[i];
        restMid += glm::dvec3{rest[i]} * static_cast<double>(weight[i]);
        nowMid += glm::dvec3{now[i]} * static_cast<double>(weight[i]);
    }
    restMid /= total;
    nowMid /= total;
    glm::dmat3 h{0.0};
    double     spread = 0.0;
    for (za::SizeT i = 0; i < rest.size(); i++)
    {
        if (weight[i] > 0.f)
        {
            const glm::dvec3 r = glm::dvec3{rest[i]} - restMid, n = glm::dvec3{now[i]} - nowMid;
            h += glm::outerProduct(n, r) * static_cast<double>(weight[i]);
            spread += glm::dot(r, r) * weight[i];
        }
    }
    // The turn nearest h: its polar factor, with a touch of the identity (points in a line or a plane: the least turn).
    glm::dmat3 x = h + glm::dmat3{1.0} * (1e-4 * spread + 1e-12);
    for (int k = 0; k < 30; k++)
    {
        x = 0.5 * (x + glm::transpose(glm::inverse(x)));
    }
    if (!(glm::determinant(x) > 0.5))
    {
        x = glm::dmat3{1.0};
    }
    glm::mat4 out{glm::mat3{x}};
    out[3] = glm::vec4{glm::vec3{nowMid - x * restMid}, 1.f};
    return out;
}

// A share `t` of a rigid motion, about `centre`: its turn there slerped, the centre's move scaled.
[[nodiscard]] glm::mat4 partMotion(const glm::mat4& m, float t, const glm::vec3& centre)
{
    if (t >= 1.f)
    {
        return m;
    }
    t                    = za::fmax(t, 0.f);
    const glm::mat3 r    = glm::mat3_cast(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat_cast(glm::mat3{m}), t));
    const glm::vec3 move = glm::vec3{m * glm::vec4{centre, 1.f}} - centre;
    glm::mat4       out{r};
    out[3] = glm::vec4{centre - r * centre + move * t, 1.f};
    return out;
}

// A pose (a place, the hands' angles) moved by a rigid motion.
void movePose(const glm::mat4& m, glm::vec3& pos, glm::vec3& angles)
{
    pos    = glm::vec3{m * glm::vec4{pos, 1.f}};
    angles = basisAngles(glm::mat3{m} * anglesBasis(angles));
}

// vr_show_weapon_hotspots: the held weapons' hotspots marked (grips green, blades' grips orange, the one the Weapon
// Offsets page edits white), each with a faint ball as big as its bias.
// The hotspots of the weapon in `hand` marked, `edited` (-1 none) white.
void drawHotspots(int hand, int edited)
{
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const WorldHotspot& w = worldHotspots()[hand][i];
        if (w.type == weapons::HotspotType::None)
        {
            continue;
        }
        const glm::vec4 colour = i == edited                            ? glm::vec4{1.f, 1.f, 1.f, 1.f}
                                 : w.type == weapons::HotspotType::Grip ? glm::vec4{0.2f, 1.f, 0.3f, 1.f}
                                 : w.type == weapons::HotspotType::Cup  ? glm::vec4{0.3f, 0.6f, 1.f, 1.f}
                                                                        : glm::vec4{1.f, 0.6f, 0.1f, 1.f};
        if (w.type == weapons::HotspotType::Blade)
        {
            lines::line(w.pos, w.end, 0.35f, colour, colour);
        }
        lines::point(w.pos, 1.2f, colour);
        if (w.bias > 0.f)
        {
            lines::point(w.pos, 2.f * w.bias, glm::vec4{colour.r, colour.g, colour.b, 0.15f});
        }
    }
}
void showHotspots()
{
    if (!vr_show_weapon_hotspots.value || obs::hides(obs::Hide::Debug)) // (OBS recording: vr_obsrec_debug)
    {
        return;
    }
    const int edited = CLAMP(1, static_cast<int>(vr_weapon_hotspot.value), weapons::maxHotspots) - 1;
    for (int hand = 0; hand < 2; hand++)
    {
        if (entities().weapon[hand].visible)
        {
            drawHotspots(hand, edited);
        }
    }
}
void setupGhosts()
{
    for (int hand = 0; hand < 2; hand++)
    {
        view::ViewEntity&   ve = entities().ghost[hand];
        const GhostRequest& g  = ghostRequests[hand];
        if (g.frame != host_framecount || !g.model)
        {
            ve.visible = false;
            continue;
        }
        // Placed as setupWeapon places a held weapon (the hand's pose, the weapon's angle offsets; no carried gun,
        // no Hand and Weapon Together turn: a take doesn't record them), the empty hand as the fist's slot.
        const bool      mirrored = hand == HAND_OFF;
        const int       slot     = isHandModel(g.model) ? weapons::fistSlot() : weapons::slotForModel(g.model);
        const glm::vec3 wt       = slot >= 0 ? weaponTurn(g.rot, slot, mirrored) : g.rot;
        place(ve, g.model, g.pos, {-wt.x, wt.y, wt.z}, 0, mirrored);
        ve.ent.alpha     = static_cast<unsigned char>(ENTALPHA_ENCODE(CLAMP(0.05f, g.alpha, 1.f)));
        ve.zeroBlend     = 0.f;
        ve.morph         = 0.f;
        ve.lightMultiply = true;
        ve.lightMod      = glm::vec3{1.2f, 1.7f, 2.6f}; // a bright cold tint: not the player's own
    }
}

namespace
{
// The magazine attached to the gun in `hand` (`ve`: drawn; held or carried), as a box (hands::State::magBox: grips and
// hits on it, the server's too): immersive, the gun's magazine in (the server's flags), not the posing mode's weapon.
void magazineBox(hands::State& s, int hand, const view::ViewEntity& ve, qmodel_t* model, bool floating)
{
    s.magBoxValid[hand]  = false;
    s.magSeatValid[hand] = false;
    // (reloadstudio3: the Reload Studio's lock's magazine out after its Eject key, as a real reload's: its grip gone.)
    const int flags = flatprocreload::lockWeaponFlags(hand,
                                                      cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS
                                                                                 : protocol::STAT_QVR_WEAPONFLAGS2]);
    // Where a magazine sits seated, one in or not (hands::State::magSeat; reloadmags): its box's middle, its feed end up the
    // box's length, its front across it as QC VR_Reload_SeatedMagAngles turns a seated one (the super nailgun's the other way).
    if (const MagMount* seat = !floating && magazinesShown() ? magMountFor(model) : nullptr)
    {
        MagShape sh;
        if (magazineShape(*seat, viewModel(seat->model), sh))
        {
            const glm::vec3 c   = view::modelPoint(ve, sh.centre);
            const glm::vec3 up  = view::modelPoint(ve, sh.centre + sh.axis[0]) - c;
            glm::vec3       fwd = (view::modelPoint(ve, sh.centre + sh.axis[1]) - c) * (seat->kind == 1 ? 1.f : -1.f);
            fwd -= up * (glm::dot(fwd, up) / za::max(glm::dot(up, up), 1e-6f));
            if (glm::length(up) > 1e-4f && glm::length(fwd) > 1e-4f)
            {
                const glm::vec3 z = glm::normalize(up), x = glm::normalize(fwd);
                s.magSeat[hand][0]   = c;
                s.magSeat[hand][1]   = x;
                s.magSeat[hand][2]   = glm::cross(z, x);
                s.magSeat[hand][3]   = z;
                s.magSeatValid[hand] = true;
            }
        }
    }
    magSlideStep(hand, model);
    // (One sliding out: its box still sent, slid with it, for where the server lets it go; no grip nor collision on it.)
    const bool      sliding = magSlidingOut(hand);
    const MagMount* mount   = !floating && magazinesShown() && (!(flags & weaponFlagNoMag) || sliding)
                                  ? magMountFor(model)
                                  : nullptr;
    MagShape        shape;
    if (!mount || !magazineShape(*mount, viewModel(mount->model), shape))
    {
        return;
    }
    glm::vec3(&box)[4] = s.magBox[hand];
    const glm::vec3 centre = shape.centre + (sliding ? magOutAxis(*mount) * magSlideTravel(hand, *mount) : glm::vec3{0.f});
    box[0] = view::modelPoint(ve, centre);
    for (int i = 0; i < 3; i++)
    {
        box[i + 1] = view::modelPoint(ve, centre + shape.axis[i] * shape.half[i]) - box[0];
    }
    s.magBoxValid[hand] = true;
    if (sliding)
    {
        return;
    }
    // For its collision (view::DrawnWeapon::mag): the magazine and its box in the hand's frame, as the gun drawn this frame.
    view::DrawnWeapon& d = drawnWeapons()[hand];
    if (d.model == ve.ent.model && d.when == vr_gametime && vr_reload_mag_collide.value)
    {
        glm::mat4 handPose{held::axesFromAngles(&s.rot[hand][0], true)};
        handPose[3]            = glm::vec4{s.pos[hand], 1.f};
        const glm::mat4 toHand = glm::inverse(handPose);
        d.mag                  = viewModel(mount->model);
        d.magBox[0]            = glm::vec3{toHand * glm::vec4{box[0], 1.f}};
        for (int i = 1; i < 4; i++)
        {
            d.magBox[i] = glm::mat3{toHand} * box[i];
        }
    }
    if (vr_reload_show_ports.value)
    {
        // Its box (blue): where a hand holds it (with Pull Reach round it) and a hit knocks it out.
        const glm::vec4 colour{0.3f, 0.5f, 1.f, 0.7f};
        for (int a = 1; a < 4; a++)
        {
            const int b = a % 3 + 1, c = (a + 1) % 3 + 1;
            for (const float sb : {-1.f, 1.f})
            {
                for (const float sc : {-1.f, 1.f})
                {
                    const glm::vec3 m = box[0] + box[b] * sb + box[c] * sc;
                    lines::line(m - box[a], m + box[a], 0.08f, colour, colour);
                }
            }
        }
    }
}

// Whether the empty other hand is on the magazine of the gun in `hand` (hands::State::onMagazine: its hotspot
// HS_MAGAZINE next frame, gripping there holds it): holding it two-handed, or within Pull Reach of its box and nearer
// it than the gun's chosen grip (held by its handle) or its handle (carried).
void magazineHand(hands::State& s, int hand, bool carried, bool stuck = false)
{
    const int other = 1 - hand;
    bool      on    = false;
    // (Never a flat-screen hand's: his magazines are drawn and ejected, not held: vr_flatreload.qc.)
    if (s.magBoxValid[hand] && !magSlidingOut(hand) && held::handEmpty(other) && !twohand::carrying(other) &&
        !lighter::held(other) && !flashlight::holds(other) && !flatplay::active())
    {
        // (As tracked: the drawn hand and gun are held out of each other, vr_body_collide.)
        const float d = boxDistance(s.magBox[hand],
                                    s.pos[other] - selfcollide::drawnOffset(other) +
                                        (stuck ? glm::vec3{0.f}
                                               : selfcollide::drawnOffset(hand))); // (a stuck gun: not moved with the drawn hand)
        const bool chosenMag = magSpot()[hand] >= 0 && chosenGrip()[hand] == magSpot()[hand];
        if (vr_reload_debug.value >= 3.f)
        {
            Con_Printf(
                "reload: %s hand %.2f units off the magazine's box (Pull Reach %g), the gun's chosen grip %d (the "
                "magazine's %d)\n",
                other == HAND_MAIN ? "main" : "off",
                static_cast<double>(d),
                static_cast<double>(vr_reload_pull_reach.value),
                chosenGrip()[hand],
                magSpot()[hand]);
        }
        if (!stuck && s.grip2HValid[hand] && chosenMag && twohand::helping(other))
        {
            on = true; // (held two-handed by it)
        }
        else if (d <= za::max(vr_reload_pull_reach.value, 0.f))
        {
            on = true;
            if (!stuck && s.grip2HValid[hand] && chosenGrip()[hand] >= 0 && !chosenMag)
            {
                on = false; // (nearer the gun's other grip)
            }
            const view::ViewEntity& gun = entities().weapon[hand];
            if (carried &&
                glm::distance(s.pos[other], glm::vec3{gun.ent.origin[0], gun.ent.origin[1], gun.ent.origin[2]}) < d)
            {
                on = false; // (nearer the carried gun's handle: taken back)
            }
        }
    }
    if (vr_reload_debug.value >= 2.f && on != s.onMagazine[other])
    {
        Con_Printf("reload: %s hand %s the magazine of the %s gun\n",
                   other == HAND_MAIN ? "main" : "off",
                   on ? "on" : "off",
                   carried ? "carried" : "held");
    }
    s.onMagazine[other] = on;
}
// setupWeapon's phases, over what it placed.
struct WeaponFrame
{
    hands::State&          s;
    int                    hand;
    qmodel_t*              model;
    view::ViewEntity&      ve;
    int                    slot;
    const twohand::HeldAs& held;
    bool                   carried;
    bool                   mirrored;
};

// Its loading port.
void placeLoadPort(const WeaponFrame& wf, float portOpen)
{
    hands::State&     s     = wf.s;
    const int         hand  = wf.hand;
    qmodel_t* const   model = wf.model;
    view::ViewEntity& ve    = wf.ve;
    const int         slot  = wf.slot;
    s.loadPortValid[hand]   = false;
    if (model && slot >= 0)
    {
        const auto& info = modelmeta::get(model);
        for (const LoadPort& port : loadPorts)
        {
            if (info.is(port.model))
            {
                // (Its point and ways in the model's space: modelLoadPort, as the server's guns lying about.)
                glm::vec3 at, axis, out;
                if (!view::modelLoadPort(model, portOpen, at, axis, out))
                {
                    break;
                }
                s.loadPort[hand]      = view::modelPoint(ve, at);
                s.loadPortValid[hand] = true;
                const glm::vec3 way   = view::modelPoint(ve, at + axis) - s.loadPort[hand];
                s.loadPortAxis[hand]  = glm::length(way) > 1e-4f ? glm::normalize(way) : glm::vec3{0.f};
                const glm::vec3 face  = view::modelPoint(ve, at + out) - s.loadPort[hand];
                s.loadPortFace[hand]  = glm::length(face) > 1e-4f ? glm::normalize(face) : glm::vec3{0.f};
                if (vr_reload_show_ports.value && cl.stats[protocol::STAT_QVR_RELOADMODE] == 3)
                {
                    // The gun's point and radius (a held magazine's reference point and radius: heldRoundRef's, drawn by
                    // setupMagazines); a magazine's well also its pull's reach (blue), where a gripping hand holds it.
                    const float within = za::max(port.radius->value, 0.f);
                    lines::point(s.loadPort[hand], 0.6f, glm::vec4{1.f, 1.f, 0.2f, 0.9f});
                    lines::point(s.loadPort[hand], 2.f * within, glm::vec4{0.2f, 1.f, 0.3f, 0.3f});
                }
            }
        }
    }
}

// The hotspots, as drawn.
void placeHotspots(const WeaponFrame& wf, const glm::mat4& hsFrame, float ssgOpen)
{
    hands::State&          s     = wf.s;
    const int              hand  = wf.hand;
    qmodel_t* const        model = wf.model;
    view::ViewEntity&      ve    = wf.ve;
    const int              slot  = wf.slot;
    const twohand::HeldAs& held  = wf.held;
    // Held reversed, blade down (the flip grip, his note 2026-11-14: "I want to be able to still hold it two-handed
    // even if the dagger is flipped"): the same hotspots, on the weapon as drawn (hsFrame: turned with it), the hand on
    // one turned with it too (helpingTurn), plus the reversed hold's Held Hand tweak (Key::RevHelp*: drawn only).
    const float     flip   = wf.carried || !model || slot < 0 ? 0.f : gripFlip(hand);
    const glm::vec3 revPos = flip > 0.f ? weapons::vec(slot, Key::RevHelpX, Key::RevHelpY, Key::RevHelpZ) * flip
                                        : glm::vec3{0.f};
    const glm::vec3 revAngles = flip > 0.f ? weapons::vec(slot, Key::RevHelpPitch, Key::RevHelpYaw, Key::RevHelpRoll) * flip
                                           : glm::vec3{0.f};
    // Mirrored (flipgrip2, vr_revgrip_2h_mirror): a grip's point where the other hand's fist is mirrored along the
    // handle about the holding fist (flipSpot), in the holding hand's frame from its controller (held.pos less the
    // reverse grip's move), moved with the weapon's Reversed X/Y/Z; its Held Hand move's part along the handle mirrored
    // too.
    const bool      mirror    = flipMirrored(slot, flip);
    const glm::mat3 handTurn  = anglesBasis(held.rot);
    const glm::vec3 handPoint = held.pos - reverseShift(slot, wf.mirrored, flip, held.rot);
    const glm::vec3 tweak     = reverseTweak(slot, wf.mirrored, flip);
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): hand is 0..1
    FlipHold& fh = flipHolds()[hand];
    fh           = FlipHold{};
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const weapons::Hotspot h = model && slot >= 0 ? weapons::hotspot(slot, i) : weapons::Hotspot{};
        WorldHotspot&          w = worldHotspots()[hand][i];
        w = WorldHotspot{h.type,
                         glm::vec3{0.f},
                         glm::vec3{0.f},
                         h.bias,
                         0.f,
                         h.angles,
                         h.style,
                         h.overlap,
                         (mirror ? flipVisualPos(slot, flip, h.visualPos) : h.visualPos) + revPos,
                         h.visualAngles + revAngles,
                         h};
        glm::vec3 qUp, delta;
        if (mirror && flipSpot(hand, slot, model, h, qUp, delta))
        {
            const glm::vec3 q = qUp + delta * reverseEased(flip) + tweak;
            w.pos = w.end = handPoint + handTurn * q;
            if (!fh.valid && h.type != weapons::HotspotType::Cup)
            {
                fh = FlipHold{true, qUp, q};
            }
        }
        else if (weapons::isGripType(h.type))
        {
            w.pos = w.end = glm::vec3{hsFrame * glm::vec4{h.pos, 1.f}};
            // The super shotgun open: its fore-end (where the other hand holds it) turned down with the barrels.
            if (ssgOpen > 0.f)
            {
                const glm::vec3 was = w.pos;
                w.pos = w.end = ssgTurnWorld(ve, w.pos, ssgOpen);
                w.ssgTurned   = w.pos != was;
            }
        }
        else if (h.type == weapons::HotspotType::Blade && s.muzzleValid[hand])
        {
            w.share               = h.pos.x;
            const glm::vec3 toTip = s.muzzle[hand] - held.pos;
            w.pos                 = held.pos + toTip * weapons::bladeFrom(h);
            w.end                 = held.pos + toTip * weapons::bladeTo(h);
        }
    }
}

// Immersive: the attached magazine as a grip.
void magazineSpot(const WeaponFrame& wf)
{
    hands::State&   s       = wf.s;
    const int       hand    = wf.hand;
    qmodel_t* const model   = wf.model;
    const int       slot    = wf.slot;
    const bool      carried = wf.carried;
    magSpot()[hand]         = -1;
    if (s.magBoxValid[hand] && !s.magBoxEmbedded[hand] && !magSlidingOut(hand) && !carried && model && slot >= 0)
    {
        for (int i = 0; i < weapons::maxHotspots && magSpot()[hand] < 0; i++)
        {
            if (worldHotspots()[hand][i].type == weapons::HotspotType::None)
            {
                magSpot()[hand] = i;
            }
        }
        if (magSpot()[hand] >= 0)
        {
            const MagHold&   hold = magHolds[magMountFor(model)->kind];
            weapons::Hotspot def{weapons::HotspotType::Grip, glm::vec3{0.f}, 0.f};
            def.visualPos    = {hold.offset[0]->value, hold.offset[1]->value, hold.offset[2]->value};
            def.visualAngles = {hold.offset[3]->value, hold.offset[4]->value, hold.offset[5]->value};
            def.manual       = hold.fingers->value >= 0.5f;
            for (int f = 0; f < handrig::FingerCount; f++)
            {
                def.curl[f] = CLAMP(0.f, hold.curl[f]->value, 1.f);
            }
            WorldHotspot& w = worldHotspots()[hand][magSpot()[hand]];
            w               = WorldHotspot{def.type,
                                           s.magBox[hand][0],
                                           s.magBox[hand][0],
                                           0.f,
                                           0.f,
                                           glm::vec3{0.f},
                                           def.style,
                                           def.overlap,
                                           def.visualPos,
                                           def.visualAngles,
                                           def};
        }
    }
}

// vr_debug_2h_grip 2's lines.
void printGrips(const WeaponFrame& wf, const glm::mat4& hsFrame)
{
    hands::State&          s        = wf.s;
    const int              hand     = wf.hand;
    qmodel_t* const        model    = wf.model;
    view::ViewEntity&      ve       = wf.ve;
    const int              slot     = wf.slot;
    const twohand::HeldAs& held     = wf.held;
    const bool             carried  = wf.carried;
    const bool             mirrored = wf.mirrored;
    if (model && slot >= 0 && slot != weapons::fistSlot() && vr_debug_2h_grip.value >= 2.f &&
        vr_gametime >= carriedPrintAt[hand])
    {
        // vr_debug_2h_grip 2: where its weapon is drawn (held or carried: a hand-off's continuity); carried, how far
        // the hand carrying it is drawn from each of its grip and blade hotspots.
        carriedPrintAt[hand] = vr_gametime + 0.5;
        Con_Printf("2h grip: %s hand %s %s: drawn at %.1f %.1f %.1f, angles %.1f %.1f %.1f%s\n",
                   hand == HAND_MAIN ? "main" : "off",
                   carried ? "carrying" : "holding",
                   model->name,
                   ve.ent.origin[0],
                   ve.ent.origin[1],
                   ve.ent.origin[2],
                   ve.ent.angles[0],
                   ve.ent.angles[1],
                   ve.ent.angles[2],
                   mirrored ? ", mirrored" : "");
        glm::vec3 handPos, handRot;
        if (carried && twohand::carryingHand(s, hand, handPos, handRot))
        {
            const glm::vec3
                tip = view::anchorPosition(ve,
                                           weapons::anchor(slot, Key::MuzzleAnchor),
                                           weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
            for (int i = 0; i < weapons::maxHotspots; i++)
            {
                const weapons::Hotspot h = weapons::hotspot(slot, i);
                glm::vec3              a{hsFrame * glm::vec4{h.pos, 1.f}}, b = a;
                if (h.type == weapons::HotspotType::Blade)
                {
                    a = held.pos + (tip - held.pos) * weapons::bladeFrom(h);
                    b = held.pos + (tip - held.pos) * weapons::bladeTo(h);
                }
                else if (!weapons::isGripType(h.type))
                {
                    continue;
                }
                const float len2 = glm::dot(b - a, b - a);
                const glm::vec3 p = len2 > 0.f ? a + (b - a) * za::clamp(glm::dot(handPos - a, b - a) / len2, 0.f, 1.f) : a;
                Con_Printf("2h grip: %s hand carrying %s: %.1f units from its hotspot %d\n",
                           hand == HAND_MAIN ? "main" : "off",
                           model->name,
                           glm::distance(handPos, p),
                           i);
            }
        }
    }
}

// A carried gun's handle and tip.
void placeCarried(const WeaponFrame& wf)
{
    hands::State&          s       = wf.s;
    const int              hand    = wf.hand;
    qmodel_t* const        model   = wf.model;
    view::ViewEntity&      ve      = wf.ve;
    const int              slot    = wf.slot;
    const twohand::HeldAs& held    = wf.held;
    const bool             carried = wf.carried;
    carriedTipValid()[hand]        = false;
    if (carried && model && slot >= 0)
    {
        // Where the hand that takes it back closes: its handle.
        // (A sword or dagger: its reversed hand point too, taken back either way: the flip grip.)
        glm::vec3  reversed;
        const bool flips = view::carriedReversedHandPoint(hand, reversed);
        twohand::setCarriedHandle(hand,
                                  glm::vec3{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2]},
                                  flips ? &reversed : nullptr);
        // Its tip, as drawn (view::carriedWeaponPose: the melee's line).
        carriedTip()[hand] = view::anchorPosition(ve,
                                                  weapons::anchor(slot, Key::MuzzleAnchor),
                                                  weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
        carriedTipValid()[hand] = true;
        carriedAngles()[hand]   = glm::vec3{-ve.ent.angles[0], ve.ent.angles[1], ve.ent.angles[2]};
        glm::vec3 f, r, u;
        hands::angleVectors(s.rot[hand], f, r, u);
        const glm::vec3 points[2]{held.pos - s.pos[hand], carriedTip()[hand] - s.pos[hand]};
        for (int i = 0; i < 2; i++)
        {
            carriedInHand()[hand][i] = {glm::dot(points[i], f), glm::dot(points[i], r), glm::dot(points[i], u)};
        }
    }
}

// The grip the other hand takes, and whether it is a cup.
void chooseGrip(const WeaponFrame& wf)
{
    hands::State&          s    = wf.s;
    const int              hand = wf.hand;
    const int              slot = wf.slot;
    const twohand::HeldAs& held = wf.held;
    if (s.grip2HValid[hand])
    {
        // The grip the other hand takes: the one nearest it, less its bias; kept while it holds it.
        int& chosen = chosenGrip()[hand];
        if (chosenGripSlot()[hand] != slot)
        {
            chosen                 = -1;
            chosenGripSlot()[hand] = slot;
        }
        const bool holdsOne = twohand::helping(1 - hand) && chosen >= 0 &&
                              weapons::isGripType(worldHotspots()[hand][chosen].type);
        // Flatscreen play, a melee weapon swung by its handle (flatplay::swungMelee: the axe, Mjolnir, the swords, the
        // crowbar, the super axe, AD's blades): always its grip, the one lowest on the handle (least far along the line from
        // the holding hand to its tip), never one further up near the head, whichever the free hand hangs nearest (his
        // notes 2026-11-10: the two-handed hold took the "sword" spot, not the grip). A headset's hand chooses as before.
        int lowest = -1;
        if (flatplay::active() && flatplay::swungMelee(hand) && s.muzzleValid[hand])
        {
            const glm::vec3 toTip = s.muzzle[hand] - held.pos;
            float           least = 1e30f;
            for (int i = 0; i < weapons::maxHotspots; i++)
            {
                const float along = glm::dot(worldHotspots()[hand][i].pos - held.pos, toTip);
                if (weapons::isGripType(worldHotspots()[hand][i].type) && i != magSpot()[hand] && along < least)
                {
                    least  = along;
                    lowest = i;
                }
            }
        }
        if (lowest >= 0)
        {
            chosen = lowest;
        }
        else if (!holdsOne)
        {
            // Flatscreen play, an AD soldier's gun (adflatgrip, his note 2026-11-30: "the defender shotgun doesn't have
            // a 2H grip pose", flat, the free hand): its foregrip, never the cup under its pistol grip. The free hand
            // hangs nearer that cup, which no pose carries it to (vr_flatsight.cpp carryToGrip), so it was never held
            // two-handed; on the foregrip the stance carries it there and vr_twohand takes the hold, as on our rocket
            // launcher. (Our burst rifle and the vanilla guns with a cup keep the nearest, as before.)
            const bool foregripOnly = flatplay::active() && wf.model && adguns::variantOf(wf.model->name) >= 0 &&
                                      hasHotspotOfType(slot, weapons::HotspotType::Grip);
            float      best         = 1e30f;
            for (int i = 0; i < weapons::maxHotspots; i++)
            {
                // A cup is where the helping hand's palm goes: taken by the palm (round 21, third pass).
                // (As tracked: the hands drawn out of each other and the body, vr_body_collide, choose as without it.)
                const WorldHotspot& w = worldHotspots()[hand][i];
                if (foregripOnly && (w.type != weapons::HotspotType::Grip || i == magSpot()[hand]))
                {
                    continue;
                }
                // (Flatscreen play: from where that hand hangs off the gun at a level look: no look changes which grip it is.)
                const glm::vec3 from = (w.type == weapons::HotspotType::Cup ? hands::palmPoint(s, 1 - hand) : s.pos[1 - hand]) +
                                       flatplay::levelHang(s, 1 - hand);
                // (The magazine: its box's surface, wherever along it.)
                const float d = i == magSpot()[hand]
                                    ? boxDistance(s.magBox[hand],
                                                  from - selfcollide::drawnOffset(1 - hand) + selfcollide::drawnOffset(hand))
                                    : glm::distance(from - selfcollide::drawnOffset(1 - hand),
                                                    w.pos - selfcollide::drawnOffset(hand)) -
                                          w.bias;
                if (weapons::isGripType(w.type) && d < best)
                {
                    best   = d;
                    chosen = i;
                }
            }
        }
        s.grip2H[hand] = worldHotspots()[hand][chosen].pos;
        // (flatparry3, his flat note 2026-11-26: "Judicator sword regular 2H grip puts one of the hands on the blade":
        // its one Grip hotspot, the death knight's sword's copied, lies 10.7 u up the weapon from its holding hand,
        // which sits lower on its longer handle. Flat play, a weapon held as a sword (twohand::swordHeld: the helping
        // hand below the holding one) whose grip lies above the holding hand or less than vr_flat_melee_grip_below
        // under it: taken that far below it, along the line from the hand to the tip; the blade is the guard's alone,
        // flatplay::bladeAsked.) (judicator: measured from the holding hand itself, not the weapon's hold: held
        // flipped, the palm's pivot puts the hold 4.5 u up the handle from the hand, and the free hand was drawn 2 u
        // off the holding one, the fists in each other.)
        if (const float below = za::clamp(vr_flat_melee_grip_below.value, 0.f, 20.f);
            lowest >= 0 && below > 0.f && twohand::swordHeld(hand) && glm::distance(s.muzzle[hand], s.pos[hand]) > 1.f)
        {
            const glm::vec3 way   = glm::normalize(s.muzzle[hand] - s.pos[hand]);
            const float     along = glm::dot(s.grip2H[hand] - s.pos[hand], way);
            if (along > -below)
            {
                s.grip2H[hand] -= way * (along + below);
            }
        }
        s.grip2HBias[hand]   = worldHotspots()[hand][chosen].bias;
        s.grip2HSticky[hand] = weapons::hotspot(slot, chosen).sticky;
        // Flatscreen play, a pole weapon held as a spear (lancespear; twohand::poleWeapon): the other hand on its pole,
        // vr_flat_pole_off_along ahead of the holding hand on the line to its tip, whatever grip was chosen.
        const bool flatPole = flatplay::active() && twohand::poleWeapon(slot) && s.muzzleValid[hand] &&
                              glm::distance(s.muzzle[hand], held.pos) > 1.f;
        if (flatPole)
        {
            // (From the holding fist: its place on the pole, the weapon drawn moved along it by vr_flat_pole_along.)
            const glm::vec3 way  = glm::normalize(s.muzzle[hand] - held.pos);
            const glm::vec3 fist = held.pos + way * glm::dot(s.pos[hand] - held.pos, way);
            // (In a spear thrust's draw the other hand stays put, the pole sliding back through it; thrust out, it rides with
            // the pole, sliding back along it: flatplay::thrustOffSlide.)
            // (polepose: held reversed, by the flip's share, vr_flat_revgrip_pole_off_along: the flipped Crystal Lance's other hand
            // at the upright's 8 met its head's housing and stayed open, curl 0.32; at 4, 0.72.)
            const float flipK    = za::clamp(drawnFlip(hand), 0.f, 1.f);
            const float offAlong = glm::mix(za::clamp(vr_flat_pole_off_along.value, -40.f, 60.f),
                                            za::clamp(vr_flat_revgrip_pole_off_along.value, -40.f, 60.f),
                                            flipK);
            s.grip2H[hand]       = fist + way * (offAlong - flatplay::thrustOffSlide(hand));
            // (Moved off the pole by vr_flat_pole_off_up / _off_out: up, and out to that hand's own side, level across
            // it; upright only: held reversed, by the flip's share, vr_flat_revgrip_pole_off_up / _off_out move the
            // drawn hand after its shaft grip instead, vr_view_hands.cpp: flatparry3.)
            if (const glm::vec3 across = glm::cross(way, glm::vec3{0.f, 0.f, 1.f}); glm::length(across) > 1e-3f)
            {
                const glm::vec3 right  = glm::normalize(across); // (the pole's right, looking along it)
                const glm::vec3 poleUp = glm::cross(right, way);
                const float out = za::clamp(vr_flat_pole_off_out.value, -10.f, 10.f) * (hand == HAND_MAIN ? -1.f : 1.f);
                s.grip2H[hand] += (poleUp * za::clamp(vr_flat_pole_off_up.value, -10.f, 10.f) + right * out) * (1.f - flipK);
            }
        }
        if (chosen == magSpot()[hand])
        {
            // The magazine is taken within Pull Reach of its box (vr_twohand.cpp takes a grip within gripTakeUnits of its
            // point, less its bias: the bias makes that the box's).
            // (As tracked: the drawn hand and gun are held out of each other, vr_body_collide.)
            const float     reach = za::max(vr_reload_pull_reach.value, 0.f);
            const glm::vec3 at = s.pos[1 - hand] - selfcollide::drawnOffset(1 - hand) + selfcollide::drawnOffset(hand);
            const float     atBox = boxDistance(s.magBox[hand], at);
            s.grip2HBias[hand]    = glm::distance(at, s.grip2H[hand]) - (atBox - reach + twohand::gripTakeUnits);
            s.grip2HSticky[hand]  = 1.f;
        }
        // A cup: a cup hotspot (unless it has Two-Handed Aim: his notes 2026-10-26, the Widowmaker's front handle), or
        // any grip not ahead of the holding hand (beside it, under it: a grip the two hands can't aim by; it is held as
        // a cup).
        const WorldHotspot& spot = worldHotspots()[hand][chosen];
        glm::vec3           fwd, right, up;
        hands::angleVectors(s.rot[hand], fwd, right, up);
        const glm::vec3 toGrip     = spot.pos - held.pos;
        const float     along      = glm::dot(toGrip, fwd);
        const bool      cupHotspot = spot.type == weapons::HotspotType::Cup;
        s.grip2HCup[hand]          = (cupHotspot && !weapons::hotspot(slot, chosen).cupAim) || along < 5.f ||
                                     along < za::cos(glm::radians(35.f)) * glm::length(toGrip);
        s.grip2HPalm[hand]         = cupHotspot;
        // (The spear's pole: a grip the pose carries the free hand to, whatever the hotspot. Measured along the holding
        // hand's forward, the Lance's pole lies some 90 degrees off it, Shot Pitch 92.5, so its place read as a cup and
        // the free hand was never carried there: his note 2026-11-23, the grip looked wrong.)
        if (flatPole)
        {
            s.grip2HCup[hand]  = false;
            s.grip2HPalm[hand] = false;
        }
    }
}

// Morphing from the other ammo's model; the lava nailguns' glow.
void placeMorph(const WeaponFrame& wf, int frame)
{
    const int              hand     = wf.hand;
    qmodel_t* const        model    = wf.model;
    view::ViewEntity&      ve       = wf.ve;
    const int              slot     = wf.slot;
    const twohand::HeldAs& held     = wf.held;
    const bool             carried  = wf.carried;
    const bool             mirrored = wf.mirrored;
    const glm::vec3&       rot      = held.rot;
    view::ViewEntity&      old      = entities().weaponMorph[hand];
    const float            t        = updateMorph(hand, model);
    const Morph&           m        = morphs()[hand];
    const int              oldSlot  = weapons::slotForModel(m.from);
    ve.morph                        = 0.f;
    old.morph                       = 0.f;
    if (m.from && oldSlot >= 0 && ve.visible)
    {
        const glm::vec3 ot = carried ? weaponTurn(rot, oldSlot, mirrored) : heldWeaponTurn(rot, hand, oldSlot, mirrored);
        place(old, m.from, held.pos, {-ot.x, ot.y, ot.z}, za::clamp(frame, 0, za::max(m.from->numframes - 1, 0)), mirrored);
        old.zeroBlend = 0.f;
        ve.morph      = morphValue(t, m.kind, true);
        old.morph     = morphValue(t, m.kind, false);
    }
    else
    {
        old.visible = false;
    }

    // The lava nailguns glow (vr_lavagun_light), fading in and out with a morph.
    const bool lavaIn  = ve.visible && slot >= 0 && emissive::isLavaGun(model);
    const bool lavaOut = old.visible && emissive::isLavaGun(m.from);
    if (lavaIn || lavaOut)
    {
        const view::ViewEntity& lit = lavaIn ? ve : old;
        emissive::lavaGunLight(hand,
                               lavaGlowPosition(lit.ent, mirrored, lit.zeroBlend, lavaIn ? slot : oldSlot),
                               (lavaIn ? t : 0.f) + (lavaOut ? 1.f - t : 0.f));
    }
}

} // namespace

// `floating`: the posing mode's weapon (vr_posing.cpp), never a carried gun.
void setupWeapon(hands::State& s, int hand, qmodel_t* model, int frame, bool floating)
{
    view::ViewEntity& ve   = entities().weapon[hand];
    const int         slot = weapons::slotForModel(model);
    const bool own = !otherSubject; // (another player's, a bot's: his weapon at his controller, none of your own phases)
    if (vr_debug_weapon_frame.value >= 0.f && model && !floating)
    {
        frame = za::clamp(static_cast<int>(vr_debug_weapon_frame.value), 0, za::max(model->numframes - 1, 0)); // (Debug > Weapons)
    }

    // A gun hanging from its foregrip (the hand-off, vr_twohand.cpp): drawn as the hand that let it go
    // held it, carried by this hand.
    twohand::HeldAs held{s.pos[hand], s.visualRot[hand], hand == HAND_OFF};
    const bool      carried = !floating && own && twohand::carriedWeapon(s, hand, held);
    weaponCarried()[hand]   = carried;
    // (mantle3, his flat note 2026-12-01: the weapons "float while the mantling animation is playing") In a hand drawn
    // on a flat mantle's ledge: placed in it there, turned with it (its muzzle, grips and parts with it).
    if (!floating && own && !carried && slot >= 0 && slot != weapons::fistSlot() && !isHandModel(model))
    {
        (void)mantleHeld(s, hand, held.pos, held.rot);
    }
    const bool mirrored = held.mirrored;
    drawnAs()[hand]     = held; // what the weapon's attachments (its button) follow

    // The reverse grip (reverseTurn): its share now, a held weapon's (not a carried gun's, nor a pose's).
    if (!floating && own)
    {
        gripFlipStep(hand, model, slot);
    }
    const float flip = floating || carried ? 0.f : gripFlip(hand);

    // (A carried gun is drawn as the hand that let it go held it, without this hand's offset turn.)
    glm::vec3 wt = carried ? weaponTurn(held.rot, slot, mirrored) : heldWeaponTurn(held.rot, hand, slot, mirrored, flip);
    if (flip > 0.f)
    {
        // (Its Reverse Grip move: the weapon's place, and the handle's that its line to the tip starts from: drawnAs.)
        held.pos += reverseShift(slot, mirrored, flip, held.rot);
        drawnAs()[hand] = held;
    }
    // A pole weapon the hand has slid along (vr_twohand.cpp poleShift; the main hand slides too): drawn moved back
    // along its pole by as much, the hand where it is; its muzzle (anchorPosition below) and handle (drawnAs) with it.
    if (float along = 0.f; !floating && own && !carried && slot >= 0)
    {
        if (glm::vec3 axis{0.f}; twohand::poleShift(hand, along, axis))
        {
            held.pos -= hands::redirect(axis, held.rot) * along;
            drawnAs()[hand] = held;
        }
        // Flatscreen play's spear pose: the hand vr_flat_pole_along up the pole (his notes 2026-11-23: where the hands
        // lie along the shaft), the same move as a headset hand's slide.
        else if (flatplay::active() && twohand::poleWeapon(slot))
        {
            along = za::clamp(vr_flat_pole_along.value, -30.f, 30.f);
            held.pos -= hands::forward(weapons::shotAngles(held.rot, slot, hand == HAND_OFF)) * along;
            drawnAs()[hand] = held;
        }
    }

    // Just out of a body into the hand (vr_view_hands.cpp embedEase): eased from where the blade was, as the hand holding it is, by
    // the same turn about the same pivot and the same arm-clamped move (his note 2026-11-06: the hand lagged behind the axe).
    if (EmbedEase ease; !floating && own && !carried && model && slot >= 0 && embedEase(hand, ease))
    {
        const glm::vec3 prePos  = held.pos;
        const glm::mat3 preTurn = anglesBasis(wt);
        const glm::mat3 turn    = glm::mat3_cast(ease.turn);
        wt                      = basisAngles(turn * preTurn);
        held.pos                = ease.pivot + ease.offset + turn * (held.pos - ease.pivot);
        held.rot                = basisAngles(turn * anglesBasis(held.rot));
        drawnAs()[hand]         = held;
        embedEaseWeapon(hand, prePos, preTurn, held.pos, anglesBasis(wt));
    }

    // Held reversed: what follows the weapon as drawn (the hand-off's carry by the other hand, a hand holding it
    // anywhere) has the angles of a hand holding it upright as it is drawn (rot Rev: uprightTurnOf), so a blade the
    // other hand takes keeps its way (the flip grip; it was drawn upright again as the other hand carried it, the
    // reverse grip being this hand's).
    if (flip > 0.f)
    {
        drawnAs()[hand].rot = uprightTurnOf(drawnAs()[hand].rot, slot, mirrored, flip);
    }

    // revspin: the heavy revolver spun round the trigger finger by a wrist flick (vr_revspin.cpp): turned about its
    // trigger guard as drawn (its muzzle, parts and grips with it; the other players see it as drawn: VrDrawnHand).
    // (revspin2: the nail pistol and the flare gun too, each about its own pivot: revspin::kindOf)
    const revspin::Kind spinKind = !floating && own && !carried ? revspin::kindOf(model) : revspin::Kind::None;
    if (own && !floating)
    {
        revspin::noteDrawn(hand, spinKind);
    }
    if (spinKind != revspin::Kind::None)
    {
        glm::mat3 basis = anglesBasis(wt);
        // (Where the index fingertip is drawn in the gun's frame, last frame: the pivot's measure, vr_revolver_twirl_test.)
        if (const IndexTip& tip = indexTips()[hand]; tip.frame >= 0)
        {
            glm::vec3 f, r, u;
            hands::angleVectors(s.rot[hand], f, r, u);
            const glm::vec3 at = s.pos[hand] + f * tip.local.x + r * tip.local.y + u * tip.local.z;
            revspin::noteIndexTip(hand, glm::transpose(basis) * (at - held.pos));
        }
        if (revspin::turnDrawn(hand, spinKind, held.rot, basis, held.pos))
        {
            wt = basisAngles(basis);
        }
    }

    // A spent enemy rifle crackling in the hand shakes (vr_shock.cpp gunShake; vr_enemygun_spent_shake): a small jitter
    // of its place and turn, fading with its arcs (the author's note map1_2026-10-08_13-56-46).
    glm::vec3 drawnPos = held.pos;
    glm::vec3 drawnAngles{-wt.x, wt.y, wt.z};
    if (const float k = floating || !own ? 0.f : shock::gunShake(hand) * vr_enemygun_spent_shake.value; k > 0.f)
    {
        const float t = static_cast<float>(vr_gametime);
        drawnPos += k * glm::vec3{za::sin(t * 97.f), za::sin(t * 113.f + 1.3f), za::sin(t * 89.f + 2.1f)};
        drawnAngles += 4.f * k * glm::vec3{za::sin(t * 71.f + 0.7f), za::sin(t * 83.f + 2.9f), za::sin(t * 101.f + 4.2f)};
    }
    // Placed as every player's held weapon is (view::drawGear); the flare gun's barrels fired: its skin by its clip
    // (floating, a pose's: loaded).
    view::GearDraw g;
    g.model    = model;
    g.origin   = drawnPos;
    g.angles   = drawnAngles;
    g.frame    = frame;
    g.skin     = weapons::drawnSkin(model,
                                    floating || !own
                                        ? -1
                                        : cl.stats[hand == HAND_MAIN ? STAT_QVR_WEAPONCLIP : STAT_QVR_WEAPONCLIP2]);
    g.mirrored = mirrored;
    view::drawGear(g, ve);
    if (!own)
    {
        // Another's: his weapon placed, and its muzzle (his aim); the rest is the local player's.
        s.muzzleValid[hand] = model && slot >= 0;
        if (s.muzzleValid[hand])
        {
            s.muzzle[hand] = view::anchorPosition(ve,
                                                  weapons::anchor(slot, Key::MuzzleAnchor),
                                                  weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
        }
        ve.visible = ve.visible && !isHandModel(model);
        return;
    }
    qvr::nailslide::step(hand, model, frame); // (the nail pistol's slide: drawn back and home, vr_nailslide.cpp)
    if (!floating)
    {
        recordDrawnWeapon(s, hand); // (for its body in Box3D)
    }
    // (vr_grapple_debug: the grappling gun's frame as drawn, when it changes: 0 the hook in it, 2 out.)
    int (&drawnFrame)[2] = grappleDebug.drawnFrame;
    if (vr_grapple_debug.value && developer.value && model && modelmeta::is(model, modelmeta::Id::VGrpple) &&
        frame != drawnFrame[hand])
    {
        Con_Printf("grapple: hand %d's gun drawn with frame %d (was %d)\n", hand, frame, drawnFrame[hand]);
    }
    drawnFrame[hand] = model && modelmeta::is(model, modelmeta::Id::VGrpple) ? frame : -1;

    // No blend towards frame 0 (that steadied the models' own kick, two-handed: the kick is taken out now,
    // vr_kickcancel.cpp, and the programmatic recoil kicks them; a blend would only damp their parts).
    const bool fixed2H = model && slot >= 0 && hasGripHotspot(slot);
    ve.zeroBlend       = 0.f;

    // The super shotgun broken open: how far its barrels are drawn down now (its parts: setupSsgParts).
    const float ssgOpen = ssgHandStep(ssgHands()[hand], floating ? nullptr : model, hand);

    // The heavy revolver: how far its crane is drawn swung out now, its cylinder's turn (its parts:
    // setupRevolverParts); its load point swings out with the crane.
    const float rvSwing  = revolverStep(rvHands()[hand], floating ? nullptr : model, hand);
    const float portOpen = model && modelmeta::is(model, modelmeta::Id::VRevolver) ? rvSwing : ssgOpen;

    const WeaponFrame wf{s, hand, model, ve, slot, held, carried, mirrored};

    // Its loading port (a gun held by its handle or carried; vr_reload_mode 3): where a round from the ammo pouch goes in.
    placeLoadPort(wf, portOpen);
    // rvweap L5 (review_gemini_1204): a stuck gun no longer held by its handle (pulled out into the hand) has its own
    // box this frame (embeddedMagazines, after the weapons, would let it go a frame late: a frame with none)
    const int embedStat = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_EMBEDMAIN : protocol::STAT_QVR_EMBEDOFF];
    if (s.magBoxEmbedded[hand] && !(embedStat > 0 && embedStatHandle(embedStat)))
    {
        s.magBoxEmbedded[hand] = false;
    }
    if (!s.magBoxEmbedded[hand]) // (holdpoint: a stuck gun's, held by its handle: embeddedMagazines)
    {
        magazineBox(s, hand, ve, model, floating);
    }

    if (model && slot >= 0 && !carried) // a carried gun has no aim
    {
        s.muzzle[hand] = view::anchorPosition(ve,
                                              weapons::anchor(slot, Key::MuzzleAnchor),
                                              weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
        s.muzzleValid[hand] = true;
    }
    else
    {
        s.muzzleValid[hand] = false;
    }

    // The hotspots, as drawn; a blade's grip between its share of the way from the hand to the tip, less and more.
    const glm::mat4 hsFrame = hotspotFrame(ve.ent, mirrored);
    placeHotspots(wf, hsFrame, ssgOpen);

    // Immersive: the attached magazine is a grip too, beside the gun's own (the author: whichever the hand is on).
    magazineSpot(wf);
    s.grip2HValid[hand] = fixed2H && !carried;
    printGrips(wf, hsFrame);
    placeCarried(wf);
    chooseGrip(wf);
    if (!s.magBoxEmbedded[hand])
    {
        magazineHand(s, hand, carried);
    }

    // Just drawn from a holster: eased from its holstered pose into the hand (vr_drawblend.cpp; drawn only, the muzzle
    // and the grips above are its real place).
    drawblend::hand(s,
                    hand,
                    ve.ent,
                    !floating && !carried && model && slot >= 0 && slot != weapons::fistSlot() && !isHandModel(model));

    // The empty hand's "weapon" is a hand model; hands are drawn separately.
    if (isHandModel(model))
    {
        ve.visible = false;
    }
    else if (model && slot >= 0)
    {
        queueWeaponText(held.rot, mirrored, hand, ve, slot);
    }

    // Morphing from the other ammo's model (vr_weapon_morph_time): that one too, where it would be held, going out.
    placeMorph(wf, frame);
}

// holdpoint (c) (his VR note: an embedded nailgun's magazine should be pullable): the hand holding a gun stuck in a body
// by its handle has that gun's magazine box, as a gun in the hand has its own (magazineBox: the stuck gun's magazine in,
// client::EntityVr::noMag), and the other, empty hand on it is on its magazine (magazineHand): it grips and pulls it out
// as from the gun in the hand (QC VR_Reload_MagFrame through VR_PropFire's bracket). (The mock's
// "vr_mock_hand_to <hand> mag" finds it there too.)
void embeddedMagazines()
{
    hands::State& s = hands::current();
    for (int hand = 0; hand < 2; hand++)
    {
        const int       stat = cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_EMBEDMAIN : protocol::STAT_QVR_EMBEDOFF];
        const int       num  = stat > 0 ? embedStatEnt(stat) : 0;
        const entity_t* e    = num > 0 && num < cl_max_edicts && embedStatHandle(stat) ? &cl_entities[num] : nullptr;
        const client::EntityVr* net = e ? client::entityVr(num) : nullptr;
        const MagMount* mount = e && e->model && e->model->type == mod_alias &&
                                        !(s.magBoxValid[hand] && !s.magBoxEmbedded[hand]) && // (its own gun's: never)
                                        magazinesShown() && !flatplay::active() && !(net && net->noMag)
                                    ? magMountFor(e->model)
                                    : nullptr;
        MagShape        shape;
        if (!mount || !magazineShape(*mount, view::viewModel(mount->model), shape))
        {
            if (s.magBoxEmbedded[hand])
            {
                s.magBoxValid[hand]    = false;
                s.onMagazine[1 - hand] = false;
            }
            s.magBoxEmbedded[hand] = false;
            continue;
        }
        view::ViewEntity gun;
        gun.ent            = *e;
        gun.visible        = true;
        gun.netEntity      = num;
        glm::vec3(&box)[4] = s.magBox[hand];
        box[0]             = view::modelPoint(gun, shape.centre);
        for (int i = 0; i < 3; i++)
        {
            box[i + 1] = view::modelPoint(gun, shape.centre + shape.axis[i] * shape.half[i]) - box[0];
        }
        s.magBoxValid[hand]    = true;
        s.magBoxEmbedded[hand] = true;
        magazineHand(s, hand, false, true);
    }
}
} // namespace view_detail

namespace qvr::view
{
bool lyingMagBox(qmodel_t* model, const glm::vec3& origin, const glm::vec3& angles, glm::vec3 (&box)[4])
{
    const MagMount* mount = model && model->type == mod_alias ? magMountFor(model) : nullptr;
    MagShape        shape;
    if (!mount || !magazineShape(*mount, viewModel(mount->model), shape))
    {
        return false;
    }
    ViewEntity gun; // (drawn as a weapon lying there is: its origin and angles, its first frame)
    gun.ent.model = model;
    gun.ent.scale = ENTSCALE_DEFAULT;
    gun.visible   = true;
    for (int i = 0; i < 3; i++)
    {
        gun.ent.origin[i] = origin[i];
        gun.ent.angles[i] = angles[i];
    }
    box[0] = modelPoint(gun, shape.centre);
    for (int i = 0; i < 3; i++)
    {
        box[i + 1] = modelPoint(gun, shape.centre + shape.axis[i] * shape.half[i]) - box[0];
    }
    return true;
}

bool lyingLoadPort(qmodel_t*        model,
                   const glm::vec3& origin,
                   const glm::vec3& angles,
                   float            open,
                   glm::vec3&       at,
                   glm::vec3&       axis,
                   glm::vec3&       face)
{
    glm::vec3 p, a, f;
    if (!model || model->type != mod_alias || !modelLoadPort(model, open, p, a, f))
    {
        return false;
    }
    ViewEntity gun; // (drawn as a weapon lying there is: lyingMagBox's)
    gun.ent.model = model;
    gun.ent.scale = ENTSCALE_DEFAULT;
    gun.visible   = true;
    for (int i = 0; i < 3; i++)
    {
        gun.ent.origin[i] = origin[i];
        gun.ent.angles[i] = angles[i];
    }
    at                  = modelPoint(gun, p);
    const glm::vec3 way = modelPoint(gun, p + a) - at;
    const glm::vec3 out = modelPoint(gun, p + f) - at;
    axis                = glm::length(way) > 1e-4f ? glm::normalize(way) : glm::vec3{0.f};
    face                = glm::length(out) > 1e-4f ? glm::normalize(out) : glm::vec3{0.f};
    return true;
}

glm::vec3 lyingModelPoint(qmodel_t* model, const glm::vec3& origin, const glm::vec3& angles, const glm::vec3& p)
{
    ViewEntity gun; // (drawn as a weapon lying there is: lyingLoadPort's)
    gun.ent.model = model;
    gun.ent.scale = ENTSCALE_DEFAULT;
    gun.visible   = true;
    for (int i = 0; i < 3; i++)
    {
        gun.ent.origin[i] = origin[i];
        gun.ent.angles[i] = angles[i];
    }
    return modelPoint(gun, p);
}

int attachmentsDrawn(entity_t* out[], int gunUid[], int max)
{
    int        n   = 0;
    const auto add = [&](ViewEntity& ve, int uid)
    {
        if (n < max && ve.visible && ve.ent.model && uid > 0)
        {
            out[n]    = &ve.ent;
            gunUid[n] = uid;
            n++;
        }
    };
    for (int hand = 0; hand < 2; hand++)
    {
        add(entities().attach[hand],
            cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_WEAPONUID : protocol::STAT_QVR_WEAPONUID2]);
    }
    for (int h = 0; h < HolsterCount; h++)
    {
        add(entities().holsterAttach[h], holsterStat(h, protocol::STAT_QVR_HOLSTERWEAPONUID0));
    }
    for (int i = 0; i < maxWorldWeapons; i++)
    {
        const entity_t*         e        = worldWeaponsNear()[i];
        const bool              numbered = e && e >= cl_entities && e < cl_entities + cl_max_edicts;
        const client::EntityVr* net      = numbered ? client::entityVr(static_cast<int>(e - cl_entities)) : nullptr;
        add(entities().worldAttach[i], net ? net->weaponUid : 0);
    }
    return n;
}
} // namespace qvr::view

bool view::placeHeld(qmodel_t* model, int hand, const glm::vec3& pos, const glm::vec3& rot, HeldPlace& out)
{
    using namespace view_detail;
    static_assert(weapons::maxHotspots == 4);
    out            = HeldPlace{};
    const int slot = model && model->type == mod_alias ? weapons::slotForModel(model) : -1;
    if (slot < 0 || slot == weapons::fistSlot() || isHandModel(model))
    {
        return false;
    }
    // (setupWeapon's for another's: drawn as held by `hand` at its controller, the off hand's mirrored)
    out.slot           = slot;
    out.mirrored       = hand == HAND_OFF;
    const glm::vec3 wt = weaponTurn(rot, slot, out.mirrored, 0.f);
    out.origin         = pos;
    out.angles         = glm::vec3{-wt.x, wt.y, wt.z};
    entity_t e{};
    e.model = model;
    e.scale = ENTSCALE_DEFAULT;
    for (int i = 0; i < 3; i++)
    {
        e.origin[i] = out.origin[i];
        e.angles[i] = out.angles[i];
    }
    out.muzzle = anchorPosition(e,
                                out.mirrored,
                                1.f,
                                weapons::anchor(slot, Key::MuzzleAnchor),
                                weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    // (placeHotspots' and weaponHotspot's, upright: a grip's point on the weapon as drawn, a blade's middle along the
    // hand to the muzzle)
    const glm::mat4 frame = hotspotFrame(e, out.mirrored);
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const weapons::Hotspot h = weapons::hotspot(slot, i);
        if (weapons::isGripType(h.type))
        {
            out.spot[i] = glm::vec3{frame * glm::vec4{h.pos, 1.f}};
        }
        else if (h.type == weapons::HotspotType::Blade)
        {
            const glm::vec3 toTip = out.muzzle - pos;
            out.spot[i]      = glm::mix(pos + toTip * weapons::bladeFrom(h), pos + toTip * weapons::bladeTo(h), 0.5f);
            out.spotShare[i] = h.pos.x;
        }
        else
        {
            continue;
        }
        out.spotType[i] = static_cast<int>(h.type);
        out.spotBias[i] = h.bias;
    }
    return true;
}
