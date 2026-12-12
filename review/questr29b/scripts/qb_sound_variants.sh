#!/bin/bash
# questr29b item 2: the carved world's acoustics' self-test (vr_geomodaudio_test) where the map's faces are copied
# another way: (late) carving turned on after the map's start (no copy at the start: the first carve's frame copies);
# (second) a carve on one map, then another map and the test there (the first map's copy dropped, the second's made
# at its start); (reload) the scene made again in the map (the spatial audio off and on again).
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
run() {
  bash $KIT/run.sh docroll -Sound -Timeout 300 -Filter "geomodaudio: |carved world|geomodx_|Host_Error|SV_Error|Sys_Error|ENGINE|TIMEOUT" \
    -QuitOn "carved world: " -Script "$2" > $T/scratch/qb_sound_variant_$1.log 2>&1
  echo "$1: $(grep -a 'geomodaudio: [0-9]* passed' $T/scratch/qb_sound_variant_$1.log | tr -d '\r' | tail -1) | $(grep -a -c 'ENGINE\|TIMEOUT\|_Error' $T/scratch/qb_sound_variant_$1.log) bad"
}
run late "volume 0.5;vr_snd_spatial 2;vr_geomod 0;map e1m1;wait60;vr_geomod 1;wait15;god;vr_geomodaudio_test;wait120;vr_snd_info;wait5;toggleconsole;quit"
run second "volume 0.5;vr_snd_spatial 2;vr_geomod 1;map e1m2;wait60;god;notarget;impulse 9;vr_geomodx_test find;wait10;vr_geomodx_test blastat 0;vr_geomodx_test settle;wait60;map e1m1;wait15;god;vr_geomodaudio_test;wait120;vr_snd_info;wait5;toggleconsole;quit"
run reload "volume 0.5;vr_snd_spatial 2;vr_geomod 1;map e1m1;wait60;vr_snd_spatial 0;wait60;vr_snd_spatial 2;wait120;god;vr_geomodaudio_test;wait120;vr_snd_info;wait5;toggleconsole;quit"
echo "QB VARIANTS DONE"
