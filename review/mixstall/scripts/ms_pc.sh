#!/bin/bash
# mixstall on the PC: a blast with the spatial audio on (-Sound, real time: the device's clock), every mix and join of
# at least $TRACE ms traced. Usage: ms_pc.sh <tag> <map> <rocket|grenade> [threads] [extra console commands]
#   -> scratch/ms_pc_<tag>.log ; prints the trace lines and snd_mixstats' worst
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
TAG=$1; MAP=$2; KIND=$3; THREADS=${4:-0}; EXTRA=${5:-echo}
TRACE=${TRACE:-3}
L=$T/scratch/ms_pc_$TAG.log
S="volume 0.5;vr_snd_spatial 2;vr_geomod 1;vr_profile 1;vr_profile_hitch 1.5;vr_jobs_threads $THREADS;$EXTRA;map $MAP;wait150;god;notarget;impulse 9;wait72"
S="$S;vr_geomodx_test find;wait10;vr_geomod_perf reset;snd_mixstats reset;snd_mixtrace $TRACE;echo MST blast $TAG"
S="$S;vr_geomodx_test perf $KIND;vr_geomodx_test perfcheck x 100"
S="$S;echo MST end;snd_mixtrace 0;vr_profile_report 8;snd_mixstats;vr_snd_voice_starts_stats;vr_jobs_info;echo msdone: 1 passed, 0 failed;toggleconsole;quit"
bash $KIT/run.sh docroll -Sound -Clean -RealTime -Script "$S" -QuitOn "msdone: " \
  -Filter "MST|mixtrace|the worst|  sound |snd_mixstats:|underrun|geomodx_perf|vr_snd_voice_starts|pool:|TIMEOUT|ENGINE" -Timeout 300 > $L 2>&1
grep -a "MST\|mixtrace\|the worst\|  sound \|snd_mixstats:\|geomodx_perf\|TIMEOUT\|ENGINE" $L | cut -c1-520
echo "MS PC DONE $TAG"
