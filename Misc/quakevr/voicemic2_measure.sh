#!/bin/bash
# voicemic2_measure.sh <agent> [tag] [denoise] -- voicemic2 (his words 2026-11-30: Test Microphone "a bit too low volume
# and low quality"): the real path measured end to end. Test Microphone plays back vr_voicechat_test_tone -1 (twelve tones
# 100 Hz-16 kHz, each at 0.5/12 of full scale, in place of the microphone) and vr_snd_capture records the final mix
# (the speakers' output) for 2 s; voicemic2_analyze.py prints each tone's level and gain, the RMS and the band.
# Real time (-RealTime): the sound device (SDL's dummy driver, nothing heard) takes the mix at its own pace, so the
# capture is of real-time playback. VR (the headless mock), map start, Noise Suppression off unless [denoise] is 1.
# Ends on the capture's line (-QuitOn); prints `voicemic2_analyze: rms ... snr ...`.
AGENT=${1:?agent}
TAG=${2:-now}
DENOISE=${3:-0}
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/voicemic2; mkdir -p "$S"
export SDL_AUDIODRIVER=dummy
SETUP="${EXTRA:-echo}; vr_voicechat_denoise $DENOISE; vr_voicechat_test_level ${LEVEL:-0.5}; vr_voicechat_test_tone -1"
TEST="menu_vr title Voice Chat; wait10; vr_voicechat_mic_test 1; wait72; vr_snd_capture 2 voicemic2_$TAG"
bash $KIT/run.sh $AGENT -Sound -RealTime -Timeout 120 -Script "${MAPCMD:-map start; wait30; ambient_level 0}; $SETUP; $TEST" \
    -QuitOn "^vr_snd_capture voicemic2_$TAG" -Filter "^vr_snd_capture|^  effects|rror" > "$S/measure_$TAG.log" 2>&1
grep -a "^vr_snd_capture\|^  effects" "$S/measure_$TAG.log"
WAV=$(ls -t $KIT/bases/$AGENT*/*/quakevr/sound_tests/capture_voicemic2_$TAG.wav 2>/dev/null | head -1)
[ -n "$WAV" ] || { echo "voicemic2_analyze: no capture (see $S/measure_$TAG.log)"; exit 1; }
cp "$WAV" "$S/capture_$TAG.wav"
python "$(dirname "$0")/voicemic2_analyze.py" "$S/capture_$TAG.wav" 0.5
