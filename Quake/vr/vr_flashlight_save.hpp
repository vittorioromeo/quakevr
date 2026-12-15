// The single-player campaign field is carried across levels in parm50.
#pragma once
namespace qvr::flashlight
{
void saveLamp(int seat, unsigned packed);
bool loadLamp(int seat, unsigned& packed);
} // namespace qvr::flashlight
