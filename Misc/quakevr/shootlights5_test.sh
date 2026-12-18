#!/bin/bash
# shootlights5_test.sh <agent> -- shootlights5 (Quake/vr/vr_shootlights_test.cpp, "shootlights5"): the lamps found on
# Dimension of the Machine's and Dawn of the Machine's light panels (no fullbrights), a grate's see-through texels no
# lamp, lava no lamp; painted lamps kept and used; Light Strength relights a lamp's light. Needs the rerelease's
# mg1 and mg3 (Steam). Each run ends on its verdict line; the script prints them and FAIL lines.
A=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
F="shootlights5_|ENGINE|exit=|TIMEOUT"
Q="shootlights5_[a-z]+: [0-9]+ passed"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "vr_campaign_native mg1;map mge1m2;wait15;god;vr_shootlights_test s5_detect ceil1_17=1 ceil1_7=1 ceil1_4=1 ceil1_22=1 %mgrate2=0"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "vr_campaign_native mg1;map start;wait15;god;vr_shootlights_test s5_detect wmet4_21_JM=1 %mgrate2=0 TF_Lava=0"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "vr_campaign_native mg3;map map1;wait15;god;vr_shootlights_test s5_detect mg_cwall1_1b=1 mg_cwall1_3b=1 mg_tech04_8g=1 mg_tech04_8f=1 mg_tech04_8e=1 ceil1_17=1 %mgrate2=0"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "map e1m1;wait15;god;vr_shootlights_test s5_paint"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 300 -Script "map e1m1;wait15;god;vr_shootlights_test s5_strength"
