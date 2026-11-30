// vr_fscache.cpp -- the loose files' presence while the game starts and while a map loads (COM_FindFile): each
// directory looked in is listed once, and a file that isn't there is answered from memory. A load looks for hundreds
// of optional files that mostly don't exist (a model's replacement skins in png, tga, jpg, pcx and lmp; its md5 and md3
// replacements; its authored normal maps), each in every game directory: 3500 misses, 0.4-0.7 s of a first map load
// in the file system. Outside those windows every lookup asks the file system, so a file made while the game runs (a
// map compiled in TrenchBroom, a config) is found as before. Inside them a file made, written or removed through the
// engine (Sys_fopen for writing, Sys_remove, Sys_ReplaceFile, Sys_rename: VR_FileCacheForgetFile, after the change)
// forgets its directory's listing, the directory known by its own identity (its volume and file index; its device and
// inode), not by its name: the same directory by another name (relative, through a junction such as the game folder's
// quakevr, in another case or with other separators) is the same; a listing of a directory that wasn't there goes
// with any. When that can't be told (the directory not opened, a directory moved or made: Sys_mkdir, the map
// installer's and the relighting's bulk work) every listing goes (VR_FileCacheForget). (Until 2026-10-12 any write
// forgot them all: the texture caches written in the background while a map loads had the main thread list the same
// directories again and again.)
// The main thread's only: another thread's lookups (the map menu's description parser, ExtraMaps_ParseDescriptions,
// which runs from start-up on while the first maps load) ask the file system, and its writes (a background save)
// leave the forgetting to the main thread's next lookup. It used to share the cache unlocked, and
// a lookup made while the main thread listed a directory or cleared the cache crashed the game now and then (a
// test run's start: an access violation or a fast fail).

#include "vr_testkit.hpp"
#include <fileapi.h>
#include <handleapi.h>
#include <stringapiset.h>
#include "q_stdinc.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "vr_files.hpp"
#include "vr_jobs.hpp"
#include "vr_tracy.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_api.h"


#ifdef _WIN32
#include "q_windows.h"
#else
#include <sys/stat.h>
#endif

namespace
{

za::Atomic<bool> enabled{false};
za::Atomic<bool> forgetAsked{false}; // VR_FileCacheForget from another thread
za::ThreadId owner; // the main thread: VR_FileCacheEnable's first caller (VR_TimeStart, before any other thread)
// By name; looked up by a view of a stack buffer (a transparent hash): no za::String made a lookup (48 K a big map's load).
struct NameHash
{
    using is_transparent = void;
    [[nodiscard]] za::U64 operator()(za::StringView s) const { return ankerl::unordered_dense::hash<za::StringView>{}(s); }
};
struct NameEqual
{
    using is_transparent = void;
    [[nodiscard]] bool operator()(za::StringView a, za::StringView b) const { return a == b; }
};
using Names = ankerl::unordered_dense::set<za::String, NameHash, NameEqual>;

// A directory's identity, whatever the name it is reached by (Windows: its volume's serial and file index; elsewhere
// its device and inode).
struct DirId
{
    za::U64 volume{0};
    za::U64 index{0};
    [[nodiscard]] bool operator==(const DirId&) const = default;
};

// A listed directory: its files (not subdirectories), and who it is (`known` false: it wasn't there, or wasn't opened).
struct Listing
{
    Names files;
    Names stems; // the files' names without their extensions (before the last '.'; VR_FileCacheHasStem)
    DirId id;
    bool known{false};
};
ankerl::unordered_dense::map<za::String, Listing, NameHash, NameEqual> dirs; // by its name as looked up (folded)

// The names COM_FindFile found in no search path while loading (as asked: a pak's names are case-sensitive), not
// looked for again until the window ends (PROFILE_20261016 B4: a warm AD load asks 4800 names 28000 times, most of
// them misses). A file written (anywhere, on any thread: a cache's too) forgets the names it may be found as
// (forgetMisses); every listing forgotten forgets them all, and so do the search paths or the folders a lookup skips
// changing (VR_FileCacheSearchChanged).
Names misses;
za::Atomic<bool> missesForgetAsked{false}; // VR_FileCacheSearchChanged from another thread
za::U64 window = 1;       // VR_FileCacheWindow: new at each enable and each time every listing goes (main thread)
za::U64 missesEpoch = 0;  // bumped as they are forgotten: a miss looked up before is not noted after (VR_FileCacheMissNote)
za::U64 lookupEpoch = 0;  // ... the epoch the lookup being made started in (VR_FileCacheMissKnown)

void clearMisses()
{
    misses.clear();
    missesEpoch++;
}

// The last window's listings and misses, kept when it closes for the models derived during play (VR_FileCacheDerived:
// limb gore's limb models, whose skins' and normal maps' names, and their monster's replacements, are asked when a kind
// of monster first appears; 16 lookups a limb in every folder, ~2 ms, in a frame of play). Brought back for those
// loads only, and kept as current as a window's: a file written forgets what it may be (forget, forgetMisses), every
// listing forgotten or the search paths changing drop them. (Main thread; keptValid: whether there are any, for others.)
struct Kept
{
    decltype(dirs) dirs;
    Names misses;
    bool valid{false};
};
Kept kept;
za::Atomic<bool> keptValid{false};
bool derivedOn = false; // the kept window open for a derived model's load (VR_FileCacheDerived)

template <typename T>
void swapMoved(T& a, T& b)
{
    T t = ZA_MOVE(a);
    a = ZA_MOVE(b);
    b = ZA_MOVE(t);
}

// The kept ones into the window's state and back (dirs and misses are empty outside a window).
void swapKept()
{
    swapMoved(dirs, kept.dirs);
    swapMoved(misses, kept.misses);
}

void dropKept()
{
    kept = Kept{};
    keptValid.storeSeqCst(false);
}

// The directories other threads wrote in (VR_FileCacheForgetFile), for the main thread's next lookup to forget, and the
// files' paths (folded: forgetMisses).
struct Pending
{
    za::AtomicMutex lock;
    za::Vector<DirId> ids;
    za::Vector<za::String> paths;
};
Pending pending;

// The folders lookups look in (each loose search path, each pak's own folder), by identity (DirId): a file written
// outside all of them can't be any lookup's file, and forgets nothing. The derived-data cache's files (<basedir>/cache,
// or vr_cache_dir: hundreds written by the workers while a map's first load runs) used to forget, each, every listing of
// a folder that wasn't there and the misses the file might have been (a scan of every miss on the main thread): 0.5-0.9 s
// of a map's first load (loadjobs, 2026-11-07). Added to by the main thread (addRoots: each window's start, each change
// of the search paths, each VR_FileCacheForget), never taken from (a superset is safe); read by any thread, locked.
// `listed`: every folder a listing was made of, by identity (listing(): a junction inside a search path is its target's),
// so a file written through a junction's target (D:\maps\x.bsp for id1/maps -> D:\maps), which no root's name walk
// reaches, still forgets that listing. Added to the same way.
struct Roots
{
    za::AtomicMutex lock;
    za::Vector<DirId> ids;
    za::Vector<DirId> listed;
};
Roots roots;

#ifdef _WIN32
constexpr bool caseInsensitive = true; // Windows' file names: the same file whatever the case (ASCII here)
#else
constexpr bool caseInsensitive = false;
#endif

void fold(char* s, za::SizeT length)
{
    if(caseInsensitive)
    {
        for(char* c = s; c != s + length; c++)
        {
            if(*c >= 'A' && *c <= 'Z')
            {
                *c = static_cast<char>(*c - 'A' + 'a');
            }
            else if(*c == '\\')
            {
                *c = '/';
            }
        }
    }
}

void fold(za::String& s)
{
    fold(s.data(), s.size());
}

// The identity of the directory `dir` (UTF-8; "": the current one): false if it isn't opened (not there).
[[nodiscard]] bool dirIdentity(const char* dir, DirId& out)
{
    if(!*dir)
    {
        dir = ".";
    }
#ifdef _WIN32
    wchar_t wide[MAX_PATH];
    if(!MultiByteToWideChar(CP_UTF8, 0, dir, -1, wide, MAX_PATH))
    {
        return false;
    }
    // (a directory's handle needs FILE_FLAG_BACKUP_SEMANTICS; a junction or a link is followed to what it names)
    const HANDLE h = CreateFileW(wide, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if(h == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    BY_HANDLE_FILE_INFORMATION info;
    const bool ok = GetFileInformationByHandle(h, &info) != 0 && (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
    CloseHandle(h);
    if(ok)
    {
        out.volume = info.dwVolumeSerialNumber;
        out.index = (static_cast<za::U64>(info.nFileIndexHigh) << 32) | info.nFileIndexLow;
    }
    return ok;
#else
    struct stat st;
    if(stat(dir, &st) != 0 || !S_ISDIR(st.st_mode))
    {
        return false;
    }
    out.volume = static_cast<za::U64>(st.st_dev);
    out.index = static_cast<za::U64>(st.st_ino);
    return true;
#endif
}

// The directory `path` (UTF-8) is in, into `out` ("" for a bare name: the current directory; "C:/x": "C:/", "/x":
// "/"): false if too long.
[[nodiscard]] bool parentOf(const char* path, char (&out)[MAX_OSPATH])
{
    const za::SizeT length = ZA_STRLEN(path);
    if(length >= sizeof(out))
    {
        return false;
    }
    za::SizeT name = length; // where the name after the last separator starts
    while(name > 0 && path[name - 1] != '/' && path[name - 1] != '\\')
    {
        name--;
    }
    za::SizeT end = name > 0 ? name - 1 : 0; // the separator dropped...
    if(name > 0 && (end == 0 || path[end - 1] == ':'))
    {
        end = name; // ... but a root's kept
    }
    ZA_MEMCPY(out, path, end);
    out[end] = '\0';
    return true;
}

// `path` (UTF-8) folded, with its "." levels and doubled separators dropped, for forgetMisses; false if it can't be
// told which names it may be (a ".." level, too long).
[[nodiscard]] bool missPath(const char* path, za::String& out)
{
    out = path;
    fold(out);
    if(!caseInsensitive)
    {
        for(char& c : out)
        {
            c = c == '\\' ? '/' : c;
        }
    }
    za::String clean;
    za::SizeT start = 0;
    while(start <= out.size())
    {
        za::SizeT end = start;
        while(end < out.size() && out[end] != '/')
        {
            end++;
        }
        const za::StringView level = za::StringView{out}.substrByPosLen(start, end - start);
        if(level == "..")
        {
            return false;
        }
        if(start == 0 || (!level.empty() && level != "."))
        {
            if(start != 0)
            {
                clean += '/';
            }
            clean += level;
        }
        start = end + 1;
    }
    out = ZA_MOVE(clean);
    return out.size() < MAX_OSPATH;
}

// Forgets the misses the file written at `path` (missPath's; empty: unknown) may be found as now: the names it ends
// with ("progs/x.mdl_0.png" for <a search path>/progs/x.mdl_0.png, in any case where the file system ignores it).
// The other misses stay misses: a file written makes only its own name findable. (Until 2026-10-30 every write
// forgot them all: the config written while the first map loads had the client's precaching look up again the
// thousands of names its server had missed.)
void forgetMisses(za::StringView path)
{
    missesEpoch++; // (a lookup made meanwhile is not noted: it may have missed the file)
    if(path.empty())
    {
        misses.clear();
        return;
    }
    char name[MAX_OSPATH];
    erase_if(misses, [&](const za::String& miss) {
        const za::StringView m{miss};
        if(m.empty() || m.contains("./") || m.contains("//") || m.contains('\\') || m.startsWith('/') || m.endsWith('.'))
        {
            return true; // (a name spelt another way than missPath's: forgotten, whatever was written)
        }
        if(miss.size() > path.size())
        {
            return false;
        }
        ZA_MEMCPY(name, miss.data(), miss.size());
        fold(name, miss.size());
        const za::SizeT at = path.size() - miss.size();
        return (at == 0 || path[at - 1] == '/') && path.substrByPosLen(at) == za::StringView{name, miss.size()};
    });
}

// Forgets the listings of the directory `id`, and those of directories that weren't there (it may be one of them now),
// and the misses the file `path` may be (forgetMisses).
void forget(const DirId& id, za::StringView path)
{
    erase_if(dirs, [&](const auto& entry) { return !entry.second.known || entry.second.id == id; });
    forgetMisses(path);
}

// The search paths' folders added to the roots (main thread: com_searchpaths is its).
void addRoots()
{
    za::Vector<DirId> found;
    char dir[MAX_OSPATH];
    for(const searchpath_t* s = com_searchpaths; s; s = s->next)
    {
        DirId id;
        const char* d = s->pack ? (parentOf(s->pack->filename, dir) ? dir : nullptr) : s->filename;
        if(d && dirIdentity(d, id))
        {
            found.pushBack(id);
        }
    }
    za::LockGuard guard{roots.lock};
    for(const DirId& id : found)
    {
        bool have = false;
        for(const DirId& r : roots.ids)
        {
            have = have || r == id;
        }
        if(!have)
        {
            roots.ids.pushBack(id);
        }
    }
}

// Whether the folder `dir` (a written file's) is a root or inside one, by its identity and its parents' named up to
// its volume's root (a junction on the way is followed: its target's identity). True when it can't be told (no roots
// yet, a folder not opened, a relative name's top). Any thread.
[[nodiscard]] bool underRoots(const char* dir)
{
    char cur[MAX_OSPATH], up[MAX_OSPATH];
    if(q_strlcpy(cur, dir, sizeof(cur)) >= sizeof(cur))
    {
        return true;
    }
    {
        za::LockGuard guard{roots.lock};
        if(roots.ids.empty())
        {
            return true;
        }
    }
    for(int depth = 0; depth < 64; depth++)
    {
        DirId id;
        if(!*cur || !dirIdentity(cur, id))
        {
            return true;
        }
        {
            za::LockGuard guard{roots.lock};
            for(const DirId& r : roots.ids)
            {
                if(r == id)
                {
                    return true;
                }
            }
            if(depth == 0) // (the written file's own folder: a listed one, reached through a junction)
            {
                for(const DirId& r : roots.listed)
                {
                    if(r == id)
                    {
                        return true;
                    }
                }
            }
        }
        if(!parentOf(cur, up) || !ZA_STRCMP(up, cur))
        {
            return false; // (the volume's root, not a root's folder nor in one)
        }
        ZA_MEMCPY(cur, up, sizeof(cur));
    }
    return true;
}

void takePendingRun();

// What other threads asked (the main thread's, before a lookup); outside a window, of the kept ones.
void takePending()
{
    const bool onKept = !enabled.loadSeqCst() && kept.valid;
    if(onKept)
    {
        swapKept();
    }
    takePendingRun();
    if(onKept)
    {
        swapKept();
    }
}

void takePendingRun()
{
    if(missesForgetAsked.exchangeSeqCst(false))
    {
        clearMisses();
    }
    if(forgetAsked.exchangeSeqCst(false))
    {
        addRoots(); // (a folder made: maybe a search path's, not there before)
        dirs.clear();
        clearMisses();
        window++;
        if(!enabled.loadSeqCst() || derivedOn)
        {
            dropKept(); // (swapped back empty)
        }
    }
    za::Vector<DirId> ids;
    za::Vector<za::String> paths;
    {
        za::LockGuard guard{pending.lock};
        if(pending.ids.empty())
        {
            return;
        }
        ids.swap(pending.ids);
        paths.swap(pending.paths);
    }
    for(za::SizeT i = 0; i < ids.size(); i++)
    {
        forget(ids[i], i < paths.size() ? za::StringView{paths[i]} : za::StringView{});
    }
}

const Listing& listing(za::StringView dir)
{
    const auto it = dirs.find(dir);
    if(it != dirs.end())
    {
        return it->second;
    }
    QVR_TRACY_SCOPE(tracyScope, "File system probe: folder listed");
    const za::String key{dir};
    Listing& l = dirs[key];
    // (who it is before what is in it: a file made in between is forgotten with it, not missed)
    l.known = dirIdentity(key.cStr(), l.id);
    if(l.known)
    {
        za::LockGuard guard{roots.lock};
        bool have = false;
        for(const DirId& r : roots.listed)
        {
            have = have || r == l.id;
        }
        if(!have)
        {
            roots.listed.pushBack(l.id);
        }
    }
    for(findfile_t* f = Sys_FindFirst(key.cStr(), nullptr); f; f = Sys_FindNext(f))
    {
        if(!(f->attribs & FA_DIRECTORY))
        {
            za::String name = f->name;
            fold(name);
            const za::SizeT dot = za::StringView{name}.findLastOf('.');
            if(dot != za::StringView::nPos)
            {
                l.stems.insert(za::String{za::StringView{name}.substrByPosLen(0, dot)});
            }
            l.files.insert(ZA_MOVE(name));
        }
    }
    return l;
}

} // namespace

extern "C" void VR_FileCacheEnable(int on)
{
    if(owner == za::ThreadId{})
    {
        owner = za::ThisThread::getId();
    }
    takePending(); // (what other threads asked, of the state as it is; all listed afresh from now on)
    if(za::ThisThread::getId() == owner)
    {
        addRoots();
    }
    const bool was = enabled.loadSeqCst();
    enabled.storeSeqCst(on != 0);
    if(on)
    {
        dropKept(); // (the new window's are kept when it closes)
    }
    else if(was && za::ThisThread::getId() == owner)
    {
        kept.dirs = ZA_MOVE(dirs);
        kept.misses = ZA_MOVE(misses);
        kept.valid = true;
        keptValid.storeSeqCst(true);
        derivedOn = false;
    }
    dirs.clear();
    clearMisses();
    window++;
}

extern "C" void VR_FileCacheDerived(int on)
{
    if(za::ThisThread::getId() != owner)
    {
        return;
    }
    if(on)
    {
        if(derivedOn || enabled.loadSeqCst())
        {
            return; // (a window open: a map's load)
        }
        takePending();
        if(!kept.valid)
        {
            return;
        }
        swapKept();
        enabled.storeSeqCst(true);
        derivedOn = true;
    }
    else if(derivedOn)
    {
        takePending();
        enabled.storeSeqCst(false);
        derivedOn = false;
        swapKept(); // (dropped meanwhile, every listing forgotten: kept.valid false, the window's emptied)
        dirs.clear();
        misses.clear();
    }
}

extern "C" unsigned long long VR_FileCacheWindow()
{
    if(!enabled.loadSeqCst() || za::ThisThread::getId() != owner)
    {
        return 0;
    }
    takePending(); // (another thread's VR_FileCacheForget: a new window)
    return window;
}

extern "C" int VR_FileCacheEnabled()
{
    return enabled.loadSeqCst() ? 1 : 0;
}

extern "C" void VR_FileCacheForget()
{
    if(za::ThisThread::getId() != owner)
    {
        forgetAsked.storeSeqCst(true); // a file written on another thread (a background save, an add-on's install): the main
        return;             // thread's next lookup forgets the listings
    }
    addRoots(); // (a folder made: maybe a search path's, not there before)
    dirs.clear();
    clearMisses();
    window++;
    if(!enabled.loadSeqCst() || derivedOn)
    {
        dropKept();
    }
}

extern "C" void VR_FileCacheSearchChanged()
{
    if(za::ThisThread::getId() != owner)
    {
        missesForgetAsked.storeSeqCst(true);
        return;
    }
    addRoots();
    clearMisses();
    kept.misses.clear(); // (in a derived load's window: the window's)
}

extern "C" int VR_FileCacheMissKnown(const char* name)
{
    if(!enabled.loadSeqCst() || za::ThisThread::getId() != owner)
    {
        return 0;
    }
    takePending();
    lookupEpoch = missesEpoch;
    return misses.find(za::StringView{name, ZA_STRLEN(name)}) != misses.end() ? 1 : 0;
}

extern "C" void VR_FileCacheMissNote(const char* name)
{
    if(!enabled.loadSeqCst() || za::ThisThread::getId() != owner)
    {
        return;
    }
    takePending(); // (a write meanwhile, on another thread: this miss may be older than it, not noted)
    if(lookupEpoch == missesEpoch)
    {
        misses.insert(za::String{name});
    }
}

extern "C" void VR_FileCacheForgetFile(const char* path)
{
    if(!enabled.loadSeqCst() && !keptValid.loadSeqCst())
    {
        return; // (none listed: VR_FileCacheEnable starts afresh, after this file's change)
    }
    char dir[MAX_OSPATH];
    DirId id;
    if(!path || !parentOf(path, dir) || !dirIdentity(dir, id))
    {
        VR_FileCacheForget();
        return;
    }
    if(!underRoots(dir))
    {
        return; // (no lookup's: the derived-data cache's files, written by the workers while a map loads)
    }
    za::String folded;
    if(!missPath(path, folded))
    {
        folded.clear(); // (every miss forgotten)
    }
    if(za::ThisThread::getId() != owner)
    {
        za::LockGuard guard{pending.lock};
        pending.ids.pushBack(id);
        pending.paths.pushBack(ZA_MOVE(folded));
        return;
    }
    const bool onKept = !enabled.loadSeqCst() && kept.valid; // (the kept ones', outside a window)
    if(onKept)
    {
        swapKept();
    }
    forget(id, folded);
    if(onKept)
    {
        swapKept();
    }
}

extern "C" void VR_FileCacheForgetMoved(const char* from, const char* to)
{
    if(!enabled.loadSeqCst() && !keptValid.loadSeqCst())
    {
        return;
    }
    // A file's move: its old directory and its new one. A directory's (or not known): every listing (those of the
    // directories in it too).
    if(!from || !to || Sys_FileType(to) != FS_ENT_FILE)
    {
        VR_FileCacheForget();
        return;
    }
    VR_FileCacheForgetFile(from);
    VR_FileCacheForgetFile(to);
}

namespace
{

// VR_FileCacheHas (`stem` false) and VR_FileCacheHasStem (true).
[[nodiscard]] int hasName(const char* path, bool stem)
{
    if(!enabled.loadSeqCst() || za::ThisThread::getId() != owner)
    {
        return -1;
    }
    takePending();
    // Only plain names: no directory walks, nothing past ASCII (whose case folding the file system does its own way).
    for(const char* p = path; *p; p++)
    {
        if(static_cast<unsigned char>(*p) >= 0x80 || (p[0] == '.' && p[1] == '.'))
        {
            return -1;
        }
    }
    // (folded in a buffer on the stack: a lookup makes no string; a longer path is the file system's to answer)
    char full[MAX_OSPATH];
    const za::SizeT length = ZA_STRLEN(path);
    if(length >= sizeof(full))
    {
        return -1;
    }
    ZA_MEMCPY(full, path, length + 1);
    fold(full, length);
    const za::StringView view{full, length};
    const za::SizeT slash = view.findLastOf("/\\");
    if(slash == za::StringView::nPos || slash + 1 == length)
    {
        return -1;
    }
    const Listing& l = listing(view.substrByPosLen(0, slash));
    const Names& names = stem ? l.stems : l.files;
    return names.find(view.substrByPosLen(slash + 1)) != names.end() ? 1 : 0;
}

} // namespace

extern "C" int VR_FileCacheHas(const char* path)
{
    return hasName(path, false);
}

extern "C" int VR_FileCacheHasStem(const char* path)
{
    return hasName(path, true);
}

namespace
{

// vr_fscache_test [the game directory by another name]: the listings forget what they must, in a folder of the game
// directory made for it (removed after): a file written by another spelling of its directory's path (".", backslashes,
// another case; the argument's name for the game directory, e.g. its junction's target), removed, moved to another
// directory, written in a directory that wasn't there, written on another thread, and a directory moved; and a
// listing of another directory kept when a file is written. Prints each failure and "fscache test: N passed, M failed".
void testCommand()
{
    int passed = 0, failed = 0;
    const auto check = [&](bool ok, const char* what) {
        ok ? passed++ : failed++;
        if(!ok)
        {
            Con_Printf("fscache test FAILED: %s\n", what);
        }
    };
    const bool wasEnabled = enabled.loadSeqCst();
    const za::String root = za::String{com_gamedir} + "/fscache_test";
    const za::String other = root + "/other";
    qvr::files::removeAll(root.cStr());
    qvr::files::createDirectories(other.cStr());
    VR_FileCacheEnable(1);

    const auto has = [](const za::String& p) { return VR_FileCacheHas(p.cStr()); };
    const auto write = [](const za::String& p) {
        FILE* f = Sys_fopen(p.cStr(), "wb");
        if(f)
        {
            fputc('x', f);
            fclose(f);
        }
        return f != nullptr;
    };
    const auto listed = [](const za::String& dir) {
        za::String key = dir;
        fold(key);
        return dirs.find(za::StringView{key}) != dirs.end();
    };
    // `p` with backslashes, upper case and a "." for its last directory.
    const auto respelt = [](const za::String& dir, const char* name) {
        za::String out = dir + "/./" + name;
        for(char& c : out)
        {
            c = c == '/' ? '\\' : (c >= 'a' && c <= 'z' ? static_cast<char>(c - 'a' + 'A') : c);
        }
        return out;
    };

    check(has(root + "/a.tmp") == 0 && has(other + "/b.tmp") == 0, "files not there yet");
    check(listed(root) && listed(other), "both directories listed");
    check(write(respelt(root, "a.tmp")) && has(root + "/a.tmp") == 1, "a file written by another spelling found");
    check(listed(other), "another directory's listing kept");
    check(Sys_remove((root + "/a.tmp").cStr()) == 0 && has(root + "/a.tmp") == 0, "a removed file gone");

    // misses (COM_FindFile's, by the game directory's search path): a file written forgets its own name only
    const auto miss = [](const char* name) { return misses.find(za::StringView{name, ZA_STRLEN(name)}) != misses.end(); };
    check(!COM_FileExists("fscache_test/m.tmp", nullptr) && !COM_FileExists("fscache_test/n.tmp", nullptr) &&
              miss("fscache_test/m.tmp") && miss("fscache_test/n.tmp"),
        "misses noted");
    check(write(respelt(root, "m.tmp")) && COM_FileExists("fscache_test/m.tmp", nullptr), "a miss written by another spelling found");
    check(miss("fscache_test/n.tmp"), "another miss kept");
    check(write(other + "/n.tmp") && miss("fscache_test/n.tmp") && !COM_FileExists("fscache_test/n.tmp", nullptr),
        "a miss kept when a file of its name is written in another directory");
    {
        // outside every search path's folder (the derived-data cache's): nothing forgotten (roots)
        const za::String outsideTop = qvr::files::baseCacheDir() + "/fscache_test";
        const za::String outside = outsideTop + "/fscache_test";
        qvr::files::createDirectories(outside.cStr()); // (folders made: every listing and miss forgotten)
        check(!COM_FileExists("fscache_test/n.tmp", nullptr) && miss("fscache_test/n.tmp") && listed(root),
            "the miss noted again, the listing made again");
        check(write(outside + "/n.tmp") && miss("fscache_test/n.tmp") && listed(root),
            "a miss and a listing kept when a file of its name is written outside every search path's folder");
        qvr::files::removeAll(outsideTop.cStr());
    }
    check(!COM_FileExists("fscache_test/d.tmp", nullptr), "a miss of a file another thread writes");

    check(write(root + "/c.tmp") && has(root + "/c.tmp") == 1 && has(other + "/c.tmp") == 0, "a file to move");
    check(Sys_ReplaceFile((root + "/c.tmp").cStr(), (other + "/c.tmp").cStr()) == 0, "moved");
    check(has(root + "/c.tmp") == 0 && has(other + "/c.tmp") == 1, "a moved file in its new directory only");

    check(has(root + "/sub/x.tmp") == 0, "a directory not there");
    check(write(root + "/sub/x.tmp") && has(root + "/sub/x.tmp") == 1, "a file in a directory made for it found");

    check(has(root + "/d.tmp") == 0, "a file not written yet (another thread)");
    za::Atomic<bool> done{false};
    za::Atomic<bool> offMain{false};
    {
        qvr::jobs::Future<void> job = qvr::jobs::async([&]() {
            offMain.storeSeqCst(VR_OnMainThread() == 0);
            write(root + "/d.tmp");
            done.storeSeqCst(true);
        });
        for(int i = 0; i < 2000 && !done.loadSeqCst(); i++)
        {
            Sys_Sleep(1);
        }
        job.get();
    }
    check(!offMain.loadSeqCst() || has(root + "/d.tmp") == 1, "a file written on another thread found");
    check(COM_FileExists("fscache_test/d.tmp", nullptr), "a miss written on another thread found");
    if(!offMain.loadSeqCst())
    {
        Con_Printf("fscache test: the job ran on the main thread (no worker took it): not a test of another thread's\n");
    }

    if(Cmd_Argc() > 1)
    {
        const za::String alias = za::String{Cmd_Argv(1)} + "/fscache_test";
        check(has(root + "/e.tmp") == 0, "a file not written yet (alias)");
        check(write(alias + "/e.tmp") && has(root + "/e.tmp") == 1, "a file written by the directory's other name found");
        check(listed(other), "another directory's listing kept (alias)");
    }

    check(has(root + "/sub2/x.tmp") == 0 && has(root + "/sub/x.tmp") == 1, "before a directory's move");
    check(Sys_rename((root + "/sub").cStr(), (root + "/sub2").cStr()) == 0, "a directory moved");
    check(has(root + "/sub2/x.tmp") == 1 && has(root + "/sub/x.tmp") == 0, "a moved directory's files where it went");

    qvr::files::removeAll(root.cStr());
    check(has(root + "/other/c.tmp") == 0, "all gone after");
    VR_FileCacheEnable(wasEnabled ? 1 : 0);
    qvr::testkit::verdict("fscache test", passed, failed);
}

} // namespace

extern "C" void VR_FileCacheRegisterCommands()
{
    Cmd_AddCommand("vr_fscache_test", testCommand);
}
