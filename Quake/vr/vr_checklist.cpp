// vr_checklist.cpp -- the playtest checklist (vr_checklist.hpp): quakevr/checklist.txt read at runtime ("[Section]"
// lines, "## Name" sub-headings, one item a line, '#' or "//" comments, a "# Tags: a b" line naming the tags, an item's
// trailing "{tags:a,b}" its tags and "{test:<id>}" its scenario), its marks in
// quakevr/checklist_ticks.txt (a passed item's text a line, a failed one's after "[fail] "), the sections folded or
// unfolded by hand in quakevr/checklist_sections.txt ("collapsed <name>" / "expanded <name>").

#include "vr_strings.hpp"
#include "vr_checklist.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "vr_files.hpp"
#include "vr_mem.hpp"
#include "vr_scenario.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/Pair.hpp"

#include <stdio.h>

namespace qvr::checklist
{

namespace
{

// The list as read, and the ticks (the main thread's; the menu's pages point at none of it: they ask by index).
struct ChecklistState
{
    za::Vector<za::String>         sections;
    za::Vector<za::String>         texts; // each item's text as in the file, its tag left out (its key in the ticks)
    za::Vector<za::String>         scenarios; // each item's "{test:<id>}" tag's id ("" none)
    za::Vector<za::String>         shown;     // as drawn: characters the menu's font lacks replaced
    za::Vector<int>                section;   // each item's (-1: none)
    za::Vector<za::String>         subs;      // each item's sub-heading: the last "## Name" line above it ("" none)
    za::Vector<int>                firstLine; // each item's first wrapped line in `lines`
    za::Vector<za::Pair<int, int>> lines;     // start and length in its `shown` text
    ankerl::unordered_dense::set<za::String> tickedTexts;   // every passed item's text, those no longer listed too
    ankerl::unordered_dense::set<za::String> failedTexts;   // every failed item's, likewise
    za::Vector<za::String>                   undoTexts;     // the presses made this session, the last at the end
    za::Vector<int>                          undoWasTicked; // and each item's Mark before (what undo() restores)
    za::Vector<int>                          sectionOpens;  // each section's open items, and its items
    za::Vector<int>                          sectionTotals;
    za::Vector<int> sectionDefaults; // each section's fold by default (1: nothing open when read)
    ankerl::unordered_dense::set<za::String> collapsedNames; // the sections folded by hand (by name), those gone too
    ankerl::unordered_dense::set<za::String> expandedNames;  // and unfolded by hand
    za::Vector<za::String>                   tagNames; // the tags: the "# Tags:" line's, then any other an item names
    za::Vector<za::U64>                      itemTags; // each item's tags (bit t: tagNames[t])
    za::Vector<za::String>                   itemTagTexts; // and its "{tags:...}" as written ("" none)
    za::Vector<int>                          itemSessions; // each item's session (0 none, 1 Flat-screen, 2 VR)
    za::Vector<int>                          tagOpens;     // each tag's open items, and its items
    za::Vector<int>                          tagTotals;
    ankerl::unordered_dense::set<za::String> pickedTags; // the tag filter: the tags picked (by name), those gone too
    auto                                     members()
    {
        return qvr::mem::list(sections,
                              texts,
                              scenarios,
                              shown,
                              section,
                              subs,
                              firstLine,
                              lines,
                              tickedTexts,
                              failedTexts,
                              undoTexts,
                              undoWasTicked,
                              sectionOpens,
                              sectionTotals,
                              sectionDefaults,
                              collapsedNames,
                              expandedNames,
                              tagNames,
                              itemTags,
                              itemTagTexts,
                              itemSessions,
                              tagOpens,
                              tagTotals,
                              pickedTags);
    }
};
mem::Cache<ChecklistState> checklistState{"checklist", mem::Never};

constexpr const char* failPrefix       = "[fail] "; // a failed item's line in the ticks file
constexpr za::SizeT   failPrefixLength = 7;

bool    ticksRead = false;
bool    fileFound = false;
int     gen       = 0;
int     open      = 0;
int     failed    = 0;
double  lastLook  = -1e9;
za::I64 fileTime{0}; // (files::lastWriteTime's stamp)
char    lineText[64];

[[nodiscard]] za::String listPath()
{
    return za::String{com_gamedir} + "/checklist.txt";
}

[[nodiscard]] za::String ticksPath()
{
    return za::String{com_gamedir} + "/checklist_ticks.txt";
}

[[nodiscard]] za::String foldsPath()
{
    return za::String{com_gamedir} + "/checklist_sections.txt";
}

constexpr const char* collapsedPrefix = "collapsed "; // a folds file's lines: one of these, then the section's name
constexpr za::SizeT   collapsedPrefixLength   = 10;
constexpr const char* expandedPrefix          = "expanded ";
constexpr za::SizeT   expandedPrefixLength    = 9;
constexpr const char* tagsPrefix              = "tags "; // and the tag filter's: "tags a,b" (none: no filter)
constexpr za::SizeT   tagsPrefixLength        = 5;
constexpr const char* tagListPrefix           = "# Tags:"; // the list's line naming the tags, in the chips' order
constexpr za::SizeT   tagListPrefixLength     = 7;
constexpr int         maxTags                 = 64;           // (an item's tags a U64's bits; any after these ignored)
constexpr const char* sessionLinePrefix       = "# Session:"; // the list's line starting a session: Flat-screen or VR
constexpr za::SizeT   sessionLinePrefixLength = 10;
constexpr const char* sessionPrefix           = "session "; // the folds file's: "session flat" or "session vr"
constexpr za::SizeT   sessionPrefixLength     = 8;
constexpr const char* sessionKeys[]           = {"all", "flat", "vr"}; // (the folds file's words, by session)
int sessionPick = 0; // seat-shared: the one list's filter, as the tag filter; 0 every item, 1 Flat-screen, 2 VR

[[nodiscard]] bool inSession(za::SizeT item)
{
    return sessionPick == 0 || checklistState.itemSessions[item] == sessionPick;
}

// The tag filter as bits of tagNames (0: none picked, every item shown).
[[nodiscard]] za::U64 pickedMask();

// `s`'s names, split at commas and spaces, each trimmed and lower case.
void splitNames(const char* s, za::Vector<za::String>& out)
{
    za::String cur;
    for (const char* p = s;; p++)
    {
        if (*p == ',' || *p == ' ' || *p == '\t' || *p == 0)
        {
            if (!cur.empty())
            {
                out.pushBack(ZA_MOVE(cur));
                cur.clear();
            }
            if (*p == 0)
            {
                break;
            }
            continue;
        }
        cur += static_cast<char>(*p >= 'A' && *p <= 'Z' ? *p - 'A' + 'a' : *p);
    }
}

// A tag's index, added to the list if it is new (-1: the list full).
[[nodiscard]] int tagIndex(const za::String& name)
{
    for (za::SizeT t = 0; t < checklistState.tagNames.size(); t++)
    {
        if (checklistState.tagNames[t] == name)
        {
            return static_cast<int>(t);
        }
    }
    if (static_cast<int>(checklistState.tagNames.size()) >= maxTags)
    {
        return -1;
    }
    checklistState.tagNames.pushBack(name);
    return static_cast<int>(checklistState.tagNames.size()) - 1;
}

// The file's lines, trimmed (false: no file).
[[nodiscard]] bool readLines(const za::String& path, za::Vector<za::String>& out)
{
    FILE* f = fopen(path.cStr(), "rb");
    if (!f)
    {
        return false;
    }
    za::String text;
    char       buf[4096];
    for (za::SizeT n; (n = fread(buf, 1, sizeof(buf), f)) > 0;)
    {
        text.append(buf, n);
    }
    fclose(f);
    if (text.size() >= 3 && static_cast<unsigned char>(text[0]) == 0xEF &&
        static_cast<unsigned char>(text[1]) == 0xBB && static_cast<unsigned char>(text[2]) == 0xBF)
    {
        text.erase(0, 3); // a UTF-8 BOM
    }
    for (za::SizeT start = 0; start <= text.size();)
    {
        za::SizeT end = text.find('\n', start);
        end           = end == za::StringView::nPos ? text.size() : end;
        out.pushBack(qvr::strings::trim(text.substrByPosLen(start, end - start)));
        start = end + 1;
    }
    return true;
}

// As the menu's font draws it: tabs as spaces, each other character outside ASCII (a UTF-8 sequence) as one '?'.
[[nodiscard]] za::String drawable(const za::String& s)
{
    za::String out;
    for (za::SizeT i = 0; i < s.size(); i++)
    {
        const auto c = static_cast<unsigned char>(s[i]);
        if (c == '\t')
        {
            out += ' ';
        }
        else if (c >= 0x80)
        {
            while (i + 1 < s.size() && (static_cast<unsigned char>(s[i + 1]) & 0xC0) == 0x80)
            {
                i++;
            }
            out += '?';
        }
        else if (c >= 32)
        {
            out += static_cast<char>(c);
        }
    }
    return out;
}

// `text` in lines of `columns` at most, broken at spaces (a longer word cut).
void wrap(const za::String& text, za::Vector<za::Pair<int, int>>& out)
{
    const int n = static_cast<int>(text.size());
    int       p = 0;
    do
    {
        while (p < n && text[p] == ' ')
        {
            p++;
        }
        int len = n - p;
        if (len > columns)
        {
            len = columns;
            while (len > 0 && text[p + len] != ' ')
            {
                len--;
            }
            if (len == 0)
            {
                len = columns;
            }
        }
        while (len > 0 && text[p + len - 1] == ' ')
        {
            len--;
        }
        out.emplaceBack(p, len);
        p += len;
        while (p < n && text[p] == ' ')
        {
            p++;
        }
    } while (p < n);
}

void countOpen()
{
    open   = 0;
    failed = 0;
    checklistState.sectionOpens.clear();
    checklistState.sectionTotals.clear();
    checklistState.sectionOpens.resize(checklistState.sections.size(), 0);
    checklistState.sectionTotals.resize(checklistState.sections.size(), 0);
    checklistState.tagOpens.clear();
    checklistState.tagTotals.clear();
    checklistState.tagOpens.resize(checklistState.tagNames.size(), 0);
    checklistState.tagTotals.resize(checklistState.tagNames.size(), 0);
    const za::U64 picked = pickedMask();
    for (za::SizeT i = 0; i < checklistState.texts.size(); i++)
    {
        const za::String& t      = checklistState.texts[i];
        const int         isOpen = checklistState.tickedTexts.count(t) ? 0 : 1;
        open += isOpen;
        failed += checklistState.failedTexts.count(t) ? 1 : 0;
        for (za::SizeT g = 0; g < checklistState.tagNames.size(); g++)
        {
            if (checklistState.itemTags[i] & (za::U64{1} << g))
            {
                checklistState.tagOpens[g] += isOpen;
                checklistState.tagTotals[g]++;
            }
        }
        const int s = checklistState.section[i];
        if (s >= 0 && (picked == 0 || (checklistState.itemTags[i] & picked) != 0) &&
            inSession(i)) // (a section's counts: the items the filter shows)
        {
            checklistState.sectionOpens[s] += isOpen;
            checklistState.sectionTotals[s]++;
        }
    }
}

za::U64 pickedMask()
{
    za::U64 m = 0;
    for (za::SizeT g = 0; g < checklistState.tagNames.size(); g++)
    {
        m |= checklistState.pickedTags.count(checklistState.tagNames[g]) ? za::U64{1} << g : 0;
    }
    return m;
}

void readFolds()
{
    checklistState.collapsedNames.clear();
    checklistState.expandedNames.clear();
    checklistState.pickedTags.clear();
    sessionPick = 0;
    za::Vector<za::String> lines;
    if (!readLines(foldsPath(), lines))
    {
        return;
    }
    for (const za::String& l : lines)
    {
        if (l.size() > sessionPrefixLength && !ZA_STRNCMP(l.cStr(), sessionPrefix, sessionPrefixLength))
        {
            for (int s = 1; s < sessionKinds; s++)
            {
                sessionPick = !q_strcasecmp(l.cStr() + sessionPrefixLength, sessionKeys[s]) ? s : sessionPick;
            }
        }
        else if (l.size() > tagsPrefixLength && !ZA_STRNCMP(l.cStr(), tagsPrefix, tagsPrefixLength))
        {
            za::Vector<za::String> names;
            splitNames(l.cStr() + tagsPrefixLength, names);
            for (za::String& n : names)
            {
                checklistState.pickedTags.insert(ZA_MOVE(n));
            }
        }
        else if (l.size() > collapsedPrefixLength && !ZA_STRNCMP(l.cStr(), collapsedPrefix, collapsedPrefixLength))
        {
            checklistState.collapsedNames.insert(za::String{l.cStr() + collapsedPrefixLength});
        }
        else if (l.size() > expandedPrefixLength && !ZA_STRNCMP(l.cStr(), expandedPrefix, expandedPrefixLength))
        {
            checklistState.expandedNames.insert(za::String{l.cStr() + expandedPrefixLength});
        }
    }
}

void writeFolds()
{
    const za::String path = foldsPath();
    FILE*            f    = fopen(path.cStr(), "wb");
    if (!f)
    {
        Con_Printf("vr_checklist: couldn't write %s\n", path.cStr());
        return;
    }
    // The tag filter (in the tags' order, then those no longer named), then the folds: in the list's order, then those
    // no longer listed (as the ticks). The Session row's pick first.
    if (sessionPick > 0)
    {
        fprintf(f, "%s%s\n", sessionPrefix, sessionKeys[sessionPick]);
    }
    if (!checklistState.pickedTags.empty())
    {
        za::String picked;
        for (const za::String& t : checklistState.tagNames)
        {
            if (checklistState.pickedTags.count(t))
            {
                picked += picked.empty() ? "" : ",";
                picked += t;
            }
        }
        for (const za::String& t : checklistState.pickedTags)
        {
            bool named = false;
            for (const za::String& n : checklistState.tagNames)
            {
                named = named || n == t;
            }
            if (!named)
            {
                picked += picked.empty() ? "" : ",";
                picked += t;
            }
        }
        fprintf(f, "%s%s\n", tagsPrefix, picked.cStr());
    }
    ankerl::unordered_dense::set<za::String> written;
    for (const za::String& s : checklistState.sections)
    {
        if (written.insert(s).second)
        {
            if (checklistState.collapsedNames.count(s))
            {
                fprintf(f, "%s%s\n", collapsedPrefix, s.cStr());
            }
            else if (checklistState.expandedNames.count(s))
            {
                fprintf(f, "%s%s\n", expandedPrefix, s.cStr());
            }
        }
    }
    for (const za::String& s : checklistState.collapsedNames)
    {
        if (!written.count(s))
        {
            fprintf(f, "%s%s\n", collapsedPrefix, s.cStr());
        }
    }
    for (const za::String& s : checklistState.expandedNames)
    {
        if (!written.count(s))
        {
            fprintf(f, "%s%s\n", expandedPrefix, s.cStr());
        }
    }
    fclose(f);
}

[[nodiscard]] int markOf(const za::String& t)
{
    return checklistState.tickedTexts.count(t) ? Passed : checklistState.failedTexts.count(t) ? Failed : Untested;
}

void setMarkOf(const za::String& t, int m)
{
    checklistState.tickedTexts.erase(t);
    checklistState.failedTexts.erase(t);
    if (m == Passed)
    {
        checklistState.tickedTexts.insert(t);
    }
    else if (m == Failed)
    {
        checklistState.failedTexts.insert(t);
    }
}

void readTicks()
{
    ticksRead = true;
    checklistState.tickedTexts.clear();
    checklistState.failedTexts.clear();
    za::Vector<za::String> lines;
    if (readLines(ticksPath(), lines))
    {
        for (za::String& l : lines)
        {
            if (l.size() > failPrefixLength && !ZA_STRNCMP(l.cStr(), failPrefix, failPrefixLength))
            {
                checklistState.failedTexts.insert(za::String{l.cStr() + failPrefixLength});
            }
            else if (!l.empty())
            {
                checklistState.tickedTexts.insert(ZA_MOVE(l)); // (an older file's: every line a tick)
            }
        }
    }
}

void writeTicks()
{
    const za::String path = ticksPath();
    FILE*            f    = fopen(path.cStr(), "wb");
    if (!f)
    {
        Con_Printf("vr_checklist: couldn't write %s\n", path.cStr());
        return;
    }
    // In the list's order, then those no longer listed: a stable file to look at.
    ankerl::unordered_dense::set<za::String> written;
    for (const za::String& t : checklistState.texts)
    {
        if (checklistState.tickedTexts.count(t) && written.insert(t).second)
        {
            fprintf(f, "%s\n", t.cStr());
        }
    }
    for (const za::String& t : checklistState.tickedTexts)
    {
        if (!written.count(t))
        {
            fprintf(f, "%s\n", t.cStr());
        }
    }
    written.clear();
    for (const za::String& t : checklistState.texts)
    {
        if (checklistState.failedTexts.count(t) && written.insert(t).second)
        {
            fprintf(f, "%s%s\n", failPrefix, t.cStr());
        }
    }
    for (const za::String& t : checklistState.failedTexts)
    {
        if (!written.count(t))
        {
            fprintf(f, "%s%s\n", failPrefix, t.cStr());
        }
    }
    fclose(f);
}

// A line's trailing "{test:<id>}" and "{tags:a,b}" (either order): the id and the tags as written (out), the line
// without them (returned).
[[nodiscard]] za::String withoutTag(const za::String& l, za::String& id, za::String& tags)
{
    id.clear();
    tags.clear();
    za::String rest = l;
    while (!rest.empty() && rest.back() == '}')
    {
        const za::SizeT open = rest.rfind('{');
        if (open == za::StringView::nPos || rest.size() - open < 7)
        {
            break;
        }
        const bool isTest = ZA_STRNCMP(rest.cStr() + open, "{test:", 6) == 0;
        if (!isTest && ZA_STRNCMP(rest.cStr() + open, "{tags:", 6) != 0)
        {
            break;
        }
        (isTest ? id : tags) = qvr::strings::trim(rest.substrByPosLen(open + 6, rest.size() - open - 7));
        rest                 = qvr::strings::trim(rest.substrByPosLen(0, open));
    }

    // A marker anywhere else in the line (a worker's line with "{tags:..} {test:..}" right after the prefix): taken
    // out too, so it is never shown as text and still applies. The text left, and so its tick, is the same as the
    // canonical line's (Misc/quakevr/cl_normalize.py; the checklist check still flags such a line).
    for (;;)
    {
        const za::StringView v{rest};
        za::SizeT            at = za::StringView::nPos;
        for (za::SizeT i = 0; i + 6 <= v.size(); i++)
        {
            if (v[i] == '{' &&
                (ZA_STRNCMP(rest.cStr() + i, "{tags:", 6) == 0 || ZA_STRNCMP(rest.cStr() + i, "{test:", 6) == 0))
            {
                at = i;
                break;
            }
        }
        const za::SizeT close = at == za::StringView::nPos ? za::StringView::nPos : v.find('}', at);
        if (close == za::StringView::nPos)
        {
            break;
        }
        const bool isTest = ZA_STRNCMP(rest.cStr() + at, "{test:", 6) == 0;
        za::String inner  = qvr::strings::trim(rest.substrByPosLen(at + 6, close - at - 6));
        if (isTest) // (the id is the marker's first word)
        {
            const za::SizeT sp = za::StringView{inner}.find(' ');
            if (sp != za::StringView::nPos)
            {
                inner = inner.substrByPosLen(0, sp);
            }
        }
        if ((isTest ? id : tags).empty())
        {
            (isTest ? id : tags) = ZA_MOVE(inner);
        }
        rest = qvr::strings::trim(
            rest.substrByPosLen(0, at) + za::String(" ") + rest.substrByPosLen(close + 1, rest.size() - close - 1));
    }
    return rest;
}

void readList()
{
    checklistState.sections.clear();
    checklistState.texts.clear();
    checklistState.scenarios.clear();
    checklistState.shown.clear();
    checklistState.section.clear();
    checklistState.subs.clear();
    checklistState.firstLine.clear();
    checklistState.lines.clear();
    checklistState.tagNames.clear();
    checklistState.itemTags.clear();
    checklistState.itemTagTexts.clear();
    checklistState.itemSessions.clear();

    za::Vector<za::String> lines;
    fileFound             = readLines(listPath(), lines);
    int        current    = -1;
    int        sessionNow = 0; // the last "# Session:" line's (1 Flat-screen, 2 VR)
    za::String sub;
    for (const za::String& l : lines)
    {
        if (l.size() > sessionLinePrefixLength && !ZA_STRNCMP(l.cStr(), sessionLinePrefix, sessionLinePrefixLength))
        {
            const za::String name = qvr::strings::trim(
                l.substrByPosLen(sessionLinePrefixLength, l.size() - sessionLinePrefixLength));
            sessionNow = !q_strncasecmp(name.cStr(), "flat", 4) ? 1 : !q_strcasecmp(name.cStr(), "vr") ? 2 : 0;
            continue;
        }
        if (l.size() > tagListPrefixLength && !ZA_STRNCMP(l.cStr(), tagListPrefix, tagListPrefixLength))
        {
            za::Vector<za::String> names; // "# Tags: a b c": the tags, in the chips' order
            splitNames(l.cStr() + tagListPrefixLength, names);
            for (const za::String& n : names)
            {
                (void)tagIndex(n);
            }
            continue;
        }
        if (l.size() > 3 && l[0] == '#' && l[1] == '#' && l[2] == ' ')
        {
            sub = za::String("> ") +
                  drawable(qvr::strings::trim(l.substrByPosLen(3, l.size() - 3))); // "## Name": a sub-heading
            continue;
        }
        if (l.empty() || l[0] == '#' || (l.size() >= 2 && l[0] == '/' && l[1] == '/'))
        {
            continue;
        }
        if (l.size() >= 2 && l.front() == '[' && l.back() == ']')
        {
            checklistState.sections.pushBack(drawable(qvr::strings::trim(l.substrByPosLen(1, l.size() - 2))));
            current = static_cast<int>(checklistState.sections.size()) - 1;
            sub.clear();
            continue;
        }
        za::String             id;
        za::String             tags;
        za::String             text = withoutTag(l, id, tags);
        za::Vector<za::String> names;
        splitNames(tags.cStr(), names);
        za::U64 mask = 0;
        for (const za::String& n : names)
        {
            const int g = tagIndex(n);
            mask |= g >= 0 ? za::U64{1} << g : 0;
        }
        checklistState.itemTags.pushBack(mask);
        checklistState.itemTagTexts.pushBack(ZA_MOVE(tags));
        checklistState.itemSessions.pushBack(sessionNow);
        checklistState.shown.pushBack(drawable(text));
        checklistState.texts.pushBack(ZA_MOVE(text));
        checklistState.scenarios.pushBack(ZA_MOVE(id));
        checklistState.section.pushBack(current);
        checklistState.subs.pushBack(sub);
        checklistState.firstLine.pushBack(static_cast<int>(checklistState.lines.size()));
        wrap(checklistState.shown.back(), checklistState.lines);
    }
    checklistState.firstLine.pushBack(static_cast<int>(checklistState.lines.size())); // (the end of the last item's)
    countOpen();
    checklistState.sectionDefaults.clear();
    for (za::SizeT s = 0; s < checklistState.sections.size(); s++)
    {
        checklistState.sectionDefaults.pushBack(
            checklistState.sectionTotals[s] > 0 && checklistState.sectionOpens[s] == 0 ? 1 : 0);
    }
    gen++;
}

} // namespace

void refresh(bool force)
{
    if (!ticksRead)
    {
        readTicks();
        readFolds();
        force = true;
    }
    if (!force && realtime - lastLook < 1.0 && realtime >= lastLook)
    {
        return;
    }
    lastLook = realtime;

    const za::I64 t     = files::lastWriteTime(listPath().cStr());
    const bool    found = t != 0;
    if (force || found != fileFound || (found && t != fileTime))
    {
        fileTime = t;
        readList();
    }
}

int generation()
{
    return gen;
}

int itemCount()
{
    return static_cast<int>(checklistState.texts.size());
}

int openCount()
{
    return open;
}

bool loaded()
{
    return fileFound;
}

int sectionOf(int item)
{
    return item >= 0 && item < itemCount() ? checklistState.section[item] : -1;
}

const char* sectionName(int section)
{
    return section >= 0 && section < static_cast<int>(checklistState.sections.size())
               ? checklistState.sections[section].cStr()
               : "";
}

int sectionCount()
{
    return static_cast<int>(checklistState.sections.size());
}

int sectionOpen(int section)
{
    return section >= 0 && section < sectionCount() ? checklistState.sectionOpens[section] : 0;
}

int sectionTotal(int section)
{
    return section >= 0 && section < sectionCount() ? checklistState.sectionTotals[section] : 0;
}

bool collapsed(int section)
{
    if (section < 0 || section >= sectionCount())
    {
        return false;
    }
    const za::String& name = checklistState.sections[section];
    return checklistState.collapsedNames.count(name) ? true
           : checklistState.expandedNames.count(name)
               ? false
               : checklistState.sectionDefaults[section] != 0;
}

void setCollapsed(int section, bool on)
{
    if (section >= sectionCount())
    {
        return;
    }
    for (int s = section < 0 ? 0 : section; s < (section < 0 ? sectionCount() : section + 1); s++)
    {
        const za::String& name = checklistState.sections[s];
        checklistState.collapsedNames.erase(name);
        checklistState.expandedNames.erase(name);
        (on ? checklistState.collapsedNames : checklistState.expandedNames).insert(name);
    }
    writeFolds();
    gen++;
}

void clearCollapseChoices()
{
    checklistState.collapsedNames.clear();
    checklistState.expandedNames.clear();
    writeFolds();
    gen++;
}

int mark(int item)
{
    return item >= 0 && item < itemCount() ? markOf(checklistState.texts[item]) : Untested;
}

bool ticked(int item)
{
    return mark(item) == Passed;
}

int failedCount()
{
    return failed;
}

const char* scenario(int item)
{
    return item >= 0 && item < itemCount() ? checklistState.scenarios[item].cStr() : "";
}

const char* subheading(int item)
{
    return item >= 0 && item < itemCount() ? checklistState.subs[item].cStr() : "";
}

const char* text(int item)
{
    return item >= 0 && item < itemCount() ? checklistState.texts[item].cStr() : "";
}

const char* tags(int item)
{
    return item >= 0 && item < itemCount() ? checklistState.itemTagTexts[item].cStr() : "";
}

int tagCount()
{
    return static_cast<int>(checklistState.tagNames.size());
}

const char* tagName(int tag)
{
    return tag >= 0 && tag < tagCount() ? checklistState.tagNames[tag].cStr() : "";
}

int tagOpen(int tag)
{
    return tag >= 0 && tag < tagCount() ? checklistState.tagOpens[tag] : 0;
}

int tagTotal(int tag)
{
    return tag >= 0 && tag < tagCount() ? checklistState.tagTotals[tag] : 0;
}

bool tagPicked(int tag)
{
    return tag >= 0 && tag < tagCount() && checklistState.pickedTags.count(checklistState.tagNames[tag]) != 0;
}

void setTagPicked(int tag, bool on)
{
    if (tag >= tagCount())
    {
        return;
    }
    if (tag < 0)
    {
        checklistState.pickedTags.clear();
        if (on)
        {
            for (const za::String& t : checklistState.tagNames)
            {
                checklistState.pickedTags.insert(t);
            }
        }
    }
    else if (on)
    {
        checklistState.pickedTags.insert(checklistState.tagNames[tag]);
    }
    else
    {
        checklistState.pickedTags.erase(checklistState.tagNames[tag]);
    }
    writeFolds();
    countOpen();
    gen++;
}

bool filterActive()
{
    return pickedMask() != 0 || sessionPick != 0;
}

bool passesFilter(int item)
{
    if (item < 0 || item >= itemCount())
    {
        return false;
    }
    const za::U64 m = pickedMask();
    return (m == 0 || (checklistState.itemTags[item] & m) != 0) && inSession(static_cast<za::SizeT>(item));
}

bool tagsPicked()
{
    return pickedMask() != 0;
}

int session()
{
    return sessionPick;
}

void setSession(int s)
{
    sessionPick = s >= 0 && s < sessionKinds ? s : 0;
    writeFolds();
    countOpen();
    gen++;
}

const char* sessionLabel(int s)
{
    return s == 1 ? "Flat-screen" : s == 2 ? "VR" : "All";
}

int filteredCount()
{
    int n = 0;
    for (int i = 0; i < itemCount(); i++)
    {
        n += passesFilter(i) ? 1 : 0;
    }
    return n;
}

void press(int item, int m)
{
    if (item < 0 || item >= itemCount() || (m != Passed && m != Failed))
    {
        return;
    }
    const za::String& t   = checklistState.texts[item];
    const int         was = markOf(t);
    setMarkOf(t, was == m ? Untested : m);
    if (static_cast<int>(checklistState.undoTexts.size()) >= undoDepth)
    {
        checklistState.undoTexts.erase(checklistState.undoTexts.begin());
        checklistState.undoWasTicked.erase(checklistState.undoWasTicked.begin());
    }
    checklistState.undoTexts.pushBack(t);
    checklistState.undoWasTicked.pushBack(was);
    writeTicks();
    countOpen();
    gen++;
}

void toggle(int item)
{
    press(item, Passed);
}

int undoCount()
{
    return static_cast<int>(checklistState.undoTexts.size());
}

const char* undoText()
{
    return checklistState.undoTexts.empty() ? "" : checklistState.undoTexts.back().cStr();
}

int undoRestores()
{
    return checklistState.undoWasTicked.empty() ? Untested : checklistState.undoWasTicked.back();
}

int undo()
{
    if (checklistState.undoTexts.empty())
    {
        return -1;
    }
    const za::String t   = checklistState.undoTexts.back();
    const int        was = checklistState.undoWasTicked.back();
    checklistState.undoTexts.popBack();
    checklistState.undoWasTicked.popBack();
    setMarkOf(t, was);
    writeTicks();
    countOpen();
    gen++;
    for (int i = 0; i < itemCount(); i++)
    {
        if (checklistState.texts[i] == t)
        {
            return i;
        }
    }
    return -2; // (no longer on the list: its tick restored all the same)
}

int lineCount(int item)
{
    return item >= 0 && item < itemCount() ? checklistState.firstLine[item + 1] - checklistState.firstLine[item] : 0;
}

const char* line(int item, int l)
{
    if (l < 0 || l >= lineCount(item))
    {
        return "";
    }
    const auto [start, len] = checklistState.lines[checklistState.firstLine[item] + l];
    const int   m           = mark(item);
    const char* prefix      = l > 0 ? "    " : m == Passed ? "[x] " : m == Failed ? "[!] " : "[ ] ";
    q_snprintf(lineText, sizeof(lineText), "%s%.*s", prefix, len, checklistState.shown[item].cStr() + start);
    return lineText;
}

void command_f()
{
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "reload"))
    {
        refresh(true);
    }
    else if (Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(1), "tick"))
    {
        refresh();
        toggle(Q_atoi(Cmd_Argv(2)));
    }
    else if (Cmd_Argc() >= 3 && (!q_strcasecmp(Cmd_Argv(1), "pass") || !q_strcasecmp(Cmd_Argv(1), "fail")))
    {
        refresh();
        press(Q_atoi(Cmd_Argv(2)), !q_strcasecmp(Cmd_Argv(1), "pass") ? Passed : Failed);
    }
    else if (Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(1), "test"))
    {
        refresh();
        const int item = Q_atoi(Cmd_Argv(2));
        if (!*scenario(item))
        {
            Con_Printf("vr_checklist: item %d has no {test:...} scenario\n", item);
            return;
        }
        scenario::start(scenario(item), text(item));
        return;
    }
    else if (Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(1), "hover"))
    {
        // (a test aid, flatvoice: item N as if under the menu's cursor, for a voice note's "checklist:" line)
        refresh();
        hovered(Q_atoi(Cmd_Argv(2)));
        Con_Printf("CLHOVER|%d\n", Q_atoi(Cmd_Argv(2)));
    }
    else if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "undo"))
    {
        refresh();
        const int item = undo();
        Con_Printf("CLUNDO|%d|%d left\n", item, undoCount());
    }
    else if (Cmd_Argc() >= 3 && (!q_strcasecmp(Cmd_Argv(1), "collapse") || !q_strcasecmp(Cmd_Argv(1), "expand")))
    {
        refresh();
        setCollapsed(!q_strcasecmp(Cmd_Argv(2), "all") ? -1 : Q_atoi(Cmd_Argv(2)), !q_strcasecmp(Cmd_Argv(1), "collapse"));
    }
    else if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "folds_default"))
    {
        refresh();
        clearCollapseChoices();
    }
    else if (Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(1), "tags"))
    {
        refresh();
        setTagPicked(-1, false);
        za::String all;
        for (int a = 2; a < Cmd_Argc(); a++)
        {
            all += Cmd_Argv(a);
            all += ",";
        }
        za::Vector<za::String> names;
        splitNames(all.cStr(), names);
        for (const za::String& n : names)
        {
            for (int g = 0; g < tagCount(); g++)
            {
                if (n == checklistState.tagNames[g])
                {
                    checklistState.pickedTags.insert(n);
                }
            }
            if (n != "none" && !checklistState.pickedTags.count(n))
            {
                Con_Printf("vr_checklist: no tag \"%s\"\n", n.cStr());
            }
        }
        writeFolds();
        countOpen();
        gen++;
    }
    else if (Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(1), "session"))
    {
        refresh();
        int s = 0;
        for (int k = 1; k < sessionKinds; k++)
        {
            s = !q_strcasecmp(Cmd_Argv(2), sessionKeys[k]) ? k : s;
        }
        setSession(s);
    }
    else if (Cmd_Argc() >= 2)
    {
        Con_Printf(
            "vr_checklist [reload | tick <n> | pass <n> | fail <n> | test <n> | undo | collapse <s|all> | expand "
            "<s|all> | folds_default | tags <a,b|none> | session <all|flat|vr>]: the checklist "
            "(quakevr/checklist.txt), read again, item n ticked or unticked, passed or failed (again: back to "
            "untested), its scenario run, the last press undone, section s folded or unfolded in the menu, every fold "
            "back to its default, the menu's tag filter set (any of those tags; none: every item), or its Session "
            "row\n");
        return;
    }
    else
    {
        refresh();
    }
    Con_Printf("CLSUM|%s|%d open|%d items|%d sections|%d failed\n",
               fileFound ? "found" : "missing",
               open,
               itemCount(),
               static_cast<int>(checklistState.sections.size()),
               failed);
    Con_Printf("CLFILTER|%d shown|%s\n", filteredCount(), filterActive() ? "" : "none");
    Con_Printf("CLSESSION|%s\n", sessionKeys[sessionPick]);
    for (int g = 0; g < tagCount(); g++)
    {
        Con_Printf("CLTAG|%d|%d|%d|%s|%s\n", g, tagOpen(g), tagTotal(g), tagPicked(g) ? "picked" : "-", tagName(g));
    }
    for (int s = 0; s < sectionCount(); s++)
    {
        Con_Printf("CLSEC|%d|%d|%d|%s|%s\n",
                   s,
                   sectionOpen(s),
                   sectionTotal(s),
                   collapsed(s) ? "collapsed" : "expanded",
                   sectionName(s));
    }
    for (int i = 0; i < itemCount(); i++)
    {
        const int m = mark(i);
        Con_Printf("CLITEM|%d|%s|%s|%s|%s|%s\n",
                   i,
                   m == Passed   ? "x"
                   : m == Failed ? "!"
                                 : " ",
                   sectionName(sectionOf(i)),
                   checklistState.shown[i].cStr(),
                   checklistState.scenarios[i].cStr(),
                   checklistState.itemTagTexts[i].cStr());
    }
}

// The item last hovered or picked in the menu, for a voice note's context (vr_notectx.cpp): by its text (the list may
// change before the note).
za::String hoveredItemText;
za::String hoveredItemSection;
double     hoveredItemAt = -1.0;

void hovered(int item)
{
    if (item < 0 || item >= itemCount())
    {
        return;
    }
    hoveredItemAt = realtime;
    if (hoveredItemText != checklistState.texts[item])
    {
        hoveredItemText    = checklistState.texts[item];
        hoveredItemSection = sectionName(sectionOf(item));
    }
}

bool lastHovered(za::String& text, za::String& section, int& item, double& when)
{
    if (hoveredItemAt < 0.0)
    {
        return false;
    }
    text    = hoveredItemText;
    section = hoveredItemSection;
    when    = hoveredItemAt;
    item    = -1;
    for (int i = 0; i < itemCount(); i++)
    {
        if (checklistState.texts[i] == hoveredItemText)
        {
            item = i;
            break;
        }
    }
    return true;
}

} // namespace qvr::checklist
