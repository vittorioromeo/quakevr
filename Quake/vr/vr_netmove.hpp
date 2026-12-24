// vr_netmove.hpp -- a remote client's moves up as quantized deltas with repeats (QVR_CLC_MOVES; MP_PLAN.md, B7).
//
// The loopback client (single player, the listen host's own) still sends NetQuake's clc_move with the VR block of floats
// (vr_move.cpp): nothing of single player changes. A remote client (a Quake VR server of QVR_NET_VERSION 17 or later)
// sends each packet's moves as one QVR_CLC_MOVES message instead:
//
//   [byte QVR_CLC_MOVES][varint the newest snapshot read, 0 none: vr_netsnap.hpp][varint base seq, 0 none][byte count][varint
//   first seq] then `count` moves, each the delta of its quantized values (quantize: every field an integer, places in
//   64ths of a unit from the move's origin, angles in 65536ths of a turn, speeds in 1024ths...) against the one before
//   it (the first against the base: the newest move the server acknowledged, QVR_SVC_MOVEACK; none: against zeros).
//
// A delta is a group mask (a bit a group of 8 values: any changed), each changed group's mask byte, then its changed
// values as zigzag varints. Each packet repeats the moves after the acknowledged one, at most `repeats` before the new one:
// a lost packet's moves come in the next one (the server runs each move once, in order, by its sequence number).
// The client keeps the moves it sent and the server those it read (`ring` moves back), so both decode the same values.

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "common.h"
#include "vr_move.hpp"

#include "Zancle/Base/IntTypes.hpp"

namespace qvr::netmove
{

// A whole move as the client sends it: NetQuake's part (clc_move's) and the VR block.
struct WireMove
{
    float time{0.f}; // the client's cl.mtime[0] (the server's ping)
    float frameTime{0.f}; // the client frame it covers, seconds (B8: the server runs his walk for it, as his prediction does)
    float viewBack{
        0.f}; // how far behind `time` the others were drawn, seconds (his interpolation buffer: B8b's lag compensation)
    glm::vec3 viewAngles{0.f};
    int       forward{0}, side{0}, up{0};
    int       buttons{0}; // clc_move's bits (1 attack, 2 jump)
    int       impulse{0};
    VrMove    vr;
};

inline constexpr int maxValues = 512; // (a move's integers: numValues() <= this)
inline constexpr int ring      = 64;  // moves each side keeps (a base older than this: the move sent whole)
inline constexpr int repeats   = 2;   // older moves repeated in a packet besides the new one

// An unsigned varint (7 bits a byte, low first) written; read from net_message (false: it ran out). (QVR_SVC_SNAPSHOT too.)
void               writeVarint(sizebuf_t* buf, za::U32 u);
[[nodiscard]] bool readVarint(za::U32& u);

// The integers a move is sent as.
struct Quant
{
    za::I32 v[maxValues]{};
};
[[nodiscard]] int numValues();
void              quantize(const WireMove& m, Quant& q, const Quant* previous = nullptr);
void              dequantize(const Quant& q, WireMove& m);
// `q` as a delta from `base` (the bytes after the move's place in the message); readDelta: false when the message ran out.
void               writeDelta(sizebuf_t* buf, const Quant& base, const Quant& q);
[[nodiscard]] bool readDelta(const Quant& base, Quant& q);

} // namespace qvr::netmove
