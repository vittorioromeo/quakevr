// vr_audio_io.cpp -- part of vr_audio.cpp (see vr_audio.hpp, vr_audio_internal.hpp): the sounds made from others
// (derived sounds; the layered ones: vr_sndlayer.cpp), the band-limit tables and the full-band resampler.

#include "sys.h"
#include "q_sound.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_simd.hpp"
#include "vr_audio_internal.hpp"
#include "cvars/vr_cvars_snd.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_content.h"
#include "vr_voice.hpp"

using namespace qvr;
using namespace qvr::audio;
using namespace qvr::audio::detail;

namespace
{

// Sounds made from Quake's own as they load (S_LoadSound, when no file has the name): one of id's recordings played
// slower, so lower and a little longer. Nothing of id's is shipped or written; a file of the name wins. (The mantle's
// deeper grunts, vr_climb_mantle_grunt_sound: vr_climb.cpp.) Or as it is, under a name of its own: the copy of a sound
// that is the player's voice in one use and not in another (vr_voice.cpp voiceSounds lists the copy).
struct DerivedSound
{
    const char* name;
    const char* source;
    float       rate;
};

constexpr DerivedSound derivedSounds[] = {
    {"vr/derived/plyrjmp8_low.wav", "player/plyrjmp8.wav", 0.8f}, // the jump's grunt, ~4 semitones down
    {"vr/derived/land2_low.wav", "player/land2.wav", 0.88f},      // a hard landing's, ~2 semitones down
    {"vr/derived/axhit1_voice.wav", "player/axhit1.wav", 1.f},    // a player hit by a blade or a fist: the thud and
                                                                  // his grunt, his voice (QC QVR_SOUND_AXHIT_VOICE)
};

} // namespace

extern "C" const char* VR_SndDerived(const char* name, float* rate)
{
    // (mpsync) A voice sound's feminine copy: the sound it copies (itself derived: its source, at its rate).
    if (const char* base = qvr::voice::feminineBase(name))
    {
        *rate                    = 1.f;
        const char* const source = VR_SndDerived(base, rate);
        return source ? source : base;
    }
    for (const DerivedSound& d : derivedSounds)
    {
        if (!ZA_STRCMP(d.name, name))
        {
            *rate = d.rate;
            return d.source;
        }
    }
    return nullptr;
}

// The sounds layered from Quake's own as they load (VR_SndLayered): vr_sndlayer.cpp.

// vr_snd_fullband: 0 Quake's 11 kHz lowpass on every sound (as it was), 1 not on the voices (the default), 2 on none.
extern "C" int VR_SndFullBand(void)
{
    return za::clamp(static_cast<int>(vr_snd_fullband.value), 0, 2);
}

namespace qvr::audio
{
namespace
{

// VR_SndFullRun's tables of taps, one for each step (each depends on it alone, and every sound of a rate has the same
// one): made as the first sound of the rate loads, kept. A table: 256 phases of 2 x half taps.
struct BandLimitTables
{
    za::Vector<int>       fracsteps;
    za::Vector<int>       halves;
    za::Vector<za::SizeT> offsets; // into rows
    za::Vector<float>     rows;
    auto                  members()
    {
        return mem::list(fracsteps, halves, offsets, rows);
    }
};
mem::Cache<BandLimitTables> bandLimitTables{"spatial audio band-limiting", mem::Never};

constexpr int bandLimitPhases = 256;

// The sound's samples (floats) a stretch of VR_SndFullRun reads at most; a filter wider than half of it (a sound of
// over 15 times the mix's rate) isn't made.
constexpr int bandLimitWindow = 2048;

// The table for `fracstep`: its rows, and `half` its taps each side; or null.
const float* bandLimitTable(int fracstep, int& half)
{
    const BandLimitTables& t = bandLimitTables;
    for (za::SizeT k = 0; k < t.fracsteps.size(); k++)
    {
        if (t.fracsteps[k] == fracstep)
        {
            half = t.halves[k];
            return t.rows.data() + t.offsets[k];
        }
    }
    return nullptr;
}

void makeBandLimitTable(int fracstep)
{
    BandLimitTables& t      = bandLimitTables;
    constexpr double pi     = 3.14159265358979;
    constexpr int    phases = bandLimitPhases;
    const double     ratio  = fracstep / static_cast<double>(S_STEP_ONE); // the sound's samples an output sample
    const double     cutoff = 0.475 / za::max(1.0, ratio);                // cycles a sample of the sound
    const int        half   = static_cast<int>(za::ceil(15.2 / cutoff));  // samples of the sound each side
    const int        taps   = 2 * half;
    if (taps > bandLimitWindow / 2)
    {
        return;
    }
    const za::SizeT offset = t.rows.size();
    t.rows.resize(offset + static_cast<za::SizeT>(phases) * taps, 0.f);
    const int h     = half;
    float*    table = t.rows.data() + offset;
    // (Each phase on its own: the pool's threads share them.)
    jobs::parallelFor(audioTaps,
                      static_cast<za::SizeT>(phases),
                      16,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT pp = begin; pp < end; pp++)
        {
            const int p   = static_cast<int>(pp);
            float*    row = table + static_cast<za::SizeT>(p) * taps;
            double    sum = 0.0;
            for (int j = 0; j < taps; j++)
            {
                const double tt = p / static_cast<double>(phases) + (h - 1 - j); // the output's time minus the sample's
                const double sinc = tt == 0.0 ? 2.0 * cutoff : za::sin(2.0 * pi * cutoff * tt) / (pi * tt);
                const double x    = tt / h;
                const double w = za::abs(x) >= 1.0 ? 0.0 : 0.42 + 0.5 * za::cos(pi * x) + 0.08 * za::cos(2.0 * pi * x);
                row[j]         = static_cast<float>(sinc * w);
                sum += sinc * w;
            }
            for (int j = 0; j < taps; j++)
            {
                row[j] = static_cast<float>(row[j] / sum);
            }
        }
    });
    t.fracsteps.pushBack(fracstep);
    t.halves.pushBack(half);
    t.offsets.pushBack(offset);
}

// `need` of the sound's samples from `first` on, as floats: a looping one's past its end are its loop's start again, and
// (`inLoop`) those before its loop the loop's end; else silence outside.
void bandLimitSource(const sfxcache_t* sc, long long first, int need, bool inLoop, float* src)
{
    const int       samples = sc->insamples;
    const int       loopLen = sc->inloop >= 0 && sc->inloop < samples ? samples - sc->inloop : 0;
    const short*    wide    = reinterpret_cast<const short*>(sc->data);
    const auto*     narrow  = reinterpret_cast<const signed char*>(sc->data);
    const auto      at   = [&](long long n) { return sc->inwidth == 2 ? static_cast<int>(wide[n]) : narrow[n] * 256; };
    const long long from = inLoop ? sc->inloop : 0; // (from here to its end: as they are)
    for (int i = 0; i < need;)
    {
        long long n = first + i;
        if (n >= from && n < samples)
        {
            const int run = static_cast<int>(za::min(static_cast<long long>(need - i), samples - n));
            for (int k = 0; k < run; k++)
            {
                src[i + k] = static_cast<float>(at(n + k));
            }
            i += run;
            continue;
        }
        if (loopLen > 0 && (n >= samples || inLoop))
        {
            const long long k = (n - sc->inloop) % loopLen;
            n                 = sc->inloop + (k < 0 ? k + loopLen : k);
        }
        src[i++] = n < 0 || n >= samples ? 0.f : static_cast<float>(at(n));
    }
}

// One output's sum as VR_SndFullRun gives it: at 1/S_FULLBAND_SCALE, rounded.
short bandLimitSample(float sum)
{
    const float v = sum / S_FULLBAND_SCALE + 0.5f;
    const int   t = static_cast<int>(v); // (its floor)
    return static_cast<short>(za::clamp(t - (static_cast<float>(t) > v ? 1 : 0), -32768, 32767));
}

// `count` outputs, the first at `phase` / S_STEP_ONE past src[half - 1], `step` / S_STEP_ONE apart: each its taps'
// products added in their order, one after another. The kernels below give the same bits: a lane is an output, its sum
// in that order.
int bandLimitOnes(const float* table, int taps, int step, int phase, const float* src, int count, short* out)
{
    for (int i = 0; i < count; i++)
    {
        const long long at  = phase + static_cast<long long>(i) * step;
        const float*    row = table + static_cast<za::SizeT>((at >> 8) & 255) * taps;
        const float*    x   = src + (at >> S_STEP_SHIFT);
        float           sum = 0.f;
        for (int j = 0; j < taps; j++)
        {
            sum += row[j] * x[j];
        }
        out[i] = bandLimitSample(sum);
    }
    return count;
}

using BandLimitV = simd::Native;

// A step that divides S_STEP_ONE (11 and 22 kHz sounds at 44.1): the outputs `every` = S_STEP_ONE / step apart have the
// same row, one sample of the sound further each, so four of them are a row's tap times four samples in a row. 16
// outputs at a time (four such sums side by side: an add waits for the one before it). How many it made.
int bandLimitEven(const float* table, int taps, int step, int phase, const float* src, int count, short* out)
{
    using V          = BandLimitV;
    const int every  = S_STEP_ONE / step;
    const int groups = za::max(4, every); // (of four outputs, in a block)
    int       i      = 0;
    for (; i + 4 * groups <= count; i += 4 * groups)
    {
        for (int g = 0; g < groups; g += 4)
        {
            const float* row[4];
            const float* x[4];
            int          to[4];
            V::F4        sum[4];
            for (int k = 0; k < 4; k++)
            {
                to[k]              = i + (g + k) % every + (g + k) / every * 4 * every;
                const long long at = phase + static_cast<long long>(to[k]) * step;
                row[k]             = table + static_cast<za::SizeT>((at >> 8) & 255) * taps;
                x[k]               = src + (at >> S_STEP_SHIFT);
                sum[k]             = V::zero();
            }
            for (int j = 0; j < taps; j++)
            {
                sum[0] = V::add(sum[0], V::mul(V::set1(row[0][j]), V::loadu(x[0] + j)));
                sum[1] = V::add(sum[1], V::mul(V::set1(row[1][j]), V::loadu(x[1] + j)));
                sum[2] = V::add(sum[2], V::mul(V::set1(row[2][j]), V::loadu(x[2] + j)));
                sum[3] = V::add(sum[3], V::mul(V::set1(row[3][j]), V::loadu(x[3] + j)));
            }
            for (int k = 0; k < 4; k++)
            {
                float y[4];
                V::storeu(y, sum[k]);
                for (int l = 0; l < 4; l++)
                {
                    out[to[k] + l * every] = bandLimitSample(y[l]);
                }
            }
        }
    }
    return i;
}

// Any other step: eight outputs at a time, four taps of each turned into the four outputs' tap after tap.
int bandLimitAny(const float* table, int taps, int step, int phase, const float* src, int count, short* out)
{
    using V         = BandLimitV;
    const int whole = taps & ~3;
    int       i     = 0;
    for (; i + 8 <= count; i += 8)
    {
        const float* row[8];
        const float* x[8];
        for (int k = 0; k < 8; k++)
        {
            const long long at = phase + static_cast<long long>(i + k) * step;
            row[k]             = table + static_cast<za::SizeT>((at >> 8) & 255) * taps;
            x[k]               = src + (at >> S_STEP_SHIFT);
        }
        const auto four = [&](V::F4& sum, int k, int j)
        {
            V::F4 a = V::mul(V::loadu(row[k] + j), V::loadu(x[k] + j));
            V::F4 b = V::mul(V::loadu(row[k + 1] + j), V::loadu(x[k + 1] + j));
            V::F4 c = V::mul(V::loadu(row[k + 2] + j), V::loadu(x[k + 2] + j));
            V::F4 d = V::mul(V::loadu(row[k + 3] + j), V::loadu(x[k + 3] + j));
            V::transpose(a, b, c, d);
            sum = V::add(V::add(V::add(V::add(sum, a), b), c), d);
        };
        V::F4 sum0 = V::zero();
        V::F4 sum1 = V::zero();
        for (int j = 0; j < whole; j += 4)
        {
            four(sum0, 0, j);
            four(sum1, 4, j);
        }
        float y[8];
        V::storeu(y, sum0);
        V::storeu(y + 4, sum1);
        for (int k = 0; k < 8; k++)
        {
            for (int j = whole; j < taps; j++)
            {
                y[k] += row[k][j] * x[k][j];
            }
            out[i + k] = bandLimitSample(y[k]);
        }
    }
    return i;
}

} // namespace
} // namespace qvr::audio

extern "C" void VR_SndFullPrepare(int step)
{
    int half = 0;
    if (!bandLimitTable(step, half))
    {
        S_MixJoin(); // (the pool's mix reads the tables)
        makeBandLimitTable(step);
    }
}

// A sound resampled to the mix's rate band-limited, where Quake holds each sample (S_HeldRun: an 11 kHz
// sound's spectrum repeats above 5.5 kHz: images that Quake's 11 kHz lowpass takes out and a mix without it plays as
// hiss and aliasing). A windowed sinc (Blackman, ~30 zero crossings a side): -6 dB at 0.475 of the lower of the two
// rates (5.24 kHz for an 11025 Hz sound, 10.5 for 22050), flat to ~0.43 of it, under -70 dB from ~0.52; DC gain 1.
// Output i is at the sound's sample i x step / 256, S_HeldRun's timing (so a channel passes between Quake's mix
// and a voice where it was), so its fraction is one of 256 phases, each with its own row of taps. A looping sound's
// samples past its end are its loop's start again, and before its loop (from the loop on) the loop's end. Given at
// 1/S_FULLBAND_SCALE: a sound clipped at full scale (id's explosions) overshoots it band-limited, and clipped again it
// was hiss (r_exp3: its share above 5.8 kHz -54 dB, -89 kept whole). Made as it is mixed: a copy of every loaded sound
// so was 76 MB in ad_tears, for the few playing.
extern "C" void VR_SndFullRun(const sfxcache_t* sc, int pos, int count, short* out)
{
    int                half  = 0;
    const float* const table = bandLimitTable(sc->step, half);
    if (!table) // (its rate too high for a filter)
    {
        S_HeldRun(sc, pos, count, out);
        for (int i = 0; i < count; i++)
        {
            out[i] = static_cast<short>(out[i] / S_FULLBAND_SCALE);
        }
        return;
    }
    const int  taps  = 2 * half;
    const bool loops = sc->inloop >= 0 && sc->inloop < sc->insamples;
    float      src[bandLimitWindow];
    for (int done = 0; done < count;)
    {
        const long long at   = static_cast<long long>(pos + done) * sc->step; // in S_STEP_ONEths of the sound's samples
        const long long base = at >> S_STEP_SHIFT;
        const bool      inLoop = loops && base >= sc->inloop;
        // As many as the window has samples for, on one side of the loop's start.
        long long last = base + bandLimitWindow - taps - 1;
        if (loops && !inLoop)
        {
            last = za::min(last, static_cast<long long>(sc->inloop) - 1);
        }
        const int n     = static_cast<int>(za::min(static_cast<long long>(count - done),
                                                   ((last << S_STEP_SHIFT) + (S_STEP_ONE - 1) - at) / sc->step + 1));
        const int phase = static_cast<int>(at & (S_STEP_ONE - 1));
        bandLimitSource(sc,
                        base - half + 1,
                        static_cast<int>((phase + static_cast<long long>(n - 1) * sc->step) >> S_STEP_SHIFT) + taps,
                        inLoop,
                        src);
        // (what one leaves goes to the next)
        int        made = 0;
        const auto rest = [&](auto kernel)
        {
            const long long from = phase + static_cast<long long>(made) * sc->step;
            made += kernel(table,
                           taps,
                           sc->step,
                           static_cast<int>(from & (S_STEP_ONE - 1)),
                           src + (from >> S_STEP_SHIFT),
                           n - made,
                           out + done + made);
        };
        if (S_STEP_ONE % sc->step == 0)
        {
            rest(bandLimitEven);
        }
        rest(bandLimitAny);
        rest(bandLimitOnes);
        done += n;
    }
}

namespace qvr::audio
{
namespace
{

// The band-limited sounds read between their samples (slow motion, Doppler; vr_snd_fullband): a 32-tap windowed sinc
// (Blackman, -6 dB at 0.47 of the rate) at 512 fractions of a sample. Linear interpolation, read at a quarter speed,
// left images of the sound's highs at -21 to -40 dB (8-14 kHz), which Quake's 11 kHz lowpass used to take out.
constexpr int     interpTaps   = 32;
constexpr int     interpHalf   = interpTaps / 2;
constexpr int     interpPhases = 512;
za::Vector<float> interpTable; // (made at init)

} // namespace

void makeInterpTable()
{
    constexpr double pi     = 3.14159265358979;
    constexpr double cutoff = 0.47;
    interpTable.resize(static_cast<za::SizeT>(interpPhases + 1) * interpTaps, 0.f);
    for (int p = 0; p <= interpPhases; p++)
    {
        float* row = interpTable.data() + static_cast<za::SizeT>(p) * interpTaps;
        double sum = 0.0;
        for (int j = 0; j < interpTaps; j++)
        {
            const double t    = p / static_cast<double>(interpPhases) + (interpHalf - 1 - j);
            const double sinc = t == 0.0 ? 2.0 * cutoff : za::sin(2.0 * pi * cutoff * t) / (pi * t);
            const double x    = t / interpHalf;
            const double w    = za::abs(x) >= 1.0 ? 0.0 : 0.42 + 0.5 * za::cos(pi * x) + 0.08 * za::cos(2.0 * pi * x);
            row[j]            = static_cast<float>(sinc * w);
            sum += sinc * w;
        }
        for (int j = 0; j < interpTaps; j++)
        {
            row[j] = static_cast<float>(row[j] / sum);
        }
    }
}

} // namespace qvr::audio

extern "C" void VR_SndFullBegin(vrsndfull_t* r, const sfxcache_t* sc)
{
    r->sc    = sc;
    r->first = r->count = 0;
}

namespace
{

// The reader's samples from `first` on made: at most `count`, those past the sound's end its loop's start again (or
// silence), those before its start a loop from 0's end (or silence).
void fullRead(vrsndfull_t& r, int first, int count)
{
    const sfxcache_t* sc      = r.sc;
    const int         length  = sc->length;
    const int         loopLen = sc->loopstart >= 0 && sc->loopstart < length ? length - sc->loopstart : 0;
    r.first                   = first;
    r.count                   = count;
    for (int i = 0; i < count;)
    {
        int n = first + i;
        if (n >= length)
        {
            n = loopLen > 0 ? sc->loopstart + (n - length) % loopLen : -1;
        }
        else if (n < 0)
        {
            if (sc->loopstart == 0 && loopLen > 0)
            {
                const int k = n % loopLen;
                n           = k < 0 ? k + loopLen : k;
            }
            else
            {
                n = -1;
            }
        }
        if (n < 0)
        {
            r.samples[i++] = 0;
            continue;
        }
        const int run = za::min(count - i, length - n);
        VR_SndFullRun(sc, n, run, r.samples + i);
        i += run;
    }
}

} // namespace

extern "C" float VR_SndFullAt(vrsndfull_t* r, double pos, int ahead)
{
    constexpr int size  = static_cast<int>(sizeof(r->samples) / sizeof(r->samples[0]));
    const int     i0    = static_cast<int>(pos);
    const double  frac  = pos - i0;
    const int     first = i0 - interpHalf + 1;
    if (first < r->first || first + interpTaps > r->first + r->count)
    {
        const int most = za::min(size, r->sc->length + interpHalf - first); // (the last that a position in it reads)
        fullRead(*r, first, za::clamp((interpTaps + ahead + 16) & ~15, interpTaps, za::max(interpTaps, most))); // (whole blocks)
    }
    const short* s = r->samples + (first - r->first);
    if (interpTable.empty())
    {
        return static_cast<float>(s[interpHalf - 1] + (s[interpHalf] - s[interpHalf - 1]) * frac);
    }
    const float* row = interpTable.data() + static_cast<za::SizeT>(frac * interpPhases + 0.5) * interpTaps;
    if (first >= 0 && first + interpTaps <= r->sc->length)
    {
        // Eight taps at a time (vr_simd.hpp: SSE2 on x64, NEON on ARM): two sums of four lanes, added at the end (the
        // same taps as one by one, summed in another order: within a few units in the last place).
        static_assert(interpTaps % 8 == 0);
        using V    = simd::Native;
        V::F4 acc0 = V::zero();
        V::F4 acc1 = V::zero();
        for (int j = 0; j < interpTaps; j += 8)
        {
            V::F4 lo, hi;
            V::widenS16(s + j, lo, hi);
            acc0 = V::add(acc0, V::mul(V::loadu(row + j), lo));
            acc1 = V::add(acc1, V::mul(V::loadu(row + j + 4), hi));
        }
        return V::hsum(V::add(acc0, acc1));
    }
    float y = 0.f; // (at its ends: one by one)
    for (int j = 0; j < interpTaps; j++)
    {
        y += row[j] * static_cast<float>(s[j]);
    }
    return y;
}
