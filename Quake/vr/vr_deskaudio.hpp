// vr_deskaudio.hpp -- mixedseats phase 4 (docs/vr-port/SPLITSCREEN.md section 44, "Phase 4"): the flat-screen player's
// sound beside the headset's. The headset player's mix goes to the system's default output as ever (the headset's,
// spatialized from his head). The desk player's listener (his view: CL_DeskListener) is heard by
// vr_coop_flatseat_audio (his Options' Sound page, "Desk Player Audio Output"):
//   - "" (Default (system)), or the default device's own name: shared: the one output (the default device is the one the
//     game already plays to), what his listener hears beyond the headset's mixed in at vr_coop_flatseat_audio_level
//     (0.5: his side's sounds heard, quieter than yours; a sound both hear not doubled);
//   - another output device's name: his own mix, from his listener alone (plain stereo, the music too) on that device (a
//     second SDL output fed as the one mix paints: snd_mix.c), the headset's from the headset's listener alone. A
//     device that will not open: shared, said once.
// The mixer's channel list and its sounds' data are shared: only each channel's volumes and the paint differ per
// listener (snd_dma.c S_SpatializeDesk, snd_mix.c S_DeskPaint).

#pragma once

namespace qvr::deskaudio
{

// Once a host frame (seat::deskFrame): the mode from the desk seat and the setting; his device opened or closed.
void frame();

void init();     // commands (vr_coop_flatseat_audio_devices)
void shutdown(); // VR_ClientShutdown: close his device before SDL quits

enum Mode
{
    None   = 0, // no desk seat beside a headset
    Shared = 1, // his listener mixed into the one output
    Own    = 2, // his own output
};
[[nodiscard]] Mode mode();

// The test's sink (vr_seat_mixed_test): his own mix painted and measured (S_OutputStats) with no device (the dummy
// audio driver has one output).
void setTestSink(bool on);

// His Options' "Desk Player Audio Output" (vr_menu_desk_audio): 0 Default (system), then each output device.
void                      refreshDevices();
[[nodiscard]] int         deviceCount();
[[nodiscard]] const char* deviceLabel(int i);
[[nodiscard]] int deviceChosen();      // vr_coop_flatseat_audio's in the list (0: Default, or a device not plugged in)
void              chooseDevice(int i); // vr_coop_flatseat_audio set to it

} // namespace qvr::deskaudio
