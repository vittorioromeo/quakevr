#pragma once
#include "vr_rigdata.hpp"
#include "common.h"
namespace qvr::rigseq
{
[[nodiscard]] inline const rigdata::Sequence* findSeq(const rigdata::ModelData* m, const char* name)
{
    if (!m)
    {
        return nullptr;
    }
    for (const rigdata::Sequence& s : m->seqs)
    {
        if (!q_strcasecmp(s.name.cStr(), name))
        {
            return &s;
        }
    }
    return nullptr;
}


void reportServer(int clientCount, int studioEntity);
void playCommand(int seat);
void stopCommand(int seat);
} // namespace qvr::rigseq
