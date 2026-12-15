#pragma once
namespace qvr::chainsaw
{
bool readPull(int seat, bool fallback);
void savePull(int seat, bool pulled);
} // namespace qvr::chainsaw
