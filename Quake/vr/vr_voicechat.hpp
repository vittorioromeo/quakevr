#pragma once

// vr_voicechat.hpp -- proximity voice chat in multiplayer (MP_PLAN.md, B10v).
//
// Sending (a client in a multiplayer game with vr_voicechat on): the microphone (SDL's capture device, the one Voice
// Notes records from: vr_note_device) at 48 kHz mono, RNNoise's noise suppression in 10 ms blocks (vr_voicechat_denoise;
// its voice probability is the voice activation's), Opus (VoIP, vr_voicechat_bitrate, 20 ms frames, in-band FEC) while
// push-to-talk is held (+vr_voicechat, or the off hand's upper button at the mouth when Voice Notes are off) or the voice
// is active (vr_voicechat_mode 1). Each frame (sequence number, a talk spurt's first flag) goes up in the client's next
// move datagram (QVR_CLC_VOICE, unreliable). The host's own player goes the same way (his loopback client).
//
// Relaying (vr_voicerelay.cpp): the server keeps each speaker's last frames and puts the others' into each client's
// datagram (QVR_SVC_VOICE) under his voice budget (vr_net_voice_bytes, at most half his vr_net_rate): every speaker's new
// frames first, from a slot that rotates, then the last datagram's again with what remains; frames that wait too long
// are dropped. A client tells the server the speakers he muted and whether his voice chat is off (vr_voicechat_listen):
// those are not sent him.
//
// Receiving: per speaker, a jitter buffer by sequence number (its delay from the measured jitter, set at each spurt's
// start), Opus's FEC for a lost frame whose next came, its packet-loss concealment otherwise; decoded just ahead of the
// mix into a looping sound played at the speaker's head (3D, attenuated by vr_voicechat_attenuation; vr_voicechat_radio:
// full volume anywhere), his volume (vr_voicechat_volume, per player: vr_voicechat_player_volume, vr_voicechat_mute). A
// talking indicator floats over his head while he is heard; yours low in your view while you send.
//
// Single player: nothing (no capture, no sends: cl.maxclients 1). Tests: vr_voicechat_test_tone (a tone in place of the
// microphone), -nomic (no real microphone ever opened: the harness), vr_voicechat_selftest, vr_voicechat_report.

#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "net.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"

struct client_s;

namespace qvr::voicechat
{

inline constexpr int sampleRate          = 48000;
inline constexpr int frameSamples        = 960; // 20 ms
inline constexpr int maxFrameBytes       = 160; // an Opus frame's bytes at most (64 kbit/s)
inline constexpr int maxFramesPerMessage = 6;
inline constexpr int flagSpurtStart      = 1; // the first frame of a talk spurt
inline constexpr int flagSpurtEnd        = 2; // a talk spurt's end marker (no data)

// One voice frame as it goes up (QVR_CLC_VOICE), is relayed (QVR_SVC_VOICE) and waits in a jitter buffer: on the wire
// [short seq][byte flags][byte len][len bytes].
struct Frame
{
    za::U16 seq{0};
    za::U8  flags{0};
    za::U8  len{0};
    za::U8  data[maxFrameBytes]{};
};
inline constexpr int frameHeaderBytes = 4;

// `f` written into `msg`.
void writeFrame(sizebuf_t* msg, const Frame& f);
// The next frame of net_message into `f`: false a bad read or one longer than maxFrameBytes (its bytes read past, so
// the message's next frame is still in step).
[[nodiscard]] bool readFrame(Frame& f);

// Sequence number `a` after `b` (> 0), before (< 0), modulo 2^16.
[[nodiscard]] inline int seqDiff(za::U16 a, za::U16 b)
{
    return static_cast<za::I16>(static_cast<za::U16>(a - b));
}

void init();
void shutdown();
// Once a frame (the client's): capture, encode, play out, the indicators.
void frame();

// CL_SendMove: the frames waiting, after the move (QVR_CLC_VOICE).
void writeClient(sizebuf_t* buf);
// QVR_SVC_VOICE's body (after its sub-command byte).
void parse();

// The off hand's upper button: push-to-talk at the mouth (Voice Notes off, a multiplayer game, push-to-talk mode).
[[nodiscard]] bool offhandButton(bool pressed);

// The Voice Chat page (Options > HUD, Haptics and Sound > Voice Chat; vr_menu_voicechat.inc): the other players'
// rows, by scoreboard slot. listed: a player in the slot, not you. players(): which slots are listed, a bit a slot (the
// page is built again when it changes). The row's text: his name, his volume, talking (heard, or arriving muted).
[[nodiscard]] bool               listed(int slot);
[[nodiscard]] unsigned long long players();
[[nodiscard]] const char*        playerLine(int slot);
[[nodiscard]] bool               muted(int slot);
// The talking indicator's (the wrist gadget's scoreboard page): the player in the slot heard now, or you sending.
[[nodiscard]] bool  talkingNow(int slot);
[[nodiscard]] float playerVolume(int slot);
void                setMuted(int slot, bool on);
void                setPlayerVolume(int slot, float volume);
// Your own line: off, single player, push-to-talk or voice activation, sending, your microphone's level.
[[nodiscard]] const char* ownLine();

// The microphone being opened or closed on a worker (Voice Notes' meter waits: SDL opens one device at a time).
[[nodiscard]] bool deviceBusy();

// The Voice Chat page's Microphone picker (voicemic; his words 2026-11-30): SDL's capture devices, "Default (system)"
// first (index 0). refreshDevices: the list read again (at most once a second unless `force`; skipped while a device
// opens or closes); deviceGeneration changes when the list does (the page is built again). The choice is kept in
// vr_note_device by name (Voice Notes', voice chat's and the smoke blow's one microphone): deviceChosen is the device
// it names (0: empty, or no such device: the default); chooseDevice(i) sets it ("" for 0).
void                      refreshDevices(bool force);
[[nodiscard]] unsigned    deviceGeneration();
[[nodiscard]] int         deviceCount();
[[nodiscard]] const char* deviceLabel(int i); // (stable storage: valid for the whole run)
[[nodiscard]] int         deviceChosen();
void                      chooseDevice(int i);

// Test Microphone (vr_voicechat_mic_test; the Voice Chat page): while on, the chosen microphone open (or the test
// tone), its level metered (RMS and peak after Noise Suppression and Microphone Gain, as it would be sent) and played
// back to you (no spatialization, through the voices' resampling and Volume). Off when the Voice Chat page is not
// shown. micTestLevel: the smoothed RMS on the meter's 0..1 (-60..0 dBFS); micTestText: the meter row's text.
[[nodiscard]] bool        micTesting();
[[nodiscard]] float       micTestLevel();
[[nodiscard]] const char* micTestText();

// Server (vr_voicerelay.cpp).
// SV_ReadClientMessage's QVR_CLC_VOICE: false a malformed one.
[[nodiscard]] bool serverRead(client_s* client);
// SV_SendClientDatagram: the other players' frames for this client, under his voice budget.
void serverWrite(sizebuf_t* msg, client_s* client);
// A client slot freed or a new map: its frames and counts forgotten.
void serverReset(int slot);
void serverInit();
void serverReport();
// vr_voicechat_selftest's relay part (synthetic speakers and a listener: no client slot touched).
void serverSelftest(za::FunctionRef<void(bool ok, const char* what)> check);

// (the self-tests) net_message pointed at a buffer of their own to read with MSG_Read* (readFrame), then put back.
struct WireRead
{
    sizebuf_t saved;
    int       savedCount;
    qboolean  savedBad;
    explicit WireRead(const sizebuf_t& from) : saved{net_message}, savedCount{msg_readcount}, savedBad{msg_badread}
    {
        net_message = from;
        MSG_BeginReading();
    }
    void restore()
    {
        net_message   = saved;
        msg_readcount = savedCount;
        msg_badread   = savedBad;
    }
};

} // namespace qvr::voicechat
