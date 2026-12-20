#pragma once
namespace qvr::humlook
{
#ifdef QVR_SERVER_TU
bool arrangeLineup(int seat, const char* name, int kind, int options, float turn);
#endif

} // namespace qvr::humlook
