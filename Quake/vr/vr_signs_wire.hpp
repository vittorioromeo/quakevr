#pragma once
#include "vr_worldtext.hpp"
#include "vr_tips.hpp"
namespace qvr::tips
{
void clearLocalHistory(const char* mapName);
}
namespace qvr::signs
{
constexpr int maxWorldTexts = 4096;
constexpr int maxMapTips    = 64;
void          beginMessage(sizebuf_t* msg, int subcmd, int handle);
void          writeText(sizebuf_t* msg, int handle, const worldtext::WorldText& wt);
void          writePos(sizebuf_t* msg, int handle, const worldtext::WorldText& wt, unsigned int protocolflags);
void          writeAngles(sizebuf_t* msg, int handle, const worldtext::WorldText& wt);
void          writeHAlign(sizebuf_t* msg, int handle, const worldtext::WorldText& wt);
void          writeScale(sizebuf_t* msg, int handle, const worldtext::WorldText& wt);
void          writeLook(sizebuf_t* msg, int handle, const worldtext::WorldText& wt);
void          writeAll(sizebuf_t* msg, const za::Vector<worldtext::WorldText>& texts, unsigned int protocolflags);
void          writeTip(sizebuf_t* msg, int handle, const tips::MapTip& mt, unsigned int protocolflags);
void          writeAll(sizebuf_t* msg, const za::Vector<tips::MapTip>& list, unsigned int protocolflags);
} // namespace qvr::signs
