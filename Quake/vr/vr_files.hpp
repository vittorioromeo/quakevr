#pragma once

// vr_files.hpp -- the VR code's file access, on Zancle strings and vectors: UTF-8 paths (as the engine's: com_gamedir)
// through the engine's Sys_* calls (wide paths on Windows). It replaced std::filesystem and the file streams (the
// Zancle migration, archive/ROUND21.md): each call does what the std:: one it replaced did (named on each).

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"

#include "q_filefwd.h" // QVR (includes-8): FILE without <stdio.h>
#include <time.h>

namespace qvr::files
{

// The whole file, its bytes as they are (std::ifstream, std::ios::binary). False: it could not be opened or read.
[[nodiscard]] bool readBytes(const char* path, za::Vector<unsigned char>& out);
[[nodiscard]] bool readBytes(const char* path, za::Vector<char>& out);

// The whole file as text: as a text-mode stream reads it (std::ifstream: on Windows CR LF read as LF); Binary: its
// bytes as they are (std::ifstream with std::ios::binary).
enum class Mode
{
    Text,
    Binary,
};
[[nodiscard]] bool readText(const char* path, za::String& out, Mode mode = Mode::Text);

// The text's pieces as std::getline(stream, piece, delimiter) gives them: each up to the delimiter (not included), the
// last one without it when it is not empty. f(za::StringView piece).
template <typename F>
void forPieces(const za::StringView text, const char delimiter, F&& f)
{
    za::SizeT start = 0;
    while (start < text.size())
    {
        za::SizeT end = text.find(delimiter, start);
        if (end == za::StringView::nPos)
        {
            end = text.size();
        }
        f(text.substrByPosLen(start, end - start));
        start = end + 1;
    }
}

// Its lines (std::getline's): forPieces with LF.
template <typename F>
void forLines(const za::StringView text, F&& f)
{
    forPieces(text, '\n', static_cast<F&&>(f));
}

// A text's words, read in turn as an std::istringstream's >> reads them (separated by the "C" locale's white space):
// a word, or a number (the whole word read by strtof, strtod or strtol, as a stream's number is for the words the game
// writes). Once a read fails (no word left, or not a number) every later one fails too, as a stream's.
class Words
{
public:
    explicit Words(za::StringView text) : text_{text}
    {
    }

    bool next(za::StringView& word);
    bool next(za::String& word);
    bool next(float& value);
    bool next(double& value);
    bool next(int& value);

    [[nodiscard]] explicit operator bool() const
    {
        return !failed_;
    }

    // `>>` chains, as a stream's.
    template <typename T>
    Words& operator>>(T& value)
    {
        next(value);
        return *this;
    }

private:
    za::StringView text_;
    bool           failed_{false};
};

// Written whole, the file replaced (std::ofstream, std::ios::trunc; text: LF written as CR LF on Windows). False: it
// could not be opened or written (a partly written file is left).
[[nodiscard]] bool writeBytes(const char* path, const void* data, za::SizeT size);
[[nodiscard]] bool writeText(const char* path, za::StringView text);

// std::filesystem::create_directories: every missing directory of the path made. True: it is a directory now.
bool createDirectories(const char* path);

// Atomically claim a new subdirectory under parent. Never returns an existing directory. Empty on failure.
[[nodiscard]] za::String createUniqueDirectory(const za::String& parent, const char* prefix);

[[nodiscard]] bool exists(const char* path);      // a file or a directory (std::filesystem::exists)
[[nodiscard]] bool isDirectory(const char* path); // (std::filesystem::is_directory)
[[nodiscard]] bool isFile(const char* path);      // (std::filesystem::is_regular_file)

// Where Quake VR's own file `name` (relative to quakevr/: a data file, the grass's marks, a studio's file) is written:
// quakevr/ in the last base folder that has one (the file the game reads is the one written), else the first base
// folder's. Kept in `out` (`size` bytes; MAX_OSPATH), which it returns.
const char* quakevrWritePath(const char* name, char* out, za::SizeT size);

bool remove(const char* path); // a file or an empty directory (std::filesystem::remove); true: it was removed
bool removeAll(const char* path); // a file, or a directory and all it holds (std::filesystem::remove_all); a link: it alone
bool rename(const char* from, const char* to); // `to` replaced when it is there (std::filesystem::rename)

// The entries of a directory (not "." and ".."), in the order the system lists them (std::filesystem::
// directory_iterator): f(name, isDirectory).
void forEachEntry(const char* dir, za::FunctionRef<void(const char* name, bool isDirectory)> f);

// The last write time: a stamp to compare (std::filesystem::last_write_time's resolution); 0 when it is not there.
[[nodiscard]] za::I64 lastWriteTime(const char* path);
// The last write time set to `stamp` (lastWriteTime's units): false when it is not there (vr_disk_pack_test's older
// segments).
bool setLastWriteTime(const char* path, za::I64 stamp);
// Seconds since the file's last write by the wall clock (a stale temp file's age); a negative number when it is not
// there. `ago`: lastWriteTime's stamp of that many seconds ago (a test's old file, setLastWriteTime).
[[nodiscard]] double  secondsSinceWrite(const char* path);
[[nodiscard]] za::I64 stampSecondsAgo(double ago);

// A file being written made durable: its bytes flushed to the system and the system's to the disk (fsync), so that a
// rename after it never leaves a short or empty file behind a power loss or a killed headset. False: not flushed.
bool syncFile(FILE* f);

// An open file's identity: the file on disk (Windows: its volume and file index; elsewhere its device and inode), its
// last write time and size. The same file again (a pak opened twice) gives the same; a file changed or replaced, another.
struct Identity
{
    za::U64            volume{0};
    za::U64            index{0};
    za::I64            writeTime{0};
    za::U64            size{0};
    [[nodiscard]] bool operator==(const Identity&) const = default;
};
[[nodiscard]] bool identity(FILE* f, Identity& out); // false: unknown (not a file on disk)

// A file's size in bytes (std::filesystem::file_size); 0 when it is not there (or is a directory).
[[nodiscard]] za::U64 fileSize(const char* path);

// The bytes free to this user on the volume holding `path` (a file or a directory that is there; std::filesystem::
// space's `available`). False: unknown.
[[nodiscard]] bool freeSpace(const char* path, za::U64& out);

// The part after the last '/' or '\' (std::filesystem::path::filename).
[[nodiscard]] za::StringView fileName(za::StringView path);

// The part before the last '/' or '\' ("" without one: std::filesystem::path::parent_path, for a file's path).
[[nodiscard]] za::StringView parentPath(za::StringView path);

// std::filesystem::path::is_relative: on Windows a path is absolute with a drive and a root ("C:/", "C:\") or a network
// share's ("//", "\\"); elsewhere from "/".
[[nodiscard]] bool isRelative(za::StringView path);

// std::filesystem::path::generic_string (on Windows): '/' for every '\'.
[[nodiscard]] za::String generic(za::StringView path);

// std::filesystem::absolute(path).generic_string(): a relative path after the working directory, '/' between the
// parts.
[[nodiscard]] za::String absolute(za::StringView path);

// std::filesystem::canonical(path).generic_string(): the absolute path with links and junctions followed (a game folder
// linked to a checkout gives the checkout's); `path` itself (absolute) when it can't be resolved.
[[nodiscard]] za::String resolved(za::StringView path);

// std::filesystem::path's `dir / rest`: `rest` when it is absolute, else the two with a '/' between (none added after a
// separator or an empty `dir`).
[[nodiscard]] za::String join(za::StringView dir, za::StringView rest);

// A name matched by a glob (* any run, ? any one character), whole; ASCII letters of either case alike (the
// std::regex::icase expression the eval made of it).
[[nodiscard]] bool globMatch(za::StringView glob, za::StringView name);

// The local time `when` as `fmt` (strftime): by default a file name's stamp, 2026-10-16_14-03-59.
[[nodiscard]] za::String timestamp(time_t when, const char* fmt = "%Y-%m-%d_%H-%M-%S");

// The profilers' folder, `<game dir>/profile` (made), and a new CSV in it, `<name><when's stamp>.csv`.
[[nodiscard]] za::String profileDir();
[[nodiscard]] za::String profileFile(const char* name, time_t when);

// The cache folder in the user's base dir, `<last base dir>/cache` (the map index's, the installed maps', the update
// check's; the derived-data cache's unless vr_cache_dir). The first base dir before any is set.
[[nodiscard]] za::String baseCacheDir();

// The reliefs Setup makes on the player's machine for the mods whose textures may not be shipped (Dwell, Quoth:
// Installer Reliefs/ReliefMaker.cs), `<last base dir>/reliefs`: `textures/pbr/<hash>_norm.png` and its provenance.txt,
// as AD's bundle in quakevr (vr_pbr.cpp searches it below every game folder).
[[nodiscard]] za::String reliefsDir();

} // namespace qvr::files
