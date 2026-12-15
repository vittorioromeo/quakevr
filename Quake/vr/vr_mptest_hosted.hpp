#pragma once
namespace qvr::mptest
{
long long wallMs();
void      initInbox();
void      pollInbox();
void      serverStatus();
void      lockstepStatus();
} // namespace qvr::mptest
