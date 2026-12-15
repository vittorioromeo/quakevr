#pragma once
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::wounds
{
int  visitDummies(int maxEntities, za::FunctionRef<void(int)> f);
void spawnRestGib(int seat);
} // namespace qvr::wounds
namespace qvr::drips
{
struct Wound
{
    float health{-1.f};
    bool  gone{};
};
Wound sampleWound(int num);
void  testOnly(int num);
void  setHealth(int num, float health);
} // namespace qvr::drips
