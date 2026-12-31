// vr_audiotest_room.cpp -- vr_snd_test's occlusion, reverb, doppler, nearfield, distance, walls and hands (see vr_audiotest.cpp).

#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/common.hpp>
#include "q_defs.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "console.h"
#include "q_sound.h"
#include "sys.h"
#include "client.h"
#include "world.h"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Log10.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_audio.hpp"
#include "vr_audiosim.hpp"
#include "vr_backend.hpp"
#include "vr_geom.hpp"
#include "vr_hands.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_audiotest_internal.hpp"
#include "cvars/vr_cvars_snd.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_host.h"
#include "vr_api_content.h"

extern "C" int VR_SndSpatialize(channel_t* ch);

namespace qvr::audio::testkit
{

void addWall(Mesh& mesh, float x, float upm)
{
    const float m = upm;
    mesh.addBox(glm::vec3{(x - 0.15f) * m, -2.f * m, -1.5f * m},
                glm::vec3{(x + 0.15f) * m, 2.f * m, 1.5f * m},
                false,
                SurfaceMaterial::Stone,
                upm);
}

void makeWallSub(int, Mesh& out, void* user)
{
    addWall(out, 0.f, *static_cast<const float*>(user));
}

void testOcclusion(Result& res)
{
    Mixer      m;
    Simulation sim;
    const int  frame = testFrame();
    if (!m.create(testRate, frame, "") || !sim.create(testRate, frame, IPL_REFLECTIONEFFECTTYPE_PARAMETRIC, 1, 1.f, 1024))
    {
        res.check("occlusion (no Steam Audio)", false);
        return;
    }
    const float    upm = units::perMetre;
    const Sound    snd = makeSound(testRate, true, noise);
    const Listener lis = centred();
    Features       f   = baseFeatures();
    f.occlusion        = za::clamp(vr_snd_occlusion.value, 0.1f, 2.f);
    SimSettings ss;
    ss.occlusion        = true;
    ss.occlusionSamples = static_cast<int>(vr_snd_occlusion_samples.value);
    ss.occlusionRadius  = za::clamp(vr_snd_occlusion_radius.value, 0.05f, 4.f);
    const glm::vec3    at{5.f * upm, 0.f, 0.f};
    Simulation::Source src;
    src.active                   = true;
    src.serial                   = 1;
    src.pos                      = toSteam(at, upm);
    const IPLCoordinateSpace3 lc = coordinates(lis.pos, lis.fwd, lis.right, lis.up, upm);

    const auto measureWith = [&](const char* name, DirectResult& d)
    {
        sim.runDirectNow(lc, &src, 1, ss);
        const bool   have = sim.direct(0, 1, d);
        const Render out  = renderVoice(m,
                                        snd.cache(),
                                        lis,
                                        f,
                                        nullptr,
                                        0.6f,
                                        [&](double, VoiceInput& in)
        {
            in.pos       = at;
            in.hasDirect = have;
            in.direct    = d;
        });
        writeWav(name, out);
        const int from = testRate / 5;
        return measure(out.l.data() + from, out.r.data() + from, static_cast<int>(out.l.size()) - from, testRate);
    };

    // A floor only, then a wall between.
    Mesh open;
    open.addBox(glm::vec3{-20.f * upm, -20.f * upm, -2.f * upm},
                glm::vec3{20.f * upm, 20.f * upm, -1.8f * upm},
                false,
                SurfaceMaterial::Stone,
                upm);
    Mesh walled = open;
    addWall(walled, 2.5f, upm);
    sim.buildSceneNow(ZA_MOVE(open));
    DirectResult dOpen, dWall, dMoved, dAway;
    const Levels a = measureWith("occl_open", dOpen);
    sim.buildSceneNow(ZA_MOVE(walled));
    const Levels b = measureWith("occl_wall", dWall);
    Con_Printf(
        "snd_test occlusion: open: occlusion %.2f, %.1f dB (lows %.1f, highs %.1f); behind the wall: occlusion %.2f, "
        "transmission %.2f %.2f %.2f, %.1f dB (lows %.1f, highs %.1f); strength %.2f\n",
        dOpen.occlusion,
        a.rms,
        a.low,
        a.high,
        dWall.occlusion,
        dWall.transmission[0],
        dWall.transmission[1],
        dWall.transmission[2],
        b.rms,
        b.low,
        b.high,
        f.occlusion);
    res.check("occlusion: behind a wall quieter (> 6 dB)", a.rms - b.rms > 6.f);
    res.check("occlusion: behind a wall duller (highs lose > 3 dB more than lows)",
              (a.high - b.high) - (a.low - b.low) > 3.f);

    // A brush model (an instance of a sub-scene) moved in the way, then up out of it: a door opening.
    Mesh floorOnly;
    floorOnly.addBox(glm::vec3{-20.f * upm, -20.f * upm, -2.f * upm},
                     glm::vec3{20.f * upm, 20.f * upm, -1.8f * upm},
                     false,
                     SurfaceMaterial::Stone,
                     upm);
    sim.buildSceneNow(ZA_MOVE(floorOnly));
    const auto place = [&](float x, float up)
    {
        IPLMatrix4x4 t{};
        t.elements[0][0] = t.elements[1][1] = t.elements[2][2] = t.elements[3][3] = 1.f;
        const IPLVector3 o = toSteam(glm::vec3{x * upm, 0.f, up * upm}, upm);
        t.elements[0][3]   = o.x;
        t.elements[1][3]   = o.y;
        t.elements[2][3]   = o.z;
        float u            = upm;
        sim.beginInstances();
        sim.placeInstance(1, 1, t, makeWallSub, &u);
        sim.update(lc, &src, 0, SimSettings{}, 0.0); // (applied: nothing runs)
    };
    place(2.5f, 0.f);
    measureWith("occl_door_shut", dMoved);
    place(2.5f, 10.f);
    measureWith("occl_door_open", dAway);
    Con_Printf("snd_test occlusion: a door (instance) in the way: occlusion %.2f; moved up 10 m: %.2f\n",
               dMoved.occlusion,
               dAway.occlusion);
    res.check("occlusion: a moving brush model occludes, then not once moved",
              dMoved.occlusion < 0.3f && dAway.occlusion > 0.9f);
}

void testReverb(Result& res)
{
    const float               upm = units::perMetre;
    const Listener            lis = centred();
    const Sound               snd = makeSound(testRate * 4, false, click);
    const IPLCoordinateSpace3 lc  = coordinates(lis.pos, lis.fwd, lis.right, lis.up, upm);
    struct Room
    {
        const char* name;
        glm::vec3   size; // metres
    };
    const Room                    rooms[2]     = {{"small", {3.f, 3.f, 2.5f}}, {"hall", {30.f, 20.f, 12.f}}};
    const IPLReflectionEffectType types[3]     = {IPL_REFLECTIONEFFECTTYPE_PARAMETRIC,
                                                  IPL_REFLECTIONEFFECTTYPE_HYBRID,
                                                  IPL_REFLECTIONEFFECTTYPE_CONVOLUTION};
    const char*                   typeNames[3] = {"parametric", "hybrid", "convolution"};
    for (int t = 0; t < 3; t++)
    {
        float measured[2]{};
        float simulated[2]{};
        for (int k = 0; k < 2; k++)
        {
            Mixer      m;
            Simulation sim;
            const int  frame = testFrame();
            if (!m.create(testRate, frame, "") || !sim.create(testRate, frame, types[t], 1, 2.f, 4096))
            {
                res.check("reverb (no Steam Audio)", false);
                return;
            }
            m.setReverb(types[t], 1, 2.f);
            Mesh            room;
            const glm::vec3 half = rooms[k].size * 0.5f * upm;
            room.addBox(-half, half, true, SurfaceMaterial::Stone, upm);
            sim.buildSceneNow(ZA_MOVE(room));
            SimSettings ss;
            ss.reverb   = true;
            ss.rays     = 4096;
            ss.bounces  = 32;
            ss.duration = 2.f;
            ss.order    = 1;
            sim.runReflectionsNow(lc, ss);
            IPLReflectionEffectParams p{};
            if (!sim.reflections(p))
            {
                res.check("reverb (no simulation)", false);
                return;
            }
            simulated[k]       = p.reverbTimes[1];
            Features f         = baseFeatures();
            f.reverb           = 1.f;
            const glm::vec3 at = lis.fwd * upm; // 1 m ahead
            const Render out = renderVoice(m, snd.cache(), lis, f, &p, 3.f, [&](double, VoiceInput& in) { in.pos = at; });
            writeWav((za::String{"reverb_"} + typeNames[t] + "_" + rooms[k].name).cStr(), out);
            const int from = testRate / 50; // (after the dry click: 20 ms)
            measured[k]    = rt60(out, from);
            // The wet energy after 20 ms against the dry click's (its first 5 ms).
            // The energy after the dry click (its first 5 ms) in three windows, against the click's.
            double dry = 0, early = 0, mid = 0, late = 0;
            for (int i = 0; i < static_cast<int>(out.l.size()); i++)
            {
                const double e = static_cast<double>(out.l[i]) * out.l[i] + static_cast<double>(out.r[i]) * out.r[i];
                const double t = static_cast<double>(i) / testRate;
                (t < 0.005 ? dry : t < 0.1 ? early : t < 0.5 ? mid : late) += e;
            }
            const auto rel = [&](double e) { return 10.0 * za::log10(za::max(e, 1e-9) / za::max(dry, 1e-9)); };
            Con_Printf(
                "snd_test reverb %s %s (%.0f x %.0f x %.0f m): simulated RT60 %.2f %.2f %.2f s, measured %.2f s; "
                "energy after the click, 5-100 ms %+.1f dB, 0.1-0.5 s %+.1f dB, 0.5-3 s %+.1f dB\n",
                typeNames[t],
                rooms[k].name,
                rooms[k].size.x,
                rooms[k].size.y,
                rooms[k].size.z,
                p.reverbTimes[0],
                p.reverbTimes[1],
                p.reverbTimes[2],
                measured[k],
                rel(early),
                rel(mid),
                rel(late));
        }
        char name[96];
        q_snprintf(name, sizeof name, "reverb %s: the hall rings longer than the small room (x2)", typeNames[t]);
        // (Convolution has no decay times of its own: the measured one only.)
        const bool simulatedOk = types[t] == IPL_REFLECTIONEFFECTTYPE_CONVOLUTION || simulated[1] > 2.f * simulated[0];
        res.check(name, simulatedOk && measured[1] > 2.f * za::max(measured[0], 0.01f));
    }
}

// The reverb's left and right: a room with a wall 1 m to the listener's right (the others 4-9 m away). The reverb is
// listener-centred (the same whatever a sound's direction), so its balance is the room's round the head: its first 50
// ms (the near wall's echo; the voice itself silent) louder in the right ear; with the listener turned (the wall
// behind, on the left, ahead), balanced, in the left, balanced. (Later on the reverb is diffuse: balanced but for the
// HRTF's own lean, its ambisonic decode a little louder on the right at 2-8 kHz.)
void testReverbSide(Result& res)
{
    const float upm = units::perMetre;
    const Sound snd = makeSound(testRate, false, click);
    float       side[4]{};
    for (int turn = 0; turn < 4; turn++)
    {
        // Facing +x (the wall on the right), +y (behind), -x (on the left), -y (ahead).
        Listener    lis = centred();
        const float yaw = static_cast<float>(turn) * 3.14159265f * 0.5f;
        lis.fwd         = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
        lis.right       = glm::vec3{za::sin(yaw), -za::cos(yaw), 0.f};
        Mixer      m;
        Simulation sim;
        const int  frame = testFrame();
        if (!m.create(testRate, frame, "") ||
            !sim.create(testRate, frame, IPL_REFLECTIONEFFECTTYPE_CONVOLUTION, 1, 1.f, 4096))
        {
            res.check("reverb side (no Steam Audio)", false);
            return;
        }
        m.setReverb(IPL_REFLECTIONEFFECTTYPE_CONVOLUTION, 1, 1.f);
        Mesh room;
        room.addBox(glm::vec3{-5.f, -1.f, -1.5f} * upm, glm::vec3{5.f, 9.f, 1.5f} * upm, true, SurfaceMaterial::Stone, upm);
        sim.buildSceneNow(ZA_MOVE(room));
        SimSettings ss;
        ss.reverb   = true;
        ss.rays     = 4096;
        ss.bounces  = 16;
        ss.duration = 1.f;
        ss.order    = 1;
        sim.runReflectionsNow(coordinates(lis.pos, lis.fwd, lis.right, lis.up, upm), ss);
        IPLReflectionEffectParams p{};
        if (!sim.reflections(p))
        {
            res.check("reverb side (no simulation)", false);
            return;
        }
        Features f         = baseFeatures();
        f.reverb           = 1.f;
        f.hrtfGain         = 0.f; // (the reverb alone)
        const glm::vec3 at = lis.fwd * upm;
        const Render out = renderVoice(m, snd.cache(), lis, f, &p, 0.2f, [&](double, VoiceInput& in) { in.pos = at; });
        double       el  = 0.0;
        double       er  = 0.0;
        for (int i = 0; i < testRate / 20; i++)
        {
            el += static_cast<double>(out.l[i]) * out.l[i];
            er += static_cast<double>(out.r[i]) * out.r[i];
        }
        side[turn] = static_cast<float>(10.0 * za::log10(za::max(er, 1e-9) / za::max(el, 1e-9)));
    }
    Con_Printf(
        "snd_test reverb side: the reverb's first 50 ms, right minus left, with a wall 1 m to the right %+.1f dB, "
        "behind %+.1f, to the left %+.1f, ahead %+.1f\n",
        side[0],
        side[1],
        side[2],
        side[3]);
    // (Steam Audio's first-order listener-centred reverb leans only a little: about +-0.5 dB.)
    res.check("reverb side: leans to the near wall (the wall right against left > 0.5 dB, behind and ahead within 1 dB)",
              side[0] > 0.f && side[2] < 0.f && side[0] - side[2] > 0.5f && za::abs(side[1]) < 1.f &&
                  za::abs(side[3]) < 1.f);
}

// The reverb at half the mix's rate (vr_snd_reverb_half: Mixer::setReverb's div 2, its simulation at 22 kHz) against
// the full rate's, both through the half rate's own filter (HalfBand: what both have), a click in the small room and
// the hall: its energy in three windows and its decay alike (the response is the simulation's noise either way:
// alike, not equal), and its cost.
void testReverbHalf(Result& res)
{
    const float               upm        = units::perMetre;
    const Listener            lis        = centred();
    const Sound               snd        = makeSound(testRate * 4, false, click);
    const IPLCoordinateSpace3 lc         = coordinates(lis.pos, lis.fwd, lis.right, lis.up, upm);
    const glm::vec3           sizes[2]   = {{3.f, 3.f, 2.5f}, {30.f, 20.f, 12.f}};
    const char*               names[2]   = {"small", "hall"};
    float                     worst      = 0.f;
    float                     worstDecay = 0.f;
    double                    ms[2]{};
    for (int k = 0; k < 2; k++)
    {
        float windows[2][3]{};
        float decay[2]{};
        for (int d = 0; d < 2; d++)
        {
            const int  div = d + 1;
            Mixer      m;
            Simulation sim;
            const int  frame = testFrame();
            if (!m.create(testRate, frame, ""))
            {
                res.check("reverb half (no Steam Audio)", false);
                return;
            }
            m.setReverb(IPL_REFLECTIONEFFECTTYPE_CONVOLUTION, 1, 2.f, div);
            if (m.reverbDivisor() != div)
            {
                res.check("reverb half (no reverb at its rate)", false);
                return;
            }
            if (!sim.create(testRate / div, frame / div, IPL_REFLECTIONEFFECTTYPE_CONVOLUTION, 1, 2.f, 4096))
            {
                res.check("reverb half (no simulation at its rate)", false);
                return;
            }
            Mesh            room;
            const glm::vec3 half = sizes[k] * 0.5f * upm;
            room.addBox(-half, half, true, SurfaceMaterial::Stone, upm);
            sim.buildSceneNow(ZA_MOVE(room));
            SimSettings ss;
            ss.reverb   = true;
            ss.rays     = 4096;
            ss.bounces  = 32;
            ss.duration = 2.f;
            ss.order    = 1;
            sim.runReflectionsNow(lc, ss);
            IPLReflectionEffectParams p{};
            if (!sim.reflections(p))
            {
                res.check("reverb half (no simulation)", false);
                return;
            }
            Features f         = baseFeatures();
            f.reverb           = 1.f;
            f.hrtfGain         = 0.f; // (the reverb alone)
            const glm::vec3 at = lis.fwd * upm;
            const double    t0 = Sys_DoubleTime();
            Render out = renderVoice(m, snd.cache(), lis, f, &p, 3.f, [&](double, VoiceInput& in) { in.pos = at; });
            ms[d] += (Sys_DoubleTime() - t0) * 1000.0;
            for (za::Vector<float>* ear : {&out.l, &out.r})
            {
                HalfBand          down, up;
                za::Vector<float> low(ear->size() / 2, 0.f);
                const int         n = static_cast<int>(low.size());
                down.decimate(ear->data(), low.data(), 2 * n);
                up.interpolate(low.data(), ear->data(), n);
            }
            writeWav((za::String{"reverb_half"} + (div == 2 ? "_on_" : "_off_") + names[k]).cStr(), out);
            decay[d] = rt60(out, testRate / 50);
            double e[3]{};
            for (int i = 0; i < static_cast<int>(out.l.size()); i++)
            {
                const double t = static_cast<double>(i) / testRate;
                e[t < 0.1   ? 0
                  : t < 0.5 ? 1
                            : 2] += static_cast<double>(out.l[i]) * out.l[i] + static_cast<double>(out.r[i]) * out.r[i];
            }
            for (int w = 0; w < 3; w++)
            {
                windows[d][w] = db(e[w] / static_cast<double>(out.l.size()));
            }
        }
        for (int w = 0; w < 3; w++)
        {
            if (windows[0][w] > -100.f) // (the small room's tail: rung out, numbers' noise)
            {
                worst = za::max(worst, za::abs(windows[1][w] - windows[0][w]));
            }
        }
        const float rel = za::abs(decay[1] - decay[0]) / za::max(decay[0], 0.01f);
        worstDecay      = za::max(worstDecay, rel);
        Con_Printf(
            "snd_test reverb half %s: energy 0-0.1 s %.1f / %.1f dB, 0.1-0.5 s %.1f / %.1f, 0.5-3 s %.1f / %.1f "
            "(full rate / half); RT60 %.2f / %.2f s\n",
            names[k],
            windows[0][0],
            windows[1][0],
            windows[0][1],
            windows[1][1],
            windows[0][2],
            windows[1][2],
            decay[0],
            decay[1]);
    }
    Con_Printf(
        "snd_test reverb half: worst energy difference %.2f dB, worst decay difference %.0f%%; render %.0f / %.0f ms "
        "(full rate / half: the two rooms' 3 s each)\n",
        worst,
        worstDecay * 100.f,
        ms[0],
        ms[1]);
    res.check("reverb half: as loud as the full rate's in every window (within 1.5 dB) and as long (RT60 within 20%)",
              worst < 1.5f && worstDecay < 0.2f);
    // (The render's time is only shown: a voice's and the pool's share in it, a busy machine's noise; vr_snd_bench's
    // reverb_conv is the measure.)
}

void testDoppler(Result& res)
{
    Mixer m;
    if (!m.create(testRate, testFrame(), ""))
    {
        res.check("doppler (no Steam Audio)", false);
        return;
    }
    const float    upm     = units::perMetre;
    const Sound    snd     = makeSound(441, true, sine1k); // (ten periods: loops seamlessly)
    const Listener lis     = centred();
    const float    speed   = 1000.f; // units/s: a rocket
    const float    seconds = 3.f;
    const auto     run     = [&](float scale, double& coming, double& going)
    {
        Features f       = baseFeatures();
        f.doppler        = scale;
        const Render out = renderVoice(m,
                                       snd.cache(),
                                       lis,
                                       f,
                                       nullptr,
                                       seconds,
                                       [&](double t, VoiceInput& in)
        {
            const float x = -1500.f + speed * static_cast<float>(t);
            in.pos        = glm::vec3{x, -1.f * upm, 0.f};
            in.vel        = glm::vec3{speed, 0.f, 0.f};
        });
        if (scale > 0.f)
        {
            writeWav("doppler", out);
        }
        coming = pitch(out.l, testRate / 5, testRate / 3);
        going  = pitch(out.l, static_cast<int>(out.l.size()) - testRate / 2, testRate / 3);
    };
    double coming = 0, going = 0, coming0 = 0, going0 = 0;
    run(1.f, coming, going);
    run(0.f, coming0, going0);
    const double c            = 343.0 * upm;
    const double expectComing = 1000.0 * c / (c - speed * 0.99);
    const double expectGoing  = 1000.0 * c / (c + speed * 0.99);
    Con_Printf(
        "snd_test doppler: %.0f units/s (%.1f m/s): coming %.1f Hz (expected %.1f), going %.1f Hz (expected %.1f); "
        "off: %.1f, %.1f Hz\n",
        speed,
        speed / upm,
        coming,
        expectComing,
        going,
        expectGoing,
        coming0,
        going0);
    res.check("doppler: higher coming, lower going (within 2%)",
              za::abs(coming / expectComing - 1.0) < 0.02 && za::abs(going / expectGoing - 1.0) < 0.02);
    res.check("doppler: off leaves the pitch (within 0.5%)",
              za::abs(coming0 / 1000.0 - 1.0) < 0.005 && za::abs(going0 / 1000.0 - 1.0) < 0.005);
}

void testNearField(Result& res)
{
    Mixer m;
    if (!m.create(testRate, testFrame(), ""))
    {
        res.check("nearfield (no Steam Audio)", false);
        return;
    }
    const float    upm = units::perMetre;
    const Sound    snd = makeSound(testRate, true, noise);
    const Listener lis = centred();
    const auto     ild = [&](float metres, float strength)
    {
        Features f           = baseFeatures();
        f.nearfield          = strength;
        const glm::vec3 at   = lis.right * (metres * upm);
        const Render    out  = renderVoice(m, snd.cache(), lis, f, nullptr, 0.5f, [&](double, VoiceInput& in) {
            in.pos = at;
        });
        const int       from = testRate / 10;
        const Levels lv = measure(out.l.data() + from, out.r.data() + from, static_cast<int>(out.l.size()) - from, testRate);
        return lv.right - lv.left;
    };
    const float strength = za::max(0.25f, za::clamp(vr_snd_nearfield.value, 0.f, 2.f));
    const float nearOn   = ild(0.2f, strength);
    const float farOn    = ild(2.f, strength);
    const float nearOff  = ild(0.2f, 0.f);
    Con_Printf("snd_test nearfield: ILD at 0.2 m %+.1f dB (near field off: %+.1f), at 2 m %+.1f dB\n", nearOn, nearOff, farOn);
    res.check("nearfield: a sound at the ear has a larger ILD than at 2 m (> 4 dB more)", nearOn - farOn > 4.f);
    res.check("nearfield: off, the same ILD near and far (within 1.5 dB)", za::abs(nearOff - farOn) < 1.5f);

    // A noise one block long, looped, 0.2 m off with Quake's panning: its blocks differ by the near field's gains
    // alone. Four blocks half to the right, then four half to the left.
    const int   n     = m.frameSize();
    const Sound block = makeSound(n, true, noise);
    Features    f     = baseFeatures();
    f.hrtf            = false;
    f.nearfield       = 2.f;
    const Sound hush  = makeSound(n, true, [](int, unsigned&) { return 0.f; });
    (void)renderVoice(m, hush.cache(), lis, f, nullptr, 0.05f, [](double, VoiceInput&) {}); // (the last voice's fade out)
    const Render out = renderVoice(m,
                                   block.cache(),
                                   lis,
                                   f,
                                   nullptr,
                                   (8.f * n - 1.f) / testRate,
                                   [&](double t, VoiceInput& in)
    {
        const float side = t < 3.5 * n / testRate ? 0.5f : -0.5f;
        in.pos           = (lis.fwd * 0.866f + lis.right * side) * (0.2f * upm);
    });
    // (samples of block `b` from its start against the same of block `settled`, dB)
    const auto against = [&](const za::Vector<float>& ear, int b, int settled, int samples)
    {
        double x = 0.0;
        double y = 0.0;
        for (int i = 0; i < samples; i++)
        {
            x += static_cast<double>(ear[b * n + i]) * ear[b * n + i];
            y += static_cast<double>(ear[settled * n + i]) * ear[settled * n + i];
        }
        return static_cast<float>(10.0 * za::log10(za::max(x, 1e-9) / za::max(y, 1e-9)));
    };
    const float firstL = against(out.l, 0, 2, n);
    const float firstR = against(out.r, 0, 2, n);
    const float turnL  = against(out.l, 4, 6, n / 8);
    const float turnR  = against(out.r, 4, 6, n / 8);
    Con_Printf(
        "snd_test nearfield: the first block against a settled one: left %+.1f, right %+.1f dB; changing sides, the "
        "start of the block: the ear it comes to %+.1f, the one it leaves %+.1f dB\n",
        firstL,
        firstR,
        turnL,
        turnR);
    res.check("nearfield: a new sound's first block at its ears' levels (within 0.5 dB)",
              za::abs(firstL) < 0.5f && za::abs(firstR) < 0.5f);
    res.check("nearfield: changing sides, each ear goes on from its own level (6 dB or more to go)",
              turnL < -6.f && turnR > 6.f);
}

// The map the tests in one use (nullptr: no map, or no sound).
static qmodel_t* soundingWorld()
{
    return cls.state == ca_connected && shm ? cl.worldmodel : nullptr;
}

// In a map: how loud a sound is by its distance from the head, Quake's panning (as vr_snd_spatial 0 mixes it) against
// the spatial mix (the settings' HRTF, occlusion from this map's own scene, the air, the near field; no reverb), each
// in dB against the sound itself. The sounds in sight of the head (the world's line of sight), round it, at three
// heights: the head's, a monster's origin (24 units over the floor), on the floor (2 units over it: an item) and half a
// unit into it (a prop's contact as it knocks: hidden by the floor, 21 dB under Quake, till outOfSolid). The author
// found sounds 5-10 m away too quiet (NOTES.md vrfiringrange_2026-10-01_00-29-12).
void testDistance(Result& res)
{
    qmodel_t* const world = soundingWorld();
    if (!world)
    {
        Con_Printf("snd_test distance: skipped (needs a map and sound)\n");
        return;
    }
    Mixer      m;
    Simulation sim;
    const int  frame = testFrame();
    if (!m.create(testRate, frame, "") || !sim.create(testRate, frame, IPL_REFLECTIONEFFECTTYPE_PARAMETRIC, 1, 1.f, 1024))
    {
        res.check("distance (no Steam Audio)", false);
        return;
    }
    Features f      = featuresFromCvars();
    f.reverb        = 0.f;
    f.doppler       = 0.f;
    const float upm = f.unitsPerMetre;
    Mesh        mesh;
    appendBrushModel(world, mesh, upm);
    sim.buildSceneNow(ZA_MOVE(mesh));
    Listener lis;
    lis.pos                      = geom::vec(listener_origin);
    lis.fwd                      = geom::vec(listener_forward);
    lis.right                    = geom::vec(listener_right);
    lis.up                       = geom::vec(listener_up);
    const IPLCoordinateSpace3 lc = coordinates(lis.pos, lis.fwd, lis.right, lis.up, upm);
    SimSettings               ss;
    ss.occlusion        = f.occlusion > 0.f;
    ss.occlusionSamples = static_cast<int>(vr_snd_occlusion_samples.value);
    ss.occlusionRadius  = za::clamp(vr_snd_occlusion_radius.value, 0.05f, 4.f);
    ss.air              = f.air;

    const Sound snd    = makeSound(testRate, true, noise);
    const float monoDb = [&]
    {
        double       s = 0;
        const short* d = reinterpret_cast<const short*>(snd.cache()->data);
        for (int i = 0; i < testRate; i++)
        {
            s += static_cast<double>(d[i]) * d[i];
        }
        return db(s / testRate);
    }();
    const auto clear = [&](const glm::vec3& a, const glm::vec3& b)
    {
        trace_t trace;
        ZA_MEMSET(&trace, 0, sizeof trace);
        trace.fraction = 1.f;
        vec3_t from{a.x, a.y, a.z};
        vec3_t to{b.x, b.y, b.z};
        SV_RecursiveHullCheck(world->hulls, 0, 0.f, 1.f, from, to, &trace);
        return trace.fraction >= 1.f && !trace.allsolid && !trace.startsolid;
    };
    const float distances[] = {1.f, 2.f, 3.f, 5.f, 7.f, 10.f, 15.f, 20.f};
    const char* heights[]   = {"head", "monster", "floor", "contact"};
    const float distMult    = 1.f / 1000.f; // ATTN_NORM
    Con_Printf(
        "snd_test distance: from %.0f %.0f %.0f, %.2f units a metre; dB against the sound, Quake's panning | the "
        "spatial mix (without occlusion) | occlusion, the air's highs\n",
        lis.pos.x,
        lis.pos.y,
        lis.pos.z,
        upm);
    // The setting's own boost: vr_snd_hrtf_gain 1.25 is as loud as Quake's panning, all round (vr_cvars.inc); the
    // shipped 2 (his, 37ecbacef 2026-10-16: sounds 5-10 m away were too quiet) is 4.1 dB over it on purpose. The check
    // is the spatial mix's level by distance against Quake's, less that boost (redmenu 2026-12-02).
    constexpr float evenGain = 1.25f;
    const float     boostDb  = 20.f * za::log10(za::max(f.hrtfGain, 1e-3f) / evenGain);
    Con_Printf("snd_test distance: vr_snd_hrtf_gain %.2f: %+.1f dB over Quake's level on purpose\n", f.hrtfGain, boostDb);
    float worst = 0.f;
    for (int h = 0; h < 4; h++)
    {
        for (const float d : distances)
        {
            constexpr int      around = 36;
            Simulation::Source src[around]{};
            glm::vec3          at[around];
            int                n = 0;
            for (int k = 0; k < around; k++)
            {
                const float a = static_cast<float>(k) * 2.f * 3.14159265f / around;
                glm::vec3   p = lis.pos + d * upm * (za::cos(a) * lis.fwd + za::sin(a) * lis.right);
                if (h > 0)
                {
                    // Down to the floor under it.
                    trace_t trace;
                    ZA_MEMSET(&trace, 0, sizeof trace);
                    trace.fraction = 1.f;
                    vec3_t from{p.x, p.y, p.z};
                    vec3_t to{p.x, p.y, p.z - 512.f};
                    SV_RecursiveHullCheck(world->hulls, 0, 0.f, 1.f, from, to, &trace);
                    if (trace.fraction >= 1.f || trace.startsolid)
                    {
                        continue;
                    }
                    p.z = trace.endpos[2] + (h == 1 ? 24.f : h == 2 ? 2.f : -0.5f);
                }
                if (!clear(lis.pos, h == 3 ? p + glm::vec3{0.f, 0.f, 1.f} : p) ||
                    za::abs(glm::length(p - lis.pos) / upm - d) > 0.5f * d)
                {
                    continue;
                }
                at[n]         = p;
                src[n].active = true;
                src[n].serial = 1;
                src[n].pos    = toSteam(outOfSolid(p, lis.pos), upm); // (as the game places it)
                n++;
            }
            if (n == 0)
            {
                Con_Printf("snd_test distance: %4.0f m, %-7s: no place in sight\n", d, heights[h]);
                continue;
            }
            sim.runDirectNow(lc, src, n, ss);
            double quake = 0, spatial = 0, open = 0, occ = 0, air = 0;
            int    guessed = 0; // hidden by the world's line of sight (the stand-in till the first result)
            for (int k = 0; k < n; k++)
            {
                const glm::vec3 dir   = glm::normalize(at[k] - lis.pos);
                const float     dot   = glm::dot(dir, lis.right);
                const float     scale = za::max(0.f, 1.f - glm::length(at[k] - lis.pos) * distMult);
                const float     power = 0.5f * ((1.f - dot) * (1.f - dot) + (1.f + dot) * (1.f + dot)) * scale * scale;
                quake += 10.0 * za::log10(za::max(power, 1e-12f));
                DirectResult dr;
                const bool   have = sim.direct(k, 1, dr);
                for (int withOcclusion = 1; withOcclusion >= 0; withOcclusion--)
                {
                    Features fk       = f;
                    fk.occlusion      = withOcclusion ? f.occlusion : 0.f;
                    const Render out  = renderVoice(m,
                                                    snd.cache(),
                                                    lis,
                                                    fk,
                                                    nullptr,
                                                    0.25f,
                                                    [&](double, VoiceInput& in)
                    {
                        in.pos       = at[k];
                        in.gain      = scale;
                        in.hasDirect = have;
                        in.direct    = dr;
                    });
                    const int    from = testRate / 20;
                    const Levels lv   = measure(out.l.data() + from,
                                                out.r.data() + from,
                                                static_cast<int>(out.l.size()) - from,
                                                testRate);
                    (withOcclusion ? spatial : open) += lv.rms - monoDb;
                }
                guessed += clear(lis.pos, outOfSolid(at[k], lis.pos)) ? 0 : 1;
                occ += have ? dr.occlusion : 1.f;
                air += have ? dr.air[2] : 1.f;
            }
            quake /= n;
            spatial /= n;
            open /= n;
            Con_Printf(
                "snd_test distance: %4.0f m, %-7s (%2d places): Quake %+6.1f dB | spatial %+6.1f dB (%+6.1f) | "
                "occlusion %.2f, air %.2f, %d hidden by the stand-in; spatial - Quake %+5.1f dB\n",
                d,
                heights[h],
                n,
                quake,
                spatial,
                open,
                occ / n,
                air / n,
                guessed,
                spatial - quake);
            worst = za::max(worst, static_cast<float>(za::abs(spatial - quake - boostDb)));
        }
    }
    res.check("distance: in sight, as loud as Quake's mix (within 3 dB, less vr_snd_hrtf_gain's boost; a contact too)",
              worst < 3.f);
}

// In a map: a sound sent from right on a wall, the floor or a door (or a little into it) against the same sound 8 units
// off the face, in sight of the head: as loud (a kick's from its contact was 10 dB down). Then a sound on the far side
// of a thin wall: still there, not brought through to the head's side. And what outOfSolid costs a sound.
void testWalls(Result& res)
{
    qmodel_t* const world = soundingWorld();
    if (!world)
    {
        Con_Printf("snd_test walls: skipped (needs a map and sound)\n");
        return;
    }
    Mixer      m;
    Simulation sim;
    const int  frame = testFrame();
    if (!m.create(testRate, frame, "") || !sim.create(testRate, frame, IPL_REFLECTIONEFFECTTYPE_PARAMETRIC, 1, 1.f, 1024))
    {
        res.check("walls (no Steam Audio)", false);
        return;
    }
    Features f      = featuresFromCvars();
    f.reverb        = 0.f;
    f.doppler       = 0.f;
    const float upm = f.unitsPerMetre;
    Listener    lis;
    lis.pos                      = geom::vec(listener_origin);
    lis.fwd                      = geom::vec(listener_forward);
    lis.right                    = geom::vec(listener_right);
    lis.up                       = geom::vec(listener_up);
    const IPLCoordinateSpace3 lc = coordinates(lis.pos, lis.fwd, lis.right, lis.up, upm);
    SimSettings               ss;
    ss.occlusion        = f.occlusion > 0.f;
    ss.occlusionSamples = static_cast<int>(vr_snd_occlusion_samples.value);
    ss.occlusionRadius  = za::clamp(vr_snd_occlusion_radius.value, 0.05f, 4.f);
    ss.air              = f.air;
    Mesh mesh;
    appendBrushModel(world, mesh, upm);
    sim.buildSceneNow(ZA_MOVE(mesh));
    trackBrushEntities(sim, upm);
    const Simulation::Source none;
    sim.update(lc, &none, 0, SimSettings{}, 0.0); // (the doors placed: nothing runs)

    constexpr float off = 8.f; // units off the face: the sound each is measured against
    enum Sender
    {
        Blow,
        Puff,
        Knock,
        Hold,
        Item,
        Door,
        Senders
    };
    constexpr const char* names[Senders] = {
        "a blow, on the wall",
        "a shot's puff, 4 back off the wall",
        "a prop's knock, 0.5 into the wall",
        "a hand's hold, 2 into the wall",
        "an item, 1 over the floor",
        "a blow on a door or a lift",
    };
    struct Place
    {
        glm::vec3 at, ref;
    };
    za::Vector<Place> places[Senders];
    int               thin = 0, leaks = 0;
    const auto        clear = [](const glm::vec3& a, const glm::vec3& b)
    {
        const trace_t tr = worldtrace::world(a, b);
        return tr.fraction >= 1.f && !tr.startsolid && !tr.allsolid;
    };
    const auto solid = [world](const glm::vec3& p)
    {
        vec3_t v{p.x, p.y, p.z};
        return Mod_PointInLeaf(v, world)->contents == CONTENTS_SOLID;
    };
    const auto add = [&](Sender s, const glm::vec3& at, const glm::vec3& ref)
    {
        if (places[s].size() < Simulation::maxSources / 2 && clear(lis.pos, ref))
        {
            places[s].pushBack(Place{at, ref});
        }
    };
    // (As the server sends it, in eighths of a unit: a trace's end, 1/32 off the face, lands right on it.)
    const auto      sent      = [](const glm::vec3& p) { return glm::round(p * 8.f) / 8.f; };
    constexpr int   around    = 72;
    constexpr float pitches[] = {0.f, -0.3f, 0.25f};
    for (int k = 0; k < around * 3; k++)
    {
        const float a = static_cast<float>(k % around) * 2.f * 3.14159265f / around;
        const glm::vec3 dir = glm::normalize(za::cos(a) * lis.fwd + za::sin(a) * lis.right + pitches[k / around] * lis.up);
        int           ent = 0;
        const trace_t tr  = worldtrace::world(lis.pos, lis.pos + dir * 800.f, true, false, 0, 0, &ent);
        if (tr.fraction >= 1.f || tr.startsolid || tr.fraction * 800.f < 40.f)
        {
            continue;
        }
        const glm::vec3 at  = worldtrace::endPos(tr);
        const glm::vec3 n   = worldtrace::normal(tr);
        const glm::vec3 ref = at + n * off;
        if (ent > 0)
        {
            add(Door, sent(at), ref);
            continue;
        }
        if (n.z > 0.7f)
        {
            add(Item, at + n, ref);
            continue;
        }
        add(Blow, sent(at), ref);
        add(Puff, at - dir * 4.f, ref);
        add(Knock, at - n * 0.5f, ref);
        add(Hold, at - n * 2.f, ref);
        // The wall's far face, when it is thin: a sound a little into it and a little out of it.
        float through = 1.f;
        while (through < 24.f && solid(at - n * through))
        {
            through += 0.25f;
        }
        const glm::vec3 beyond = at - n * (through + off + 4.f);
        if (through < 3.f || through >= 24.f || !clear(at - n * (through + 0.5f), beyond) || clear(lis.pos, beyond))
        {
            continue;
        }
        constexpr float outs[] = {-0.75f, 0.5f};
        for (const float out : outs)
        {
            const glm::vec3 to = outOfSolid(at - n * (through + out), lis.pos);
            thin++;
            if (!clear(to, beyond))
            {
                leaks++;
                if (leaks <= 4)
                {
                    Con_Printf("snd_test walls: a wall %.1f thick: a sound %.2f past its far face is moved %.1f units\n",
                               through,
                               out,
                               glm::length(to - (at - n * (through + out))));
                }
            }
        }
    }

    const Sound snd     = makeSound(testRate, true, noise);
    int         kinds   = 0;
    bool        allGood = true;
    for (int s = 0; s < Senders; s++)
    {
        const int n = static_cast<int>(places[s].size());
        if (n == 0)
        {
            Con_Printf("snd_test walls: %s: no place in sight\n", names[s]);
            continue;
        }
        kinds++;
        za::Array<Simulation::Source, Simulation::maxSources> src{};
        for (int k = 0; k < n * 2; k++)
        {
            const Place& p = places[s][k / 2];
            src[k].active  = true;
            src[k].serial  = 1;
            src[k].pos     = toSteam(k % 2 == 0 ? outOfSolid(p.at, lis.pos) : p.ref, upm);
        }
        sim.runDirectNow(lc, src.data(), n * 2, ss);
        double sum   = 0;
        float  worst = 0.f;
        float  occ[2]{};
        for (int k = 0; k < n; k++)
        {
            float level[2]{};
            for (int side = 0; side < 2; side++)
            {
                DirectResult dr;
                const bool   have = sim.direct(k * 2 + side, 1, dr);
                occ[side] += have ? dr.occlusion : 1.f;
                const Render out  = renderVoice(m,
                                                snd.cache(),
                                                lis,
                                                f,
                                                nullptr,
                                                0.25f,
                                                [&](double, VoiceInput& in)
                {
                    in.pos       = places[s][k].at;
                    in.gain      = 1.f;
                    in.hasDirect = have;
                    in.direct    = dr;
                });
                const int    from = testRate / 20;
                const Levels lv = measure(out.l.data() + from, out.r.data() + from, static_cast<int>(out.l.size()) - from, testRate);
                level[side] = lv.rms;
            }
            const float d = level[0] - level[1];
            sum += d;
            worst = za::abs(d) > za::abs(worst) ? d : worst;
        }
        const double mean = sum / n;
        Con_Printf("snd_test walls: %s (%d places): %+.1f dB, the farthest off %+.1f; open %.2f, %.2f 8 off\n",
                   names[s],
                   n,
                   mean,
                   worst,
                   occ[0] / static_cast<float>(n),
                   occ[1] / static_cast<float>(n));
        allGood = allGood && za::abs(mean) < 1.0;
    }
    res.check(va("walls: %d kinds of senders on a surface as loud as 8 units off it (within 1 dB)", kinds),
              kinds > 0 && allGood);
    Con_Printf("snd_test walls: %d sounds on a thin wall's far face, %d brought through it\n", thin, leaks);
    res.check("walls: none brought through a thin wall", leaks == 0);

    // The cost a sound: in the open (the head's own place), on a wall and in one.
    const auto cost = [&](const glm::vec3& at)
    {
        constexpr int runs  = 20000;
        const double  start = Sys_DoubleTime();
        float         sink  = 0.f;
        for (int k = 0; k < runs; k++)
        {
            sink += outOfSolid(at, lis.pos).x;
        }
        const double each = (Sys_DoubleTime() - start) * 1e9 / runs;
        return sink == 12345.f ? 0.0 : each; // (sink: kept, so that the calls are)
    };
    Con_Printf("snd_test walls: outOfSolid takes %.0f ns in the open, %.0f on a wall, %.0f in one\n",
               cost(lis.pos),
               places[Blow].empty() ? 0.0 : cost(places[Blow][0].at),
               places[Knock].empty() ? 0.0 : cost(places[Knock][0].at));
}

void testHands(Result& res)
{
    const hands::State& hs = hands::current();
    if (!hs.valid || !VR_IsActive() || cl.viewentity <= 0 || !shm)
    {
        Con_Printf("snd_test hands: skipped (needs a map, VR and sound)\n");
        return;
    }
    for (int k = 0; k < 4; k++)
    {
        // The weapon channels (1, 5: from the muzzle), then the hands' own (SND_CHAN_HAND, SND_CHAN_HAND2: from the hand).
        const int  h   = k % 2 == 0 ? HAND_MAIN : HAND_OFF;
        const bool own = k >= 2;
        channel_t  ch{};
        ch.entnum     = cl.viewentity;
        ch.entchannel = own ? (h == HAND_MAIN ? SND_CHAN_HAND : SND_CHAN_HAND2) : (h == HAND_MAIN ? 1 : 5);
        ch.master_vol = 255;
        ch.dist_mult  = 1.f / 1000.f;
        VectorCopy(listener_origin, ch.origin);
        const int       handled = VR_SndSpatialize(&ch);
        const glm::vec3 at{ch.origin[0], ch.origin[1], ch.origin[2]};
        const glm::vec3 hand = !own && hs.muzzleValid[h] ? hs.muzzle[h] : hs.pos[h];
        const glm::vec3 head{listener_origin[0], listener_origin[1], listener_origin[2]};
        const glm::vec3 right{listener_right[0], listener_right[1], listener_right[2]};
        const float     side = glm::dot(hand - head, right);
        Con_Printf(
            "snd_test hands: %s hand's channel %d: from %.0f %.0f %.0f (the hand %.1f units off it, %.1f from the "
            "head, %.1f to the right), left %d, right %d\n",
            h == HAND_MAIN ? "main" : "off",
            ch.entchannel,
            at.x,
            at.y,
            at.z,
            glm::length(at - hand),
            glm::length(at - head),
            side,
            ch.leftvol,
            ch.rightvol);
        const bool panned = za::abs(side) < 2.f || (side > 0.f) == (ch.rightvol > ch.leftvol);
        res.check(own ? (h == HAND_MAIN ? "hands: the main hand's own channel plays from the hand"
                                        : "hands: the off hand's own from it")
                      : (h == HAND_MAIN ? "hands: the main hand's weapon channel plays from it"
                                        : "hands: the off hand's from it"),
                  handled && glm::length(at - hand) < 0.5f && panned);
    }
}

} // namespace qvr::audio::testkit
