// vr_dlssnr.cpp -- DLSS 5 Neural Rendering through a player's own injector (vr_dlssnr.hpp; TEMPORAL.md 9c.4 (a), 9c.8).
// Nothing here loads or calls the injector or NVIDIA's DLL: files are looked for, OptiScaler.ini read and written, the
// injector's version read from its file's bytes, and the process's module list asked whether it is loaded.

#include "vr_dlssnr.hpp"

#if defined(_WIN32) && !defined(__ANDROID__)
#include "q_windows.h"
#define QVR_DLSSNR 1
#endif

#include "q_types.h"
#include "cvar_type.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "q_gl.h"
#include "glquake.h" // (gl_renderer: NVIDIA's RTX 50 rule)
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_flat.hpp"

#include "Zancle/Container/Vector.hpp"

#include <stdio.h>
#include <string.h>

namespace qvr::dlssnr
{

#ifdef QVR_DLSSNR

namespace
{

constexpr int kUpscaleDlss = 4; // vr_flat_upscale's DLSS
constexpr const char* kIni = "OptiScaler.ini";
constexpr const char* kBackup = "OptiScaler.ini.qvr-backup"; // the ini as it was before Quake VR first wrote it
constexpr const char* kSection = "DlssNr";
constexpr const char* kKey = "Enabled";
// OptiScaler's DLL as shipped, and the names its README has players rename it to (a proxy the game loads)
constexpr const char* kProxies[] = {"OptiScaler.dll", "OptiScaler.asi", "dxgi.dll", "winmm.dll", "version.dll",
    "dbghelp.dll", "d3d12.dll", "wininet.dll", "winhttp.dll"};
constexpr int kProxyCount = static_cast<int>(sizeof(kProxies) / sizeof(kProxies[0]));
constexpr const char* kNrDll = "nvngx_dlssnr.dll"; // NVIDIA's DLSS 5 runtime: the player's own copy
constexpr const char* kRenodx = "renodx-dlss5.addon64";
constexpr const char* kReshade = "ReShade.ini";
constexpr int kVersionReadMax = 64 << 20; // the injector's file read for its version only up to this size

constexpr const char* kNoInjector =
    "No DLSS 5 injector found next to the game's exe. Quake VR ships none and downloads none: a player's own "
    "OptiScaler_DLSSNR can be used, unsupported (docs/vr-port/TEMPORAL.md 9c.8 says how).";
constexpr const char* kNoSection =
    "OptiScaler is next to the game's exe, but its OptiScaler.ini has no [DlssNr] section: mainline OptiScaler has no "
    "DLSS 5, its OptiScaler_DLSSNR fork does (docs/vr-port/TEMPORAL.md 9c.8).";
constexpr const char* kNoProxy =
    "OptiScaler.ini has a [DlssNr] section, but no OptiScaler DLL is next to the game's exe (OptiScaler.dll, renamed "
    "to dxgi.dll, winmm.dll or version.dll; docs/vr-port/TEMPORAL.md 9c.8).";

using Bytes = za::Vector<char>;

struct Found
{
    bool scanned = false;
    char dir[1024] = {}; // the folder searched, UTF-8, with its trailing slash
    bool exeDir = false; // the exe's own (not vr_flat_dlss_nr_dir): the module list asked too
    bool ini = false;
    bool section = false;    // [DlssNr] in OptiScaler.ini
    bool iniEnabled = false; // its Enabled when read
    int proxy = -1;          // kProxies' index found as a file
    int loaded = -1;         // kProxies' index loaded in the process from that folder
    bool nrDll = false;
    bool renodx = false;
    bool reshade = false;
    bool versionTried = false;
    char version[48] = {}; // the injector file's version ("" unreadable)
};

struct State
{
    Found f;
    bool synced = false;  // vr_flat_dlss_nr set from the ini (once a scan)
    bool quiet = false;   // set by this file: its callback writes nothing
    bool changed = false; // the ini written this session: applies at the next start
    char line[64] = {};   // statusLine's text
    char msg[256] = {};   // the last write's outcome (vr_dlss_nr_status, the test)
};
State s; // seat-shared: the one game folder's injector

// ---- files (UTF-8 paths, wide for Windows) ----

void widen(const char* in, wchar_t* out, int len)
{
    if(MultiByteToWideChar(CP_UTF8, 0, in, -1, out, len) <= 0)
    {
        out[0] = 0;
    }
}

[[nodiscard]] FILE* openFile(const char* path, const wchar_t* mode)
{
    wchar_t w[1100];
    widen(path, w, 1100);
    return _wfopen(w, mode);
}

[[nodiscard]] bool exists(const char* path)
{
    wchar_t w[1100];
    widen(path, w, 1100);
    const DWORD a = GetFileAttributesW(w);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

// The exe's folder, UTF-8, with its trailing backslash.
void exeFolder(char* out, int len)
{
    wchar_t w[1024];
    const DWORD n = GetModuleFileNameW(nullptr, w, 1024);
    w[n < 1024 ? n : 0] = 0;
    if(WideCharToMultiByte(CP_UTF8, 0, w, -1, out, len, nullptr, nullptr) <= 0)
    {
        out[0] = 0;
    }
    for(char* p = out + strlen(out); p > out; p--)
    {
        if(p[-1] == '\\' || p[-1] == '/')
        {
            *p = 0;
            return;
        }
    }
}

[[nodiscard]] bool readFile(const char* path, Bytes& out, long most)
{
    out.clear();
    FILE* f = openFile(path, L"rb");
    if(!f)
    {
        return false;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    size = size < 0 ? 0 : (size > most ? most : size);
    out.resize(static_cast<decltype(out.size())>(size));
    const bool ok = size == 0 || fread(out.data(), 1, static_cast<size_t>(size), f) == static_cast<size_t>(size);
    fclose(f);
    return ok;
}

[[nodiscard]] bool writeFile(const char* path, const char* data, int len)
{
    FILE* f = openFile(path, L"wb");
    if(!f)
    {
        return false;
    }
    const bool ok = len == 0 || fwrite(data, 1, static_cast<size_t>(len), f) == static_cast<size_t>(len);
    return fclose(f) == 0 && ok;
}

// `path` replaced by `data` through a temporary file beside it (never half written).
[[nodiscard]] bool replaceFile(const char* path, const char* data, int len)
{
    char tmp[1100];
    q_snprintf(tmp, sizeof(tmp), "%s.qvr-tmp", path);
    if(!writeFile(tmp, data, len))
    {
        return false;
    }
    wchar_t from[1100], to[1100];
    widen(tmp, from, 1100);
    widen(path, to, 1100);
    return MoveFileExW(from, to, MOVEFILE_REPLACE_EXISTING) != 0;
}

// `path` and the folders above it made where missing (the test's folder)
void makeDir(const char* path)
{
    wchar_t w[1100];
    widen(path, w, 1100);
    for(wchar_t* p = w + (wcslen(w) > 3 ? 3 : 0); *p; p++) // (past a drive's "C:/")
    {
        if(*p == L'/' || *p == L'\\')
        {
            const wchar_t c = *p;
            *p = 0;
            CreateDirectoryW(w, nullptr);
            *p = c;
        }
    }
    CreateDirectoryW(w, nullptr);
}

void scan();

// `name` in the folder searched (scanned first: a changed vr_flat_dlss_nr_dir)
void pathOf(char* out, int len, const char* name)
{
    scan();
    q_snprintf(out, static_cast<size_t>(len), "%s%s", s.f.dir, name);
}

// ---- OptiScaler.ini ----

struct Line
{
    int start, end, next; // [start, end): the text without its line ending; next: the following line's start
};

[[nodiscard]] Line lineAt(const char* t, int len, int pos)
{
    int e = pos;
    while(e < len && t[e] != '\n' && t[e] != '\r')
    {
        e++;
    }
    int n = e;
    if(n < len && t[n] == '\r')
    {
        n++;
    }
    if(n < len && t[n] == '\n')
    {
        n++;
    }
    return {pos, e, n};
}

[[nodiscard]] int skipBlanks(const char* t, int i, int end)
{
    while(i < end && (t[i] == ' ' || t[i] == '\t'))
    {
        i++;
    }
    return i;
}

[[nodiscard]] bool sameNoCase(const char* t, int from, int to, const char* word)
{
    const int n = static_cast<int>(strlen(word));
    return to - from == n && q_strncasecmp(t + from, word, static_cast<size_t>(n)) == 0;
}

// Where [DlssNr]'s Enabled value is: 0 no such section, 1 the section without the key (`header` its header line), 2 the
// key's value at [vs, ve) (blanks and a trailing comment left out).
struct Spot
{
    int kind = 0;
    Line header{0, 0, 0};
    int vs = 0, ve = 0;
};

[[nodiscard]] Spot findEnabled(const char* t, int len)
{
    Spot spot;
    bool in = false;
    for(int pos = 0; pos < len;)
    {
        const Line l = lineAt(t, len, pos);
        pos = l.next > l.start ? l.next : len;
        const int a = skipBlanks(t, l.start, l.end);
        if(a < l.end && t[a] == '[')
        {
            int b = a + 1;
            while(b < l.end && t[b] != ']')
            {
                b++;
            }
            const int ns = skipBlanks(t, a + 1, b);
            int ne = b;
            while(ne > ns && (t[ne - 1] == ' ' || t[ne - 1] == '\t'))
            {
                ne--;
            }
            in = b < l.end && sameNoCase(t, ns, ne, kSection);
            if(in && spot.kind == 0)
            {
                spot.kind = 1;
                spot.header = l;
            }
            continue;
        }
        if(!in || a >= l.end || t[a] == ';' || t[a] == '#')
        {
            continue;
        }
        int eq = a;
        while(eq < l.end && t[eq] != '=')
        {
            eq++;
        }
        int ke = eq;
        while(ke > a && (t[ke - 1] == ' ' || t[ke - 1] == '\t'))
        {
            ke--;
        }
        if(eq >= l.end || !sameNoCase(t, a, ke, kKey))
        {
            continue;
        }
        spot.kind = 2;
        spot.vs = skipBlanks(t, eq + 1, l.end);
        int ve = spot.vs;
        while(ve < l.end && t[ve] != ';' && t[ve] != '#')
        {
            ve++;
        }
        while(ve > spot.vs && (t[ve - 1] == ' ' || t[ve - 1] == '\t'))
        {
            ve--;
        }
        spot.ve = ve;
        return spot;
    }
    return spot;
}

[[nodiscard]] bool truthy(const char* t, int from, int to)
{
    return sameNoCase(t, from, to, "true") || sameNoCase(t, from, to, "1") || sameNoCase(t, from, to, "yes") ||
           sameNoCase(t, from, to, "on"); // ("auto", OptiScaler's default, and anything else: off)
}

void append(Bytes& out, const char* p, int n)
{
    for(int i = 0; i < n; i++)
    {
        out.pushBack(p[i]);
    }
}

// The ini's text with [DlssNr] Enabled set (every other byte kept; the key added under the header when missing).
// False: no [DlssNr] section.
[[nodiscard]] bool setEnabled(const char* t, int len, bool on, Bytes& out)
{
    const Spot spot = findEnabled(t, len);
    if(spot.kind == 0)
    {
        return false;
    }
    const char* value = on ? "true" : "false";
    out.clear();
    if(spot.kind == 2)
    {
        append(out, t, spot.vs);
        append(out, value, static_cast<int>(strlen(value)));
        append(out, t + spot.ve, len - spot.ve);
        return true;
    }
    // the header's own line ending (the file's first one, or CRLF, when the header ends the file)
    const Line h = spot.header;
    const char* eol = t + h.end;
    int eolLen = h.next - h.end;
    if(eolLen == 0)
    {
        const Line first = lineAt(t, len, 0);
        eol = first.next > first.end ? t + first.end : "\r\n";
        eolLen = first.next > first.end ? first.next - first.end : 2;
    }
    append(out, t, h.end);
    append(out, eol, eolLen);
    append(out, kKey, static_cast<int>(strlen(kKey)));
    append(out, "=", 1);
    append(out, value, static_cast<int>(strlen(value)));
    if(h.next < len || h.next > h.end)
    {
        append(out, eol, eolLen);
    }
    append(out, t + h.next, len - h.next);
    return true;
}

// ---- the injector's version: VS_FIXEDFILEINFO found in the file's bytes (never loaded) ----

void readVersion()
{
    if(s.f.versionTried || s.f.proxy < 0)
    {
        return;
    }
    s.f.versionTried = true;
    char path[1100];
    pathOf(path, sizeof(path), kProxies[s.f.proxy]);
    Bytes b;
    if(!readFile(path, b, kVersionReadMax))
    {
        return;
    }
    const char* t = b.data();
    const int n = static_cast<int>(b.size());
    constexpr char key[] = "VS_VERSION_INFO";
    constexpr int keyLen = 15;
    for(int i = 0; i + keyLen * 2 + 64 < n; i++)
    {
        bool match = true;
        for(int k = 0; k < keyLen && match; k++)
        {
            match = t[i + k * 2] == key[k] && t[i + k * 2 + 1] == 0;
        }
        if(!match)
        {
            continue;
        }
        for(int j = i + keyLen * 2; j + 16 <= n && j < i + keyLen * 2 + 64; j++)
        {
            const auto u = [&](int at) {
                return static_cast<unsigned>(static_cast<unsigned char>(t[at])) |
                       static_cast<unsigned>(static_cast<unsigned char>(t[at + 1])) << 8 |
                       static_cast<unsigned>(static_cast<unsigned char>(t[at + 2])) << 16 |
                       static_cast<unsigned>(static_cast<unsigned char>(t[at + 3])) << 24;
            };
            if(u(j) == 0xFEEF04BDu)
            {
                const unsigned ms = u(j + 8), ls = u(j + 12);
                q_snprintf(s.f.version, sizeof(s.f.version), "%u.%u.%u.%u", ms >> 16, ms & 0xFFFFu, ls >> 16, ls & 0xFFFFu);
                return;
            }
        }
    }
}

// ---- the scan ----

void scan()
{
    if(s.f.scanned)
    {
        return;
    }
    s.f = Found{};
    s.f.scanned = true;
    const char* over = vr_flat_dlss_nr_dir.string;
    if(over && over[0])
    {
        const size_t n = strlen(over);
        const bool slash = over[n - 1] == '/' || over[n - 1] == '\\';
        q_snprintf(s.f.dir, sizeof(s.f.dir), "%s%s", over, slash ? "" : "/");
    }
    else
    {
        exeFolder(s.f.dir, sizeof(s.f.dir));
        s.f.exeDir = true;
    }
    char path[1100];
    pathOf(path, sizeof(path), kIni);
    Bytes b;
    s.f.ini = readFile(path, b, 1 << 20);
    if(s.f.ini)
    {
        const Spot spot = findEnabled(b.data(), static_cast<int>(b.size()));
        s.f.section = spot.kind != 0;
        s.f.iniEnabled = spot.kind == 2 && truthy(b.data(), spot.vs, spot.ve);
    }
    for(int i = 0; i < kProxyCount && s.f.proxy < 0; i++)
    {
        pathOf(path, sizeof(path), kProxies[i]);
        s.f.proxy = exists(path) ? i : -1;
    }
    pathOf(path, sizeof(path), kNrDll);
    s.f.nrDll = exists(path);
    pathOf(path, sizeof(path), kRenodx);
    s.f.renodx = exists(path);
    pathOf(path, sizeof(path), kReshade);
    s.f.reshade = exists(path);
}

// A proxy loaded in the process from the exe's folder (asked each time: OptiScaler as dxgi.dll loads with D3D).
void checkLoaded()
{
    s.f.loaded = -1;
    if(!s.f.exeDir)
    {
        return;
    }
    for(int i = 0; i < kProxyCount && s.f.loaded < 0; i++)
    {
        wchar_t w[64];
        widen(kProxies[i], w, 64);
        const HMODULE m = GetModuleHandleW(w);
        char path[1100];
        wchar_t wp[1024];
        const DWORD n = m ? GetModuleFileNameW(m, wp, 1024) : 0;
        wp[n < 1024 ? n : 0] = 0;
        if(n && WideCharToMultiByte(CP_UTF8, 0, wp, -1, path, sizeof(path), nullptr, nullptr) > 0)
        {
            const size_t d = strlen(s.f.dir);
            s.f.loaded = strlen(path) > d && q_strncasecmp(path, s.f.dir, d) == 0 && !strpbrk(path + d, "\\/") ? i : -1;
        }
    }
}

[[nodiscard]] bool injector()
{
    return s.f.section && s.f.proxy >= 0;
}

// vr_flat_dlss_nr set to the ini's Enabled, once a scan (its default stays Off: after the engine's start)
void sync()
{
    scan();
    if(s.synced)
    {
        return;
    }
    s.synced = true;
    const float want = injector() && s.f.iniEnabled ? 1.f : 0.f;
    if(vr_flat_dlss_nr.value != want)
    {
        s.quiet = true;
        Cvar_SetValueQuick(&vr_flat_dlss_nr, want);
        s.quiet = false;
    }
}

// vr_flat_dlss_nr changed: [DlssNr] Enabled written (a backup the first time), or set back with no injector.
void onChanged(cvar_t* var)
{
    if(s.quiet)
    {
        return;
    }
    scan();
    s.synced = true; // (the player's choice wins over the ini's)
    const bool on = var->value != 0.f;
    char path[1100];
    pathOf(path, sizeof(path), kIni);
    Bytes was, now;
    if(!injector() || !readFile(path, was, 1 << 20) ||
        !setEnabled(was.data(), static_cast<int>(was.size()), on, now))
    {
        q_snprintf(s.msg, sizeof(s.msg), "dlss_nr: not switched: %s", unavailableReason() ? unavailableReason() : "OptiScaler.ini unreadable");
        Con_Printf("%s\n", s.msg);
        if(on)
        {
            s.quiet = true;
            Cvar_SetValueQuick(var, 0.f);
            s.quiet = false;
        }
        return;
    }
    if(now.size() == was.size() && memcmp(now.data(), was.data(), was.size()) == 0)
    {
        q_snprintf(s.msg, sizeof(s.msg), "dlss_nr: OptiScaler.ini already [DlssNr] Enabled=%s", on ? "true" : "false");
        return;
    }
    char backup[1100];
    pathOf(backup, sizeof(backup), kBackup);
    const bool backedUp = exists(backup) || writeFile(backup, was.data(), static_cast<int>(was.size()));
    if(!backedUp || !replaceFile(path, now.data(), static_cast<int>(now.size())))
    {
        q_snprintf(s.msg, sizeof(s.msg), "dlss_nr: couldn't write %s (read-only folder?)", backedUp ? path : backup);
        Con_Printf("%s\n", s.msg);
        return;
    }
    s.f.iniEnabled = on;
    s.changed = true;
    q_snprintf(s.msg, sizeof(s.msg), "dlss_nr: OptiScaler.ini [DlssNr] Enabled=%s (applies at the next start)", on ? "true" : "false");
    Con_Printf("%s\n", s.msg);
}

// NVIDIA's rule (TEMPORAL.md 9c.1): RTX 50 desktop and laptop cards, Blackwell RTX PRO cards, RTX Spark.
[[nodiscard]] bool officialGpu(const char* r)
{
    if(!r)
    {
        return false;
    }
    const char* g = strstr(r, "GeForce RTX 50");
    const bool rtx50 = g && g[14] >= '0' && g[14] <= '9' && g[15] >= '0' && g[15] <= '9';
    return rtx50 || strstr(r, "Blackwell") || strstr(r, "RTX Spark") || strstr(r, "GB10");
}

[[nodiscard]] const char* injectorName()
{
    return s.f.proxy >= 0 ? kProxies[s.f.proxy] : "none";
}

void printStatus()
{
    sync();
    checkLoaded();
    readVersion();
    Con_Printf("dlss_nr: folder %s%s\n", s.f.dir, s.f.exeDir ? " (the exe's)" : " (vr_flat_dlss_nr_dir)");
    Con_Printf("dlss_nr: OptiScaler.ini %s%s, DLL %s%s%s%s\n", s.f.ini ? "found" : "missing",
        s.f.ini ? (s.f.section ? (s.f.iniEnabled ? ", [DlssNr] Enabled" : ", [DlssNr] off") : ", no [DlssNr]") : "",
        injectorName(), s.f.version[0] ? " " : "", s.f.version, s.f.loaded >= 0 ? " (loaded)" : "");
    Con_Printf("dlss_nr: %s %s, RenoDX add-on %s, ReShade %s\n", kNrDll, s.f.nrDll ? "present" : "missing",
        s.f.renodx ? "present (it hooks D3D12 DLSS only: not Quake VR's D3D11 DLSS yet)" : "missing",
        s.f.reshade ? "present" : "missing");
    Con_Printf("dlss_nr: card %s: %s; Upscaling %s; vr_flat_dlss_nr %g%s\n", gl_renderer ? gl_renderer : "?",
        officialGpu(gl_renderer) ? "an RTX 50 (NVIDIA runs DLSS 5 there)" : "not an RTX 50 (NVIDIA runs DLSS 5 on RTX 50 only)",
        static_cast<int>(vr_flat_upscale.value) == kUpscaleDlss ? "DLSS" : "not DLSS (DLSS 5 needs it)", vr_flat_dlss_nr.value,
        s.changed ? " (changed: applies at the next start)" : "");
    const char* why = unavailableReason();
    Con_Printf("dlss_nr: %s\n", why ? why : "the injector can be switched (Scaling > DLSS 5 Neural Rendering)");
}

// ---- vr_dlss_nr_test <folder>: a fake injector in a test folder (never the game's) ----

constexpr const char kSampleIni[] =
    "; OptiScaler.ini (a test's sample)\r\n"
    "[Upscalers]\r\n"
    "Dx11Upscaler=auto\r\n"
    "Enabled=true\r\n"
    "\r\n"
    "[DlssNr]\r\n"
    "; DLSS 5 neural rendering\r\n"
    "Enabled = false ; set by the overlay too\r\n"
    "Model=auto\r\n"
    "\r\n"
    "[Menu]\r\n"
    "Enabled=auto\r\n";
constexpr const char kSampleIniOn[] =
    "; OptiScaler.ini (a test's sample)\r\n"
    "[Upscalers]\r\n"
    "Dx11Upscaler=auto\r\n"
    "Enabled=true\r\n"
    "\r\n"
    "[DlssNr]\r\n"
    "; DLSS 5 neural rendering\r\n"
    "Enabled = true ; set by the overlay too\r\n"
    "Model=auto\r\n"
    "\r\n"
    "[Menu]\r\n"
    "Enabled=auto\r\n";
constexpr const char kNoKeyIni[] = "[Menu]\nScale=1\n[dlssnr]\nModel=auto\n";
constexpr const char kNoKeyIniOn[] = "[Menu]\nScale=1\n[dlssnr]\nEnabled=true\nModel=auto\n";
constexpr const char kMainlineIni[] = "[Upscalers]\r\nDx11Upscaler=auto\r\n";

[[nodiscard]] bool fileIs(const char* path, const char* text)
{
    Bytes b;
    const size_t n = strlen(text);
    return readFile(path, b, 1 << 20) && b.size() == n && memcmp(b.data(), text, n) == 0;
}

void useFolder(const char* dir)
{
    Cvar_Set("vr_flat_dlss_nr_dir", dir);
}

void runTest()
{
    testkit::Tally t;
    if(Cmd_Argc() < 2)
    {
        Con_Printf("vr_dlss_nr_test <folder>: a test folder, made if missing (never the game's own)\n");
        return;
    }
    const char* root = Cmd_Argv(1);
    char dirNone[1024], dirInj[1024], dirMain[1024], dirKey[1024], path[1100];
    q_snprintf(dirNone, sizeof(dirNone), "%s/none", root);
    q_snprintf(dirInj, sizeof(dirInj), "%s/injector", root);
    q_snprintf(dirMain, sizeof(dirMain), "%s/mainline", root);
    q_snprintf(dirKey, sizeof(dirKey), "%s/nokey", root);
    makeDir(root);
    makeDir(dirNone);
    makeDir(dirInj);
    makeDir(dirMain);
    makeDir(dirKey);
    const float upscaleWas = vr_flat_upscale.value;

    // 1. no injector: the row dimmed with the reason (pointing at TEMPORAL's instructions), On refused, nothing written
    useFolder(dirNone);
    const char* why = unavailableReason();
    Con_Printf("dlss_nr_test: none: %s | %s\n", why ? why : "(available)", statusLine());
    t.check(why && strstr(why, "TEMPORAL.md 9c.8"), "dlss_nr_test", "no injector: the row not dimmed with the reason");
    t.check(strstr(statusLine(), "no injector") != nullptr, "dlss_nr_test", "no injector: the status line");
    Cvar_Set("vr_flat_dlss_nr", "1");
    t.check(vr_flat_dlss_nr.value == 0.f, "dlss_nr_test", "no injector: On not refused");
    pathOf(path, sizeof(path), kIni);
    t.check(!exists(path), "dlss_nr_test", "no injector: an ini written");

    // 2. mainline OptiScaler (no [DlssNr]): dimmed with its own reason
    useFolder(dirMain);
    pathOf(path, sizeof(path), kIni);
    t.check(writeFile(path, kMainlineIni, static_cast<int>(strlen(kMainlineIni))), "dlss_nr_test", "the sample unwritable");
    pathOf(path, sizeof(path), "dxgi.dll");
    t.check(writeFile(path, "", 0), "dlss_nr_test", "the fake DLL unwritable");
    useFolder("");
    useFolder(dirMain);
    why = unavailableReason();
    Con_Printf("dlss_nr_test: mainline: %s\n", why ? why : "(available)");
    t.check(why && strstr(why, "no [DlssNr]"), "dlss_nr_test", "mainline OptiScaler: not dimmed with its reason");

    // 3. a fake OptiScaler_DLSSNR (an empty DLL, a sample ini, nvngx_dlssnr.dll): found, the cvar Off as its ini
    useFolder(dirInj);
    char ini[1100], backup[1100];
    pathOf(ini, sizeof(ini), kIni);
    pathOf(backup, sizeof(backup), kBackup);
    t.check(!exists(backup), "dlss_nr_test", "a backup there before the test (use a fresh folder)");
    t.check(writeFile(ini, kSampleIni, static_cast<int>(strlen(kSampleIni))), "dlss_nr_test", "the sample unwritable");
    pathOf(path, sizeof(path), "OptiScaler.dll");
    t.check(writeFile(path, "", 0), "dlss_nr_test", "the fake DLL unwritable");
    pathOf(path, sizeof(path), kNrDll);
    t.check(writeFile(path, "", 0), "dlss_nr_test", "the fake runtime unwritable");
    useFolder("");
    useFolder(dirInj);
    Cvar_SetValueQuick(&vr_flat_upscale, static_cast<float>(kUpscaleDlss));
    why = unavailableReason();
    Con_Printf("dlss_nr_test: injector: %s | %s | dll %s, runtime %d\n", why ? why : "(available)", statusLine(),
        injectorName(), s.f.nrDll ? 1 : 0);
    t.check(!why && s.f.proxy == 0 && s.f.nrDll && s.f.section && !s.f.iniEnabled, "dlss_nr_test", "the injector not found");
    t.check(vr_flat_dlss_nr.value == 0.f, "dlss_nr_test", "the row not Off as the ini");
    t.check(strstr(statusLine(), "DLSS 5") != nullptr, "dlss_nr_test", "no status line");

    // 4. On: only [DlssNr]'s Enabled value changed (its spacing and comment kept), a backup of the original made
    Cvar_Set("vr_flat_dlss_nr", "1");
    Con_Printf("dlss_nr_test: %s | %s\n", s.msg, statusLine());
    t.check(fileIs(ini, kSampleIniOn), "dlss_nr_test", "On: the ini not exactly the sample with Enabled = true");
    t.check(fileIs(backup, kSampleIni), "dlss_nr_test", "On: no backup of the original");
    t.check(s.changed && strstr(statusLine(), "next start"), "dlss_nr_test", "On: no 'applies at the next start'");

    // 5. Off: the ini byte for byte the original again; the backup not made again (still the original)
    Cvar_Set("vr_flat_dlss_nr", "0");
    t.check(fileIs(ini, kSampleIni), "dlss_nr_test", "Off: the ini not back to the original byte for byte");
    t.check(fileIs(backup, kSampleIni), "dlss_nr_test", "Off: the backup overwritten");

    // 6. read back: Enabled=true in the ini sets the row On at the next scan
    t.check(writeFile(ini, kSampleIniOn, static_cast<int>(strlen(kSampleIniOn))), "dlss_nr_test", "the sample unwritable");
    useFolder("");
    useFolder(dirInj);
    (void)unavailableReason();
    t.check(vr_flat_dlss_nr.value == 1.f, "dlss_nr_test", "the row not On as the ini");

    // 7. [DlssNr] without Enabled (lower case, LF endings): the key added under its header, the rest kept
    useFolder(dirKey);
    pathOf(ini, sizeof(ini), kIni);
    t.check(writeFile(ini, kNoKeyIni, static_cast<int>(strlen(kNoKeyIni))), "dlss_nr_test", "the sample unwritable");
    pathOf(path, sizeof(path), "winmm.dll");
    t.check(writeFile(path, "", 0), "dlss_nr_test", "the fake DLL unwritable");
    useFolder("");
    useFolder(dirKey);
    t.check(!unavailableReason() && vr_flat_dlss_nr.value == 0.f, "dlss_nr_test", "no key: not found, or not Off");
    Cvar_Set("vr_flat_dlss_nr", "1");
    t.check(fileIs(ini, kNoKeyIniOn), "dlss_nr_test", "no key: Enabled=true not added under [dlssnr]");

    // 8. NVIDIA's RTX 50 rule on cards' names
    const struct
    {
        const char* name;
        bool ok;
    } cards[] = {{"NVIDIA GeForce RTX 5090/PCIe/SSE2", true}, {"NVIDIA GeForce RTX 5060 Laptop GPU/PCIe/SSE2", true},
        {"NVIDIA GeForce RTX 4090/PCIe/SSE2", false}, {"NVIDIA RTX 5000 Ada Generation/PCIe/SSE2", false},
        {"NVIDIA RTX PRO 6000 Blackwell Workstation Edition/PCIe/SSE2", true}, {"AMD Radeon RX 7900 XTX", false},
        {"NVIDIA GeForce RTX 3080/PCIe/SSE2", false}};
    for(const auto& c : cards)
    {
        t.check(officialGpu(c.name) == c.ok, "dlss_nr_test", c.name);
    }
    Con_Printf("dlss_nr_test: this card: %s (%s)\n", gl_renderer ? gl_renderer : "?", officialGpu(gl_renderer) ? "RTX 50" : "not RTX 50");

    // the game's own folder again (read only: the row set from its ini, or Off)
    useFolder("");
    s.changed = false;
    s.msg[0] = 0;
    (void)unavailableReason();
    Cvar_SetValueQuick(&vr_flat_upscale, upscaleWas);
    t.verdict("dlss_nr_test");
}

} // namespace

const char* unavailableReason()
{
    sync();
    if(injector())
    {
        return nullptr;
    }
    if(s.f.proxy >= 0 && s.f.ini)
    {
        return kNoSection;
    }
    return s.f.section ? kNoProxy : kNoInjector;
}

const char* statusLine()
{
    if(unavailableReason())
    {
        q_strlcpy(s.line, s.f.nrDll ? "DLSS 5: no injector (DLL found)" : "DLSS 5: no injector found", sizeof(s.line));
        return s.line;
    }
    readVersion();
    if(s.changed)
    {
        q_snprintf(s.line, sizeof(s.line), "DLSS 5 %s: applies at next start", s.f.iniEnabled ? "on" : "off");
    }
    else if(!s.f.nrDll)
    {
        q_strlcpy(s.line, "DLSS 5: injector, no nvngx_dlssnr.dll", sizeof(s.line));
    }
    else if(!officialGpu(gl_renderer))
    {
        q_strlcpy(s.line, "DLSS 5: injector found, not an RTX 50", sizeof(s.line));
    }
    else if(static_cast<int>(vr_flat_upscale.value) != kUpscaleDlss)
    {
        q_strlcpy(s.line, "DLSS 5: needs Upscaling DLSS", sizeof(s.line));
    }
    else
    {
        q_snprintf(s.line, sizeof(s.line), "DLSS 5: OptiScaler %s", s.f.version[0] ? s.f.version : "found");
    }
    return s.line;
}

void registerCommands()
{
    Cvar_SetCallback(&vr_flat_dlss_nr, onChanged);
    Cvar_SetCallback(&vr_flat_dlss_nr_dir, [](cvar_t*) {
        s.f.scanned = false;
        s.synced = false;
    });
    Cmd_AddCommand("vr_dlss_nr_status", printStatus);
    Cmd_AddCommand("vr_dlss_nr_test", runTest);
}

#else // (not a Windows PC: no injector to look for)

const char* unavailableReason()
{
    return "DLSS 5 needs Windows and an NVIDIA graphics card.";
}

const char* statusLine()
{
    return "DLSS 5: Windows and NVIDIA only";
}

void registerCommands()
{
}

#endif

} // namespace qvr::dlssnr
