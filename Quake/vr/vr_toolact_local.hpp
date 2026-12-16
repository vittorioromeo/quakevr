#pragma once
#include "vr_toolact.hpp"
namespace qvr::toolact
{
Result submitFrom(const Action& a, bool host);
using ReplyFn = void (*)(const Action&);
struct View
{
    void (*forwardRequest)(const char*);
    bool (*deliver)(const Action&, ReplyFn, bool network);
    ReplyFn dragStart, pick;
    void (*forget)(int);
};
void attach(const View& view);
void forgetLocalEntity(int num);
} // namespace qvr::toolact
