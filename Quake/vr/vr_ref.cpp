// vr_ref.cpp -- see vr_ref.hpp: which source files may draw. glquake.h's draw and dispatch macros ask VR_RefMayDraw
// while vr_ref_on, with their file; a file that may not makes no draw and no dispatch, everything else (clears,
// framebuffers, blits, uploads) goes on. ImGui draws through its own loader: vr_imgui.cpp asks for it.
//
// The names: `r_world.c`, `vr/vr_water.cpp` or `Quake/vr/iw/r_world_arrays.c`, matched from the end of the file's path
// at a '/', whatever the case. An included .c is a file of its own. The file asked is the one the call stands in: what
// a caller draws through gfx:: is vr_gfx_gl.cpp's.
//   vr_ref_files                  says what is set; for each name how many draws its files asked for since then (0: none,
//                                 or no file has the name); and which files drew, all of them
//   vr_ref_files all              no mask: every file draws
//   vr_ref_files none             no file draws
//   vr_ref_files <name> ...       these alone draw
//   vr_ref_files -<name> ...      all but these draw (-nothing: every file, and counted)
//   vr_ref_files @<list>          the names from a file: words, '#' to the line's end is a comment (ported.txt)
// QVR_REF_FILES in the environment holds the same words (separated by spaces or ';').

#include "vr_ref.hpp"

#include "cmd.h"
#include "console.h"
#include "glquake.h"
#include "vr_device.hpp"
#include "vr_files.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"

#include <stdlib.h>

extern "C" int vr_ref_on = 1; // (1 until the first draw has read the environment)

namespace qvr::ref
{
namespace
{

struct File
{
    za::String path;
    int        name{-1}; // its place in Mask::names, -1: none of them
    bool       may{true};
    int        asked{0}; // draws and dispatches since the mask was set
};

struct Mask
{
    bool                                           started{false};
    bool                                           set{false};
    bool                                           except{false}; // the names are the files that may not draw
    za::Vector<za::String>                         names;         // lower case, '/' between the parts
    za::Vector<File>                               files;         // that asked to draw
    ankerl::unordered_dense::map<const void*, int> known;         // a macro's __FILE__ -> its place in files
    int                                            skipped{0};    // draws not made since the mask was set
};
mem::Device<Mask> mask;

[[nodiscard]] za::String normal(za::StringView path)
{
    za::String out{path};
    for (char& c : out)
    {
        c = c == '\\' ? '/' : (c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c);
    }
    return out;
}

[[nodiscard]] bool named(const za::String& file, const za::String& name)
{
    if (name.size() > file.size())
    {
        return false;
    }
    const za::SizeT at = file.size() - name.size();
    for (za::SizeT i = 0; i < name.size(); i++)
    {
        if (file[at + i] != name[i])
        {
            return false;
        }
    }
    return at == 0 || file[at - 1] == '/';
}

void addWord(za::StringView word)
{
    if (word.empty())
    {
        return;
    }
    if (word == "all")
    {
        mask.set = false;
        mask.names.clear();
        return;
    }
    mask.set = true;
    if (word == "none")
    {
        return;
    }
    if (word[0] == '-')
    {
        mask.except = true;
        word        = word.substrByPosLen(1, word.size() - 1);
    }
    mask.names.pushBack(normal(word));
}

template <typename F>
void forWords(za::StringView text, bool comments, F&& f)
{
    za::SizeT at = 0;
    while (at < text.size())
    {
        const char c = text[at];
        if (comments && c == '#')
        {
            while (at < text.size() && text[at] != '\n')
            {
                at++;
            }
            continue;
        }
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == ';' || c == ',')
        {
            at++;
            continue;
        }
        const za::SizeT start = at;
        while (at < text.size() && !(text[at] == ' ' || text[at] == '\t' || text[at] == '\r' || text[at] == '\n' ||
                                     text[at] == ';' || text[at] == ','))
        {
            at++;
        }
        f(text.substrByPosLen(start, at - start));
    }
}

void setMask(za::StringView words)
{
    mask.set    = false;
    mask.except = false;
    mask.names.clear();
    mask.files.clear();
    mask.known.clear();
    mask.skipped = 0;
    forWords(words,
             false,
             [](za::StringView word)
    {
        if (word[0] != '@')
        {
            addWord(word);
            return;
        }
        const za::String path{word.substrByPosLen(1, word.size() - 1)};
        za::String       text;
        mask.set = true; // (an empty list: no file draws)
        if (!files::readText(path.cStr(), text))
        {
            Con_Warning("vr_ref_files: cannot read %s: no file draws\n", path.cStr());
            return;
        }
        forWords(text, true, [](za::StringView listed) { addWord(listed); });
    });
    vr_ref_on = mask.set || recordingPipelines() ? 1 : 0;
}

void say()
{
    if (!mask.set)
    {
        Con_Printf("vr_ref_files: every file draws\n");
        return;
    }
    Con_Printf("vr_ref_files: %s %d file%s draw%s; %d draws not made\n",
               mask.except ? "all but" : "only",
               static_cast<int>(mask.names.size()),
               mask.names.size() == 1 ? "" : "s",
               mask.names.size() == 1 && !mask.except ? "s" : "",
               mask.skipped);
    for (za::SizeT i = 0; i < mask.names.size(); i++)
    {
        int asked = 0;
        for (const File& f : mask.files)
        {
            asked += f.name == static_cast<int>(i) ? f.asked : 0;
        }
        Con_Printf("  %s: %d draws\n", mask.names[i].cStr(), asked); // (golden.py reads these)
    }
    for (const File& f : mask.files)
    {
        if (f.may)
        {
            Con_Printf("  drew %d %s\n", f.asked, f.path.cStr());
        }
    }
}

void start()
{
    mask.started    = true;
    const char* env = getenv("QVR_REF_FILES");
    setMask(env ? env : "all");
    if (mask.set)
    {
        say(); // (golden.py looks for the line)
    }
}

void files_f()
{
    if (!mask.started)
    {
        start();
    }
    if (Cmd_Argc() > 1)
    {
        za::String words;
        for (int i = 1; i < Cmd_Argc(); i++)
        {
            words += Cmd_Argv(i);
            words += ' ';
        }
        setMask(words);
    }
    say();
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_ref_files", files_f);
    Cmd_AddCommand("vr_dump", dump_f);
    Cmd_AddCommand("vr_dump_test", dumpTest_f);
}

} // namespace qvr::ref

// Whether the draw at file:line is made (mode: its primitives; 0xFFFF a dispatch); noted while the pipelines are.
extern "C" int VR_RefMayDraw(const char* file, int line, unsigned mode)
{
    using namespace qvr::ref;
    if (!mask.started)
    {
        start();
        if (!vr_ref_on)
        {
            return 1;
        }
    }
    int may = 1;
    if (mask.set)
    {
        const auto found = mask.known.find(file);
        const int  at    = found != mask.known.end() ? found->second : static_cast<int>(mask.files.size());
        if (found == mask.known.end())
        {
            File f{.path = normal(file)};
            for (za::SizeT i = 0; i < mask.names.size() && f.name < 0; i++)
            {
                f.name = named(f.path, mask.names[i]) ? static_cast<int>(i) : -1;
            }
            f.may = (f.name >= 0) != mask.except;
            mask.files.pushBack(ZA_MOVE(f));
            mask.known[file] = at;
        }
        File& asking = mask.files[static_cast<za::SizeT>(at)];
        asking.asked++;
        may = asking.may ? 1 : 0;
        mask.skipped += 1 - may;
    }
    if (may && recordingPipelines())
    {
        notePipeline(file, line, mode);
    }
    return may;
}
