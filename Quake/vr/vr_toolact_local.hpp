#pragma once
#include "vr_toolact.hpp"
namespace qvr::toolact
{
struct Transport
{
    bool (*hosting)();
    Result (*submit)(const Action&, bool trusted);
};
const Transport* transport();
#ifdef QVR_SERVER_TU
void installTransport(const Transport&);
bool holdsToolgun(edict_s*);
#endif
using ReplyFn = void (*)(const Action&);
struct View
{
    void (*forwardRequest)(const char*);
    bool (*deliver)(const Action&, ReplyFn, bool network);
    ReplyFn dragStart, pick;
    void (*forget)(int);
};
void        attach(const View& view);
const View* view();
void        forgetLocalEntity(int num);
} // namespace qvr::toolact
