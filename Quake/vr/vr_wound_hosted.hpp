#pragma once
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::drips
{
struct Wound
{
    float health{-1.f};
    bool  gone{};
};
} // namespace qvr::drips
namespace qvr::wounds
{
struct Host
{
    drips::Wound (&sample)(int num);
    int (&visitDummies)(int maxEntities, za::FunctionRef<void(int)> f);
    void (&spawnRestGib)(int seat);
    void (&testOnly)(int num);
    void (&setHealth)(int num, float health);
    void (&notePrecise)(float off, int part);
};
} // namespace qvr::wounds
