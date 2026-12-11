#!/usr/bin/env bash
# geomodaudio_test.sh <agent> -- the carved world in the acoustics' scene (Quake/vr/vr_audiocarve_test.cpp): a wall
# blasted through on e1m1, a sound behind it heard through the hole (Steam Audio's direct occlusion) and the intact
# wall still hiding one; a second blast making only its cells again; each change's cost and the simulations' printed.
# Then the live scene (with sound): the carves' cells in it (vr_snd_info's "carved world" line).
# Ends on "geomodaudio: N passed, M failed" (and the live line).
AGENT=${1:?usage: geomodaudio_test.sh <agent>}
KIT=${QVR_KIT:-C:/OHWorkspace/qvr-kit}
bash "$KIT/run.sh" "$AGENT" -Sound -Timeout 300 \
  -Filter "geomodaudio: |carved world|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
  -QuitOn "carved world: " \
  -Script "volume 0.5;vr_snd_spatial 2;vr_geomod 1;map e1m1;wait15;god;vr_geomodaudio_test;wait120;vr_snd_info;wait5;toggleconsole;quit"
