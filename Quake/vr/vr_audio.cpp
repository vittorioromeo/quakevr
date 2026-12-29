// vr_audio.cpp -- spatial audio over Quake's mixer; see vr_audio.hpp and docs/vr-port/archive/ROUND21.md, "Spatial audio
// (Steam Audio)".
//
// - The listener (S_Update, VR_SndListener): in VR, the head (hands::State: between the eyes, its angles), so the
//   panning, the ambient levels and the underwater filter (Ironwail's snd_waterfx, by the leaf the listener is in) go
//   by the head, not the body. Its velocity (Doppler) from its moves.
// - The hands' sounds (SND_Spatialize, VR_SndSpatialize): the player's weapon channels (QC VRGetGunChannel:
//   CHAN_WEAPON the main hand, CHAN_WEAPON2 the off hand) play from that hand's muzzle, not from the middle of the
//   head (vr_snd_hands), with Quake's panning too when the voices are off. Other entities' sounds follow their entity
//   while it moves (vr_snd_follow: the offset they started at kept; frozen once it stops being sent, jumps or changes
//   model; a loop only while it isn't sent: seen again, it is back at its entity), which gives them a velocity for the
//   Doppler.
// - Voices (S_PaintChannels, VR_SndPaint): each paint call, the channels are ranked by Quake's own loudness (master
//   volume by distance falloff) and the loudest vr_snd_voices take a voice (a channel keeps its voice: half again
//   louder to lose it). A voice reads the channel's samples itself (Doppler: at a changing rate, interpolated), and
//   keeps the channel's pos and end as Quake's would be, so that a channel can go back to Quake at any time. The
//   paint calls come in whole frames (VR_SndMixEnd rounds the mix-ahead down to a frame; a remainder is carried).
//   Voices render on the game's thread pool (one task a voice; summed in their order after), then the reverb.
// - Per voice: Steam Audio's direct effect (occlusion and transmission as a 3-band EQ, the air's absorption), the
//   binaural effect (HRTF; vr_snd_hrtf 0: Quake's panning), the near field (a source within a metre of the head: the
//   nearer ear louder and the farther one shadowed, by how much it is to the side), a send to the reverb.
// - The reverb: Steam Audio's reflections simulated from the listener (vr_audiosim.cpp), its effect on the sum of the
//   voices' sends, decoded binaurally with the head's orientation, vr_snd_reverb loud.
// - Quake's 11 kHz lowpass (sndspeed 11025): by default (vr_snd_fullband 1) the voices go round it (held out of the
//   paint buffer and added after it: VR_SndBypass), each reading its sound band-limited (VR_SndFullRun, made
//   as it is mixed; between samples windowed-sinc: VR_SndFullAt), not Quake's held samples, whose images would be hiss; their
//   reverb anti-aliased (renderVoices). With vr_snd_fullband 0 the voices' sum (and the reverb) is low-passed before it
//   joins Quake's paint buffer (AntiAlias): that lowpass keeps every fourth sample, which folded the
//   HRTF's highs into the lows.
// - The simulations (vr_audiosim.hpp): the map's scene built on the pool at each new map; doors and lifts moved in
//   it; the direct paths 30 times a second and the reverb every vr_snd_reverb_interval, each a pool task, their
//   results taken under a mutex.
// - Threads (the channels, snd_channels, and the mix's clock): the main thread's hooks run inside Ironwail's sound entry
//   points, after their S_MixJoin: VR_SndListener, VR_SndHandOf and VR_SndKeepStatics (S_Update), VR_SndSpatialize and
//   VR_SndStarted (S_StartSound), VR_SndStopAll (S_StopAllSounds), VR_SndHoldsSfx (S_ForgetGameSounds), VR_SndRebase
//   (S_RebaseSoundTime). The mixer's run inside S_Update_, on a pool worker while the screen draws (S_MixKick) or on
//   the main thread with no mix posted: VR_SndMixEnd, VR_SndPaint (and the voices' tasks it starts), VR_SndOwns,
//   VR_SndBus, VR_SndBypass, VR_SndShadow, VR_SndLimit, VR_SndCapture, VR_SndGameMix. Development builds check every
//   read of the channels by name (q_sound.h, S_MixCheckAt: on the main thread only with no mix posted).

#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "zone.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/Assert.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "vr_audiosim.hpp"
#include "vr_steamaudio.hpp"
#include "vr_geom.hpp"
#include "vr_audio.hpp"
#include "vr_alloccount.hpp"
#include "vr_audiobench.hpp"
#include "vr_drillsound.hpp"
#include "vr_flatplay.hpp"
#include "vr_gunsfx.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_snd.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_hands.hpp"
#include "vr_impacts.hpp"
#include "vr_jobs.hpp"
#include "vr_main.hpp"
#include "vr_physsound.hpp"
#include "vr_platform.h"
#include "vr_profile.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"

#include "Zancle/Algorithm/Copy.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/NthElement.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Log10.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "vr_audio_internal.hpp"
#include "glm/ext/vector_float2.hpp"
#include "vr_api_host.h"
#include "vr_api_content.h"
#include "vr_api_runtime.h"

#include "vr_simd.hpp" // (the filters four lanes at a time: SSE2 on x64, NEON on ARM)
#include "Zancle/Base/CpuRelax.hpp"
#include <stdio.h>

namespace qvr::audio
{
using namespace detail;


// ----------------------------------------------------------------------------
// Settings

Features featuresFromCvars()
{
    Features f;
    f.hrtf          = vr_snd_hrtf.value != 0.f;
    f.bilinear      = vr_snd_hrtf_interp.value != 0.f;
    f.hrtfGain      = za::clamp(vr_snd_hrtf_gain.value, 0.f, 4.f);
    f.occlusion     = za::clamp(vr_snd_occlusion.value, 0.f, 2.f);
    f.air           = vr_snd_air.value != 0.f;
    f.reverb        = za::clamp(vr_snd_reverb.value, 0.f, 2.f);
    f.reverbOwn     = za::clamp(vr_snd_reverb_own.value, 0.f, 1.f);
    f.doppler       = za::clamp(vr_snd_doppler.value, 0.f, 4.f);
    f.nearfield     = za::clamp(vr_snd_nearfield.value, 0.f, 2.f);
    f.unitsPerMetre = units::metresToUnits();
    f.rate          = VR_SndRate();
    f.fullBand      = VR_SndFullBand() >= 1;
    return f;
}

namespace
{

struct Quality
{
    IPLReflectionEffectType type;
    int                     order;
    float                   duration;
    int                     rays;
    int                     bounces;
};

// vr_snd_reverb_quality: 0 parametric (a feedback delay network driven by the simulated decay times: cheapest, no
// echoes), 1 convolution with 2 s of the simulated response, 2 convolution with 3 s from twice the rays and bounces.
// (Steam Audio's hybrid, convolution then parametric, measured no cheaper here than convolution for the one reverb,
// and its tail came out 13-20 dB quieter than either's: vr_snd_test reverb.)
Quality qualityPreset(int q)
{
    switch (za::clamp(q, 0, 2))
    {
        case 0:
            return {IPL_REFLECTIONEFFECTTYPE_PARAMETRIC, 1, 1.0f, 1024, 8};
        case 2:
            return {IPL_REFLECTIONEFFECTTYPE_CONVOLUTION, 1, 3.0f, 4096, 32};
        default:
            return {IPL_REFLECTIONEFFECTTYPE_CONVOLUTION, 1, 2.0f, 2048, 16};
    }
}

constexpr float speedOfSound = 343.f; // m/s

} // namespace

// ----------------------------------------------------------------------------
// Mixer

Mixer::~Mixer()
{
    destroy();
}

bool Mixer::create(int rate, int frameSize, const char* sofa)
{
    destroy();
    sa = steamaudio::api();
    if (!sa)
    {
        return false;
    }
    sampleRate = rate;
    frame      = frameSize;
    IPLAudioSettings as{rate, frameSize};
    IPLHRTFSettings  hs{};
    hs.type     = IPL_HRTFTYPE_DEFAULT;
    hs.volume   = 1.f;
    hs.normType = IPL_HRTFNORMTYPE_NONE;
    sofaLoaded  = false;
    za::Vector<IPLuint8> sofaBytes;
    if (sofa && *sofa)
    {
        // Read custom SOFA file once into memory so primary, lane, and reverb HRTFs avoid 9 redundant disk reads.
        if (FILE* fp = Sys_fopen(sofa, "rb"))
        {
            if (fseek(fp, 0, SEEK_END) == 0)
            {
                const long len = ftell(fp);
                if (len > 0 && len <= 64 * 1024 * 1024 && fseek(fp, 0, SEEK_SET) == 0)
                {
                    sofaBytes.resize(static_cast<za::SizeT>(len));
                    if (fread(sofaBytes.data(), 1, static_cast<za::SizeT>(len), fp) != static_cast<za::SizeT>(len))
                    {
                        sofaBytes.clear();
                    }
                }
            }
            fclose(fp);
        }
        IPLHRTFSettings custom = hs;
        custom.type            = IPL_HRTFTYPE_SOFA;
        if (!sofaBytes.empty())
        {
            custom.sofaData     = sofaBytes.data();
            custom.sofaDataSize = static_cast<int>(sofaBytes.size());
        }
        else
        {
            custom.sofaFileName = sofa;
        }
        if (sa->iplHRTFCreate(steamaudio::context(), &as, &custom, &hrtf) == IPL_STATUS_SUCCESS && hrtf)
        {
            sofaLoaded = true;
        }
        else
        {
            hrtf = nullptr;
        }
    }
    if (!hrtf && sa->iplHRTFCreate(steamaudio::context(), &as, &hs, &hrtf) != IPL_STATUS_SUCCESS)
    {
        hrtf = nullptr;
        return false;
    }
    // The lanes' HRTFs: copies of it (as many as the pool's threads, the caller's too, up to maxLanes).
    laneHrtfs[0]     = hrtf;
    lanes            = 1;
    const int wanted = za::clamp(jobs::workers() + 1, 1, maxLanes);
    while (lanes < wanted)
    {
        IPLHRTFSettings copy = hs;
        if (sofaLoaded)
        {
            copy.type = IPL_HRTFTYPE_SOFA;
            if (!sofaBytes.empty())
            {
                copy.sofaData     = sofaBytes.data();
                copy.sofaDataSize = static_cast<int>(sofaBytes.size());
            }
            else
            {
                copy.sofaFileName = sofa;
            }
        }
        IPLHRTF h = nullptr;
        if (sa->iplHRTFCreate(steamaudio::context(), &as, &copy, &h) != IPL_STATUS_SUCCESS || !h)
        {
            break;
        }
        laneHrtfs[lanes++] = h;
    }
    {
        IPLHRTFSettings copy = hs;
        if (sofaLoaded)
        {
            copy.type = IPL_HRTFTYPE_SOFA;
            if (!sofaBytes.empty())
            {
                copy.sofaData     = sofaBytes.data();
                copy.sofaDataSize = static_cast<int>(sofaBytes.size());
            }
            else
            {
                copy.sofaFileName = sofa;
            }
        }
        if (sa->iplHRTFCreate(steamaudio::context(), &as, &copy, &reverbHrtf) != IPL_STATUS_SUCCESS || !reverbHrtf)
        {
            reverbHrtf = nullptr;
            destroy();
            return false;
        }
    }
    for (Voice& v : voices)
    {
        IPLBinauralEffectSettings bs{hrtf};
        IPLDirectEffectSettings   ds{1};
        if (sa->iplBinauralEffectCreate(steamaudio::context(), &as, &bs, &v.binaural) != IPL_STATUS_SUCCESS ||
            sa->iplDirectEffectCreate(steamaudio::context(), &as, &ds, &v.direct) != IPL_STATUS_SUCCESS)
        {
            destroy();
            return false;
        }
        v.in0.clear();
        v.in0.resize(frame, 0.f);
        v.mid.clear();
        v.mid.resize(frame, 0.f);
        v.l.clear();
        v.l.resize(frame, 0.f);
        v.r.clear();
        v.r.resize(frame, 0.f);
        v.outL.clear();
        v.outL.resize(maxSamples, 0.f);
        v.outR.clear();
        v.outR.resize(maxSamples, 0.f);
        v.send.clear();
        v.send.resize(maxSamples, 0.f);
        v.active = false;
    }
    reverbOrder = -1;
    return true;
}

void Mixer::destroy()
{
    if (!sa)
    {
        return;
    }
    for (Voice& v : voices)
    {
        if (v.binaural)
        {
            sa->iplBinauralEffectRelease(&v.binaural);
        }
        if (v.direct)
        {
            sa->iplDirectEffectRelease(&v.direct);
        }
        v = Voice{};
    }
    if (reflection)
    {
        sa->iplReflectionEffectRelease(&reflection);
    }
    if (decode)
    {
        sa->iplAmbisonicsDecodeEffectRelease(&decode);
    }
    reflection  = nullptr;
    decode      = nullptr;
    reverbOrder = -1;
    for (int i = 1; i < lanes; i++)
    {
        sa->iplHRTFRelease(&laneHrtfs[i]);
    }
    laneHrtfs = {};
    lanes     = 0;
    if (reverbHrtf)
    {
        sa->iplHRTFRelease(&reverbHrtf);
    }
    reverbHrtf = nullptr;
    if (hrtf)
    {
        sa->iplHRTFRelease(&hrtf);
    }
    hrtf = nullptr;
    sa   = nullptr;
}

void Mixer::setReverb(IPLReflectionEffectType type, int order, float duration, int div)
{
    // (the convolution only: the parametric reverb is cheap, and its level is not the response's)
    div              = div == 2 && frame % 2 == 0 && type == IPL_REFLECTIONEFFECTTYPE_CONVOLUTION ? 2 : 1;
    const int rate   = sampleRate / div;
    const int rframe = frame / div;
    const int size   = za::max(rframe, static_cast<int>(za::ceil(duration * static_cast<float>(rate))));
    if (!valid() || (reflection && type == reverbType && order == reverbOrder && size == irSize && div == reverbDiv))
    {
        return;
    }
    reverbDiv   = div;
    reverbFrame = rframe;
    if (reflection)
    {
        sa->iplReflectionEffectRelease(&reflection);
    }
    if (decode)
    {
        sa->iplAmbisonicsDecodeEffectRelease(&decode);
    }
    reflection     = nullptr;
    decode         = nullptr;
    reverbType     = type;
    reverbOrder    = order;
    reverbChannels = (order + 1) * (order + 1);
    irSize         = size;
    IPLAudioSettings            ras{rate, rframe};     // (the convolution's: at the reverb's rate)
    IPLAudioSettings            as{sampleRate, frame}; // (the decode's: at the mix's)
    IPLReflectionEffectSettings rs{type, irSize, reverbChannels};
    if (sa->iplReflectionEffectCreate(steamaudio::context(), &ras, &rs, &reflection) != IPL_STATUS_SUCCESS)
    {
        reflection = nullptr;
        return;
    }
    IPLAmbisonicsDecodeEffectSettings ds{};
    ds.speakerLayout.type = IPL_SPEAKERLAYOUTTYPE_STEREO;
    ds.hrtf               = reverbHrtf;
    ds.maxOrder           = order;
    if (sa->iplAmbisonicsDecodeEffectCreate(steamaudio::context(), &as, &ds, &decode) != IPL_STATUS_SUCCESS)
    {
        sa->iplReflectionEffectRelease(&reflection);
        reflection = nullptr;
        decode     = nullptr;
        return;
    }
    reverbIn.clear();
    reverbIn.resize(frame, 0.f);
    reverbAmbi.clear();
    reverbAmbi.resize(reverbChannels, za::Vector<float>(maxSamples, 0.f));
    reverbL.clear();
    reverbL.resize(frame, 0.f);
    reverbR.clear();
    reverbR.resize(frame, 0.f);
    reverbOutL.clear();
    reverbOutL.resize(maxSamples, 0.f);
    reverbOutR.clear();
    reverbOutR.resize(maxSamples, 0.f);
    reverbLow.clear();
    reverbLow.resize(rframe, 0.f);
    reverbAmbiUp.clear();
    reverbAmbiUp.resize(div == 2 ? reverbChannels : 0, za::Vector<float>(frame, 0.f));
    decimator.reset();
    for (HalfBand& h : upAmbi)
    {
        h.reset();
    }
    reverbSilence = 1 << 30;
}

void Mixer::resetReverb()
{
    if (reflection)
    {
        sa->iplReflectionEffectReset(reflection);
    }
    if (decode)
    {
        sa->iplAmbisonicsDecodeEffectReset(decode);
    }
    decimator.reset();
    for (HalfBand& h : upAmbi)
    {
        h.reset();
    }
    reverbSilence = 1 << 30;
    stealLen      = 0;
}

void Mixer::start(int index, const sfxcache_t* sc, double pos)
{
    Voice& v = voices[index];
    v.active = true;
    v.ended  = false;
    v.sc     = sc;
    v.pos    = za::max(0.0, pos);
    v.first  = true;
    v.lp[0] = v.lp[1] = 0.f;
    v.nearGi = v.nearGc = 1.f;
    v.directWasOn       = false;
    v.lastOutL = v.lastOutR = 0.f;
    for (int b = 0; b < 3; b++)
    {
        v.eq[b] = v.eqTarget[b] = v.air[b] = 1.f;
    }
    v.doppler = v.dopplerTarget = 1.f;
    sa->iplBinauralEffectReset(v.binaural);
    sa->iplDirectEffectReset(v.direct);
}

void Mixer::stop(int index)
{
    Voice& v = voices[index];
    if (v.active && !v.ended && (za::abs(v.lastOutL) > 1e-4f || za::abs(v.lastOutR) > 1e-4f))
    {
        if (stealLen < stealFadeSamples)
        {
            za::fill(stealL.begin() + stealLen, stealL.end(), 0.f);
            za::fill(stealR.begin() + stealLen, stealR.end(), 0.f);
            stealLen = stealFadeSamples;
        }
        for (int i = 0; i < stealFadeSamples; i++)
        {
            const float w = 1.f - static_cast<float>(i + 1) / static_cast<float>(stealFadeSamples);
            stealL[i] += v.lastOutL * w;
            stealR[i] += v.lastOutR * w;
        }
    }
    v.active   = false;
    v.sc       = nullptr;
    v.lastOutL = v.lastOutR = 0.f;
}

void Mixer::set(int index, const VoiceInput& in)
{
    voices[index].in = in;
}

void Mixer::prepare(Voice& v, const Listener& l, const Features& f) const
{
    const glm::vec3 d    = v.in.pos - l.pos;
    const float     dist = glm::length(d);
    const glm::vec3 dir  = dist > 0.01f ? d / dist : l.fwd;
    const float     x    = glm::dot(dir, l.right);
    const float     y    = glm::dot(dir, l.up);
    const float     z    = glm::dot(dir, l.fwd);
    v.dir                = IPLVector3{x, y, -z};
    v.lateral            = x;
    const float metres   = dist / f.unitsPerMetre;
    v.blend              = za::clamp(metres / 0.1f, 0.f, 1.f); // (inside the head: towards the middle)
    v.gainTarget         = za::max(0.f, v.in.gain);

    v.dopplerTarget = 1.f;
    if (f.doppler > 0.f && !v.in.attached)
    {
        const float c   = speedOfSound * f.unitsPerMetre;
        const float vs  = za::clamp(glm::dot(v.in.vel, dir) * f.doppler, -0.5f * c, 0.5f * c);
        const float vl  = za::clamp(glm::dot(l.vel, dir) * f.doppler, -0.5f * c, 0.5f * c);
        v.dopplerTarget = za::clamp((c + vl) / (c + vs), 0.5f, 2.f);
    }
    v.dopplerTarget *= f.rate * v.in.pitch; // slow motion: read slower (lower), the rate eased as the Doppler's; a pitch

    v.closeness = f.nearfield > 0.f ? za::clamp((1.f - metres) / 0.9f, 0.f, 1.f) * f.nearfield : 0.f;

    for (int b = 0; b < 3; b++)
    {
        v.eqTarget[b] = 1.f;
        v.air[b]      = 1.f;
    }
    if (v.in.hasDirect && f.occlusion > 0.f)
    {
        // What reaches the ear: the open part, and the hidden part through the wall; the strength an exponent (0.5:
        // half as many dB), so that a weaker setting keeps it duller, not just louder.
        const float occ = v.in.direct.occlusion;
        for (int b = 0; b < 3; b++)
        {
            const float e = occ + (1.f - occ) * v.in.direct.transmission[b];
            v.eqTarget[b] = za::pow(za::max(e, 1e-4f), f.occlusion);
        }
    }
    if (v.in.hasDirect && f.air)
    {
        for (int b = 0; b < 3; b++)
        {
            v.air[b] = v.in.direct.air[b];
        }
    }
    if (v.first)
    {
        v.first   = false;
        v.gain    = v.gainTarget;
        v.doppler = v.dopplerTarget;
        za::copy(v.eqTarget, v.eqTarget + 3, v.eq);
    }
}

namespace
{

// The sound's samples from `pos` on, at the mix's rate (`full`: band-limited), into `out`: at most `count`, to its end,
// a stretch at a time. How many.
int readRun(const sfxcache_t* sc, bool full, int pos, int count, float* out)
{
    short     samples[512];
    const int n = za::min(za::min(count, sc->length - pos), static_cast<int>(sizeof(samples) / sizeof(samples[0])));
    if (full)
    {
        VR_SndFullRun(sc, pos, n, samples);
    }
    else
    {
        S_HeldRun(sc, pos, n, samples);
    }
    const int scale = full ? S_FULLBAND_SCALE : 1;
    for (int i = 0; i < n; i++)
    {
        out[i] = static_cast<float>(samples[i] * scale);
    }
    return n;
}

} // namespace

void Mixer::read(Voice& v, float* out, float step0, float step1, bool fullBand)
{
    const int         n  = frame;
    const sfxcache_t* sc = v.sc;
    if (v.ended || !sc || sc->length <= 0)
    {
        za::fill(out, out + n, 0.f);
        v.ended = true;
        return;
    }
    const int length = sc->length;
    const int loop   = sc->loopstart < length ? sc->loopstart : -1;
    // Band-limited (vr_snd_fullband: the voices not low-passed by Quake), when it isn't at the mix's rate.
    const bool   full     = fullBand && sc->step != 0;
    const double integral = za::floor(v.pos);
    if (step0 == 1.f && step1 == 1.f && v.pos == integral)
    {
        int p = static_cast<int>(v.pos);
        for (int i = 0; i < n;)
        {
            if (p >= length)
            {
                if (loop < 0)
                {
                    za::fill(out + i, out + n, 0.f);
                    v.ended = true;
                    v.pos   = length;
                    return;
                }
                p = loop;
            }
            const int run = readRun(sc, full, p, n - i, out + i);
            p += run;
            i += run;
        }
        v.pos = p;
        return;
    }
    vrsndfull_t reader;
    if (full)
    {
        VR_SndFullBegin(&reader, sc);
    }
    const float fastest = za::max(step0, step1);
    double      pos     = v.pos;
    for (int i = 0; i < n; i++)
    {
        if (pos >= length)
        {
            if (loop < 0)
            {
                za::fill(out + i, out + n, 0.f);
                v.ended = true;
                v.pos   = length;
                return;
            }
            pos = loop + za::fmod(pos - length, static_cast<double>(length - loop));
        }
        if (full) // (band-limited: read so, not linearly, or its highs' images come back)
        {
            out[i] = VR_SndFullAt(&reader, pos, static_cast<int>(static_cast<float>(n - i) * fastest)) * S_FULLBAND_SCALE;
        }
        else
        {
            const int   i0   = static_cast<int>(pos);
            const float frac = static_cast<float>(pos - i0);
            const int   i1   = i0 + 1 < length ? i0 + 1 : (loop >= 0 ? loop : i0);
            const float s0   = static_cast<float>(S_HeldAt(sc, i0));
            out[i]           = s0 + (static_cast<float>(S_HeldAt(sc, i1)) - s0) * frac;
        }
        pos += step0 + (step1 - step0) * (static_cast<float>(i) / static_cast<float>(n));
    }
    v.pos = pos;
}

namespace
{

// vr_snd_bench: the time since the voice's last lap into its part `part` (when this render is timed).
void lap(bool timed, double& since, double* cpu, int part)
{
    if (timed)
    {
        const double now = Sys_DoubleTime();
        cpu[part] += now - since;
        since = now;
    }
}

} // namespace

void Mixer::processSource(Voice& v, int blocks, const Features& f)
{
    const int  n         = frame;
    const bool timed     = timing; // (vr_snd_bench)
    v.lapStart           = timed ? Sys_DoubleTime() : 0.0;
    const za::U64 allocs = timed ? alloccount::thisThread() : 0;
    for (int b = 0; b < blocks; b++)
    {
        // Doppler: the rate eased towards its target (half the way each frame), ramped within the frame.
        const float step0 = v.doppler;
        const float step1 = v.doppler + (v.dopplerTarget - v.doppler) * 0.5f;
        read(v, v.in0.data(), step0, step1, f.fullBand);
        v.doppler = step1;
        lap(timed, v.lapStart, v.cpu, 0);

        // The volume ramped to its new value over the first frame.
        const float g0 = v.gain;
        const float g1 = v.gainTarget;
        if (b == 0 && g0 != g1)
        {
            for (int i = 0; i < n; i++)
            {
                v.in0[i] *= g0 + (g1 - g0) * (static_cast<float>(i + 1) / static_cast<float>(n));
            }
        }
        else
        {
            for (int i = 0; i < n; i++)
            {
                v.in0[i] *= g1;
            }
        }
        v.gain = g1;

        float* src      = v.in0.data();
        bool   filtered = false;
        for (int k = 0; k < 3; k++)
        {
            v.eq[k] += (v.eqTarget[k] - v.eq[k]) * 0.35f;
            filtered = filtered || v.eq[k] < 0.999f || v.air[k] < 0.999f;
        }
        if (filtered || v.directWasOn)
        {
            IPLDirectEffectParams p{};
            p.flags = static_cast<IPLDirectEffectFlags>(
                IPL_DIRECTEFFECTFLAGS_APPLYOCCLUSION | IPL_DIRECTEFFECTFLAGS_APPLYTRANSMISSION |
                IPL_DIRECTEFFECTFLAGS_APPLYAIRABSORPTION);
            p.transmissionType    = IPL_TRANSMISSIONTYPE_FREQDEPENDENT;
            p.distanceAttenuation = 1.f;
            p.directivity         = 1.f;
            p.occlusion           = 0.f; // all of it through the "transmission": the EQ worked out in prepare
            for (int k = 0; k < 3; k++)
            {
                p.transmission[k]  = filtered ? v.eq[k] : 1.f;
                p.airAbsorption[k] = filtered ? v.air[k] : 1.f;
            }
            float*         inPtr[1]  = {v.in0.data()};
            float*         outPtr[1] = {v.mid.data()};
            IPLAudioBuffer in{1, n, inPtr};
            IPLAudioBuffer out{1, n, outPtr};
            sa->iplDirectEffectApply(v.direct, &p, &in, &out);
            src = v.mid.data();
        }
        v.directWasOn = filtered;
        za::copy(src, src + n, v.send.data() + b * n);
        lap(timed, v.lapStart, v.cpu, 1);
    }
    // Not-numbers (it never should make them) kept out of the reverb: they would stay in its convolution and crackle on
    // and on. The voice is dropped from this call (render).
    float        check[4]{};
    const float* send  = v.send.data();
    const int    count = blocks * n;
    int          i     = 0;
    for (; i + 4 <= count; i += 4)
    {
        for (int k = 0; k < 4; k++)
        {
            check[k] += send[i + k] * 0.f;
        }
    }
    for (; i < count; i++)
    {
        check[0] += send[i] * 0.f;
    }
    v.bad = (check[0] + check[1]) + (check[2] + check[3]) != 0.f;
    if (v.bad)
    {
        za::fill(v.send.begin(), v.send.begin() + count, 0.f);
    }
    if (timed)
    {
        v.cpu[4] += static_cast<double>(alloccount::thisThread() - allocs);
    }
}

void Mixer::processEars(Voice& v, int blocks, const Features& f, IPLHRTF laneHrtf)
{
    const int  n         = frame;
    const bool timed     = timing; // (vr_snd_bench)
    v.lapStart           = timed ? Sys_DoubleTime() : 0.0;
    const za::U64 allocs = timed ? alloccount::thisThread() : 0;
    // Near-field parameters are constant across all blocks in this paint call.
    // Asymmetric head-shadow (+2 dB near ear max, -10 dB far ear max): full 12 dB ILD without pumping the bus limiter.
    const float amount  = za::min(1.f, v.closeness * za::abs(v.lateral));
    const int   contra  = v.lateral >= 0.f ? 0 : 1; // the far ear: the left for a sound on the right
    float*      nearEar = contra == 0 ? v.r.data() : v.l.data();
    float*      farEar  = contra == 0 ? v.l.data() : v.r.data();
    const bool  nearOn  = amount > 0.001f;
    float       gi = 1.f, gc = 1.f, a = 1.f;
    if (nearOn)
    {
        gi             = za::pow(10.f, (2.f * amount) / 20.f);
        gc             = za::pow(10.f, (-10.f * amount) / 20.f);
        const float fc = za::max(1500.f, 20000.f * (1.f - 0.85f * amount));
        a              = 1.f - za::exp(-2.f * 3.14159265f * fc / static_cast<float>(sampleRate));
    }
    const float gi0 = v.first ? gi : v.nearGi;
    const float gc0 = v.first ? gc : v.nearGc;
    for (int b = 0; b < blocks; b++)
    {
        float* src = v.send.data() + b * n; // (the direct sound: the reverb's input too)
        if (f.hrtf)
        {
            IPLBinauralEffectParams p{};
            p.direction              = v.dir;
            p.interpolation          = f.bilinear ? IPL_HRTFINTERPOLATION_BILINEAR : IPL_HRTFINTERPOLATION_NEAREST;
            p.spatialBlend           = v.blend;
            p.hrtf                   = laneHrtf;
            p.peakDelays             = nullptr;
            float*         inPtr[1]  = {src};
            float*         outPtr[2] = {v.l.data(), v.r.data()};
            IPLAudioBuffer in{1, n, inPtr};
            IPLAudioBuffer out{2, n, outPtr};
            sa->iplBinauralEffectApply(v.binaural, &p, &in, &out);
            if (f.hrtfGain != 1.f)
            {
                for (int i = 0; i < n; i++)
                {
                    v.l[i] *= f.hrtfGain;
                    v.r[i] *= f.hrtfGain;
                }
            }
        }
        else
        {
            // Quake's panning (SND_Spatialize).
            const float gl = 1.f - v.lateral;
            const float gr = 1.f + v.lateral;
            for (int i = 0; i < n; i++)
            {
                v.l[i] = src[i] * gl;
                v.r[i] = src[i] * gr;
            }
        }
        lap(timed, v.lapStart, v.cpu, 2);

        // The near field: the nearer ear slightly louder, the farther one quieter and duller (the head's shadow),
        // ramped across block 0 to avoid clicks when proximity or angle changes.
        const bool ramp = b == 0 && (gi0 != gi || gc0 != gc);
        if (nearOn || ramp)
        {
            float       lp  = v.lp[contra];
            const float inv = 1.f / static_cast<float>(n);
            for (int i = 0; i < n; i++)
            {
                const float t   = ramp ? static_cast<float>(i + 1) * inv : 1.f;
                const float cgi = ramp ? gi0 + (gi - gi0) * t : gi;
                const float cgc = ramp ? gc0 + (gc - gc0) * t : gc;
                nearEar[i] *= cgi;
                lp += a * (farEar[i] - lp);
                farEar[i] = lp * cgc;
            }
            v.lp[contra] = lp;
        }
        else
        {
            v.lp[contra] = farEar[n - 1];
        }
        v.lp[1 - contra] = nearEar[n - 1];

        za::copy(v.l.data(), v.l.data() + n, v.outL.data() + b * n);
        za::copy(v.r.data(), v.r.data() + n, v.outR.data() + b * n);
        lap(timed, v.lapStart, v.cpu, 3);
    }
    v.nearGi = gi;
    v.nearGc = gc;
    // Not-numbers (it never should make them): the voice is dropped from this call and its effects reset (render), or
    // they would stay in the HRTF's convolution and crackle on and on.
    float        check[4]{};
    const int    count = blocks * n;
    const float* l     = v.outL.data();
    const float* r     = v.outR.data();
    int          i     = 0;
    for (; i + 4 <= count; i += 4)
    {
        for (int k = 0; k < 4; k++)
        {
            check[k] += l[i + k] * 0.f + r[i + k] * 0.f;
        }
    }
    for (; i < count; i++)
    {
        check[0] += l[i] * 0.f + r[i] * 0.f;
    }
    v.bad = v.bad || (check[0] + check[1]) + (check[2] + check[3]) != 0.f;
    if (!v.bad && count > 0)
    {
        v.lastOutL = l[count - 1];
        v.lastOutR = r[count - 1];
    }
    else
    {
        v.lastOutL = v.lastOutR = 0.f;
    }
    if (timed)
    {
        v.cpu[4] += static_cast<double>(alloccount::thisThread() - allocs);
    }
}

namespace detail
{
// (Their parallelFor calls: vr_jobs_sites.)
jobs::Site audioSources{"audio sources"};
jobs::Site audioLanes{"audio lanes"};
jobs::Site audioTaps{"audio band-limit taps"};
} // namespace detail

Mixer::Times Mixer::takeTimes()
{
    Times out = times;
    for (Voice& v : voices)
    {
        for (int k = 0; k < 5; k++)
        {
            out.cpu[k] += v.cpu[k];
            v.cpu[k] = 0.0;
        }
    }
    times = Times{};
    return out;
}

// The reverb in two tasks one block behind the other: its convolution (reverbConvolve: the voices' sends summed, the
// reflection effect into reverbAmbi's block) and its decode (reverbDecode: the ambisonics decoded to the ears, added at
// its wet mix to toL/toR, then `roomFilter` on that block of roomL/roomR). The decode waits for each block's
// convolution (reverbConvolved); the convolution never waits, and parallelFor hands out its tasks in order (the
// convolution's, task 0, is taken first), so the wait always ends. Run on one thread, one after the other, it is the
// same. `own`: an attached voice's share (Features::reverbOwn: the player's own sounds, a step from his ears, heard
// over the room's wash as they are: archive/ROUND26.md, "muffled").
void Mixer::reverbConvolve(int blocks, const int* list, int active, const IPLReflectionEffectParams& params, float own)
{
    reverbStarted               = timing ? Sys_DoubleTime() : 0.0;
    IPLReflectionEffectParams p = params; // (Steam Audio's takes it mutable: one copy for the call, as it was)
    for (int b = 0; b < blocks; b++)
    {
        bool silent = true;
        za::fill(reverbIn, 0.f);
        for (int k = 0; k < active; k++)
        {
            const Voice& v     = voices[list[k]];
            const float  share = v.in.noReverb ? 0.f : (v.in.attached ? own : 1.f);
            if (share <= 0.f)
            {
                continue;
            }
            const float* s = v.send.data() + b * frame;
            if (share == 1.f)
            {
                for (int i = 0; i < frame; i++)
                {
                    reverbIn[i] += s[i];
                }
            }
            else
            {
                for (int i = 0; i < frame; i++)
                {
                    reverbIn[i] += s[i] * share;
                }
            }
            silent = false;
        }
        // Nothing in for longer than the response: the tail has rung out (the effect keeps saying it hasn't).
        reverbSilence = silent ? za::min(reverbSilence + frame, 1 << 30) : 0;
        // (at a lower rate: its response in mix samples, and the rate changes' filters to ring out too)
        reverbRan[b] = reverbSilence <= irSize * reverbDiv + frame + (reverbDiv == 2 ? 2 * HalfBand::taps : 0);
        if (!reverbRan[b])
        {
            decimator.reset(); // (rung out: its history zeros, as it would be)
        }
        else
        {
            float* ambiPtr[16]{};
            for (int c = 0; c < reverbChannels && c < 16; c++)
            {
                ambiPtr[c] = reverbAmbi[c].data() + b * reverbFrame;
            }
            float* inPtr[1] = {reverbIn.data()};
            if (reverbDiv == 2)
            {
                decimator.decimate(reverbIn.data(), reverbLow.data(), frame);
                inPtr[0] = reverbLow.data();
            }
            IPLAudioBuffer in{1, reverbFrame, inPtr};
            IPLAudioBuffer ambi{reverbChannels, reverbFrame, ambiPtr};
            const double   convStart = timing ? Sys_DoubleTime() : 0.0;
            sa->iplReflectionEffectApply(reflection, &p, &in, &ambi, nullptr);
            times.reverbConv += timing ? Sys_DoubleTime() - convStart : 0.0;
        }
        reverbConvolved.storeRelease(b + 1);
    }
}

void Mixer::reverbDecode(int blocks, const Features& f, float* toL, float* toR, float* roomL, float* roomR, AntiAlias* roomFilter)
{
    for (int b = 0; b < blocks; b++)
    {
        while (reverbConvolved.loadAcquire() <= b)
        {
            ZA_CPU_RELAX(); // (pause on x86, yield on ARM)
        }
        if (!reverbRan[b])
        {
            for (HalfBand& h : upAmbi)
            {
                h.reset(); // (rung out: their history zeros, as it would be)
            }
        }
        else
        {
            float* ambiPtr[16]{};
            for (int c = 0; c < reverbChannels && c < 16; c++)
            {
                ambiPtr[c] = reverbAmbi[c].data() + b * reverbFrame;
                if (reverbDiv == 2)
                {
                    // (back to the mix's rate for the decode: its HRTF's)
                    upAmbi[c].interpolate(ambiPtr[c], reverbAmbiUp[c].data(), reverbFrame);
                    ambiPtr[c] = reverbAmbiUp[c].data();
                }
            }
            IPLAudioBuffer                  ambi{reverbChannels, frame, ambiPtr};
            const double                    decodeStart = timing ? Sys_DoubleTime() : 0.0;
            IPLAmbisonicsDecodeEffectParams dp{};
            dp.order                    = reverbOrder;
            dp.hrtf                     = reverbHrtf;
            dp.orientation              = orientation;
            dp.binaural                 = f.hrtf ? IPL_TRUE : IPL_FALSE;
            float*         stereoPtr[2] = {reverbL.data(), reverbR.data()};
            IPLAudioBuffer stereo{2, frame, stereoPtr};
            sa->iplAmbisonicsDecodeEffectApply(decode, &dp, &ambi, &stereo);
            times.reverbDecode += timing ? Sys_DoubleTime() - decodeStart : 0.0;
            // (Steam Audio's response has the same level a sample at any rate: at half the rate, half its energy a
            // second, 3 dB quieter; vr_snd_test reverbhalf)
            const float mix = reverbDiv == 2 ? f.reverb * 1.41421356f : f.reverb;
            for (int i = 0; i < frame; i++)
            {
                toL[b * frame + i] += reverbL[i] * mix;
                toR[b * frame + i] += reverbR[i] * mix;
            }
        }
        if (roomFilter && roomL)
        {
            roomFilter->apply(roomL + b * frame, roomR + b * frame, frame);
        }
    }
    times.reverb += timing ? Sys_DoubleTime() - reverbStarted : 0.0;
}

void Mixer::render(int                              blocks,
                   const Listener&                  l,
                   const Features&                  f,
                   const IPLReflectionEffectParams* reverb,
                   float*                           outL,
                   float*                           outR,
                   float*                           roomL,
                   float*                           roomR,
                   AntiAlias*                       roomFilter)
{
    if (!valid() || blocks <= 0)
    {
        if (roomFilter && roomL && blocks > 0)
        {
            roomFilter->apply(roomL, roomR, blocks * frame);
        }
        return;
    }
    blocks          = za::min(blocks, maxSamples / frame);
    const int count = blocks * frame;
    if (stealLen > 0)
    {
        const int fade = za::min(count, stealLen);
        for (int i = 0; i < fade; i++)
        {
            outL[i] += stealL[i];
            outR[i] += stealR[i];
        }
        if (fade < stealLen)
        {
            za::copy(stealL.begin() + fade, stealL.begin() + stealLen, stealL.begin());
            za::copy(stealR.begin() + fade, stealR.begin() + stealLen, stealR.begin());
        }
        stealLen -= fade;
    }
    timing                   = bench::on;
    const double voicesStart = timing ? Sys_DoubleTime() : 0.0;
    int          list[maxVoices];
    int          active = 0;
    for (int i = 0; i < maxVoices; i++)
    {
        if (voices[i].active)
        {
            prepare(voices[i], l, f);
            list[active++] = i;
        }
    }
    const bool reverbOn = f.reverb > 0.f && reflection && decode && reverb;
    if (!reverbOn)
    {
        reverbSilence = 1 << 30;
    }
    // The reverb into the room's buffers, or its own (added to outL/outR after the voices' sum, as it was).
    float*                    revToL = roomL ? roomL : reverbOutL.data();
    float*                    revToR = roomR ? roomR : reverbOutR.data();
    IPLReflectionEffectParams params{};
    if (reverbOn)
    {
        params             = *reverb;
        params.type        = reverbType;
        params.numChannels = reverbChannels;
        params.irSize      = irSize;
        orientation        = coordinates(l.pos, l.fwd, l.right, l.up, f.unitsPerMetre);
        if (!roomL)
        {
            za::fill(reverbOutL.begin(), reverbOutL.begin() + count, 0.f);
            za::fill(reverbOutR.begin(), reverbOutR.begin() + count, 0.f);
        }
    }
    bool filtered = false; // (roomFilter applied)
    // First the sources (read, gain, direct effect: the reverb's input), each voice a task of its own on any of the
    // pool's threads (no HRTF in them). Then the ears: lane j renders the voices j, j + lanes, ... with its own HRTF
    // (never two threads on one); beside them the reverb (task 0, the longest: started first) and the room's filter
    // after it on its thread.
    if (active == 1)
    {
        processSource(voices[list[0]], blocks, f);
    }
    else if (active > 1)
    {
        jobs::parallelFor(audioSources,
                          static_cast<za::SizeT>(active),
                          1,
                          [&](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT k = begin; k < end; k++)
            {
                processSource(voices[list[k]], blocks, f);
            }
        });
    }
    const int used = za::min(active, lanes);
    // A pass: the lanes (the voices' HRTF) and, beside them, the reverb (its convolution, then its decode a block behind).
    const auto pass = [&](bool withReverb)
    {
        reverbConvolved.storeRelaxed(0);
        // (Beside the reverb, at most lanesBesideReverb lanes: more of them slow the reverb's convolution down, the
        // longest part, more than they save; vr_snd_bench: its p95 0.70 -> 0.56 ms with 4 of the 8.)
        // With a single block, splitting decode onto a second worker would busy-spin for the entire convolution; run
        // convolve + decode back-to-back in one unit instead.
        const int  laneCount   = withReverb ? za::min(used, lanesBesideReverb) : used;
        const bool splitReverb = withReverb && blocks > 1;
        const int  units       = laneCount + (withReverb ? (splitReverb ? 2 : 1) : 0);
        if (units <= 1 || active == 0)
        {
            if (withReverb)
            {
                reverbConvolve(blocks, list, active, params, f.reverbOwn);
                reverbDecode(blocks, f, revToL, revToR, roomL, roomR, roomFilter);
                filtered = true;
            }
            for (int k = 0; k < active && laneCount > 0; k++)
            {
                processEars(voices[list[k]], blocks, f, laneHrtfs[0]);
            }
            return;
        }
        // Each task one part, whichever is left: the calling thread takes the reverb's convolution first (the longest
        // single part: on the thread that waits for them all anyway, not on a slower core of the pool's), a helper its
        // decode once the convolution is taken (it waits for each block), the others a lane each. The decode is never
        // taken before the convolution, which never waits: its wait always ends.
        const za::ThreadId caller = za::ThisThread::getId();
        za::Atomic<int>    convTaken{withReverb ? 0 : 1};
        za::Atomic<int>    decodeTaken{splitReverb ? 0 : 1};
        za::Atomic<int>    nextLane{0};
        const auto         takeConv = [&]()
        {
            if (convTaken.loadAcquire() != 0 || convTaken.exchangeSeqCst(1) != 0)
            {
                return false;
            }
            reverbConvolve(blocks, list, active, params, f.reverbOwn);
            if (!splitReverb)
            {
                reverbDecode(blocks, f, revToL, revToR, roomL, roomR, roomFilter);
            }
            return true;
        };
        const auto takeDecode = [&]()
        {
            if (convTaken.loadAcquire() == 0 || decodeTaken.loadAcquire() != 0 || decodeTaken.exchangeSeqCst(1) != 0)
            {
                return false;
            }
            reverbDecode(blocks, f, revToL, revToR, roomL, roomR, roomFilter);
            return true;
        };
        const auto takeLane = [&]()
        {
            const int lane = nextLane.fetchAddRelaxed(1);
            if (lane >= laneCount)
            {
                return false;
            }
            for (int k = lane; k < active; k += laneCount)
            {
                processEars(voices[list[k]], blocks, f, laneHrtfs[lane]);
            }
            return true;
        };
        jobs::parallelFor(audioLanes,
                          static_cast<za::SizeT>(units),
                          1,
                          [&](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT j = begin; j < end; j++)
            {
                bool took = false;
                if (za::ThisThread::getId() == caller)
                {
                    took = takeConv() || takeLane() || takeDecode();
                }
                else
                {
                    took = takeDecode() || takeLane() || takeConv() || takeDecode();
                }
                ZA_ASSERT(took);
                (void)took;
            }
        });
        filtered = filtered || withReverb;
    };
    pass(reverbOn);
    for (int k = 0; k < active; k++)
    {
        Voice& v = voices[list[k]];
        // A voice that made not-numbers (it never should) is dropped from this call and its effects reset: one would
        // stay in the reverb's and the HRTF's convolutions and crackle on and on.
        if (v.bad)
        {
            sa->iplBinauralEffectReset(v.binaural);
            sa->iplDirectEffectReset(v.direct);
            za::fill(v.send.begin(), v.send.begin() + count, 0.f);
            continue;
        }
        for (int i = 0; i < count; i++)
        {
            outL[i] += v.outL[i];
            outR[i] += v.outR[i];
        }
    }
    if (reverbOn && !roomL)
    {
        for (int i = 0; i < count; i++)
        {
            outL[i] += reverbOutL[i];
            outR[i] += reverbOutR[i];
        }
    }
    if (timing)
    {
        times.voices += Sys_DoubleTime() - voicesStart - times.reverb;
    }
    if (roomFilter && roomL && !filtered)
    {
        roomFilter->apply(roomL, roomR, count);
    }
}

// ----------------------------------------------------------------------------
// The voices' anti-aliasing (before Quake's 11 kHz lowpass)

namespace
{
bool quakeLowpassOn()
{
    return shm && sndspeed.value == 11025 && shm->speed == 44100 && VR_SndFullBand() < 2;
}
} // namespace

bool antiAliasWanted()
{
    return VR_SndFullBand() == 0 && quakeLowpassOn();
}

void renderVoices(Mixer&                           m,
                  int                              blocks,
                  const Listener&                  l,
                  const Features&                  f,
                  const IPLReflectionEffectParams* reverb,
                  za::Vector<float>&               mixL,
                  za::Vector<float>&               mixR,
                  za::Vector<float>&               revL,
                  za::Vector<float>&               revR,
                  AntiAlias&                       aa)
{
    (void)revL;
    (void)revR;
    const int rendered = blocks * m.frameSize();
    za::fill(mixL.begin(), mixL.begin() + rendered, 0.f);
    za::fill(mixR.begin(), mixR.begin() + rendered, 0.f);
    m.render(blocks, l, f, reverb, mixL.data(), mixR.data());
    if (antiAliasWanted())
    {
        aa.apply(mixL.data(), mixR.data(), rendered);
    }
    else
    {
        aa.reset();
    }
}

void AntiAlias::reset()
{
    za::fill(histL, 0.f);
    za::fill(histR, 0.f);
    quietL = quietR = taps;
}

void AntiAlias::apply(float* l, float* r, int n)
{
    if (kernel.empty())
    {
        // A Blackman-windowed sinc at 5650 Hz of 44100 (its sum 1).
        kernel.resize(taps, 0.f);
        constexpr double fc  = 5650.0 / 44100.0;
        constexpr double pi  = 3.14159265358979;
        double           sum = 0.0;
        for (int k = 0; k < taps; k++)
        {
            const double t    = k - delay;
            const double sinc = t == 0.0 ? 2.0 * fc : za::sin(2.0 * pi * fc * t) / (pi * t);
            const double w = 0.42 - 0.5 * za::cos(2.0 * pi * k / (taps - 1)) + 0.08 * za::cos(4.0 * pi * k / (taps - 1));
            kernel[k] = static_cast<float>(sinc * w);
            sum += sinc * w;
        }
        for (float& c : kernel)
        {
            c = static_cast<float>(c / sum);
        }
        histL.resize(taps - 1, 0.f);
        histR.resize(taps - 1, 0.f);
    }
    applyOne(l, histL, quietL, n);
    applyOne(r, histR, quietR, n);
}

void AntiAlias::applyOne(float* x, za::Vector<float>& history, int& quiet, int n)
{
    const int h = taps - 1;
    // Silence in, after silence for the filter's length (the reverb rung out, no voices): silence out, as it is.
    int trailing = 0;
    while (trailing < n && x[n - 1 - trailing] == 0.f)
    {
        trailing++;
    }
    const int quietBefore = quiet;
    quiet                 = trailing == n ? za::min(quiet + n, 1 << 30) : trailing;
    if (trailing == n && quietBefore >= h)
    {
        return; // (the history: zeros, as it would have been)
    }
    if (static_cast<int>(work.size()) < h + n)
    {
        work.resize(h + n, 0.f);
    }
    za::copy(history.begin(), history.end(), work.begin());
    za::copy(x, x + n, work.begin() + h);
    const float* c = kernel.data();
    int          i = 0;
    // Four outputs at a time, each lane the scalar loop's own sums in its order (the same results, bit for bit; any
    // backend of vr_simd.hpp).
    using V = simd::Native;
    for (; i + 4 <= n; i += 4)
    {
        const float* in = work.data() + i;
        V::F4        s[8];
        for (int j = 0; j < 8; j++)
        {
            s[j] = V::zero();
        }
        int k = 0;
        for (; k + 8 <= taps; k += 8)
        {
            for (int j = 0; j < 8; j++)
            {
                s[j] = V::add(s[j], V::mul(V::set1(c[k + j]), V::loadu(in + k + j)));
            }
        }
        V::F4 y = V::add(V::add(V::add(s[0], s[1]), V::add(s[2], s[3])), V::add(V::add(s[4], s[5]), V::add(s[6], s[7])));
        for (; k < taps; k++)
        {
            y = V::add(y, V::mul(V::set1(c[k]), V::loadu(in + k)));
        }
        V::storeu(x + i, y);
    }
    for (; i < n; i++)
    {
        // (symmetric: the kernel the same reversed; eight sums, for the compiler to keep in lanes)
        const float* in = work.data() + i;
        float        s[8]{};
        int          k = 0;
        for (; k + 8 <= taps; k += 8)
        {
            for (int j = 0; j < 8; j++)
            {
                s[j] += c[k + j] * in[k + j];
            }
        }
        float y = ((s[0] + s[1]) + (s[2] + s[3])) + ((s[4] + s[5]) + (s[6] + s[7]));
        for (; k < taps; k++)
        {
            y += c[k] * in[k];
        }
        x[i] = y;
    }
    za::copy(work.begin() + n, work.begin() + n + h, history.begin());
}

// ----------------------------------------------------------------------------
// The reverb's 2:1 rate change (HalfBand)

namespace
{

// The kernel `c` (taps long) against the high-rate samples from `in`, in eight sums.
float dot(const float* c, const float* in)
{
    float s[8]{};
    int   k = 0;
    for (; k + 8 <= HalfBand::taps; k += 8)
    {
        for (int j = 0; j < 8; j++)
        {
            s[j] += c[k + j] * in[k + j];
        }
    }
    float y = ((s[0] + s[1]) + (s[2] + s[3])) + ((s[4] + s[5]) + (s[6] + s[7]));
    for (; k < HalfBand::taps; k++)
    {
        y += c[k] * in[k];
    }
    return y;
}

} // namespace

void HalfBand::reset()
{
    za::fill(work, 0.f);
}

void HalfBand::prepare(int highSamples)
{
    if (kernel.empty())
    {
        // A Blackman-windowed sinc at a quarter of the high rate (its sum 1).
        kernel.resize(taps, 0.f);
        constexpr double fc  = 0.25;
        constexpr double pi  = 3.14159265358979;
        double           sum = 0.0;
        for (int k = 0; k < taps; k++)
        {
            const double t    = k - delay;
            const double sinc = t == 0.0 ? 2.0 * fc : za::sin(2.0 * pi * fc * t) / (pi * t);
            const double w = 0.42 - 0.5 * za::cos(2.0 * pi * k / (taps - 1)) + 0.08 * za::cos(4.0 * pi * k / (taps - 1));
            kernel[k] = static_cast<float>(sinc * w);
            sum += sinc * w;
        }
        for (float& c : kernel)
        {
            c = static_cast<float>(c / sum);
        }
    }
    if (static_cast<int>(work.size()) < taps - 1 + highSamples)
    {
        work.resize(taps - 1 + highSamples, 0.f); // (the history kept: at the front)
    }
}

void HalfBand::decimate(const float* in, float* out, int n)
{
    const int h = taps - 1;
    prepare(n);
    za::copy(in, in + n, work.begin() + h);
    for (int j = 0; j < n / 2; j++)
    {
        out[j] = dot(kernel.data(), work.data() + 2 * j + 1); // (the taps up to the high rate's sample 2 j + 1)
    }
    za::copy(work.begin() + n, work.begin() + n + h, work.begin());
}

void HalfBand::interpolate(const float* in, float* out, int n)
{
    const int h    = taps - 1;
    const int high = 2 * n;
    prepare(high);
    // Zeros between the samples, twice as loud (the kernel's sum 1 at the high rate), then the low-pass.
    for (int i = 0; i < n; i++)
    {
        work[h + 2 * i]     = 2.f * in[i];
        work[h + 2 * i + 1] = 0.f;
    }
    for (int i = 0; i < high; i++)
    {
        out[i] = dot(kernel.data(), work.data() + i); // (the taps up to the high rate's sample i)
    }
    za::copy(work.begin() + high, work.begin() + high + h, work.begin());
}

// ----------------------------------------------------------------------------
// The game's mixer

namespace detail
{
Live* live{nullptr};
} // namespace detail
namespace
{

// The whole mix's volume while the runtime's menu pauses the game (vr_xr_unfocused_volume; setDuck), on its way to the
// target a tenth of a second at a time (no click), in VR_SndLimit (with or without the spatial audio).
struct Duck
{
    za::Atomic<float> target{1.f};
    za::Atomic<float> gain{1.f};
};
Duck duck;

// The hands as the sounds need them, and the player they are of. The mix on its own thread reads the copy made as it is
// posted (VR_SndJobPost, the main thread): hands::current() poses them when it is a frame's first asker, over the main
// thread's own poses of the same frame (a crash on mge2m1, 2026-12-21: the flat gun's shape built by both); and beside
// a headset the main thread draws the desk seat's view meanwhile, that seat's client current (cl, VR_IsActive).
struct SoundHands
{
    bool      valid{false};
    glm::vec3 pos[2]{};
    glm::vec3 muzzle[2]{};
    bool      muzzleValid[2]{false, false};
    // (the copy's alone)
    int       player{0}; // cl.viewentity
    qmodel_t* world{nullptr};
    bool      vr{false};
    bool      heard{false}; // handsHeard
};

SoundHands mixHands; // seat-shared: the mix's (one mix), written with none posted

// The render's mix is posted (the main thread's; the mix's own thread never asks: it always reads the copy).
bool mixPosted = false;

bool onMixCopy()
{
    return !VR_OnMainThread() || mixPosted; // (the join runs a mix still queued on the main thread)
}

int playerEnt()
{
    return onMixCopy() ? mixHands.player : cl.viewentity;
}

qmodel_t* playerWorld()
{
    return onMixCopy() ? mixHands.world : cl.worldmodel;
}

bool playerInVr()
{
    return onMixCopy() ? mixHands.vr : VR_IsActive() != 0;
}

} // namespace
namespace detail
{
bool wanted()
{
    if (!live || !shm || shm->channels != 2 || cls.state == ca_dedicated || vr_snd_spatial.value <= 0.f ||
        S_SeatListeners() > 1) // (splitscreen: seats in tiles, several listeners: Quake's panning from each)
    {
        return false;
    }
    if (vr_snd_spatial.value < 2.f && !playerInVr())
    {
        return false;
    }
    const Features f = featuresFromCvars();
    return f.hrtf || f.occlusion > 0.f || f.reverb > 0.f || f.doppler > 0.f || f.nearfield > 0.f;
}

bool running()
{
    return live && live->ok && wanted();
}
} // namespace detail
namespace
{

void releaseVoice(int v)
{
    const int c = live->channelOf[v];
    if (c >= 0)
    {
        live->voiceOf[c] = -1;
    }
    live->channelOf[v] = -1;
    live->mixer.stop(v);
}

void releaseAll()
{
    for (int v = 0; v < Mixer::maxVoices; v++)
    {
        releaseVoice(v);
    }
    live->mixer.resetReverb();
    live->carryLen   = 0;
    live->voicesUsed = 0;
    live->antiAlias.reset();
}

za::String sofaPath()
{
    const char* name = vr_snd_hrtf_sofa.string;
    if (!name || !*name)
    {
        return {};
    }
    return za::String{com_gamedir} + "/" + name;
}

int frameSetting()
{
    const int f = static_cast<int>(vr_snd_frame.value);
    return f >= 1024 ? 1024 : f >= 512 ? 512 : 256;
}

// The reverb's rate divisor (Mixer::setReverb): 2, half the mix's rate, with vr_snd_reverb_half while the reverb is
// low-passed to 5.5 kHz after it anyway (Quake's 11 kHz sound at 44.1 kHz: renderVoices' AntiAlias); else 1.
int reverbDivWanted()
{
    return vr_snd_reverb_half.value != 0.f && shm && sndspeed.value == 11025 && shm->speed == 44100 ? 2 : 1;
}

void createSim()
{
    live->quality   = static_cast<int>(vr_snd_reverb_quality.value);
    const Quality q = qualityPreset(live->quality);
    live->mixer.setReverb(q.type, q.order, q.duration, reverbDivWanted());
    live->reverbDiv = live->mixer.reverbDivisor(); // (the simulation's response at the reverb's rate)
    live->sim.create(live->rate / live->reverbDiv, live->frame / live->reverbDiv, q.type, q.order, q.duration, 8192);
    live->worldGen         = -1; // (the scene made again)
    live->haveReverb       = false;
    live->haveReverbSecond = false;
}

// Made (again) as the settings and the mix rate want it.
void ensure()
{
    const int        frame = frameSetting();
    const za::String sofa  = sofaPath();
    if (live->tried && live->rate == shm->speed && live->frame == frame && live->sofa == sofa)
    {
        if (live->ok &&
            (live->quality != static_cast<int>(vr_snd_reverb_quality.value) || live->reverbDiv != reverbDivWanted()))
        {
            createSim();
        }
        return;
    }
    if (live->ok)
    {
        releaseAll();
    }
    live->tried = true;
    live->ok    = false;
    live->rate  = shm->speed;
    live->frame = frame;
    live->sofa  = sofa;
    live->sim.destroy();
    const double start = Sys_DoubleTime();
    if (!live->mixer.create(live->rate, live->frame, sofa.cStr()))
    {
        Con_DPrintf("Spatial audio: off (%s)\n", steamaudio::status());
        return;
    }
    if (!sofa.empty() && !live->mixer.customHrtf())
    {
        Con_Printf("Spatial audio: couldn't load the HRTF %s; Steam Audio's own instead\n", sofa.cStr());
    }
    za::fill(live->voiceOf, -1);
    za::fill(live->channelOf, -1);
    live->mixL.clear();
    live->mixL.resize(Mixer::maxSamples, 0.f);
    live->revL.resize(Mixer::maxSamples, 0.f);
    live->revR.resize(Mixer::maxSamples, 0.f);
    live->mixR.clear();
    live->mixR.resize(Mixer::maxSamples, 0.f);
    createSim();
    live->ok = true;
    Con_DPrintf("Spatial audio: %d Hz, %d-sample frames, %.1f ms to start\n",
                live->rate,
                live->frame,
                (Sys_DoubleTime() - start) * 1000.0);
}

constexpr int chanWeapon  = 1; // QC CHAN_WEAPON: the main hand's gun
constexpr int chanWeapon2 = 5; // QC CHAN_WEAPON2: the off hand's gun

[[nodiscard]] bool isWeaponChannel(int c)
{
    return c == chanWeapon || c == chanWeapon2 ||
           drillsound::channelHand(c) >= 0; // (the drill's layers: vr_drillsound.cpp)
}

// The hand of one of the player's hand channels: the weapon channels (QC VRGetGunChannel: CHAN_WEAPON the main hand,
// CHAN_WEAPON2 the off hand; from the muzzle) and the hands' own (VRGetHandChannel: CHAN_HAND, CHAN_HAND2, protocol.h
// SND_CHAN_HAND; any free one, from the hand: a parry, a reload, a holster). -1 for the player's other channels.
//
// flatownsound (his "Yes, do it", 2026-12-21): flat-screen play has hands too (vr_flatplay.cpp poses them, the drawn
// gun and its muzzle), so there they play from it the same way, in the room's reverb (Features::reverbOwn), while the
// spatial mixer runs for one listener (wanted(): not in splitscreen, nor with vr_snd_spatial off, where Quake's middle
// of the head stays); vr_snd_flat_hands 0 keeps them there in flat-screen play too.
bool handsHeard()
{
    if (onMixCopy())
    {
        return mixHands.heard;
    }
    return VR_IsActive() || (vr_snd_flat_hands.value != 0.f && flatplay::active() && detail::wanted());
}

SoundHands soundHandsFrom(const hands::State& hs)
{
    return {hs.valid, {hs.pos[0], hs.pos[1]}, {hs.muzzle[0], hs.muzzle[1]}, {hs.muzzleValid[0], hs.muzzleValid[1]}};
}

SoundHands soundHands()
{
    return onMixCopy() ? mixHands : soundHandsFrom(hands::current());
}

int handOf(const channel_t* ch)
{
    if (vr_snd_hands.value == 0.f || ch->entnum != playerEnt() || ch->entnum <= 0 || !handsHeard())
    {
        return -1;
    }
    const int c = ch->entchannel;
    if (!isWeaponChannel(c) && c != SND_CHAN_HAND && c != SND_CHAN_HAND2)
    {
        return -1;
    }
    if (!soundHands().valid)
    {
        return -1;
    }
    return c == chanWeapon2 || c == SND_CHAN_HAND2 || drillsound::channelHand(c) == HAND_OFF ? HAND_OFF : HAND_MAIN;
}

// Where a hand channel's sound plays from: a weapon channel's from the muzzle (or the hand), a hand's own from the hand.
glm::vec3 handSoundAt(const channel_t* ch, int hand)
{
    const SoundHands hs     = soundHands();
    const bool       weapon = isWeaponChannel(ch->entchannel);
    if (!weapon || !hs.muzzleValid[hand])
    {
        return hs.pos[hand];
    }
    // An action's sound (breaking open, a magazine in) from the action, along the gun (vr_gunsfx.cpp).
    const float action = gunsfx::actionPlace(ch->sfx ? ch->sfx->name : nullptr);
    return action >= 0.f ? hs.pos[hand] + (hs.muzzle[hand] - hs.pos[hand]) * action : hs.muzzle[hand];
}

// vr_snd_falloff: Quake's distance falloff scaled (1 Quake's own; 0.5 a sound carries twice as far).
float falloffScale()
{
    return za::clamp(vr_snd_falloff.value, 0.f, 4.f);
}

// vr_snd_spatial_level: the spatial voices' level (dB; direct and reverb alike), so that with vr_snd_hrtf_gain's boost
// over Quake's panning the world stays at Quake's level and the loudest sounds (your own gun) keep the mix's headroom:
// archive or ROUND28, "gunbalance".
float spatialLevel()
{
    return za::pow(10.f, za::clamp(vr_snd_spatial_level.value, -24.f, 12.f) / 20.f);
}

// vr_snd_flat_hands_level: the hands' voices' level in flat-screen play (handOf, flatownsound).
float flatHandsLevel()
{
    return za::pow(10.f, za::clamp(vr_snd_flat_hands_level.value, -24.f, 12.f) / 20.f);
}

// ---- A sound's place by a surface (outOfSolid)

constexpr float faceGap      = 4.f; // units a sound's place is kept off a solid face
constexpr float contactDepth = 3.f; // units: one this little into a solid belongs to the face it is nearest to

// The map's tree or a brush entity's (a door's, a lift's; not rotated, as worldtrace::world's).
struct SolidTree
{
    const mnode_t* root{nullptr};
    hull_t*        hull{nullptr};
    glm::vec3      org{0.f};
};

// How near to a place the nearest leaf wanted is (0: the place is in one), and the way from it to the place.
struct NearLeaf
{
    float     dist{0.f}; // (before the search: how far to look)
    glm::vec3 way{0.f};
};

// The nearest leaf under `node` to `p` that is solid, or (`solid` false) that isn't: by the farthest of the planes
// between, `crossed` so far, its side of `p` `way` (a flat face: exact; past an edge a little too near).
void nearestLeaf(const mnode_t* node, const glm::vec3& p, bool solid, float crossed, const glm::vec3& way, NearLeaf& best)
{
    while (node->contents >= 0)
    {
        const glm::vec3 n    = geom::vec(node->plane->normal);
        const float     d    = glm::dot(p, n) - node->plane->dist;
        const int       side = d > 0.f ? 0 : 1;
        const float     off  = za::abs(d);
        if (za::max(crossed, off) < best.dist)
        {
            const bool deeper = off >= crossed;
            nearestLeaf(node->children[side ^ 1], p, solid, deeper ? off : crossed, deeper ? (side ? -n : n) : way, best);
        }
        node = node->children[side];
    }
    if ((node->contents == CONTENTS_SOLID) == solid && crossed < best.dist)
    {
        best = NearLeaf{crossed, way};
    }
}

} // namespace

// A sound's place on a surface or a little into it (a kick's or a blow's contact, which the network rounds onto the
// face; a prop knocking; a hold the hand takes; a shot's impact) taken faceGap off it, on its own side: Steam Audio's
// occlusion (and the world's line of sight standing in for it) found such a place behind the surface and hid it, 10 to
// 21 dB quieter than Quake in sight of the head (vr_snd_test distance, walls). Doors and lifts too, but for the mix's
// stand-in (the main thread's entities). A place deeper than contactDepth in goes towards the head, up to 32 units (a
// metre) along the line to it, in 2-unit steps; one deeper still stays where it is.
glm::vec3 outOfSolid(const glm::vec3& at, const glm::vec3& head)
{
    qmodel_t* const world = playerWorld();
    if (!world || !world->nodes)
    {
        return at;
    }
    za::Array<SolidTree, 6> trees{};
    int                     count = 1;
    trees[0]                      = SolidTree{world->nodes, &world->hulls[0], glm::vec3{0.f}};
    if (!onMixCopy())
    {
        constexpr float reach = 2.f * faceGap + contactDepth;
        for (const int i : worldtrace::brushModelEntities())
        {
            const entity_t& e  = cl_entities[i];
            const glm::vec3 p  = at - geom::vec(e.origin);
            const float*    lo = e.model->mins;
            const float*    hi = e.model->maxs;
            if (p.x < lo[0] - reach || p.x > hi[0] + reach || p.y < lo[1] - reach || p.y > hi[1] + reach ||
                p.z < lo[2] - reach || p.z > hi[2] + reach || !Mod_IsBspSubmodel(e.model) ||
                e.model->hulls[0].firstclipnode < 0)
            {
                continue;
            }
            trees[count++] = SolidTree{e.model->nodes + e.model->hulls[0].firstclipnode,
                                       &e.model->hulls[0],
                                       geom::vec(e.origin)};
            if (count == static_cast<int>(trees.size()))
            {
                break;
            }
        }
    }
    // The nearest solid leaf within `reach` of `p`, and the tree it is of.
    const auto nearestSolid = [&](const glm::vec3& p, float reach, int& tree)
    {
        NearLeaf best{reach};
        for (int i = 0; i < count; i++)
        {
            const float was = best.dist;
            nearestLeaf(trees[i].root, p - trees[i].org, true, 0.f, glm::vec3{0.f}, best);
            tree = best.dist < was ? i : tree;
        }
        return best;
    };
    // How far from `p` to `end` it is open.
    const auto open = [&](const glm::vec3& p, const glm::vec3& end)
    {
        float fraction = 1.f;
        for (int i = 0; i < count; i++)
        {
            trace_t trace;
            ZA_MEMSET(&trace, 0, sizeof trace);
            trace.fraction    = 1.f;
            const glm::vec3 a = p - trees[i].org, b = end - trees[i].org;
            vec3_t          from{a.x, a.y, a.z}, to{b.x, b.y, b.z};
            SV_RecursiveHullCheck(trees[i].hull, trees[i].hull->firstclipnode, 0.f, 1.f, from, to, &trace);
            fraction = za::min(fraction, trace.fraction);
        }
        return fraction;
    };
    glm::vec3     p        = at;
    bool          within   = false; // (p maybe in a solid)
    constexpr int maxFaces = 4;     // (out of one, then off it and a corner's other two)
    for (int k = 0; k < maxFaces; k++)
    {
        int            tree = 0;
        const NearLeaf face = nearestSolid(p, faceGap, tree);
        within              = face.dist <= 0.f;
        if (face.dist > faceGap - 0.1f)
        {
            return p;
        }
        if (!within)
        {
            // Off the face: as far as there is room, half way between two.
            const float look = 2.f * faceGap - face.dist;
            const float room = face.dist + look * open(p, p + face.way * look);
            const float want = za::min(faceGap, room * 0.5f);
            if (want <= face.dist + 0.1f)
            {
                return p;
            }
            p += face.way * (want - face.dist);
            continue;
        }
        NearLeaf out{contactDepth};
        nearestLeaf(trees[tree].root, p - trees[tree].org, false, 0.f, glm::vec3{0.f}, out);
        if (out.dist >= contactDepth)
        {
            break;
        }
        p -= out.way * (out.dist + 0.1f);
    }
    int  tree   = 0;
    auto inside = [&](const glm::vec3& q) { return nearestSolid(q, 0.01f, tree).dist <= 0.f; };
    if (!within || !inside(p))
    {
        return p;
    }
    const glm::vec3 d   = head - at;
    const float     len = glm::length(d);
    if (len < 1.f)
    {
        return at;
    }
    const glm::vec3 dir = d / len;
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
    for (float step = 2.f; step <= za::min(32.f, len); step += 2.f)
    {
        const glm::vec3 q = at + dir * step;
        if (!inside(q))
        {
            return q + dir * 1.f; // (and a unit clear of the surface)
        }
    }
    return at;
}

namespace
{

bool eligible(const channel_t* ch)
{
    if (!ch->sfx || ch->entchannel < 0)
    {
        return false;
    }
    if (ch->entnum > 0 && ch->entnum == playerEnt())
    {
        return handOf(ch) >= 0; // (the player's other sounds stay in the middle of the head)
    }
    return true;
}

int selectVoices(int time)
{
    Live&       L     = *live;
    const float scale = falloffScale();
    int         n     = 0;
    for (int i = NUM_AMBIENTS; i < total_channels; i++)
    {
        const channel_t* ch = &snd_channels[i];
        if (!eligible(ch))
        {
            continue;
        }
        const glm::vec3 d{ch->origin[0] - L.listener.pos.x,
                          ch->origin[1] - L.listener.pos.y,
                          ch->origin[2] - L.listener.pos.z};
        const float     falloff = 1.f - glm::length(d) * ch->dist_mult * scale;
        float priority = static_cast<float>(ch->master_vol) * falloff * ch->mixgain; // (soundmix: a muted one none)
        if (priority <= 0.f)
        {
            continue;
        }
        if (L.voiceOf[i] >= 0)
        {
            priority *= 1.5f;
        }
        L.candidates[n++] = Candidate{i, priority};
    }
    const int k = za::min(n, za::clamp(static_cast<int>(vr_snd_voices.value), 1, Mixer::maxVoices));
    if (n > k)
    {
        // (The k kept, whatever the order of equal priorities: which of a tie at the k-th is kept is the partition's.)
        za::nthElement(L.candidates.begin(),
                       L.candidates.begin() + k,
                       L.candidates.begin() + n,
                       [](const Candidate& a, const Candidate& b) { return a.priority > b.priority; });
    }
    for (int j = 0; j < k; j++)
    {
        L.keep[L.candidates[j].channel] = true;
    }
    for (int v = 0; v < Mixer::maxVoices; v++)
    {
        const int c = L.channelOf[v];
        if (c >= 0 && (!L.keep[c] || !snd_channels[c].sfx))
        {
            releaseVoice(v);
        }
    }
    int freeVoice   = 0;
    int startedHere = 0;
    for (int j = 0; j < k; j++)
    {
        const int c    = L.candidates[j].channel;
        L.keep[c]      = false;
        channel_t*  ch = &snd_channels[c];
        sfxcache_t* sc = S_LoadSound(ch->sfx);
        if (!sc)
        {
            if (L.voiceOf[c] >= 0)
            {
                releaseVoice(L.voiceOf[c]);
            }
            continue;
        }
        int v = L.voiceOf[c];
        if (v >= 0 && !L.fresh[c])
        {
            L.mixer.source(v, sc); // (the same sound: its samples looked up again, in case the cache moved them)
            continue;
        }
        if (v < 0)
        {
            while (freeVoice < Mixer::maxVoices && L.channelOf[freeVoice] >= 0)
            {
                freeVoice++;
            }
            if (freeVoice >= Mixer::maxVoices)
            {
                continue;
            }
            v = freeVoice;
            startedHere += L.fresh[c] ? 1 : 0;
        }
        // A new sound starts where Quake would start it; one Quake was painting goes on from where it is now.
        double pos = ch->pos;
        if (!L.fresh[c])
        {
            // (Slow motion, a pitch: Quake painted it at that rate, its end in output samples; snd_mix.c.)
            const float rate = VR_SndRate() * S_CHANPITCH(ch);
            pos = rate == 1.f ? static_cast<double>(sc->length - (ch->end - time))
                              : static_cast<double>(sc->length) - static_cast<double>(ch->end - time) * rate;
            if (pos >= sc->length && sc->loopstart >= 0 && sc->loopstart < sc->length)
            {
                pos = sc->loopstart + za::fmod(pos - sc->length, static_cast<double>(sc->length - sc->loopstart));
            }
        }
        L.mixer.start(v, sc, pos);
        L.serial[v]++;
        L.voiceOf[c]   = v;
        L.channelOf[v] = c;
    }
    za::fill(L.fresh.begin(), L.fresh.begin() + total_channels, false);
    return startedHere;
}

// A voiced channel's input: its place, volume and velocity, and the live voice `v`'s simulation result (the world's
// own line of sight until its first). VR_SndPaint's voices; the game-time render's too.
VoiceInput channelInput(int c, int v, const Features& f, float volume)
{
    Live&            L  = *live;
    const channel_t* ch = &snd_channels[c];
    VoiceInput       in;
    in.pos              = geom::vec(ch->origin);
    const float falloff = za::max(0.f, 1.f - glm::length(in.pos - L.listener.pos) * ch->dist_mult * falloffScale());
    in.gain = static_cast<float>(ch->master_vol) * falloff * volume * ch->mixgain * // (soundmix: its category's gain)
              spatialLevel();
    in.attached = handOf(ch) >= 0;
    in.noReverb = ch->sfx && !q_strncasecmp(ch->sfx->name, "vr/derived/gun_tail_", 20);
    if (in.attached && !playerInVr())
    {
        in.gain *= flatHandsLevel(); // (flatownsound: flat play's hand voices against VR's, 0 dB by default)
    }
    in.pitch = S_CHANPITCH(ch);
    if (c < dynamicChannels && L.follow[c].active && vr_snd_follow.value != 0.f)
    {
        in.vel = L.follow[c].vel;
    }
    // Local player's own hand/weapon sounds never self-occlude behind a nearby wall/corner.
    if (in.attached)
    {
        in.hasDirect = false;
        return in;
    }
    const double lockStart = bench::now();
    in.hasDirect           = L.sim.direct(v, L.serial[v], in.direct);
    bench::add(bench::Lock, lockStart);
    qmodel_t* const world = playerWorld();
    if (!in.hasDirect && f.occlusion > 0.f && L.sim.hasScene() && world)
    {
        // Until the simulation's first result (a frame or two): the world's own line of sight (hull 0), so that a
        // sound starting behind a wall doesn't start at full volume.
        if (L.guessSerial[v] != L.serial[v])
        {
            L.guessSerial[v] = L.serial[v];
            trace_t trace;
            ZA_MEMSET(&trace, 0, sizeof trace);
            trace.fraction      = 1.f;
            const glm::vec3 out = outOfSolid(in.pos, L.listener.pos);
            vec3_t          from{L.listener.pos.x, L.listener.pos.y, L.listener.pos.z};
            vec3_t          to{out.x, out.y, out.z};
            SV_RecursiveHullCheck(world->hulls, 0, 0.f, 1.f, from, to, &trace);
            L.guess[v] = DirectResult{};
            if (trace.fraction < 1.f || trace.allsolid)
            {
                const IPLMaterial& wall = material(SurfaceMaterial::Stone);
                L.guess[v].occlusion    = 0.f;
                za::copy(wall.transmission, wall.transmission + 3, L.guess[v].transmission);
            }
        }
        in.hasDirect = true;
        in.direct    = L.guess[v];
    }
    return in;
}

void report()
{
    Live& L = *live;
    if (vr_debug_snd.value <= 0.f || realtime - L.lastReport < 1.0)
    {
        return;
    }
    L.lastReport     = realtime;
    const Features f = featuresFromCvars();
    Con_Printf("snd: %d voices, mix %.3f ms, direct %.2f ms, reverb %.2f ms (RT60 %.2f %.2f %.2f s)\n",
               L.voicesUsed,
               L.mixMs,
               L.sim.directMs(),
               L.sim.reflectionsMs(),
               L.haveReverb ? L.reverb.reverbTimes[0] : 0.f,
               L.haveReverb ? L.reverb.reverbTimes[1] : 0.f,
               L.haveReverb ? L.reverb.reverbTimes[2] : 0.f);
    if (vr_debug_snd.value < 2.f)
    {
        return;
    }
    for (int v = 0; v < Mixer::maxVoices; v++)
    {
        const int c = L.channelOf[v];
        if (c < 0)
        {
            continue;
        }
        const channel_t* ch = &snd_channels[c];
        const glm::vec3  d{ch->origin[0] - L.listener.pos.x,
                           ch->origin[1] - L.listener.pos.y,
                           ch->origin[2] - L.listener.pos.z};
        const float*     eq  = L.mixer.equaliser(v);
        const IPLVector3 dir = L.mixer.direction(v);
        Con_Printf("  %2d ch %3d ent %4d/%d %-24s %5.1f m  az %+6.1f el %+5.1f  eq %.2f %.2f %.2f  doppler %.3f\n",
                   v,
                   c,
                   ch->entnum,
                   ch->entchannel,
                   ch->sfx ? ch->sfx->name : "-",
                   glm::length(d) / f.unitsPerMetre,
                   za::atan2(dir.x, -dir.z) * 180.f / 3.14159265f,
                   za::atan2(dir.y, glm::length(glm::vec2{dir.x, dir.z})) * 180.f / 3.14159265f,
                   eq[0],
                   eq[1],
                   eq[2],
                   L.mixer.dopplerFactor(v));
    }
}

} // namespace
namespace detail
{
// Final mix to a WAV file (16-bit stereo).
bool writeWav16(const char* path, const za::Vector<float>& l, const za::Vector<float>& r, int rate)
{
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        return false;
    }
    const auto     u32 = [&](unsigned v) { fwrite(&v, 4, 1, f); };
    const auto     u16 = [&](unsigned short v) { fwrite(&v, 2, 1, f); };
    const unsigned n   = static_cast<unsigned>(za::min(l.size(), r.size()));
    fwrite("RIFF", 1, 4, f);
    u32(36 + n * 4);
    fwrite("WAVEfmt ", 1, 8, f);
    u32(16);
    u16(1);
    u16(2);
    u32(static_cast<unsigned>(rate));
    u32(static_cast<unsigned>(rate) * 4);
    u16(4);
    u16(16);
    fwrite("data", 1, 4, f);
    u32(n * 4);
    for (unsigned i = 0; i < n; i++)
    {
        const short s[2] = {static_cast<short>(za::clamp(l[i], -32768.f, 32767.f)),
                            static_cast<short>(za::clamp(r[i], -32768.f, 32767.f))};
        fwrite(s, 2, 2, f);
    }
    fclose(f);
    return true;
}
} // namespace detail
namespace
{

// The game-time WAV's header: 24-bit stereo at `rate`, `frames` long.
void writeWav24Header(FILE* f, int rate, long long frames)
{
    const auto     u32  = [&](unsigned v) { fwrite(&v, 4, 1, f); };
    const auto     u16  = [&](unsigned short v) { fwrite(&v, 2, 1, f); };
    const unsigned data = static_cast<unsigned>(frames * 6);
    fwrite("RIFF", 1, 4, f);
    u32(36 + data);
    fwrite("WAVEfmt ", 1, 8, f);
    u32(16);
    u16(1);
    u16(2);
    u32(static_cast<unsigned>(rate));
    u32(static_cast<unsigned>(rate) * 6);
    u16(6);
    u16(24);
    fwrite("data", 1, 4, f);
    u32(data);
}

// `game`: vr_snd_capture_game's (the game-time mix, at normal speed), else the final mix's.
void finishCapture(Capture& c, bool game)
{
    c.running       = false;
    const int  rate = shm ? shm->speed : 44100;
    za::String path = za::String{com_gamedir} + (game ? "/sound_tests/capture_game_" : "/sound_tests/capture_") +
                      c.name + ".wav";
    COM_CreatePath(path.data());
    writeWav16(path.cStr(), c.left, c.right, rate);
    const Levels lv = measure(c.left.data(), c.right.data(), static_cast<int>(c.left.size()), rate);
    Con_Printf(
        "vr_snd_capture%s %s: %d samples, rms %.1f dB, left %.1f dB, right %.1f dB, below 500 Hz %.1f dB, above 4 kHz "
        "%.1f dB (%s)\n",
        game ? "_game" : "",
        c.name.cStr(),
        static_cast<int>(c.left.size()),
        lv.rms,
        lv.left,
        lv.right,
        lv.low,
        lv.high,
        path.cStr());
    if (game)
    {
        Con_Printf("  the game-time limiter: deepest %.1f dB, 0.5 dB or more off %.1f%% of the time\n",
                   c.minGain > 0.f ? 20.f * za::log10(c.minGain) : -200.f,
                   c.left.empty() ? 0.0 : 100.0 * c.limited / static_cast<double>(c.left.size()));
        c.left.clear();
        c.right.clear();
        return;
    }
    const auto db = [](float x) { return x > 0.f ? 20.f * za::log10(x) : -200.f; };
    Con_Printf(
        "  effects: peak %.1f dB of full scale, %d samples over it; mix: peak %.1f dB, %d samples clipped; limiter %s, "
        "deepest %.1f dB\n",
        db(c.busPeak / BusLimiter::fullScale),
        c.busOver,
        db(c.outPeak / BusLimiter::fullScale),
        c.outClipped,
        vr_snd_limiter.value != 0.f ? "on" : "off",
        db(c.minGain));
    c.left.clear();
    c.right.clear();
}

// Flush captures/WAV closes that finished on mixLane (where Con_Printf and file finalization are unsafe).
void flushPendingOutputs()
{
    if (!live)
    {
        return;
    }
    Live& L = *live;
    if (L.capture.readyToFinish)
    {
        L.capture.readyToFinish = false;
        finishCapture(L.capture, false);
    }
    if (L.gameCapture.readyToFinish)
    {
        L.gameCapture.readyToFinish = false;
        finishCapture(L.gameCapture, true);
    }
    if (L.wav.stopPending)
    {
        L.wav.stopPending = false;
        Con_Printf("vr_timescale_wav: %s ended (%s)\n", L.wav.path.cStr(), L.wav.stopWriteErr ? "can't write" : "2 GB");
        stopGameWav();
    }
}


// vr_snd_bench <seconds> [label] [sounds a second] [orbit units/s]: records each sound frame's time in each stage of
// the mix for that long (real time), playing a combat-like scene meanwhile (random sounds of id's monsters, weapons and
// explosions round the listener, and the listener going round a circle), then prints each stage's median, 95th and 99th
// percentiles, worst and load, the simulations' runs and the sounds' memory, and appends them to
// sound_tests/bench.csv. Load the scene's other parts first (vr_snd_bench_spawn, vr_snd_voices, vr_timescale, ...).
} // namespace

// The calling thread's allocations in its scope into the bench's count (vr_snd_bench).
struct BenchAllocs
{
    za::U64 at{bench::on ? alloccount::thisThread() : 0};
    BenchAllocs()                              = default;
    BenchAllocs(const BenchAllocs&)            = delete;
    BenchAllocs& operator=(const BenchAllocs&) = delete;
    ~BenchAllocs()
    {
        if (bench::on)
        {
            bench::addCount(bench::Allocs, static_cast<double>(alloccount::thisThread() - at));
        }
    }
};

void init()
{
    live = new Live{};
    za::fill(live->voiceOf, -1);
    za::fill(live->channelOf, -1);
    Cmd_AddCommand("vr_snd_info", info_f);
    Cmd_AddCommand("vr_snd_test", test_f);
    Cmd_AddCommand("vr_snd_outtest", outTest_f);
    Cmd_AddCommand("vr_snd_capture", capture_f);
    Cmd_AddCommand("vr_snd_capture_game", captureGame_f);
    Cmd_AddCommand("vr_snd_bench_spawn", benchSpawn_f);
    Cmd_AddCommand("vr_snd_scene_obj", sceneObj_f);
    Cmd_AddCommand("vr_snd_play", play_f);
    Cmd_AddCommand("vr_snd_burst", burst_f);
    Cmd_AddCommand("vr_snd_play_dir", playDir_f);
    Cmd_AddCommand("vr_snd_play_own", playOwn_f);
    Cmd_AddCommand("vr_snd_hands_test", handsTest_f);
    Cmd_AddCommand("vr_snd_dump", dump_f);
    Cmd_AddCommand("vr_snd_bench", bench_f);
    Cmd_AddCommand("vr_snd_wav_check", wavCheck_f);
    Cmd_AddCommand("vr_snd_wrap_test", wrapTest_f);
    Cmd_AddCommand("vr_snd_mixcheck_test", mixCheckTest_f);
    Cmd_AddCommand("vr_snd_precache_test", precacheTest_f);
    makeInterpTable();
}

void stopMixLane(); // (below: the mix done and its own thread joined)

void shutdown()
{
    if (live)
    {
        stopMixLane();
        flushPendingOutputs();
        stopGameWav();
        live->shadow.mixer.destroy();
        live->sim.destroy();
        live->mixer.destroy();
        delete live;
        live = nullptr;
    }
    steamaudio::shutdown();
}

void setDuck(float volume)
{
    duck.target.storeRelaxed(za::clamp(volume, 0.f, 1.f));
}

float duckGain()
{
    return duck.gain.loadRelaxed();
}

bool reverbActive()
{
    return running() && live->haveReverb && vr_snd_reverb.value > 0.f;
}

namespace detail
{

const entity_t* seenEntity(int ent)
{
    if (ent <= 0 || ent >= cl.num_entities || !cl_entities)
    {
        return nullptr;
    }
    const entity_t* e = &cl_entities[ent];
    return e->model && e->msgtime == cl.mtime[0] ? e : nullptr;
}

} // namespace detail

} // namespace qvr::audio

using namespace qvr;
using namespace qvr::audio;

// ----------------------------------------------------------------------------
// Hooks (vr_api.h)

extern "C" void VR_SndListener(float* origin, float* forward, float* right, float* up)
{
    if (!live)
    {
        return;
    }
    QVR_PROFILE("spatial audio");
    steamaudio::flushLog();
    flushPendingOutputs();
    Live& L = *live;
    benchFrame(); // (vr_snd_bench: the last frame's row; its scene)
    const bench::Timed timedListener{bench::Listener};
    const BenchAllocs  allocs;

    // The head, in VR.
    const hands::State& hs = hands::current();
    L.head                 = VR_IsActive() && hs.valid && cls.state == ca_connected;
    if (L.head)
    {
        glm::vec3 f, r, u;
        hands::angleVectors(hs.headAngles, f, r, u);
        for (int i = 0; i < 3; i++)
        {
            origin[i]  = hs.head[i];
            forward[i] = f[i];
            right[i]   = r[i];
            up[i]      = u[i];
        }
    }
    if (L.bench.running && L.bench.orbitSpeed > 0.f)
    {
        // (vr_snd_bench: round a circle)
        const double a = (realtime - L.bench.orbitStart) * L.bench.orbitSpeed / L.bench.orbitRadius;
        origin[0] += static_cast<float>(za::cos(a) - 1.0) * L.bench.orbitRadius;
        origin[1] += static_cast<float>(za::sin(a)) * L.bench.orbitRadius;
    }
    const glm::vec3 pos{origin[0], origin[1], origin[2]};
    const double    dt = realtime - L.lastTime;
    if (dt > 0.0)
    {
        glm::vec3 v = (pos - L.lastPos) / static_cast<float>(dt);
        if (glm::length(v) > 5000.f || dt > 0.25) // (a teleport, a new map, a pause)
        {
            v = glm::vec3{0.f};
        }
        L.listener.vel += (v - L.listener.vel) * geom::shareAt72(0.3f, static_cast<float>(dt));
        L.lastPos  = pos;
        L.lastTime = realtime;
    }
    L.listener.pos   = pos;
    L.listener.fwd   = geom::vec(forward);
    L.listener.right = geom::vec(right);
    L.listener.up    = geom::vec(up);

    if (!wanted())
    {
        if (L.ok)
        {
            releaseAll();
        }
        return;
    }
    ensure();
    if (!L.ok)
    {
        return;
    }

    // The simulations: the scene (a new map, the movers), the sources, the listener.
    const Features f = featuresFromCvars();
    if (L.sim.valid())
    {
        const int  gen  = worldGeneration();
        const bool need = cl.worldmodel && (f.occlusion > 0.f || f.reverb > 0.f || f.air);
        if (gen != L.worldGen || f.unitsPerMetre != L.worldUpm || need != L.worldNeeded)
        {
            L.worldGen         = gen;
            L.worldUpm         = f.unitsPerMetre;
            L.worldNeeded      = need;
            L.haveReverb       = false;
            L.haveReverbSecond = false;
            L.carved.reset(L.sim); // (geomodaudio: its build waited for before the scene goes)
            L.sim.dropScene();     // (the last map's out at once: no sound hidden by its walls meanwhile)
            if (need)
            {
                Mesh                            mesh;
                za::Vector<Simulation::SubMesh> subs;
                appendBrushModel(cl.worldmodel, mesh, f.unitsPerMetre);
                for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
                {
                    const qmodel_t* m = cl.model_precache[i];
                    if (Mod_IsBspSubmodel(m) && m->brush_id > 0 && m->brush_id <= 4096)
                    {
                        Simulation::SubMesh sm;
                        sm.sub = m->brush_id;
                        appendBrushModel(m, sm.mesh, f.unitsPerMetre);
                        if (!sm.mesh.triangles.empty())
                        {
                            subs.pushBack(ZA_MOVE(sm));
                        }
                    }
                }
                L.sim.buildScene(ZA_MOVE(mesh), ZA_MOVE(subs));
                L.carved.prepare(cl.worldmodel); // (questr29b: the map's faces copied now, not in the first carve's frame)
            }
        }
        if (need)
        {
            QVR_PROFILE("audio carved world");
            L.carved.frame(L.sim, cl.worldmodel, f.unitsPerMetre); // (geomodaudio: a carve's cells made again)
        }
        if (f.occlusion > 0.f || f.reverb > 0.f)
        {
            QVR_PROFILE("audio brush models");
            const bench::Timed timed{bench::Brush};
            L.brushSeen = trackBrushEntities(L.sim, f.unitsPerMetre);
        }
        int n = 0;
        for (int v = 0; v < Mixer::maxVoices; v++)
        {
            Simulation::Source& s = L.sources[v];
            const int           c = L.channelOf[v];
            s.active              = c >= 0 && handOf(&snd_channels[c]) < 0;
            s.serial              = L.serial[v];
            if (s.active)
            {
                // A sound from inside a brush model (a door's: its box's middle) is taken out of it, towards the
                // listener, or its own faces would hide it.
                glm::vec3       at{snd_channels[c].origin[0], snd_channels[c].origin[1], snd_channels[c].origin[2]};
                const int       e   = snd_channels[c].entnum;
                const entity_t* ent = cl_entities && e > 0 && e < cl.num_entities ? &cl_entities[e] : nullptr;
                if (ent && ent->model && ent->model->type == mod_brush)
                {
                    const glm::vec3 mins   = geom::vec(ent->origin) + geom::vec(ent->model->mins);
                    const glm::vec3 maxs   = geom::vec(ent->origin) + geom::vec(ent->model->maxs);
                    const glm::vec3 d      = L.listener.pos - at;
                    float           leave  = 0.f; // how far along d the box is left
                    bool            inside = true;
                    for (int k = 0; k < 3; k++)
                    {
                        if (at[k] < mins[k] || at[k] > maxs[k])
                        {
                            inside = false;
                        }
                    }
                    if (inside)
                    {
                        leave = 1e9f;
                        for (int k = 0; k < 3; k++)
                        {
                            if (d[k] > 1e-3f)
                            {
                                leave = za::min(leave, (maxs[k] - at[k]) / d[k]);
                            }
                            else if (d[k] < -1e-3f)
                            {
                                leave = za::min(leave, (mins[k] - at[k]) / d[k]);
                            }
                        }
                        if (leave < 1.f)
                        {
                            at += d * leave + glm::normalize(d) * 8.f;
                        }
                    }
                }
                // Re-trace outOfSolid only when the sound starts/moves, listener shifts meaningfully, or a brush mover changed.
                SoundPlace& place        = L.places[v];
                const bool  brushChanged = L.sim.instancesChanged();
                const bool  listenerFar  = glm::distance(L.listener.pos, place.listenerPos) > 16.f;
                if (place.serial != s.serial || place.at != at || listenerFar ||
                    (brushChanged && (realtime - place.time > 0.25 || realtime < place.time)))
                {
                    place = SoundPlace{s.serial, realtime, at, outOfSolid(at, L.listener.pos), L.listener.pos};
                }
                s.pos = toSteam(place.out, f.unitsPerMetre);
                n     = v + 1;
            }
        }
        SimSettings ss;
        ss.occlusion        = f.occlusion > 0.f;
        ss.occlusionSamples = static_cast<int>(vr_snd_occlusion_samples.value);
        ss.occlusionRadius  = za::clamp(vr_snd_occlusion_radius.value, 0.05f, 4.f);
        ss.air              = f.air;
        ss.reverb           = f.reverb > 0.f;
        const Quality q     = qualityPreset(L.quality);
        ss.rays             = q.rays;
        ss.bounces          = q.bounces;
        ss.duration         = q.duration;
        ss.order            = q.order;
        ss.reverbInterval   = za::clamp(static_cast<double>(vr_snd_reverb_interval.value), 0.05, 5.0);
        // questopt6c: the simulation's share of a worker (-1: 0.25 on the standalone headset, none on a PC) and its
        // rate while the listener stands still (vr_snd_reverb_still in Quake units)
#ifdef __ANDROID__
        constexpr double autoDuty = 0.25;
#else
        constexpr double autoDuty = 0.0;
#endif
        ss.reverbDuty  = vr_snd_reverb_duty.value < 0.f ? autoDuty
                                                        : za::min(static_cast<double>(vr_snd_reverb_duty.value), 1.0);
        ss.reverbStill = za::max(vr_snd_reverb_still.value, 0.f) / f.unitsPerMetre;
        ss.reverbStillTime = za::clamp(static_cast<double>(vr_snd_reverb_still_time.value), 0.05, 10.0);
        ss.second          = ss.reverb && (L.shadow.running || vr_timescale_wav.value != 0.f);
        QVR_PROFILE("audio sim update");
        const bench::Timed timed{bench::SimUpdate};
        L.sim.update(coordinates(L.listener.pos, L.listener.fwd, L.listener.right, L.listener.up, f.unitsPerMetre),
                     L.sources.data(),
                     n,
                     ss,
                     realtime);
        IPLReflectionEffectParams p{};
        if (L.sim.reflections(p))
        {
            L.reverb     = p;
            L.haveReverb = true;
        }
        IPLReflectionEffectParams p2{};
        if (L.sim.reflectionsSecond(p2))
        {
            L.reverbSecond     = p2;
            L.haveReverbSecond = true;
        }
        else if (!ss.second)
        {
            L.haveReverbSecond = false;
        }
    }
    report();
}

extern "C" int VR_SndHandOf(const channel_t* ch, float* hand)
{
    const int h = handOf(ch);
    if (h >= 0)
    {
        const glm::vec3 p = handSoundAt(ch, h);
        geom::store(p, hand);
    }
    return h < 0 ? -1 : h == HAND_MAIN ? 0 : 1;
}

namespace
{

// A loop's channel `ch` put at its entity `e` (null: not seen now, it stays where it was). It plays until the server ends
// it, whatever its entity did meanwhile: an ogre's chainsaw idles where the ogre is, also after it was out of sight.
void followLoop(channel_t* ch, Follow& f, const entity_t* e)
{
    if (!e)
    {
        f.vel  = glm::vec3{0.f};
        f.time = realtime;
        return;
    }
    if (!f.placed)
    {
        f.placed = true;
        f.offset = e->model->type == mod_brush ? (geom::vec(e->model->mins) + geom::vec(e->model->maxs)) * 0.5f
                                               : glm::vec3{0.f};
    }
    const glm::vec3 at     = geom::vec(e->origin) + f.offset;
    const double    dt     = realtime - f.time;
    const bool      jumped = glm::length(at - f.last) > 64.f; // (seen again elsewhere, or a teleport: no speed of it)
    if (jumped)
    {
        f.vel = glm::vec3{0.f};
    }
    else if (dt > 1e-4)
    {
        f.vel += ((at - f.last) / static_cast<float>(dt) - f.vel) * geom::shareAt72(0.5f, static_cast<float>(dt));
    }
    if (jumped || dt > 1e-4)
    {
        f.time = realtime;
        f.last = at;
    }
    geom::store(at, ch->origin);
}

} // namespace

extern "C" int VR_SndSpatialize(channel_t* ch)
{
    if (!live)
    {
        return 0;
    }
    const int index = static_cast<int>(ch - snd_channels);
    const int hand  = handOf(ch);
    if (hand >= 0)
    {
        // The hand's muzzle (or the hand), panned as Quake would a sound there.
        const glm::vec3 p = handSoundAt(ch, hand);
        geom::store(p, ch->origin);
        vec3_t d;
        VectorSubtract(ch->origin, listener_origin, d);
        const float dist  = VectorNormalize(d) * ch->dist_mult * falloffScale();
        const float dot   = shm && shm->channels == 1 ? 0.f : DotProduct(listener_right, d);
        const float scale = za::max(0.f, 1.f - dist);
        ch->rightvol      = za::max(0, static_cast<int>(static_cast<float>(ch->master_vol) * scale * (1.f + dot)));
        ch->leftvol       = za::max(0, static_cast<int>(static_cast<float>(ch->master_vol) * scale * (1.f - dot)));
        return 1;
    }
    if (index >= 0 && index < dynamicChannels && ch->sfx)
    {
        Follow& f = live->follow[index];
        if (f.active && vr_snd_follow.value != 0.f)
        {
            const entity_t* e = seenEntity(f.ent);
            if (f.loop)
            {
                followLoop(ch, f, e);
            }
            else if (!e || e->model != f.model)
            {
                f.active = false; // (gone, hidden or another thing now: the sound stays where it was)
            }
            else
            {
                const glm::vec3 at = geom::vec(e->origin) + f.offset;
                const double    dt = realtime - f.time;
                if (glm::length(at - f.last) > 256.f)
                {
                    f.active = false; // (a teleport, or the slot taken by another entity)
                }
                else
                {
                    if (dt > 1e-4)
                    {
                        const glm::vec3 v = (at - f.last) / static_cast<float>(dt);
                        f.vel += (v - f.vel) * geom::shareAt72(0.5f, static_cast<float>(dt));
                        f.time = realtime;
                        f.last = at;
                    }
                    geom::store(at, ch->origin);
                }
            }
            if (!f.active)
            {
                f.vel = glm::vec3{0.f};
            }
        }
    }
    const float scale = falloffScale();
    if (scale == 1.f || ch->entnum == cl.viewentity)
    {
        return 0; // (Quake's own panning and falloff; the player's own sounds at full volume)
    }
    // SND_Spatialize's panning with the falloff scaled.
    vec3_t d;
    VectorSubtract(ch->origin, listener_origin, d);
    const float dist = VectorNormalize(d) * ch->dist_mult * scale;
    const float dot  = shm && shm->channels == 1 ? 0.f : DotProduct(listener_right, d);
    const float gain = 1.f - dist;
    ch->rightvol     = za::max(0, static_cast<int>(static_cast<float>(ch->master_vol) * gain * (1.f + dot)));
    ch->leftvol      = za::max(0, static_cast<int>(static_cast<float>(ch->master_vol) * gain * (1.f - dot)));
    return 1;
}

extern "C" float VR_SndFalloffScale(void)
{
    return falloffScale();
}

extern "C" void VR_SndStarted(channel_t* ch)
{
    // The physics sounds louder than the server can send (its volume byte stops at 1): vr_physsound over 1 multiplies
    // them here (vr_physsound.cpp sends them at most at 1).
    if (ch->sfx && vr_physsound.value > 1.f && !q_strncasecmp(ch->sfx->name, "vr/phys/", 8))
    {
        const float boost = za::min(vr_physsound.value, 2.f);
        ch->master_vol    = static_cast<int>(static_cast<float>(ch->master_vol) * boost);
        ch->leftvol       = static_cast<int>(static_cast<float>(ch->leftvol) * boost); // (spatialized already)
        ch->rightvol      = static_cast<int>(static_cast<float>(ch->rightvol) * boost);
        ch->deskleft      = static_cast<int>(static_cast<float>(ch->deskleft) * boost);
        ch->deskright     = static_cast<int>(static_cast<float>(ch->deskright) * boost);
    }
    if (ch->sfx && physsound::isWallKick(ch->sfx->name))
    {
        impacts::soundedAt(glm::vec3{ch->origin[0], ch->origin[1], ch->origin[2]});
    }
    // Debug > Tests > Log Sounds, "Heard Too" (vr_debug_sound_log 3): each sound this client starts and hears, its own
    // (grass, fires, footsteps: never the server's) with the server's: what plays where, how loud at the ear.
    if (ch->sfx && vr_debug_sound_log.value >= 3.f)
    {
        const glm::vec3 from{ch->origin[0] - listener_origin[0],
                             ch->origin[1] - listener_origin[1],
                             ch->origin[2] - listener_origin[2]};
        Con_Printf("heardlog: t %.3f ent %d chan %d %s vol %.2f pitch %.2f, %.0f units off (reach %.0f), at the ear %d %d\n",
                   cl.time,
                   ch->entnum,
                   ch->entchannel,
                   ch->sfx->name,
                   ch->master_vol / 255.0,
                   S_CHANPITCH(ch),
                   glm::length(from),
                   ch->dist_mult > 0.f ? 1.f / ch->dist_mult : 0.f,
                   ch->leftvol,
                   ch->rightvol);
    }
    if (!live)
    {
        return;
    }
    const int index = static_cast<int>(ch - snd_channels);
    if (index < 0 || index >= MAX_CHANNELS)
    {
        return;
    }
    live->fresh[index]           = true;
    live->shadow.started[index]  = true; // (the game-time render: a new sound, from here)
    live->shadow.startPos[index] = ch->pos;
    if (index >= dynamicChannels)
    {
        return;
    }
    Follow& f = live->follow[index];
    f         = Follow{};
    if (ch->entnum <= 0 || ch->entnum == cl.viewentity || ch->entnum >= cl.num_entities || !cl_entities)
    {
        return;
    }
    const glm::vec3         at{ch->origin[0], ch->origin[1], ch->origin[2]};
    const sfxcache_t* const sc = ch->sfx ? S_LoadSound(ch->sfx) : nullptr;
    f.loop                     = sc && sc->loopstart >= 0;
    const entity_t* e          = f.loop ? seenEntity(ch->entnum) : &cl_entities[ch->entnum];
    if (f.loop && !e)
    {
        f.active = true;
        f.placed = false;
        f.ent    = ch->entnum;
        f.last   = at;
        f.time   = realtime;
        return;
    }
    if (!e->model)
    {
        return;
    }
    const glm::vec3 offset = at - geom::vec(e->origin);
    if (glm::length(offset) > 256.f)
    {
        return; // (not the entity's own place)
    }
    f.active = true;
    f.ent    = ch->entnum;
    f.model  = e->model;
    f.offset = offset;
    f.last   = at;
    f.time   = realtime;
}

// The channels were all cleared (a disconnect, a map change, a game switch): the voices let go of them now, not at the
// next mix. Until then a voice kept a cleared channel (its place 0 0 0) that the listener's update (VR_SndListener,
// which runs first) placed in the world: after a game switch, on a world model already reset (archive/ROUND21.md, "The
// Loading... crash, root cause").
extern "C" void VR_SndStopAll(void)
{
    if (live && live->ok)
    {
        releaseAll();
    }
}

// S_ForgetGameSounds: whether the game-time render still plays the sound (a shadow channel goes on past its live
// channel's end): kept then, its pointer valid.
extern "C" int VR_SndHoldsSfx(const sfx_t* sfx)
{
    if (!live)
    {
        return 0;
    }
    for (const ShadowChannel& s : live->shadow.channels)
    {
        if (!s.done && s.sfx == sfx)
        {
            return 1;
        }
    }
    return 0;
}

// S_RebaseSoundTime: the sample counter moved back by delta (its 2^30 wrap): the carried-over render's start with it,
// so the mix goes on seamlessly.
extern "C" void VR_SndRebase(int delta)
{
    if (live)
    {
        live->carryStart -= delta;
    }
}

extern "C" int VR_SndKeepStatics(void)
{
    return running() ? 1 : 0;
}

extern "C" int VR_SndMixEnd(int painted, int endtime)
{
    if (!running() || endtime <= painted)
    {
        return endtime;
    }
    const int frame = live->frame;
    return painted + (endtime - painted) / frame * frame;
}

extern "C" int VR_SndOwns(const channel_t* ch)
{
    return live && live->voiceOf[ch - snd_channels] >= 0 ? 1 : 0;
}

namespace
{

// snd_mixtrace (VR_SndMixNote): the mix under way's part in the voices, summed over its paints (the mixer's thread's),
// and what its thread and the render's parallel loops had done as it began.
struct MixTrace
{
    bool              on{false};
    vrsndmixnote_t    note{};
    plat::ThreadUsage usage{};
    za::SizeT         srcCaller{0}, srcHelpers{0}, laneCaller{0}, laneHelpers{0};
    za::U64           srcWait{0}, laneWait{0};
};
MixTrace mixTrace; // seat-shared: the mix's (one mix)

} // namespace

extern "C" void VR_SndMixNote(int end, vrsndmixnote_t* note)
{
    MixTrace&               t  = mixTrace;
    const plat::ThreadUsage u  = plat::threadUsage();
    const za::SizeT         sc = audioSources.chunksCaller.loadRelaxed(), sh = audioSources.chunksHelpers.loadRelaxed();
    const za::SizeT         lc = audioLanes.chunksCaller.loadRelaxed(), lh = audioLanes.chunksHelpers.loadRelaxed();
    const za::U64 sw = audioSources.waitNanoseconds.loadRelaxed(), lw = audioLanes.waitNanoseconds.loadRelaxed();
    if (!end)
    {
        t.on   = true;
        t.note = {};
        (void)jobs::describeNow(t.note.pool, sizeof(t.note.pool));
        t.usage       = u;
        t.srcCaller   = sc;
        t.srcHelpers  = sh;
        t.laneCaller  = lc;
        t.laneHelpers = lh;
        t.srcWait     = sw;
        t.laneWait    = lw;
        return;
    }
    t.on               = false;
    t.note.srcCaller   = static_cast<int>(sc - t.srcCaller);
    t.note.srcHelpers  = static_cast<int>(sh - t.srcHelpers);
    t.note.laneCaller  = static_cast<int>(lc - t.laneCaller);
    t.note.laneHelpers = static_cast<int>(lh - t.laneHelpers);
    t.note.srcWaitMs   = static_cast<double>(sw - t.srcWait) * 1e-6;
    t.note.laneWaitMs  = static_cast<double>(lw - t.laneWait) * 1e-6;
    t.note.cpuMs       = u.cpuSeconds < 0.0 ? -1.0 : (u.cpuSeconds - t.usage.cpuSeconds) * 1000.0;
    t.note.preempted   = static_cast<int>(u.preempted - t.usage.preempted);
    t.note.waited      = static_cast<int>(u.waited - t.usage.waited);
    t.note.faults      = static_cast<int>(u.faults - t.usage.faults);
    *note              = t.note;
}

extern "C" void VR_SndPaint(portable_samplepair_t* buffer, int start, int end)
{
    if (!live)
    {
        return;
    }
    Live& L   = *live;
    L.heldLen = 0;
    if (!running())
    {
        if (L.ok)
        {
            releaseAll();
        }
        return;
    }
    QVR_PROFILE("spatial audio mix");
    const double      t0         = Sys_DoubleTime();
    const double      benchStart = bench::now();
    const BenchAllocs allocs;
    const int         count = end - start;
    // vr_snd_fullband: the voices are added after Quake's 11 kHz lowpass (VR_SndBypass), not to its input.
    if (VR_SndFullBand() >= 1)
    {
        if (static_cast<int>(L.held.size()) < count)
        {
            L.held.resize(count);
        }
        ZA_MEMSET(L.held.data(), 0, sizeof(portable_samplepair_t) * static_cast<za::SizeT>(count));
        L.heldLen = count;
        buffer    = L.held.data();
    }
    int written = 0;
    if (L.carryLen > 0 && L.carryStart == start)
    {
        written = za::min(count, L.carryLen);
        for (int i = 0; i < written; i++)
        {
            buffer[i].left += static_cast<int>(L.carryL[i]);
            buffer[i].right += static_cast<int>(L.carryR[i]);
        }
        za::copy(L.carryL.begin() + written, L.carryL.begin() + L.carryLen, L.carryL.begin());
        za::copy(L.carryR.begin() + written, L.carryR.begin() + L.carryLen, L.carryR.begin());
        L.carryLen -= written;
        L.carryStart += written;
    }
    else
    {
        L.carryLen = 0;
    }
    if (written >= count)
    {
        return;
    }
    const int    time        = start + written;
    const double selectStart = bench::now();
    const double traceSelect = mixTrace.on ? Sys_DoubleTime() : 0.0; // (snd_mixtrace)
    const int    startedHere = selectVoices(time);

    const Features f      = featuresFromCvars();
    const float    volume = sfxvolume.value;
    int            used   = 0;
    for (int v = 0; v < Mixer::maxVoices; v++)
    {
        const int c = L.channelOf[v];
        if (c < 0)
        {
            continue;
        }
        used++;
        L.mixer.set(v, channelInput(c, v, f, volume));
    }
    L.voicesUsed = used;
    bench::add(bench::Select, selectStart);

    const int    remain      = count - written;
    const int    frame       = L.frame;
    const int    blocks      = (remain + frame - 1) / frame;
    const int    rendered    = blocks * frame;
    const double renderStart = bench::now();
    const double traceRender = mixTrace.on ? Sys_DoubleTime() : 0.0; // (snd_mixtrace)
    renderVoices(L.mixer, blocks, L.listener, f, L.haveReverb ? &L.reverb : nullptr, L.mixL, L.mixR, L.revL, L.revR, L.antiAlias);
    if (mixTrace.on)
    {
        vrsndmixnote_t& n = mixTrace.note;
        n.selectMs += (traceRender - traceSelect) * 1000.0;
        n.renderMs += (Sys_DoubleTime() - traceRender) * 1000.0;
        n.voices = za::max(n.voices, used);
        n.blocks += blocks;
        n.started += startedHere;
    }
    if (bench::on)
    {
        const Mixer::Times mt = L.mixer.takeTimes();
        bench::addSeconds(bench::Voices, mt.voices);
        bench::addSeconds(bench::Reverb, mt.reverb);
        bench::addSeconds(bench::ReverbConv, mt.reverbConv);
        bench::addSeconds(bench::ReverbDecode, mt.reverbDecode);
        bench::addSeconds(bench::AntiAlias, Sys_DoubleTime() - renderStart - mt.voices - mt.reverb);
        for (int k = 0; k < 4; k++)
        {
            bench::addSeconds(bench::CpuRead + k, mt.cpu[k]);
        }
        bench::addCount(bench::Allocs, mt.cpu[4]);
        bench::painted(rendered, used);
    }

    // The channels as Quake would have left them at the end of what was rendered.
    const int renderedEnd = time + rendered;
    for (int v = 0; v < Mixer::maxVoices; v++)
    {
        const int c = L.channelOf[v];
        if (c < 0)
        {
            continue;
        }
        channel_t* ch = &snd_channels[c];
        if (L.mixer.ended(v))
        {
            ch->sfx = nullptr;
            releaseVoice(v);
            continue;
        }
        // (a look, from any thread: S_MixKick's mix on the pool; selectVoices's S_LoadSound moved it up the LRU)
        const sfxcache_t* sc  = static_cast<const sfxcache_t*>(Cache_Peek(&ch->sfx->cache));
        const double      pos = L.mixer.position(v);
        ch->pos               = static_cast<int>(pos);
        ch->frac              = static_cast<float>(pos - ch->pos);
        const int length      = sc ? sc->length : ch->pos;
        ch->end = renderedEnd + static_cast<int>((length - pos) / za::max(0.01f, L.mixer.dopplerFactor(v)));
    }

    for (int i = 0; i < remain; i++)
    {
        buffer[written + i].left += static_cast<int>(L.mixL[i]);
        buffer[written + i].right += static_cast<int>(L.mixR[i]);
    }
    L.carryLen   = rendered - remain;
    L.carryStart = end;
    for (int i = 0; i < L.carryLen; i++)
    {
        L.carryL[i] = L.mixL[remain + i];
        L.carryR[i] = L.mixR[remain + i];
    }
    const double ms = (Sys_DoubleTime() - t0) * 1000.0;
    mixTrace.note.spatialMs += mixTrace.on ? ms : 0.0;
    L.mixMs += (ms - L.mixMs) * 0.05;
    bench::add(bench::Spatial, benchStart);
}

namespace
{

// The render's mix on the pool (snd_dma.c S_MixKick .. S_MixJoin; archive/ROUND22.md, "Sound mix off the render path").
jobs::Task mixTask;
// The mix's own thread (mixstall, 2026-12-12; docs/vr-port/archive/ROUND28.md): on a Quest the pool has 2 workers, a blast's
// carve keeps both busy for its 100-450 ms, and the mix posted to that pool waited 5-9 ms in its queue, until the
// frame's join ran all of it on the main thread (3.3-5.9 ms a blast frame). On its own thread it starts when it is
// posted and is done when the frame comes for it (the join's wait there: 0.01 ms). Its loops over the voices still
// take the game pool's free workers. Made with the first mix, at the main thread's priority (jobs::waitedNice); one
// thread asleep but for the mix on a PC. The samples mixed are the pool's (qvr-kit/review/repo_review/mixstall/results/pc_same.txt).
za::UniquePtr<jobs::Pool> mixLane; // seat-shared: the mix's (one mix)

} // namespace

void qvr::audio::stopMixLane()
{
    VR_SndJobWait();
    mixLane.reset();
}

extern "C" int VR_SndJobPost(void (*fn)(void*))
{
    if (!jobs::pool() || mixPosted)
    {
        return 0; // (no pool: no threads, the caller mixes itself)
    }
    if (!mixLane)
    {
        mixLane = jobs::makeLane("qvr mix", jobs::waitedNice);
    }
    mixHands = soundHandsFrom(hands::lastPosed()); // (as they stand: at most a frame old, never posed for the sound)
    mixHands.player = cl.viewentity;
    mixHands.world  = cl.worldmodel;
    mixHands.vr     = VR_IsActive() != 0;
    mixHands.heard  = handsHeard();
    mixTask.post(*mixLane, fn, nullptr);
    mixPosted = true;
    return 1;
}

extern "C" void VR_SndJobWait(void)
{
    if (mixPosted)
    {
        mixTask.wait();
        mixPosted = false;
    }
}

qvr::audio::detail::MixCheckCount qvr::audio::detail::mixCheckCount;

bool qvr::audio::detail::mixOnPool()
{
    return mixPosted;
}

// S_MixCheckAt's failure (development builds; q_sound.h): `file`:`line` read the channels or the mix's clock on the
// main thread while the mix runs on the pool, with no S_MixJoin first: a race with the mixer. In a development build the
// game ends with the crash report naming the reader (vr_snd_mixcheck_test counts it instead); a release has no checks.
extern "C" void VR_SndMixRace(const char* file, int line)
{
    qvr::audio::detail::MixCheckCount& c = qvr::audio::detail::mixCheckCount;
    if (c.counting)
    {
        ++c.caught;
        c.file = file;
        c.line = line;
        return;
    }
#ifdef QVR_RELEASE
    // (A release has no checked reads, q_sound.h: never reached; and never an error ending a player's game if it were.)
    Con_DPrintf("S_MixCheck: %s:%d read the sound's channels with the mix on the pool\n", file, line);
#else
    Sys_Error(
        "S_MixCheck: %s:%d read the sound's channels on the main thread while the mix runs on the pool "
        "(S_MixJoin () first)",
        file,
        line);
#endif
}


namespace qvr::audio
{
namespace
{

// The limiter's settings from the rate and the release (cvar); its state reset when they change.
// `stretch`: the release times this (slow motion's output: its release in the game's time).
void configureBus(BusLimiter& b, int rate, float stretch)
{
    const float release = za::clamp(vr_snd_limiter_release.value, 0.02f, 1.f) * stretch;
    const int look = za::clamp(static_cast<int>(static_cast<float>(rate) * 0.003f), 1, BusLimiter::maxLook - 1); // 3 ms
    const float coef = 1.f - za::exp(-1.f / (static_cast<float>(rate) * release));
    if (b.look == look && b.rate == rate && b.releaseCoef == coef)
    {
        return;
    }
    const bool fresh = b.look != look || b.rate != rate;
    b.rate           = rate;
    b.releaseCoef    = coef;
    if (!fresh)
    {
        return;
    }
    b.look = look;
    b.n    = 0;
    za::fill(b.delayL.begin(), b.delayL.end(), 0.f);
    za::fill(b.delayR.begin(), b.delayR.end(), 0.f);
    za::fill(b.box.begin(), b.box.end(), 1.f);
    b.boxSum  = static_cast<double>(look);
    b.dqFront = 0;
    b.dqCount = 0;
    b.gain    = 1.f;
}

// A gain the captures count as the limiter acting: 0.5 dB or more off (vr_snd_capture*: how often it acts).
constexpr float limitedGain = 0.94406088f;

// One sample through the limiter: `l` and `r` in, the one from its look-ahead back out at the gain it needs.
void limitStep(BusLimiter& b, float& l, float& r, float peak, float threshold)
{
    const int look = b.look;
    // The gain this sample needs, into the sliding minimum over the look-ahead.
    const float need = peak > threshold ? threshold / peak : 1.f;
    while (b.dqCount > 0 && b.dqGain[(b.dqFront + b.dqCount - 1) % BusLimiter::maxLook] >= need)
    {
        b.dqCount--;
    }
    const int back = (b.dqFront + b.dqCount) % BusLimiter::maxLook;
    b.dqGain[back] = need;
    b.dqAt[back]   = b.n;
    b.dqCount++;
    while (b.dqAt[b.dqFront] <= b.n - look)
    {
        b.dqFront = (b.dqFront + 1) % BusLimiter::maxLook;
        b.dqCount--;
    }
    const float held = b.dqGain[b.dqFront];
    // Averaged over the same length: smooth, and never above what the delayed sample needs.
    const int slot = static_cast<int>(b.n % look);
    b.boxSum += static_cast<double>(held) - static_cast<double>(b.box[slot]);
    b.box[slot]        = held;
    const float smooth = za::clamp(static_cast<float>(b.boxSum / static_cast<double>(look)), 0.f, 1.f);
    b.gain             = smooth < b.gain ? smooth : b.gain + (smooth - b.gain) * b.releaseCoef;
    b.minGain          = za::min(b.minGain, b.gain);
    // The delay: this sample in, the one look - 1 samples back out.
    b.delayL[slot] = l;
    b.delayR[slot] = r;
    const int out  = static_cast<int>((b.n + 1) % look);
    l              = b.delayL[out] * b.gain;
    r              = b.delayR[out] * b.gain;
    b.n++;
}

} // namespace
} // namespace qvr::audio

extern "C" void VR_SndBus(portable_samplepair_t* buffer, int count)
{
    constexpr int ceiling = 32767 * 256;
    constexpr int bottom  = -32768 * 256;
    const bool    limit   = live && shm && vr_snd_limiter.value != 0.f;
    if (live && live->capture.running)
    {
        Capture&  c        = live->capture;
        const int measured = za::max(0, za::min(count, c.wanted - c.busSeen));
        const portable_samplepair_t* held = live->heldLen >= measured ? live->held.data() : nullptr; // (vr_snd_fullband)
        for (int i = 0; i < measured; i++)
        {
            const int peak = held ? za::max(za::abs(buffer[i].left + held[i].left), za::abs(buffer[i].right + held[i].right))
                                  : za::max(za::abs(buffer[i].left), za::abs(buffer[i].right));
            c.busPeak = za::max(c.busPeak, static_cast<float>(peak));
            c.busOver += peak > ceiling ? 1 : 0;
        }
        c.busSeen += measured;
    }
    // With the limiter, the effects keep what is over full scale here (the 6 dB under the output's full scale that
    // Quake keeps for the music): the limiter on the whole mix (VR_SndLimit) brings it down. (The wide clamp: only so
    // that the filters on the way can't overflow.)
    const int hi = limit ? ceiling * 8 : ceiling;
    const int lo = limit ? bottom * 8 : bottom;
    for (int i = 0; i < count; i++)
    {
        buffer[i].left  = za::clamp(buffer[i].left, lo, hi) / 2;
        buffer[i].right = za::clamp(buffer[i].right, lo, hi) / 2;
    }
}

extern "C" void VR_SndDeskBus(portable_samplepair_t* buffer, int count)
{
    constexpr int ceiling = 32767 * 256;
    constexpr int bottom  = -32768 * 256;
    const bool    limit   = live && shm && vr_snd_limiter.value != 0.f;
    const int     hi      = limit ? ceiling * 8 : ceiling;
    const int     lo      = limit ? bottom * 8 : bottom;
    for (int i = 0; i < count; i++)
    {
        buffer[i].left  = za::clamp(buffer[i].left, lo, hi) / 2;
        buffer[i].right = za::clamp(buffer[i].right, lo, hi) / 2;
    }
}

extern "C" void VR_SndDeskLimit(portable_samplepair_t* buffer, int count)
{
    if (!live || !shm)
    {
        return;
    }
    const float duckNow = duck.gain.loadRelaxed();
    if (duckNow != 1.f)
    {
        for (int i = 0; i < count; i++)
        {
            buffer[i].left  = static_cast<int>(static_cast<float>(buffer[i].left) * duckNow);
            buffer[i].right = static_cast<int>(static_cast<float>(buffer[i].right) * duckNow);
        }
    }
    BusLimiter& b     = live->deskBus;
    const bool  limit = vr_snd_limiter.value != 0.f;
    if (limit)
    {
        configureBus(b, shm->speed, 1.f);
    }
    else
    {
        b.look = 0;
        b.gain = 1.f;
    }
    constexpr int ceiling   = 32767 * 256;
    constexpr int bottom    = -32768 * 256;
    const float   threshold = BusLimiter::fullScale *
                              za::pow(10.f, za::clamp(vr_snd_limiter_ceiling.value, -12.f, 0.f) / 20.f);
    for (int i = 0; i < count; i++)
    {
        float l = static_cast<float>(buffer[i].left);
        float r = static_cast<float>(buffer[i].right);
        if (limit)
        {
            limitStep(b, l, r, za::max(za::abs(l), za::abs(r)), threshold);
        }
        buffer[i].left  = za::clamp(static_cast<int>(l), bottom, ceiling);
        buffer[i].right = za::clamp(static_cast<int>(r), bottom, ceiling);
    }
}

namespace qvr::audio
{
namespace
{
// VR_SndBus's clip and halving, on samples held out of Quake's lowpass, then added to `buffer`.
void addHeld(portable_samplepair_t* buffer, const portable_samplepair_t* held, int n)
{
    constexpr int ceiling = 32767 * 256;
    constexpr int bottom  = -32768 * 256;
    const bool    limit   = shm && vr_snd_limiter.value != 0.f;
    const int     hi      = limit ? ceiling * 8 : ceiling;
    const int     lo      = limit ? bottom * 8 : bottom;
    for (int i = 0; i < n; i++)
    {
        buffer[i].left += za::clamp(held[i].left, lo, hi) / 2;
        buffer[i].right += za::clamp(held[i].right, lo, hi) / 2;
    }
}
} // namespace
} // namespace qvr::audio

extern "C" void VR_SndBypass(portable_samplepair_t* buffer, int count)
{
    if (!live || live->heldLen <= 0)
    {
        return;
    }
    // The voices held out of Quake's lowpass (vr_snd_fullband).
    addHeld(buffer, live->held.data(), za::min(count, live->heldLen));
    live->heldLen = 0;
}

extern "C" void VR_SndAddVoices(portable_samplepair_t* buffer, const portable_samplepair_t* voices, int count)
{
    // Voice chat's channels, painted apart from Quake's lowpass (voicemic2).
    addHeld(buffer, voices, count);
}

extern "C" void VR_SndLimit(portable_samplepair_t* buffer, int count)
{
    // The runtime's menu pausing the game (setDuck): the whole mix faded, the music too.
    const float duckTarget = duck.target.loadRelaxed();
    float       duckNow    = duck.gain.loadRelaxed();
    if (shm && (duckNow != duckTarget || duckNow != 1.f))
    {
        const float step = 10.f / static_cast<float>(za::max(shm->speed, 1));
        for (int i = 0; i < count; i++)
        {
            duckNow = duckNow < duckTarget ? za::min(duckTarget, duckNow + step) : za::max(duckTarget, duckNow - step);
            buffer[i].left  = static_cast<int>(static_cast<float>(buffer[i].left) * duckNow);
            buffer[i].right = static_cast<int>(static_cast<float>(buffer[i].right) * duckNow);
        }
        duck.gain.storeRelaxed(duckNow);
    }
    if (!live || !shm)
    {
        return;
    }
    const bench::Timed timed{bench::Limit};
    const BenchAllocs  allocs;
    BusLimiter&        b = live->bus;
    Capture&           c = live->capture;
    const int  measured  = c.running ? za::max(0, za::min(count, c.wanted - static_cast<int>(c.left.size()))) : 0;
    const bool limit     = vr_snd_limiter.value != 0.f;
    if (limit)
    {
        configureBus(b, shm->speed, 1.f);
    }
    else
    {
        b.look = 0; // (fresh when it's back on)
        b.gain = 1.f;
    }
    constexpr int ceiling   = 32767 * 256;
    constexpr int bottom    = -32768 * 256;
    const float   threshold = BusLimiter::fullScale *
                              za::pow(10.f, za::clamp(vr_snd_limiter_ceiling.value, -12.f, 0.f) / 20.f);
    for (int i = 0; i < count; i++)
    {
        float       l    = static_cast<float>(buffer[i].left);
        float       r    = static_cast<float>(buffer[i].right);
        const float peak = za::max(za::abs(l), za::abs(r));
        if (peak > BusLimiter::fullScale)
        {
            b.over++;
        }
        if (i < measured)
        {
            c.outPeak = za::max(c.outPeak, peak);
        }
        if (limit)
        {
            limitStep(b, l, r, peak, threshold);
            if (i < measured)
            {
                c.minGain = za::min(c.minGain, b.gain);
                c.limited += b.gain < limitedGain ? 1 : 0;
            }
        }
        const int li = static_cast<int>(l);
        const int ri = static_cast<int>(r);
        if (li > ceiling || li < bottom || ri > ceiling || ri < bottom)
        {
            b.clipped++;
            if (i < measured)
            {
                c.outClipped++;
            }
        }
        buffer[i].left  = za::clamp(li, bottom, ceiling);
        buffer[i].right = za::clamp(ri, bottom, ceiling);
    }
}

extern "C" void VR_SndCapture(const portable_samplepair_t* buffer, int count)
{
    if (!live || !live->capture.running)
    {
        return;
    }
    Capture& c = live->capture;
    for (int i = 0; i < count && static_cast<int>(c.left.size()) < c.wanted; i++)
    {
        c.left.pushBack(static_cast<float>(buffer[i].left) / 256.f);
        c.right.pushBack(static_cast<float>(buffer[i].right) / 256.f);
    }
    if (static_cast<int>(c.left.size()) >= c.wanted)
    {
        c.running = false;
        if (VR_OnMainThread())
        {
            finishCapture(c, false);
        }
        else
        {
            c.readyToFinish = true;
        }
    }
}

// ----------------------------------------------------------------------------
// The game-time mix (the recording's WAV, vr_snd_capture_game)

extern "C" void VR_SndGameMix(const portable_samplepair_t* buffer, int count)
{
    if (!live || !shm)
    {
        return;
    }
    Capture& c = live->gameCapture;
    GameWav& w = live->wav;
    if (!c.running && !w.file)
    {
        return;
    }
    BusLimiter& b     = live->gameBus;
    const bool  limit = vr_snd_limiter.value != 0.f;
    if (limit)
    {
        configureBus(b, shm->speed, 1.f);
    }
    const float     threshold = BusLimiter::fullScale *
                                za::pow(10.f, za::clamp(vr_snd_limiter_ceiling.value, -12.f, 0.f) / 20.f);
    constexpr float ceiling   = 8388607.f; // (24 bits: paintbuffer's units are 16-bit samples times 256)
    w.bytes.clear();
    for (int i = 0; i < count; i++)
    {
        float l = static_cast<float>(buffer[i].left);
        float r = static_cast<float>(buffer[i].right);
        if (limit)
        {
            limitStep(b, l, r, za::max(za::abs(l), za::abs(r)), threshold);
        }
        l = za::clamp(l, -ceiling - 1.f, ceiling);
        r = za::clamp(r, -ceiling - 1.f, ceiling);
        if (c.running && static_cast<int>(c.left.size()) < c.wanted)
        {
            c.left.pushBack(l / 256.f);
            c.right.pushBack(r / 256.f);
            c.minGain = za::min(c.minGain, b.gain);
            c.limited += b.gain < limitedGain ? 1 : 0;
        }
        if (w.file)
        {
            const int s[2] = {static_cast<int>(l), static_cast<int>(r)};
            for (const int v : s)
            {
                w.bytes.pushBack(static_cast<unsigned char>(v & 0xff));
                w.bytes.pushBack(static_cast<unsigned char>((v >> 8) & 0xff));
                w.bytes.pushBack(static_cast<unsigned char>((v >> 16) & 0xff));
            }
        }
    }
    if (c.running && static_cast<int>(c.left.size()) >= c.wanted)
    {
        c.running = false;
        if (VR_OnMainThread())
        {
            finishCapture(c, true);
        }
        else
        {
            c.readyToFinish = true;
        }
    }
    if (w.file && !w.stopPending && !w.bytes.empty())
    {
        constexpr long long most  = 0x7fffffffLL / 6 - 64; // (a WAV's sizes are 32 bits)
        const bool          wrote = fwrite(w.bytes.data(), 1, w.bytes.size(), w.file) == w.bytes.size();
        w.frames += count;
        if (!wrote || w.frames >= most)
        {
            if (VR_OnMainThread())
            {
                Con_Printf("vr_timescale_wav: %s ended (%s)\n", w.path.cStr(), wrote ? "2 GB" : "can't write");
                stopGameWav();
            }
            else
            {
                w.stopPending  = true;
                w.stopWriteErr = !wrote;
            }
        }
    }
}

namespace qvr::audio
{

void startGameWav(const char* path)
{
    S_MixJoin();
    stopGameWav();
    if (!live || !shm)
    {
        return;
    }
    GameWav& w     = live->wav;
    w.stopPending  = false;
    w.stopWriteErr = false;
    w.file         = fopen(path, "wb");
    if (!w.file)
    {
        Con_Printf("vr_timescale_wav: can't write %s\n", path);
        return;
    }
    w.path   = path;
    w.frames = 0;
    writeWav24Header(w.file, shm->speed, 0);
    live->gameBus.look = 0; // (fresh)
    Con_Printf("vr_timescale_wav: the game-time mix to %s\n", path);
}

void stopGameWav()
{
    S_MixJoin();
    if (!live || !live->wav.file)
    {
        return;
    }
    GameWav&  w    = live->wav;
    const int rate = shm ? shm->speed : 44100;
    fseek(w.file, 0, SEEK_SET);
    writeWav24Header(w.file, rate, w.frames);
    fclose(w.file);
    w.file         = nullptr;
    w.stopPending  = false;
    w.stopWriteErr = false;
    Con_Printf("vr_timescale_wav: %s, %.1f s\n", w.path.cStr(), static_cast<double>(w.frames) / rate);
}

} // namespace qvr::audio

// ----------------------------------------------------------------------------
// The game-time render (Shadow; S_PaintChannels, VR_SndShadow)

namespace qvr::audio
{
namespace
{

void shadowStopVoice(Shadow& sh, int v)
{
    const int c = sh.channelOf[v];
    if (c >= 0)
    {
        sh.channels[c].voice = -1;
    }
    sh.channelOf[v] = -1;
    sh.mixer.stop(v);
}

// Its mixer made as the live one is (rate, frames, HRTF, reverb); false while there is none.
bool shadowMixer(Shadow& sh)
{
    Live& L = *live;
    if (!running())
    {
        return false;
    }
    if (sh.tried && sh.rate == L.rate && sh.frame == L.frame && sh.sofa == L.sofa && sh.quality == L.quality &&
        sh.reverbDiv == L.reverbDiv)
    {
        return sh.mixer.valid();
    }
    for (int v = 0; v < Mixer::maxVoices; v++)
    {
        if (sh.channelOf[v] >= 0)
        {
            shadowStopVoice(sh, v);
        }
    }
    sh.tried     = true;
    sh.rate      = L.rate;
    sh.frame     = L.frame;
    sh.sofa      = L.sofa;
    sh.quality   = L.quality;
    sh.reverbDiv = L.reverbDiv;
    sh.mixer.destroy();
    if (!sh.mixer.create(L.rate, L.frame, L.sofa.cStr()))
    {
        return false;
    }
    const Quality q = qualityPreset(L.quality);
    sh.mixer.setReverb(q.type, q.order, q.duration, L.reverbDiv); // (the simulation's second response: at its rate)
    sh.carryLen = 0;
    return true;
}

// From the live channels as they are now (the render starting).
void shadowReset(Shadow& sh)
{
    for (int v = 0; v < Mixer::maxVoices; v++)
    {
        if (sh.channelOf[v] >= 0)
        {
            shadowStopVoice(sh, v);
        }
    }
    for (int c = 0; c < MAX_CHANNELS; c++)
    {
        ShadowChannel& s = sh.channels[c];
        s                = ShadowChannel{};
        if (c < total_channels && snd_channels[c].sfx)
        {
            s.sfx  = snd_channels[c].sfx;
            s.pos  = snd_channels[c].pos;
            s.done = false;
        }
        sh.started[c] = false;
    }
    sh.owed     = 0.0;
    sh.carryLen = 0;
    sh.antiAlias.reset();
}

// `count` samples of the game-time mix (at most a paint call's) into sh.buffer.
void shadowRender(Shadow& sh, int count)
{
    Live&                  L   = *live;
    portable_samplepair_t* out = sh.buffer.data();
    ZA_MEMSET(out, 0, sizeof(portable_samplepair_t) * static_cast<za::SizeT>(count));
    // vr_snd_fullband: the voices kept out of its lowpass (as the live mix's, VR_SndBypass), Quake's mix in `out`.
    const int              fullBand  = VR_SndFullBand();
    portable_samplepair_t* voicesOut = out;
    if (fullBand >= 1)
    {
        voicesOut = sh.held.data();
        ZA_MEMSET(voicesOut, 0, sizeof(portable_samplepair_t) * static_cast<za::SizeT>(count));
    }

    // New sounds, sounds stopped (S_StopSound, S_StopAllSounds: no end left).
    for (int c = 0; c < MAX_CHANNELS; c++)
    {
        ShadowChannel&   s       = sh.channels[c];
        const channel_t* ch      = &snd_channels[c];
        const bool       fresh   = sh.started[c] || (ch->sfx && ch->sfx != s.sfx);
        const bool       stopped = !ch->sfx && ch->end == 0;
        if (fresh || (stopped && !s.done))
        {
            if (s.voice >= 0)
            {
                shadowStopVoice(sh, s.voice);
            }
            s.sfx  = fresh ? ch->sfx : nullptr;
            s.pos  = sh.started[c] ? sh.startPos[c] : ch->pos;
            s.done = !s.sfx;
        }
        sh.started[c] = false;
    }

    // The voices: the channels the live mix voices (the same sound), and those still sounding here whose live
    // channel ended.
    if (shadowMixer(sh))
    {
        Features f         = featuresFromCvars();
        f.rate             = 1.f; // (the game's time: the normal speed)
        const float volume = sfxvolume.value;
        for (int c = 0; c < MAX_CHANNELS; c++)
        {
            ShadowChannel&   s         = sh.channels[c];
            const channel_t* ch        = &snd_channels[c];
            const int        liveVoice = c < total_channels ? L.voiceOf[c] : -1;
            const bool       voiced    = !s.done && liveVoice >= 0 && ch->sfx == s.sfx;
            const bool       orphan    = !s.done && s.voice >= 0 && !ch->sfx;
            if (s.voice >= 0 && !voiced && !orphan)
            {
                s.pos = static_cast<int>(sh.mixer.position(s.voice)); // (Quake's mix goes on from there)
                shadowStopVoice(sh, s.voice);
            }
            if (voiced && s.voice < 0)
            {
                const sfxcache_t* sc = S_LoadSound(s.sfx);
                int               v  = 0;
                while (v < Mixer::maxVoices && sh.channelOf[v] >= 0)
                {
                    v++;
                }
                if (sc && v < Mixer::maxVoices)
                {
                    sh.mixer.start(v, sc, s.pos);
                    sh.channelOf[v] = c;
                    s.voice         = v;
                }
            }
            if (voiced && s.voice >= 0)
            {
                sh.mixer.set(s.voice, channelInput(c, liveVoice, f, volume));
            }
        }

        const int frame   = sh.frame;
        int       written = za::min(count, sh.carryLen);
        for (int i = 0; i < written; i++)
        {
            voicesOut[i].left += static_cast<int>(sh.carryL[i]);
            voicesOut[i].right += static_cast<int>(sh.carryR[i]);
        }
        za::copy(sh.carryL.begin() + written, sh.carryL.begin() + sh.carryLen, sh.carryL.begin());
        za::copy(sh.carryR.begin() + written, sh.carryR.begin() + sh.carryLen, sh.carryR.begin());
        sh.carryLen -= written;
        const int remain = count - written;
        if (remain > 0)
        {
            const int blocks   = (remain + frame - 1) / frame;
            const int rendered = blocks * frame;
            renderVoices(sh.mixer,
                         blocks,
                         L.listener,
                         f,
                         L.haveReverbSecond ? &L.reverbSecond : nullptr,
                         sh.mixL,
                         sh.mixR,
                         sh.revL,
                         sh.revR,
                         sh.antiAlias);
            for (int i = 0; i < remain; i++)
            {
                voicesOut[written + i].left += static_cast<int>(sh.mixL[i]);
                voicesOut[written + i].right += static_cast<int>(sh.mixR[i]);
            }
            sh.carryLen = rendered - remain;
            for (int i = 0; i < sh.carryLen; i++)
            {
                sh.carryL[i] = sh.mixL[remain + i];
                sh.carryR[i] = sh.mixR[remain + i];
            }
        }
        for (int v = 0; v < Mixer::maxVoices; v++)
        {
            const int c = sh.channelOf[v];
            if (c < 0)
            {
                continue;
            }
            ShadowChannel& s = sh.channels[c];
            s.pos            = static_cast<int>(sh.mixer.position(v));
            if (sh.mixer.ended(v))
            {
                s.done = true;
                shadowStopVoice(sh, v);
            }
        }
    }
    else
    {
        for (int v = 0; v < Mixer::maxVoices; v++)
        {
            if (sh.channelOf[v] >= 0)
            {
                ShadowChannel& s = sh.channels[sh.channelOf[v]];
                s.pos            = static_cast<int>(sh.mixer.position(v));
                shadowStopVoice(sh, v);
            }
        }
        sh.carryLen = 0;
    }

    // Quake's own mix of the rest (SND_PaintChannelFrom8/16's volumes, read at the normal speed).
    for (int c = 0; c < MAX_CHANNELS; c++)
    {
        ShadowChannel&   s  = sh.channels[c];
        const channel_t* ch = &snd_channels[c];
        if (s.done || s.voice >= 0 || (!ch->leftvol && !ch->rightvol))
        {
            continue;
        }
        const sfxcache_t* sc = S_LoadSound(s.sfx);
        if (!sc || sc->length <= 0)
        {
            s.done = true;
            continue;
        }
        const bool uncapped = sc->width == 2 ||
                              ch->master_vol > 255;           // (louder than full: SND_LOUD, as SND_PaintChannelFrom8)
        const bool full     = fullBand == 2 && sc->step != 0; // (as SND_PaintChannelFull)
        const float lv = static_cast<float>(uncapped ? ch->leftvol : za::min(ch->leftvol, S_CHAN8CAP(ch))) * sfxvolume.value;
        const float rv   = static_cast<float>(uncapped ? ch->rightvol : za::min(ch->rightvol, S_CHAN8CAP(ch))) *
                           sfxvolume.value;
        const int   loop = sc->loopstart >= 0 && sc->loopstart < sc->length ? sc->loopstart : -1;
        for (int i = 0; i < count;)
        {
            if (s.pos >= sc->length)
            {
                if (loop < 0)
                {
                    s.done = true;
                    break;
                }
                s.pos = loop;
            }
            float     data[512];
            const int run = readRun(sc, full, s.pos, za::min(count - i, 512), data);
            for (int k = 0; k < run; k++, i++)
            {
                out[i].left += static_cast<int>(data[k] * lv);
                out[i].right += static_cast<int>(data[k] * rv);
            }
            s.pos += run;
        }
    }

    // The effects' bus (VR_SndBus's, without its counts), Quake's lowpass and the underwater filter (their own).
    constexpr int ceiling = 32767 * 256;
    constexpr int bottom  = -32768 * 256;
    const bool    limit   = vr_snd_limiter.value != 0.f;
    const int     hi      = limit ? ceiling * 8 : ceiling;
    const int     lo      = limit ? bottom * 8 : bottom;
    for (int i = 0; i < count; i++)
    {
        out[i].left  = za::clamp(out[i].left, lo, hi) / 2;
        out[i].right = za::clamp(out[i].right, lo, hi) / 2;
    }
    if (voicesOut != out)
    {
        for (int i = 0; i < count; i++)
        {
            voicesOut[i].left  = za::clamp(voicesOut[i].left, lo, hi) / 2;
            voicesOut[i].right = za::clamp(voicesOut[i].right, lo, hi) / 2;
        }
    }
    S_ShadowFilters(out, voicesOut != out ? voicesOut : nullptr, count);
}

} // namespace
} // namespace qvr::audio

extern "C" void VR_SndShadow(int count)
{
    if (!live || !shm)
    {
        return;
    }
    Shadow& sh = live->shadow;
    if (!live->gameCapture.running && (!live->wav.file || live->wav.stopPending))
    {
        sh.running = false;
        return;
    }
    if (!sh.running)
    {
        sh.running = true;
        if (sh.buffer.empty())
        {
            sh.buffer.resize(2048);
            sh.held.resize(2048);
            sh.mixL.resize(Mixer::maxSamples, 0.f);
            sh.mixR.resize(Mixer::maxSamples, 0.f);
            sh.revL.resize(Mixer::maxSamples, 0.f);
            sh.revR.resize(Mixer::maxSamples, 0.f);
            sh.carryL.resize(Mixer::maxSamples, 0.f);
            sh.carryR.resize(Mixer::maxSamples, 0.f);
            za::fill(sh.channelOf, -1);
        }
        shadowReset(sh);
    }
    sh.owed += static_cast<double>(count) * VR_TimeScale();
    int due = static_cast<int>(za::floor(sh.owed));
    sh.owed -= due;
    QVR_PROFILE("game-time sound render");
    const double       t0 = Sys_DoubleTime();
    const bench::Timed timed{bench::Shadow};
    const BenchAllocs  allocs;
    while (due > 0)
    {
        const int n = za::min(due, 2048);
        shadowRender(sh, n);
        VR_SndGameMix(sh.buffer.data(), n);
        due -= n;
    }
    sh.ms += ((Sys_DoubleTime() - t0) * 1000.0 - sh.ms) * 0.05;
}
