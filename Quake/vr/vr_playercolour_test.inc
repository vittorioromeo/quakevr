// vr_playercolour_test.inc -- "vr_playercolour_test" (fxhsl; included by vr_playercolour.cpp; ROUND26.md "fxhsl"): the
// player's colour, hue, saturation and lightness, made by one function (hue::shade) for every consumer.
//   - the defaults (saturation 1, lightness 0.5) give exactly the colours made before (bit for bit): the effects
//     (hue::color, with and without their own saturation), the markers (mix(hsv(h, 1, 1), white, 0.15)), the shirt and
//     trousers (the hue's row);
//   - a saturation and lightness change every consumer (the effects, the marker, the rows: grey when nearly grey or
//     black) and each the same as shade makes it;
//   - the wire: the bytes round trip; "vr_hue <h>" alone (a client before fxhsl) the defaults; the older place message
//     (QVR_SVC_PLAYERPOS, a demo's) read with the defaults, QVR_SVC_PLAYERPOS2 with the colour.
// Verdict "playercolour_test: N passed, M failed". Needs no map.

#include "vr_testkit.hpp"
#include "cvars/vr_cvars_gadget.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "vr_coopmarkers.hpp"
#include "net.h"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>

namespace qvr::playercolour
{
namespace
{

constexpr const char* testName = "playercolour_test";

[[nodiscard]] bool sameBits(const glm::vec3& a, const glm::vec3& b)
{
    return ZA_MEMCMP(&a, &b, sizeof(a)) == 0;
}

[[nodiscard]] bool near(const glm::vec3& a, const glm::vec3& b, const float eps = 1e-5f)
{
    return glm::length(a - b) < eps;
}

// A cvar set for the test and its string put back after.
struct Kept
{
    cvar_t* cvar;
    char    was[64];
};

// Reads one place message of slot 5 with hue byte 60 (120 degrees) and, `withColour`, the bytes `sat`, `light`.
[[nodiscard]] Colour readPlace(const bool withColour, const int sat, const int light)
{
    constexpr int slot = 5;
    byte          data[64];
    sizebuf_t     buf{};
    buf.data    = data;
    buf.maxsize = sizeof(data);
    MSG_WriteByte(&buf, 1);
    MSG_WriteByte(&buf, slot);
    for (int k = 0; k < 3; k++)
    {
        MSG_WriteCoord(&buf, 16.f * static_cast<float>(k), cl.protocolflags);
    }
    MSG_WriteByte(&buf, 60);
    MSG_WriteByte(&buf, 0);
    if (withColour)
    {
        MSG_WriteByte(&buf, sat);
        MSG_WriteByte(&buf, light);
    }
    // (read as the client's parse reads it: net_message pointed at it, then put back)
    const sizebuf_t was      = net_message;
    const int       wasCount = msg_readcount;
    const int       keep[3]{cl.qvr_playerhue[slot], cl.qvr_playersat[slot], cl.qvr_playerlight[slot]};
    net_message = buf;
    MSG_BeginReading();
    coopmarkers::parse(withColour);
    Colour c{-1.f, 0.f, 0.f};
    (void)slotColour(slot, c);
    net_message                 = was;
    msg_readcount               = wasCount;
    cl.qvr_playerhue[slot]      = keep[0];
    cl.qvr_playersat[slot]      = keep[1];
    cl.qvr_playerlight[slot]    = keep[2];
    cl.qvr_playerpos_count      = za::max(0, cl.qvr_playerpos_count - 1);
    cl.qvr_playerpos_time[slot] = 0.0;
    return c;
}

void test_f()
{
    testkit::Tally t;
    const auto     check = [&t](const bool ok, const char* what)
    {
        if (t.check(ok, testName, what))
        {
            Con_Printf("%s: PASS %s\n", testName, what);
        }
    };
    Kept kept[] = {{&vr_player_hue, {}},
                   {&vr_player_saturation, {}},
                   {&vr_player_lightness, {}},
                   {&vr_crosshair_hue, {}},
                   {&vr_gadget_screen_hue, {}},
                   {&vr_forcegrab_hue, {}},
                   {&vr_forcegrab_saturation, {}}};
    for (Kept& k : kept)
    {
        q_strlcpy(k.was, k.cvar->string, sizeof(k.was));
    }
    Cvar_SetQuick(&vr_player_hue, "100");
    Cvar_SetQuick(&vr_player_saturation, "1");
    Cvar_SetQuick(&vr_player_lightness, "0.5");
    Cvar_SetQuick(&vr_crosshair_hue, "-1");
    Cvar_SetQuick(&vr_gadget_screen_hue, "-1");
    Cvar_SetQuick(&vr_forcegrab_hue, "-1");
    Cvar_SetQuick(&vr_forcegrab_saturation, "0.7");

    // 1. the defaults: today's colours exactly
    constexpr float looks[][2] = {{0.55f, 1.f}, {0.6f, 0.045f}, {0.5f, 0.95f}, {1.f, 1.f}, {0.8f, 1.f}, {0.3f, 1.f}};
    constexpr float ownSats[]  = {1.f, 0.65f, 1.5f, 2.f};
    int             same = 0, all = 0, markers = 0, rows = 0, hues = 0;
    for (int h = 0; h < 360; h += 5, hues++)
    {
        const float hf = static_cast<float>(h);
        for (const auto& l : looks)
        {
            for (const float k : ownSats)
            {
                same += sameBits(hue::shade(hf, l[0], l[1], k, 0.5f), hsv(hf, za::clamp(l[0] * k, 0.f, 1.f), l[1])) ? 1 : 0;
                all++;
            }
        }
        markers += sameBits(markerRgb(Colour{hf, 1.f, 0.5f}), glm::mix(hsv(hf, 1.f, 1.f), glm::vec3{1.f}, 0.15f)) ? 1 : 0;
        rows += coloursOf(Colour{hf, 1.f, 0.5f}) == rowOfHue(hf) * 17 ? 1 : 0;
    }
    check(same == all, va("defaults: shade is hsv exactly, every hue, look and own saturation (%d of %d)", same, all));
    check(markers == hues, va("defaults: the markers' colour exactly as before (%d of %d hues)", markers, hues));
    check(rows == hues, va("defaults: the shirt and trousers' row the hue's as before (%d of %d hues)", rows, hues));
    check(sameBits(hue::color(vr_crosshair_hue, 1.f, 1.f), hsv(100.f, 1.f, 1.f)) &&
              sameBits(hue::color(vr_gadget_screen_hue, 0.55f, 1.f), hsv(100.f, 0.55f, 1.f)) &&
              sameBits(hue::color(vr_gadget_screen_hue, 0.6f, 0.045f), hsv(100.f, 0.6f, 0.045f)) &&
              sameBits(hue::color(vr_forcegrab_hue, vr_forcegrab_saturation, 0.75f, 1.f), hsv(100.f, 0.75f * 0.7f, 1.f)),
          "defaults: the game's effects (crosshair, screen text and background, force grab) exactly as before");

    // 2. saturation and lightness change every consumer, each as shade makes it
    Cvar_SetQuick(&vr_player_saturation, "0.5");
    Cvar_SetQuick(&vr_player_lightness, "0.25");
    const Colour mine = own();
    check(near(hue::color(vr_crosshair_hue, 1.f, 1.f), hue::shade(100.f, 1.f, 1.f, 0.5f, 0.25f)) &&
              near(hue::color(vr_crosshair_hue, 1.f, 1.f), hsv(100.f, 0.5f, 0.5f)),
          "saturation 0.5, lightness 0.25: the crosshair half as saturated, half as bright");
    check(near(hue::color(vr_gadget_screen_hue, 0.55f, 1.f), hsv(100.f, 0.275f, 0.5f)) &&
              near(hue::color(vr_forcegrab_hue, vr_forcegrab_saturation, 0.75f, 1.f), hsv(100.f, 0.75f * 0.7f * 0.5f, 0.5f)),
          "... the wrist screen and the force grab (its own saturation times the player's) alike");
    check(!near(markerRgb(mine), markerRgb(Colour{100.f, 1.f, 0.5f}), 0.05f) &&
              near(markerRgb(mine), glm::mix(hsv(100.f, 0.5f, 0.5f), glm::vec3{1.f}, 0.15f)),
          "... the marker the others see (shade, a little pale)");
    Cvar_SetQuick(&vr_player_lightness, "0.75");
    check(near(hue::color(vr_crosshair_hue, 1.f, 1.f), hsv(100.f, 0.25f, 1.f)) &&
              near(hue::color(vr_gadget_screen_hue, 0.6f, 0.045f), hsv(100.f, 0.15f, 0.045f)),
          "lightness 0.75: lighter (whiter) at their own brightness: the screen's background stays dark");
    Cvar_SetQuick(&vr_crosshair_hue, "240");
    check(sameBits(hue::color(vr_crosshair_hue, 1.f, 1.f), hsv(240.f, 1.f, 1.f)),
          "an effect with a hue of its own keeps its own look (the player's saturation and lightness not applied)");
    check(rowOf(Colour{100.f, 0.1f, 0.5f}) == 0 && rowOf(Colour{100.f, 1.f, 0.05f}) == 0 &&
              rowOf(Colour{100.f, 1.f, 0.95f}) == 0 && rowOf(Colour{100.f, 1.f, 0.7f}) == rowOfHue(100.f) &&
              rowOf(Colour{100.f, 1.5f, 0.3f}) == rowOfHue(100.f),
          "the shirt and trousers: the grey row when nearly grey, black or white; the hue's row else");

    // 3. the wire
    bool bytes = satOfByte(255) == 1.f && lightOfByte(255) == 0.5f && satByteOf(1.f) == 100 && lightByteOf(0.5f) == 100;
    for (int i = 0; i <= 40; i++)
    {
        const float s = static_cast<float>(i) * 0.05f, l = static_cast<float>(i) * 0.025f;
        bytes = bytes && za::fabs(satOfByte(satByteOf(s)) - s) < 0.006f &&
                za::fabs(lightOfByte(lightByteOf(l)) - l) < 0.003f;
    }
    check(bytes, "the wire's saturation and lightness bytes round trip (none: the defaults)");
    Cmd_TokenizeString("vr_hue 120");
    const Colour oldCmd = colourFromArgs();
    Cmd_TokenizeString("vr_hue 120 0.4 0.7");
    const Colour newCmd = colourFromArgs();
    check(oldCmd.hue == 120.f && oldCmd.saturation == 1.f && oldCmd.lightness == 0.5f && newCmd.saturation == 0.4f &&
              newCmd.lightness == 0.7f,
          va("\"vr_hue 120\" (an older client) the defaults; \"vr_hue 120 0.4 0.7\" its own (%.2f %.2f)",
             static_cast<double>(newCmd.saturation),
             static_cast<double>(newCmd.lightness)));
    const Colour oldMsg = readPlace(false, 0, 0);
    const Colour newMsg = readPlace(true, 40, 150);
    check(oldMsg.hue == 120.f && oldMsg.saturation == 1.f && oldMsg.lightness == 0.5f,
          "the older place message (QVR_SVC_PLAYERPOS, a demo's): his hue, the defaults' saturation and lightness");
    check(newMsg.hue == 120.f && za::fabs(newMsg.saturation - 0.4f) < 1e-6f && za::fabs(newMsg.lightness - 0.75f) < 1e-6f,
          "QVR_SVC_PLAYERPOS2: his hue, saturation and lightness");

    for (const Kept& k : kept)
    {
        Cvar_SetQuick(k.cvar, k.was);
    }
    t.verdict(testName);
}

} // namespace
} // namespace qvr::playercolour
