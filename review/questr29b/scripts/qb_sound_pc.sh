#!/bin/bash
# questr29b item 2 on the PC: vrstart's first rocket with the spatial audio on (-Sound, vr_snd_spatial 2), the
# profile's `sound` row over the blast (its max: the blast frame's) and the hitch file's rows naming the audio's
# scopes; then the map's load frame's copy. Usage: qb_sound_pc.sh <tag>  -> scratch/qb_sound_pc_<tag>.log
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
L=$T/scratch/qb_sound_pc_$1.log
S="volume 0.5;vr_snd_spatial 2;vr_geomod 1;vr_profile 1;vr_profile_hitch 0.2;map vrstart;wait150;god;notarget;impulse 9;wait72"
S="$S;vr_geomodx_test find;wait10;vr_profile_report 1;echo QBT blast;vr_geomodx_test perf rocket;vr_geomodx_test perfcheck x 100"
S="$S;echo QBT end;vr_snd_info;vr_profile_report 8;echo qbsound: done;toggleconsole;quit"
bash $KIT/run.sh docroll -Sound -Clean -Script "$S" -QuitOn "qbsound: done" \
  -Filter "QBT|more hitches|carved world:|  sound |geomodx_perf|TIMEOUT|ENGINE" -Timeout 300 > $L 2>&1
grep -a "  sound \|carved world:\|geomodx_perf\|TIMEOUT\|ENGINE" $L | cut -c1-200
csv=$(ls -t $KIT/bases/docroll/qbase/quakevr/profile/hitches_*.csv | head -1)
echo "hitch rows naming an audio scope (period ms, the scopes):"
grep -a "audio" "$csv" | awk -F, '{print $3, $NF}' | cut -c1-220 | head -8
echo "QB SOUND PC DONE $1"
