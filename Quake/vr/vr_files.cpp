// vr_files.cpp -- the VR code's file access (vr_files.hpp): the engine's Sys_* calls, and the system's own where the
// engine has none (a directory's removal, a file's write time to the system's resolution). Its own translation unit:
// <windows.h> stays out of the engine's headers.

#include "vr_files.hpp"

#include <time.h>
#include "q_stdinc.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "vr_gamepaths.hpp"
#include "vr_engine_console.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/ToString.hpp"
#include "vr_api_runtime.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#ifdef _WIN32
    #include "q_windows.h"
    #include <io.h>
#else
    #include <fcntl.h>
    #include <sys/statvfs.h>
    #include <unistd.h>
#endif

extern "C" void VR_FileCacheForget(); // vr_fscache.cpp

namespace qvr::files
{

namespace
{

#ifdef _WIN32
// UTF-8 to UTF-16 (the engine's UTF8ToWideString, for the calls it doesn't wrap): false when it doesn't fit.
[[nodiscard]] bool wide(const char* path, wchar_t (&out)[MAX_PATH])
{
    return MultiByteToWideChar(CP_UTF8, 0, path, -1, out, MAX_PATH) != 0;
}
#endif

// Whether `path` is itself a link to a directory (a symbolic link, a Windows junction), its target there or not.
[[nodiscard]] bool isDirectoryLink(const char* path)
{
#ifdef _WIN32
    wchar_t w[MAX_PATH];
    if (!wide(path, w))
    {
        return false;
    }
    WIN32_FIND_DATAW data; // (its tag: a cloud folder is a reparse point too, and no link)
    const HANDLE     h = FindFirstFileW(w, &data);
    if (h == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    FindClose(h);
    constexpr DWORD linked = FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT;
    return (data.dwFileAttributes & linked) == linked &&
           (data.dwReserved0 == IO_REPARSE_TAG_SYMLINK || data.dwReserved0 == IO_REPARSE_TAG_MOUNT_POINT);
#else
    struct stat st;
    return lstat(path, &st) == 0 && S_ISLNK(st.st_mode);
#endif
}

bool removeDirectory(const char* path)
{
#ifdef _WIN32
    wchar_t    w[MAX_PATH];
    const bool removed = wide(path, w) && RemoveDirectoryW(w) != 0;
#else
    const bool removed = rmdir(path) == 0;
#endif
    // (the listings know a directory by its identity: one made again by this name is another, and every listing goes)
    VR_FileCacheForget();
    return removed;
}

template <typename Vector>
bool readWhole(const char* path, const char* mode, Vector& out)
{
    out.clear();
    FILE* f = Sys_fopen(path, mode);
    if (!f)
    {
        return false;
    }
    char chunk[16384];
    bool ok = true;
    for (;;)
    {
        const za::SizeT n = fread(chunk, 1, sizeof(chunk), f);
        if (n > 0)
        {
            const za::SizeT at = out.size();
            out.resize(at + n);
            ZA_MEMCPY(out.data() + at, chunk, n);
        }
        if (n < sizeof(chunk))
        {
            ok = !ferror(f);
            break;
        }
    }
    fclose(f);
    return ok;
}

bool writeWhole(const char* path, const char* mode, const void* data, za::SizeT size)
{
    FILE* f = Sys_fopen(path, mode);
    if (!f)
    {
        return false;
    }
    const bool wrote  = size == 0 || fwrite(data, 1, size, f) == size;
    const bool closed = fclose(f) == 0;
    return wrote && closed;
}

} // namespace

bool readBytes(const char* path, za::Vector<unsigned char>& out)
{
    return readWhole(path, "rb", out);
}

bool readBytes(const char* path, za::Vector<char>& out)
{
    return readWhole(path, "rb", out);
}

bool readText(const char* path, za::String& out, Mode mode)
{
    za::Vector<char> bytes;
    const bool ok = readWhole(path, mode == Mode::Text ? "r" : "rb", bytes); // (text mode: CR LF read as LF on Windows)
    out.clear();
    if (!bytes.empty())
    {
        out.append(bytes.data(), bytes.size());
    }
    return ok;
}

bool writeBytes(const char* path, const void* data, za::SizeT size)
{
    return writeWhole(path, "wb", data, size);
}

bool writeText(const char* path, za::StringView text)
{
    return writeWhole(path, "w", text.data(), text.size());
}

bool createDirectories(const char* path)
{
    if (isDirectory(path))
    {
        return true;
    }
    // Each level from the first, as std::filesystem::create_directories makes them (Sys_mkdir: the one level).
    za::String           level;
    const za::StringView p{path};
    for (za::SizeT i = 0; i <= p.size(); i++)
    {
        if (i == p.size() || p[i] == '/' || p[i] == '\\')
        {
            level = za::String{p.substrByPosLen(0, i)};
            if (!level.empty() && !(level.size() == 2 && level[1] == ':') && !isDirectory(level.cStr()))
            {
                // Not Sys_mkdir: it ends the game (Sys_Error) when it cannot, e.g. a file of that name is in the way,
                // and this is called from worker threads (the map installer). A failure is the caller's to report:
                // the result below says it.
                VR_FileCacheForget(); // (thread-safe: another thread's only asks the main thread to)
#ifdef _WIN32
                if (wchar_t w[MAX_PATH]; wide(level.cStr(), w))
                {
                    CreateDirectoryW(w, nullptr);
                }
#else
                mkdir(level.cStr(), 0777);
#endif
            }
        }
    }
    return isDirectory(path);
}

za::String createUniqueDirectory(const za::String& parent, const char* prefix)
{
    if (!createDirectories(parent.cStr()))
    {
        return {};
    }
    const za::String base = parent + "/" + prefix + "-";
    for (unsigned i = 1; i != 0; ++i)
    {
        za::String path = base + za::toString(i);
#ifdef _WIN32
        wchar_t w[MAX_PATH];
        if (!wide(path.cStr(), w))
        {
            return {};
        }
        if (!CreateDirectoryW(w, nullptr))
        {
            if (GetLastError() == ERROR_ALREADY_EXISTS)
                continue;
            return {};
        }
#else
        if (mkdir(path.cStr(), 0700) != 0)
        {
            if (errno == EEXIST)
                continue;
            return {};
        }
#endif
        VR_FileCacheForget();
        return path;
    }
    return {};
}

bool exists(const char* path)
{
    return Sys_FileType(path) != FS_ENT_NONE;
}

bool isDirectory(const char* path)
{
    return Sys_FileType(path) == FS_ENT_DIRECTORY;
}

bool isFile(const char* path)
{
    return Sys_FileType(path) == FS_ENT_FILE;
}

const char* quakevrWritePath(const char* name, char* out, const za::SizeT size)
{
    for (int i = com_numbasedirs - 1; i >= 0; i--)
    {
        char dir[MAX_OSPATH];
        q_snprintf(dir, sizeof(dir), "%s/quakevr", com_basedirs[i]);
        if (isDirectory(dir) || i == 0)
        {
            q_snprintf(out, size, "%s/%s", dir, name);
            return out;
        }
    }
    q_snprintf(out, size, "quakevr/%s", name);
    return out;
}

bool remove(const char* path)
{
    if (isDirectory(path))
    {
        return removeDirectory(path);
    }
    return Sys_remove(path) == 0;
}

bool removeAll(const char* path)
{
    if (isDirectoryLink(path)) // (the link alone: what it points to is the player's, not this folder's)
    {
#ifdef _WIN32
        return removeDirectory(path);
#else
        return Sys_remove(path) == 0;
#endif
    }
    if (isDirectory(path))
    {
        za::Vector<za::String> entries;
        forEachEntry(path, [&](const char* name, bool) { entries.pushBack(za::String{path} + "/" + name); });
        for (const za::String& e : entries)
        {
            removeAll(e.cStr());
        }
        return removeDirectory(path);
    }
    return Sys_remove(path) == 0;
}

bool rename(const char* from, const char* to)
{
    return Sys_ReplaceFile(from, to) == 0;
}

void forEachEntry(const char* dir, za::FunctionRef<void(const char* name, bool isDirectory)> f)
{
    for (findfile_t* find = Sys_FindFirst(dir, nullptr); find; find = Sys_FindNext(find))
    {
        if (!ZA_STRCMP(find->name, ".") || !ZA_STRCMP(find->name, ".."))
        {
            continue;
        }
        f(find->name, (find->attribs & FA_DIRECTORY) != 0);
    }
}

za::I64 lastWriteTime(const char* path)
{
#ifdef _WIN32
    wchar_t                   w[MAX_PATH];
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (!wide(path, w) || !GetFileAttributesExW(w, GetFileExInfoStandard, &data))
    {
        return 0;
    }
    return static_cast<za::I64>(
        (static_cast<za::U64>(data.ftLastWriteTime.dwHighDateTime) << 32) | data.ftLastWriteTime.dwLowDateTime);
#else
    struct stat st;
    if (stat(path, &st) != 0)
    {
        return 0;
    }
    #ifdef __APPLE__
    return static_cast<za::I64>(st.st_mtimespec.tv_sec) * 1000000000 + st.st_mtimespec.tv_nsec;
    #else
    return static_cast<za::I64>(st.st_mtim.tv_sec) * 1000000000 + st.st_mtim.tv_nsec;
    #endif
#endif
}

bool setLastWriteTime(const char* path, za::I64 stamp)
{
#ifdef _WIN32
    wchar_t w[MAX_PATH];
    if (!wide(path, w))
    {
        return false;
    }
    const HANDLE h = CreateFileW(w, FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    FILETIME t;
    t.dwLowDateTime  = static_cast<DWORD>(static_cast<za::U64>(stamp) & 0xffffffffu);
    t.dwHighDateTime = static_cast<DWORD>(static_cast<za::U64>(stamp) >> 32);
    const bool ok    = SetFileTime(h, nullptr, nullptr, &t) != 0;
    CloseHandle(h);
    return ok;
#else
    struct timespec times[2];
    times[0].tv_sec  = 0;
    times[0].tv_nsec = UTIME_OMIT; // (the access time kept)
    times[1].tv_sec  = static_cast<time_t>(stamp / 1000000000);
    times[1].tv_nsec = static_cast<long>(stamp % 1000000000);
    return utimensat(AT_FDCWD, path, times, 0) == 0;
#endif
}

za::I64 stampSecondsAgo(double ago)
{
#ifdef _WIN32
    FILETIME now; // (100 ns since 1601: lastWriteTime's units here)
    GetSystemTimeAsFileTime(&now);
    const za::I64 stamp = static_cast<za::I64>((static_cast<za::U64>(now.dwHighDateTime) << 32) | now.dwLowDateTime);
    return stamp - static_cast<za::I64>(ago * 1e7);
#else
    struct timespec now; // (ns since 1970)
    clock_gettime(CLOCK_REALTIME, &now);
    const za::I64 stamp = static_cast<za::I64>(now.tv_sec) * 1000000000 + now.tv_nsec;
    return stamp - static_cast<za::I64>(ago * 1e9);
#endif
}

double secondsSinceWrite(const char* path)
{
    const za::I64 stamp = lastWriteTime(path);
    if (stamp == 0)
    {
        return -1.0;
    }
#ifdef _WIN32
    constexpr double perSecond = 1e7;
#else
    constexpr double perSecond = 1e9;
#endif
    return static_cast<double>(stampSecondsAgo(0.0) - stamp) / perSecond;
}

bool syncFile(FILE* f)
{
    if (!f || fflush(f) != 0)
    {
        return false;
    }
#ifdef _WIN32
    return _commit(_fileno(f)) == 0;
#else
    return fsync(fileno(f)) == 0;
#endif
}

extern "C" int VR_SyncFile(FILE* f)
{
    return syncFile(f) ? 1 : 0;
}

bool identity(FILE* f, Identity& out)
{
    out = Identity{};
    if (!f)
    {
        return false;
    }
#ifdef _WIN32
    const HANDLE               h = reinterpret_cast<HANDLE>(_get_osfhandle(_fileno(f)));
    BY_HANDLE_FILE_INFORMATION info;
    if (h == INVALID_HANDLE_VALUE || !GetFileInformationByHandle(h, &info))
    {
        return false;
    }
    out.volume    = info.dwVolumeSerialNumber;
    out.index     = (static_cast<za::U64>(info.nFileIndexHigh) << 32) | info.nFileIndexLow;
    out.writeTime = static_cast<za::I64>(
        (static_cast<za::U64>(info.ftLastWriteTime.dwHighDateTime) << 32) | info.ftLastWriteTime.dwLowDateTime);
    out.size = (static_cast<za::U64>(info.nFileSizeHigh) << 32) | info.nFileSizeLow;
#else
    struct stat st;
    if (fstat(fileno(f), &st) != 0)
    {
        return false;
    }
    out.volume = static_cast<za::U64>(st.st_dev);
    out.index  = static_cast<za::U64>(st.st_ino);
    #ifdef __APPLE__
    out.writeTime = static_cast<za::I64>(st.st_mtimespec.tv_sec) * 1000000000 + st.st_mtimespec.tv_nsec;
    #else
    out.writeTime = static_cast<za::I64>(st.st_mtim.tv_sec) * 1000000000 + st.st_mtim.tv_nsec;
    #endif
    out.size = static_cast<za::U64>(st.st_size);
#endif
    return true;
}

za::U64 fileSize(const char* path)
{
#ifdef _WIN32
    wchar_t                   w[MAX_PATH];
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (!wide(path, w) || !GetFileAttributesExW(w, GetFileExInfoStandard, &data) ||
        (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
    {
        return 0;
    }
    return (static_cast<za::U64>(data.nFileSizeHigh) << 32) | data.nFileSizeLow;
#else
    struct stat st;
    if (stat(path, &st) != 0 || !S_ISREG(st.st_mode))
    {
        return 0;
    }
    return static_cast<za::U64>(st.st_size);
#endif
}

bool freeSpace(const char* path, za::U64& out)
{
#ifdef _WIN32
    wchar_t        w[MAX_PATH];
    ULARGE_INTEGER available;
    if (!wide(path, w) || !GetDiskFreeSpaceExW(w, &available, nullptr, nullptr))
    {
        return false;
    }
    out = static_cast<za::U64>(available.QuadPart);
    return true;
#else
    struct statvfs st;
    if (statvfs(path, &st) != 0)
    {
        return false;
    }
    out = static_cast<za::U64>(st.f_bavail) * static_cast<za::U64>(st.f_frsize);
    return true;
#endif
}

namespace
{

[[nodiscard]] bool isSpace(const char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r';
}

// The next word (the white space before it skipped), or false at the end (a stream's sentry failing).
[[nodiscard]] bool nextWord(za::StringView& text, za::StringView& word)
{
    za::SizeT i = 0;
    while (i < text.size() && isSpace(text[i]))
    {
        i++;
    }
    za::SizeT j = i;
    while (j < text.size() && !isSpace(text[j]))
    {
        j++;
    }
    word = text.substrByPosLen(i, j - i);
    text = text.substrByPosLen(j);
    return !word.empty();
}

// A number from the whole word (0, and false, when it doesn't start with one: a stream's failed extraction).
template <typename T, typename Parse>
bool nextNumber(za::StringView& text, bool& failed, T& value, Parse&& parse)
{
    za::StringView word;
    if (failed || !nextWord(text, word))
    {
        failed = true;
        return false;
    }
    char            buf[128];
    const za::SizeT n = za::min<za::SizeT>(word.size(), sizeof(buf) - 1);
    ZA_MEMCPY(buf, word.data(), n);
    buf[n]      = '\0';
    char*   end = buf;
    const T v   = parse(buf, &end);
    if (end == buf)
    {
        value  = T{0};
        failed = true;
        return false;
    }
    value = v;
    return true;
}

} // namespace

bool Words::next(za::StringView& word)
{
    if (failed_ || !nextWord(text_, word))
    {
        failed_ = true;
        return false;
    }
    return true;
}

bool Words::next(za::String& word)
{
    za::StringView w;
    if (!next(w))
    {
        return false;
    }
    word = w;
    return true;
}

bool Words::next(float& value)
{
    return nextNumber(text_, failed_, value, [](const char* s, char** e) { return strtof(s, e); });
}

bool Words::next(double& value)
{
    return nextNumber(text_, failed_, value, [](const char* s, char** e) { return strtod(s, e); });
}

bool Words::next(int& value)
{
    return nextNumber(text_, failed_, value, [](const char* s, char** e) { return static_cast<int>(strtol(s, e, 10)); });
}

za::StringView fileName(za::StringView path)
{
    const za::SizeT slash = path.findLastOf("/\\");
    return slash == za::StringView::nPos ? path : path.substrByPosLen(slash + 1);
}

za::StringView parentPath(za::StringView path)
{
    const za::SizeT slash = path.findLastOf("/\\");
    return slash == za::StringView::nPos ? za::StringView{} : path.substrByPosLen(0, slash);
}

bool isRelative(za::StringView path)
{
    const auto sep = [](char c) { return c == '/' || c == '\\'; };
#ifdef _WIN32
    const bool drive = path.size() >= 3 && ((path[0] >= 'a' && path[0] <= 'z') || (path[0] >= 'A' && path[0] <= 'Z')) &&
                       path[1] == ':' && sep(path[2]);
    const bool share = path.size() >= 2 && sep(path[0]) && sep(path[1]);
    return !drive && !share;
#else
    return path.empty() || !sep(path[0]);
#endif
}

za::String absolute(za::StringView path)
{
    za::String out;
    if (isRelative(path))
    {
#ifdef _WIN32
        wchar_t wcwd[MAX_PATH];
        char    cwd[MAX_PATH * 3];
        if (GetCurrentDirectoryW(MAX_PATH, wcwd) &&
            WideCharToMultiByte(CP_UTF8, 0, wcwd, -1, cwd, sizeof(cwd), nullptr, nullptr))
#else
        char cwd[4096];
        if (getcwd(cwd, sizeof(cwd)))
#endif
        {
            out = join(cwd, path);
        }
        else
        {
            out = za::String{path};
        }
    }
    else
    {
        out = za::String{path};
    }
    return generic(out);
}

za::String generic(za::StringView path)
{
    za::String out{path};
#ifdef _WIN32
    for (char& c : out)
    {
        c = c == '\\' ? '/' : c;
    }
#endif
    return out;
}

za::String resolved(za::StringView path)
{
    const za::String abs = absolute(path);
#ifdef _WIN32
    wchar_t wpath[MAX_PATH * 2];
    if (!MultiByteToWideChar(CP_UTF8, 0, abs.cStr(), -1, wpath, MAX_PATH * 2))
    {
        return abs;
    }
    const HANDLE h = CreateFileW(wpath,
                                 0,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                 nullptr,
                                 OPEN_EXISTING,
                                 FILE_FLAG_BACKUP_SEMANTICS,
                                 nullptr); // (a folder too)
    if (h == INVALID_HANDLE_VALUE)
    {
        return abs;
    }
    wchar_t     wout[MAX_PATH * 2];
    const DWORD n = GetFinalPathNameByHandleW(h, wout, MAX_PATH * 2, FILE_NAME_NORMALIZED);
    CloseHandle(h);
    char out[MAX_PATH * 6];
    if (n == 0 || n >= MAX_PATH * 2 || !WideCharToMultiByte(CP_UTF8, 0, wout, -1, out, sizeof(out), nullptr, nullptr))
    {
        return abs;
    }
    const char* p = out;
    if (ZA_STRNCMP(p, "\\\\?\\UNC\\", 8) == 0)
    {
        return generic(za::String{"\\\\"} + (p + 8));
    }
    if (ZA_STRNCMP(p, "\\\\?\\", 4) == 0)
    {
        p += 4;
    }
    return generic(p);
#else
    char out[4096];
    return realpath(abs.cStr(), out) ? za::String{out} : abs;
#endif
}

za::String join(za::StringView dir, za::StringView rest)
{
    if (!isRelative(rest) || dir.empty())
    {
        return za::String{rest};
    }
    za::String out{dir};
    if (!dir.endsWith('/') && !dir.endsWith('\\'))
    {
        out += '/';
    }
    out += rest;
    return out;
}

bool globMatch(za::StringView glob, za::StringView name)
{
    const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c; };
    // Iterative wildcard matching: the last '*' remembered, backtracked to on a mismatch.
    za::SizeT g = 0, n = 0, star = za::StringView::nPos, mark = 0;
    while (n < name.size())
    {
        if (g < glob.size() && (glob[g] == '?' || (glob[g] != '*' && lower(glob[g]) == lower(name[n]))))
        {
            g++;
            n++;
        }
        else if (g < glob.size() && glob[g] == '*')
        {
            star = g++;
            mark = n;
        }
        else if (star != za::StringView::nPos)
        {
            g = star + 1;
            n = ++mark;
        }
        else
        {
            return false;
        }
    }
    while (g < glob.size() && glob[g] == '*')
    {
        g++;
    }
    return g == glob.size();
}

za::String timestamp(time_t when, const char* fmt)
{
    char stamp[64];
    strftime(stamp, sizeof(stamp), fmt, localtime(&when));
    return stamp;
}

za::String profileDir()
{
    const za::String dir = za::String{com_gamedir} + "/profile";
    Sys_mkdir(dir.cStr());
    return dir;
}

za::String profileFile(const char* name, time_t when)
{
    return profileDir() + "/" + name + timestamp(when) + ".csv";
}

za::String baseCacheDir()
{
    return za::String{com_basedirs[com_numbasedirs > 0 ? com_numbasedirs - 1 : 0]} + "/cache";
}

za::String reliefsDir()
{
    return za::String{com_basedirs[com_numbasedirs > 0 ? com_numbasedirs - 1 : 0]} + "/reliefs";
}

} // namespace qvr::files

namespace
{
char* lastSeparator(char* s)
{
    char* slash     = ZA_STRRCHR(s, '/');
    char* backslash = ZA_STRRCHR(s, '\\');
    return !slash || (backslash && backslash > slash) ? backslash : slash;
}

} // namespace

// The game folder's name of a search path: its last component, or the folder a pak is in.
extern "C" void VR_GameFolderName(const char* path, char* out, za::SizeT size)
{
    char dir[MAX_OSPATH];
    q_strlcpy(dir, path, sizeof(dir));
    const char* ext = COM_FileGetExtension(dir);
    if (!q_strcasecmp(ext, "pak") || !q_strcasecmp(ext, "pk3") || !q_strcasecmp(ext, "zip"))
    {
        if (char* cut = lastSeparator(dir))
        {
            *cut = '\0';
        }
    }
    const char* sep = lastSeparator(dir);
    q_strlcpy(out, sep ? sep + 1 : dir, size);
}

namespace qvr::files
{
namespace
{
bool contains(const char* paths, const char* game)
{
    // com_gamenames is "a;b;c" (without id1).
    const za::SizeT len = ZA_STRLEN(game);
    for (const char* p = paths; p && *p;)
    {
        if (!q_strncasecmp(p, game, len) && (p[len] == ';' || p[len] == '\0'))
        {
            return true;
        }

        p = ZA_STRCHR(p, ';');
        if (!p)
        {
            break;
        }
        ++p;
    }

    return false;
}

} // namespace

bool gameDirAlreadyAdded(const char* game)
{
    return contains(com_gamenames, game);
}

const char* quakeRoot(const char* dir)
{
    // quakevr from one base dir only: the last one that has it (the install's own; the installer's shortcuts pass
    // "-basedir <Quake> -basedir <Quake VR>"). A quakevr folder in the Quake folder too (an old zip install, or the
    // author's link to his checkout) was searched under it: with no saved config of its own, a new install ran that
    // folder's ironwail.cfg (its Menu Detail, voice notes, no first start), and listed its saves and maps.
    // 1.0.1: the last that has the game code (progs.dat, or a pak0.pak), else the last that has the folder. A quakevr
    // folder with a config and saves but no game code, in a later base dir (Ironwail's Saved Games user dir, where a
    // pre-release launched without -basedir saved them: COM_InitBaseDir's store branch adds it last), made every
    // progs.dat searched id's: Quake VR's gameplay off, weapons only props (VR_OnProgsLoaded's game code check).
    if (com_numbasedirs > 1)
    {
        int only   = -1;
        int folder = -1;
        for (int i = com_numbasedirs - 1; i >= 0 && only < 0; --i)
        {
            if (Sys_FileType(va("%s/%s", com_basedirs[i], dir)) != FS_ENT_DIRECTORY)
            {
                continue;
            }
            folder = folder < 0 ? i : folder;
            if (COM_HasVRGameData(com_basedirs[i])) // (progs.dat, data/weapons.txt or pak0.pak: the C++ build has
            {                                       // no progs.dat)
                only = i;
            }
        }
        only = only >= 0 ? only : folder >= 0 ? folder : 0;
        return com_basedirs[only];
    }
    return com_numbasedirs > 0 ? com_basedirs[0] : nullptr;
}

} // namespace qvr::files

extern "C" int VR_HasNativeCampaignDirectory(const char* paths)
{
    return qvr::files::contains(paths, qvr::files::vrGameDir);
}

// Quake VR's own folder: com_gamedir in the shipped launches (quakevr the last game dir), the mod's under
// "-game quakevr -game <mod>" (an empty mod had no rigs/: the armed grunts' plates, "progs/vrgrunt.mdl#plate0 not
// found", ROUND26 "nogamedir"). com_gamedir when quakevr isn't mounted (a broken install, a test's own folders).
extern "C" void VR_QuakeVRGameDir(char* out, size_t size)
{
    using namespace qvr::files;
    const char* base = gameDirAlreadyAdded(vrGameDir) ? quakeRoot() : nullptr;
    if (base && base[0])
    {
        q_snprintf(out, size, "%s/%s", base, vrGameDir);
    }
    else
    {
        q_strlcpy(out, com_gamedir, size);
    }
}
