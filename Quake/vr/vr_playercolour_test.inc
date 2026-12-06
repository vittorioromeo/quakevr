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
#include "gl_texmgr.h"
#include "tunables/vr_tunables_misc_c.hpp"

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

// "vr_clothhue_mask_test" (clothhue): the player key's masks dye the clothes and nothing else. Quake VR's body skins
// (0 bare, 3 its worst wounds, 4/8/12 the green, yellow, red armour): the vest's and trousers' blocks mostly dyed, the
// arms' skin, the head (hair, face), the boots (laces) and the bracers not; the flesh's and the worn armour's own
// texels (full size) almost never under a dyed mask texel (only a 2 x 2 at a seam); the armour covering the vest leaves
// fewer dyed, the wounds' blood no more. id's player.mdl has its mask (its rows 1 and 6); a weapon model none. Verdict
// "clothhue_mask_test: N passed, M failed". Run with a map (its models).
constexpr const char* maskTestName = "clothhue_mask_test";

void maskTest_f()
{
    testkit::Tally t;
    const auto     check = [&t](const bool ok, const char* what)
    {
        if (t.check(ok, maskTestName, what))
        {
            Con_Printf("%s: PASS %s\n", maskTestName, what);
        }
    };
    constexpr const char* blockNames[humlook::playerMaskBlocks] = {"arms", "head", "torso", "legs", "boots", "bracers"};
    int                   bareTorso = 0, bareLegs = 0;
    // gemrev2_colour2: two masks a skin. As made (make_vrbody.py's palette rows, the studio's paint left out): the
    // counted checks below, the generator's own (his paint changes the counts at will). In use (his paint from
    // humlook_masks.txt on top): what no paint of his may change: the trousers and the vest dyed, the face and hair,
    // the arms' skin and the bracers not, the worn armour's plates not.
    for (const int skin : {0, 3, 4, 8, 12})
    {
        int        clothes[humlook::playerMaskBlocks], all[humlook::playerMaskBlocks], armour[2], flesh[2];
        int        useClothes[humlook::playerMaskBlocks], useAll[humlook::playerMaskBlocks], useArmour[2], useFlesh[2];
        const bool got = humlook::playerMaskStats(skin, clothes, all, armour, flesh, true) &&
                         humlook::playerMaskStats(skin, useClothes, useAll, useArmour, useFlesh, false);
        check(got, va("body skin %d: its mask made", skin));
        if (!got)
        {
            continue;
        }
        const auto share = [&](int b)
        { return all[b] ? static_cast<float>(clothes[b]) / static_cast<float>(all[b]) : 0.f; };
        const auto useShare = [&](int b)
        { return useAll[b] ? static_cast<float>(useClothes[b]) / static_cast<float>(useAll[b]) : 0.f; };
        for (int b = 0; b < humlook::playerMaskBlocks; b++)
        {
            Con_Printf("%s: skin %d %s dyed %d of %d (%.1f%%; in use %d)\n",
                       maskTestName,
                       skin,
                       blockNames[b],
                       clothes[b],
                       all[b],
                       100.f * share(b),
                       useClothes[b]);
        }
        Con_Printf("%s: skin %d armour texels dyed %d of %d, flesh %d of %d (in use: armour %d, flesh %d)\n",
                   maskTestName,
                   skin,
                   armour[0],
                   armour[1],
                   flesh[0],
                   flesh[1],
                   useArmour[0],
                   useFlesh[0]);
        check(useShare(3) > 0.4f && (skin != 0 || useShare(2) > 0.4f),
              va("skin %d in use: the trousers (%.0f%%) and a bare body's vest (%.0f%%) dyed",
                 skin,
                 100.f * useShare(3),
                 100.f * useShare(2)));
        check(useClothes[1] == 0 && useShare(0) < 0.02f && useShare(5) < 0.05f,
              va("skin %d in use: head (face, hair), arms' skin, bracers not dyed (%d, %d, %d)",
                 skin,
                 useClothes[1],
                 useClothes[0],
                 useClothes[5]));
        if (skin >= 4)
        {
            check(useArmour[1] > 0 && useArmour[0] <= useArmour[1] / 50,
                  va("armour %d in use: its plates not dyed (%d of %d texels)", skin / 4, useArmour[0], useArmour[1]));
        }
        check(share(3) > 0.4f,
              va("skin %d as made: the trousers dyed (%.0f%% of the legs' block)", skin, 100.f * share(3)));
        check(share(0) < 0.02f && clothes[1] == 0 && clothes[4] == 0 && share(5) < 0.05f,
              va("skin %d as made: arms' skin, head (hair, face), boots (laces), bracers not dyed (%d, %d, %d, %d)",
                 skin,
                 clothes[0],
                 clothes[1],
                 clothes[4],
                 clothes[5]));
        check(flesh[1] > 0 && flesh[0] <= flesh[1] / 100,
              va("skin %d as made: the flesh's own texels not dyed (%d of %d)", skin, flesh[0], flesh[1]));
        if (skin == 0)
        {
            bareTorso = clothes[2];
            bareLegs  = clothes[3];
            check(share(2) > 0.4f, va("bare as made: the vest dyed (%.0f%% of the torso's block)", 100.f * share(2)));
        }
        else if (skin == 3)
        {
            check(clothes[2] <= bareTorso && clothes[3] <= bareLegs,
                  va("wounded as made: the blood not dyed (torso %d <= %d, legs %d <= %d)",
                     clothes[2],
                     bareTorso,
                     clothes[3],
                     bareLegs));
        }
        else
        {
            check(armour[1] > 0 && armour[0] <= armour[1] / 50,
                  va("armour %d as made: its plates not dyed (%d of %d texels)", skin / 4, armour[0], armour[1]));
            check(clothes[2] < bareTorso,
                  va("armour %d as made: less of the torso dyed than bare (%d < %d)", skin / 4, clothes[2], bareTorso));
        }
    }
    // id's player.mdl: its mask (rows 1 and 6); a weapon: none
    const float rgb[3]{1.f, 0.f, 0.f};
    float       rows[4][4]{};
    entity_t    e{};
    e.model            = Mod_ForName("progs/player.mdl", false);
    int         texels = 0;
    const float hslRed[3]{0.f, 1.f, 0.5f};
    const bool  idMask = e.model && humlook::playerRows(&e, rgb, hslRed, rows, &texels);
    check(idMask && texels > 0 && rows[0][0] == 1.f,
          va("id's player.mdl: its shirt and trousers' mask (%d texels)", texels));
    check(idMask && rows[2][1] < 0.f && rows[1][0] == 0.f &&
              rows[1][1] == za::clamp(vr_clothes_saturation.value, 0.f, 4.f) && rows[1][2] == 0.5f &&
              rows[1][3] == vr_clothes_sat_floor.value,
          "clothhue2: the rows ask for the hue shift (hue 0, saturation 1 times vr_clothes_saturation, lightness 0.5, "
          "the floor)");
#ifndef QVR_RELEASE
    // gemrev2 2.5: the frame cache's key (VR_PlayerColourKey) moves with each of the rest playerRows dyes from, and
    // comes back with it (a still body's clothes made again: vr_alias_frame_cache)
    for (const char* name :
         {"vr_clothes_saturation", "vr_clothes_lightness", "vr_clothes_sat_floor", "vr_humstudio_overlay"})
    {
        const int      id  = tunableIndex(name); // (a tuning constant; else a cvar: vr_humstudio_overlay)
        cvar_t*        cv  = id < 0 ? Cvar_FindVar(name) : nullptr;
        const cvar_t*  now = id >= 0 ? tunableFind(name) : cv;
        const unsigned key = VR_PlayerColourKey();
        char           was[32];
        q_strlcpy(was, now ? now->string : "0", sizeof(was));
        const char* other = atof(was) == 0.f ? "0.25" : "0";
        if (id >= 0)
        {
            tunableSet(id, other);
        }
        else if (cv)
        {
            Cvar_SetQuick(cv, other);
        }
        const unsigned moved = VR_PlayerColourKey();
        if (id >= 0)
        {
            tunableSet(id, was);
        }
        else if (cv)
        {
            Cvar_SetQuick(cv, was);
        }
        check((id >= 0 || cv) && moved != key && VR_PlayerColourKey() == key,
              va("the players' colour key follows %s (frame cache)", name));
    }
#endif
    e.model = Mod_ForName("progs/v_shot.mdl", false);
    check(e.model && !humlook::playerRows(&e, rgb, hslRed, rows), "a weapon model (v_shot.mdl): no player mask");
    // clothhue2: the hue shift (humlook::humHue, the shader's HumHue) on the clothes' own colours (Quake's rows 1 and
    // 6: the vest's olive browns, the trousers' red browns)
    const auto hsl = [](const float* c, float& h, float& s, float& l)
    {
        const float mx = za::max(c[0], za::max(c[1], c[2])), mn = za::min(c[0], za::min(c[1], c[2]));
        l             = (mx + mn) * 0.5f;
        s             = mx > mn ? (mx - mn) / (1.f - za::fabs(2.f * l - 1.f)) : 0.f;
        const float d = za::max(mx - mn, 1e-6f);
        h             = mx == c[0] ? (c[1] - c[2]) / d : mx == c[1] ? 2.f + (c[2] - c[0]) / d : 4.f + (c[0] - c[1]) / d;
        h             = h * 60.f < 0.f ? h * 60.f + 360.f : h * 60.f;
    };
    for (const float hue : {0.f, 120.f, 240.f, 60.f})
    {
        int   n = 0, hueOff = 0, lightOff = 0, satOrder = 0, lighter = 0, darker = 0, notGrey = 0, lightOrder = 0;
        float minChroma = 1.f, prevS[2]{-1.f, -1.f}, prevSOut[2]{-1.f, -1.f}, prevL = -1.f, prevLOut = -1.f;
        for (const int row : {1, 6})
        {
            for (int i = row * 16; i < row * 16 + 16; i++)
            {
                const za::U32 p = d_8to24table[i];
                const float   c[3]{static_cast<float>(p & 255u) / 255.f,
                                   static_cast<float>((p >> 8) & 255u) / 255.f,
                                   static_cast<float>((p >> 16) & 255u) / 255.f};
                float         h0, s0, l0, h1, s1, l1, o[3];
                hsl(c, h0, s0, l0);
                const float full[2]{1.f, 1.f};
                const float asMade[4]{hue / 360.f, 1.f, 0.5f, vr_clothes_sat_floor.value};
                humlook::humHue(c, asMade, full, o);
                hsl(o, h1, s1, l1);
                n++;
                const float dh = za::fabs(h1 - hue);
                hueOff += za::min(dh, 360.f - dh) > 2.f ? 1 : 0;
                lightOff += za::fabs(l1 - l0) > 0.004f ? 1 : 0;
                minChroma = za::min(minChroma, za::max(o[0], za::max(o[1], o[2])) - za::min(o[0], za::min(o[1], o[2])));
                // (the texel's own saturation's order kept: a less saturated one never comes out more saturated)
                const int k = row == 1 ? 0 : 1;
                satOrder += prevS[k] >= 0.f && (s0 - prevS[k]) * (s1 - prevSOut[k]) < -1e-4f ? 1 : 0;
                prevS[k]    = s0;
                prevSOut[k] = s1;
                const float light[4]{hue / 360.f, 1.f, 0.85f, vr_clothes_sat_floor.value};
                const float dark[4]{hue / 360.f, 1.f, 0.15f, vr_clothes_sat_floor.value};
                const float grey[4]{hue / 360.f, 0.f, 0.5f, vr_clothes_sat_floor.value};
                float       ol[3], od[3], og[3];
                humlook::humHue(c, light, full, ol);
                humlook::humHue(c, dark, full, od);
                humlook::humHue(c, grey, full, og);
                float hh, ss, ll, ld;
                hsl(ol, hh, ss, ll);
                lighter += ll > l0 ? 1 : 0;
                lightOrder += row == 1 && prevL >= 0.f && (l0 - prevL) * (ll - prevLOut) < -1e-4f ? 1 : 0;
                prevL    = row == 1 ? l0 : prevL;
                prevLOut = row == 1 ? ll : prevLOut;
                hsl(od, hh, ss, ld);
                darker += ld < l0 || l0 < 0.01f ? 1 : 0;
                notGrey += za::max(og[0], za::max(og[1], og[2])) - za::min(og[0], za::min(og[1], og[2])) > 1e-4f ? 1 : 0;
            }
        }
        Con_Printf(
            "%s: hue %.0f: %d clothes colours, hue off %d, lightness off %d, saturation order broken %d, least chroma "
            "%.3f, lighter %d, darker %d, not grey %d, lightness order broken %d\n",
            maskTestName,
            static_cast<double>(hue),
            n,
            hueOff,
            lightOff,
            satOrder,
            static_cast<double>(minChroma),
            lighter,
            darker,
            notGrey,
            lightOrder);
        check(hueOff == 0 && lightOff == 0 && satOrder == 0,
              va("hue %.0f as made: each clothes colour his hue, its own lightness and saturation order kept",
                 static_cast<double>(hue)));
        check(minChroma > 0.02f,
              va("hue %.0f: even the darkest brown reads the hue (chroma %.3f)",
                 static_cast<double>(hue),
                 static_cast<double>(minChroma)));
        check(lighter == n && darker == n && lightOrder == 0 && notGrey == 0,
              va("hue %.0f: lightness 0.85 lighter, 0.15 darker (the order kept), saturation 0 grey",
                 static_cast<double>(hue)));
    }
    t.verdict(maskTestName);
}

} // namespace
} // namespace qvr::playercolour
