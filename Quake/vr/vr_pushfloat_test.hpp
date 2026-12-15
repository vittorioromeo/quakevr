// vr_pushfloat_test.hpp -- vr_push_float_test: a map pickup floating over a mover rides it (ambfix3; SV_PushMove's
// "floating" riders, sv_phys.c). docs/vr-port/archive/ROUND26.md, "ambfix3".
#pragma once

namespace qvr::pushfloat
{
void init();                             // the command
void testFrame(const char* clientWorld); // its steps, once a host frame
} // namespace qvr::pushfloat
