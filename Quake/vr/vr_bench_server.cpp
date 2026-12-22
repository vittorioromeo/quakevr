#include "vr_bench_hosted.hpp"
#include "vr_progs.hpp"
#include "cmd.h"
#include "host.h"
#include "console.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include <stdio.h>
#include <stdlib.h>
namespace qvr::bench
{
void serverCounts(int& edicts, int& monsters)
{
    if (sv.active && sv.qcvm.progs)
    {
        progs::ServerVm serverVm;
        progs::forEachEdict(1,
                            [&](edict_t* ent)
        {
            edicts++;
            if (!ZA_STRNCMP(PR_GetString(ent->v.classname), "monster_", 8) && ent->v.deadflag == 0.f && ent->v.health > 0.f)
            {
                monsters++;
            }
        });
    }
}
namespace
{
// vr_bench_statehash: one FNV-1a hash of the server's whole entity state (every edict's free flag and, in use, all its
// QuakeC fields) and the edict count, for checking that an optimisation leaves the game the same: the same script on
// two builds, the hashes compared (BENCHMARKS.md "Dawn of the Machine"; Debug > Profiling and Memory).
void stateHash_f()
{
    if (!sv.active || !sv.qcvm.progs)
    {
        Con_Printf("vr_bench_statehash: no server\n");
        return;
    }
    progs::ServerVm serverVm;
    za::U64         h   = 1469598103934665603ull;
    const auto      mix = [&h](const void* data, za::SizeT size)
    {
        const auto* bytes = static_cast<const unsigned char*>(data);
        for (za::SizeT i = 0; i < size; i++)
        {
            h = (h ^ bytes[i]) * 1099511628211ull;
        }
    };
    const za::SizeT fieldBytes = static_cast<za::SizeT>(qcvm->progs->entityfields) * 4u;
    int             used       = 0;
    for (int i = 0; i < qcvm->num_edicts; i++)
    {
        edict_t*            ent    = EDICT_NUM(i);
        const unsigned char isFree = ent->free ? 1 : 0;
        mix(&isFree, 1);
        if (!ent->free)
        {
            mix(&ent->v, fieldBytes);
            used++;
        }
    }
    Con_Printf("vr_bench_statehash: %d edicts (%d in use), time %.3f, %016llx\n",
               qcvm->num_edicts,
               used,
               qcvm->time,
               static_cast<unsigned long long>(h));
    // vr_bench_statehash fields: also a hash per QuakeC field (over the edicts in use), to find what two runs differ in.
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "fields"))
    {
        for (int f = 1; f < qcvm->progs->numfielddefs; f++)
        {
            const ddef_t& def = qcvm->fielddefs[f];
            za::U64       fh  = 1469598103934665603ull;
            progs::forEachEdict(0,
                                [&](edict_t* ent)
            {
                const auto* bytes = reinterpret_cast<const unsigned char*>(&ent->v) + def.ofs * 4;
                for (int k = 0; k < 4; k++)
                {
                    fh = (fh ^ bytes[k]) * 1099511628211ull;
                }
            });
            Con_Printf("statefield %s %016llx\n", PR_GetString(def.s_name), static_cast<unsigned long long>(fh));
        }
    }
    // vr_bench_statehash values <prefix> <ent>...: those edicts' fields named <prefix>... each as its float, %.9g (what
    // two runs' differing fields hold: mp_test.py lockstep, B14c)
    if (Cmd_Argc() > 3 && !q_strcasecmp(Cmd_Argv(1), "values"))
    {
        const char*     prefix = Cmd_Argv(2);
        const za::SizeT n      = ZA_STRLEN(prefix);
        for (int a = 3; a < Cmd_Argc(); a++)
        {
            const int e = atoi(Cmd_Argv(a));
            if (e <= 0 || e >= qcvm->num_edicts || EDICT_NUM(e)->free)
            {
                continue;
            }
            const auto* v = reinterpret_cast<const float*>(&EDICT_NUM(e)->v);
            for (int f = 1; f < qcvm->progs->numfielddefs; f++)
            {
                const ddef_t& def  = qcvm->fielddefs[f];
                const char*   name = PR_GetString(def.s_name);
                if (!ZA_STRNCMP(name, prefix, n))
                {
                    Con_Printf("statevalue %d %s %.9g\n", e, name, static_cast<double>(v[def.ofs]));
                }
            }
        }
        Con_Printf("statevalue end\n");
    }
}

// vr_bench_statetrace <file> | stop: after every server tick, one record of the whole QuakeC state into <file> (two
// runs of a script compared tick by tick: Misc/quakevr/statetrace_diff.py names the first tick, field and edict that
// differ; qcleak, ROUND26). First "n" and the fields' names; each tick: "t <host frame> <server time> <tick length>
// <realtime> <edicts> <hash>" (times as %a: exact), then "f" and each field's hash over the edicts in use (field
// order), then "e" and each edict's hash (0 free). The clocks are on the line for reading, not in the hashes. A string
// field goes in by its text and an entity field by its edict number: what they hold differs from build to build.
struct StateTrace
{
    FILE*   file{nullptr};
    za::U64 ticks{0};
};
StateTrace stateTrace; // seat-shared: the server's state, one trace a process

void stateTrace_f()
{
    StateTrace& t = stateTrace;
    if (t.file)
    {
        fclose(t.file);
        Con_Printf("vr_bench_statetrace: %llu ticks written\n", static_cast<unsigned long long>(t.ticks));
        t.file = nullptr;
    }
    if (Cmd_Argc() < 2 || !q_strcasecmp(Cmd_Argv(1), "stop"))
    {
        if (Cmd_Argc() < 2)
        {
            Con_Printf("vr_bench_statetrace <file> | stop: the QuakeC state after every server tick, into <file>\n");
        }
        return;
    }
    t.file  = fopen(Cmd_Argv(1), "w");
    t.ticks = 0;
    Con_Printf("vr_bench_statetrace: %s %s\n", Cmd_Argv(1), t.file ? "started" : "could not be opened");
}

void stateTraceTick()
{
    StateTrace& t = stateTrace;
    if (!t.file || !sv.active || !qcvm || !qcvm->progs)
    {
        return;
    }
    constexpr za::U64 basis = 1469598103934665603ull;
    const auto        mix   = [](za::U64 h, const unsigned char* bytes, za::SizeT size)
    {
        for (za::SizeT i = 0; i < size; i++)
        {
            h = (h ^ bytes[i]) * 1099511628211ull;
        }
        return h;
    };
    const za::SizeT words  = static_cast<za::SizeT>(qcvm->progs->entityfields);
    const int       fields = qcvm->progs->numfielddefs;
    const int       edicts = qcvm->num_edicts;
    if (t.ticks == 0) // the fields' names, once: "n" and each name in the "f" lines' order
    {
        fputc('n', t.file);
        for (int f = 1; f < fields; f++)
        {
            fprintf(t.file, " %s", PR_GetString(qcvm->fielddefs[f].s_name));
        }
        fputc('\n', t.file);
    }
    za::U64             whole = basis;
    za::Vector<za::U64> ofField, ofEdict;
    za::Vector<int>     is; // an edict's fields: a string is a hash of its text, an entity its edict's number
    ofField.resize(static_cast<za::SizeT>(fields), basis);
    ofEdict.resize(static_cast<za::SizeT>(edicts), 0);
    is.resize(words, 0);
    const auto wordOf = [&is](int at) { return reinterpret_cast<const unsigned char*>(&is[static_cast<za::SizeT>(at)]); };
    for (int i = 0; i < edicts; i++)
    {
        const edict_t*      ent    = EDICT_NUM(i);
        const unsigned char isFree = ent->free ? 1 : 0;
        whole                      = mix(whole, &isFree, 1);
        if (ent->free)
        {
            continue;
        }
        ZA_MEMCPY(is.data(), &ent->v, words * 4u);
        for (int f = 1; f < fields; f++)
        {
            const ddef_t&     def  = qcvm->fielddefs[f];
            int&              word = is[static_cast<za::SizeT>(def.ofs)];
            const int         type = def.type & ~DEF_SAVEGLOBAL;
            const char* const text = type == ev_string ? PR_StringIfAny(word) : nullptr;
            if (text)
            {
                word = static_cast<int>(mix(basis, reinterpret_cast<const unsigned char*>(text), ZA_STRLEN(text)));
            }
            else if (type == ev_entity && word % qcvm->edict_size == 0)
            {
                word /= qcvm->edict_size; // (its place in memory: another build's edicts may be larger)
            }
        }
        for (int f = 1; f < fields; f++)
        {
            za::U64& h = ofField[static_cast<za::SizeT>(f)];
            h          = mix(h, wordOf(qcvm->fielddefs[f].ofs), 4);
        }
        whole                              = mix(whole, wordOf(0), words * 4u);
        ofEdict[static_cast<za::SizeT>(i)] = mix(basis, wordOf(0), words * 4u);
    }
    fprintf(t.file,
            "t %d %a %a %a %d %016llx\nf",
            host_framecount,
            qcvm->time,
            host_frametime,
            realtime,
            edicts,
            static_cast<unsigned long long>(whole));
    for (int f = 1; f < fields; f++)
    {
        fprintf(t.file, " %llx", static_cast<unsigned long long>(ofField[static_cast<za::SizeT>(f)]));
    }
    fputs("\ne", t.file);
    for (const za::U64 h : ofEdict)
    {
        fprintf(t.file, " %llx", static_cast<unsigned long long>(h));
    }
    fputc('\n', t.file);
    t.ticks++;
}

} // namespace

// host.c, after each server tick (the server's QuakeC VM current). (C linkage: the namespace doesn't name it.)
extern "C" void VR_BenchStateTraceTick(void)
{
    stateTraceTick();
}

void registerServerCommands()
{
    Cmd_AddCommand("vr_bench_statehash", stateHash_f);
    Cmd_AddCommand("vr_bench_statetrace", stateTrace_f);
}
} // namespace qvr::bench
