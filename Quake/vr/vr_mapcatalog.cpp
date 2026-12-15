// Published metadata is shared by map selection, scenario lookup and server rules.
// Fetch threads only work on private indices.
#include "vr_mapindex.hpp"
#include "vr_process.hpp"
#include "Zancle/Base/Macros.hpp"
#include "common.h"
#include <ctype.h>

namespace qvr::mapindex
{
namespace
{
struct Catalog
{
    // The live index, counted by vr_memstats (mem::Never: only the fetch thread's handoff replaces it). Main thread.
    mem::Cache<Index> indexSet{"map index", mem::Never};
    za::U32           indexGeneration = 0; // generation(): poll() replaced indexSet this many times

    // Slipseer's entries (vr_slipseer.cpp; their own arena), and how much of indexSet is Quaddicted's: Slipseer's
    // follow it, rebased (appendSlipseer). Main thread.
    Index     slipseerPart;
    za::SizeT ownEntries = 0;
    za::SizeT ownText    = 0;
};
mem::Process<Catalog> catalog;

template <typename F>
void forEachText(Entry& e, F&& f)
{
    for (Text* t :
         {&e.sha256,
          &e.title,
          &e.author,
          &e.date,
          &e.startmap,
          &e.extract,
          &e.urls,
          &e.types,
          &e.modes,
          &e.sizes,
          &e.themes,
          &e.description,
          &e.page,
          &e.shot,
          &e.needs})
    {
        f(*t);
    }
}

// Index cut back to Quaddicted's entries, then Slipseer's appended (their texts moved past Quaddicted's arena).
void appendSlipseer()
{
    Index& idx = catalog.indexSet;
    idx.entries.resize(catalog.ownEntries);
    idx.text.resize(catalog.ownText);
    const za::U32 base = static_cast<za::U32>(catalog.ownText);
    idx.text.reserveMore(catalog.slipseerPart.text.size());
    for (const char c : catalog.slipseerPart.text)
    {
        idx.text.pushBack(c);
    }
    for (const Entry& from : catalog.slipseerPart.entries)
    {
        Entry e  = from;
        e.source = Source::Slipseer;
        forEachText(e, [&](Text& t) { t.off += base; });
        idx.entries.pushBack(e);
    }
}

} // namespace

void publish(Index&& replacement)
{
    static_cast<Index&>(catalog.indexSet) = ZA_MOVE(replacement); // (the registered set holds the live index: vr_memstats)
    catalog.ownEntries = catalog.indexSet.entries.size();
    catalog.ownText    = catalog.indexSet.text.size();
    appendSlipseer();
    catalog.indexGeneration++;
}

const Index& index()
{
    return catalog.indexSet;
}

bool validSha(za::StringView sha)
{
    if (sha.size() != 64)
    {
        return false;
    }
    for (const char c : sha)
    {
        if (!isxdigit(static_cast<unsigned char>(c)))
        {
            return false;
        }
    }
    return true;
}

za::U32 generation()
{
    return catalog.indexGeneration;
}

void setSlipseer(Index&& part)
{
    catalog.slipseerPart = ZA_MOVE(part);
    appendSlipseer();
    catalog.indexGeneration++;
}

int countFrom(Source s)
{
    int n = 0;
    for (const Entry& e : catalog.indexSet.entries)
    {
        n += e.source == s ? 1 : 0;
    }
    return n;
}

const Entry* find(const za::String& shaPrefix)
{
    const Entry* found   = nullptr;
    int          matches = 0;
    for (const Entry& e : catalog.indexSet.entries)
    {
        if (!q_strncasecmp(catalog.indexSet.field(e.sha256), shaPrefix.cStr(), shaPrefix.size()))
        {
            found = &e;
            matches++;
        }
    }
    return matches == 1 ? found : nullptr;
}

} // namespace qvr::mapindex
