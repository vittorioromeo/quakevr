// Both sides derive rule membership from the same registered settings. Only the client needs menu ranges.
#pragma once
#include "vr_config.hpp"
#include "vr_cvars_util.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Container/Vector.hpp"
#include <stdlib.h>
namespace qvr::serverrules
{
inline void gatherRules(za::Vector<cvar_t*>& list)
{
    cvars::forEachWithKind([&list](cvar_t* var, cvars::Kind kind)
    {
        if (kind == cvars::Kind::Rule)
        {
            list.pushBack(var);
        }
    });
    for (const za::Span<cvar_t> table : standInTables()) // (the data tables' values: their tables' kinds)
    {
        for (cvar_t& var : table)
        {
            if (cvars::kindOf(&var) == cvars::Kind::Rule)
            {
                list.pushBack(&var);
            }
        }
    }
    za::quickSort(list.begin(), list.end());
}
[[nodiscard]] inline float defaultOf(const cvar_t* var)
{
    return var->default_string ? static_cast<float>(atof(var->default_string)) : 0.f;
}

// QVR_SVC_RULES: [byte flags (1: all -- every rule not in these messages is at its default)][byte count]
// ([string cvar][string value]) x count, a message at most chunkBytes long (the first of several carries the flag).
constexpr int flagAll = 1;
} // namespace qvr::serverrules
