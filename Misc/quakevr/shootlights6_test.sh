#!/bin/bash
# shootlights6_test.sh <agent> -- shootlights6 (Quake/vr/vr_shootlights_test.cpp, "shootlights6"): the lamps of his saves
# lightbug3 to 8 from where he aimed (a fixture's shell on mg3's start, static brush models and a wall on mg1's), lamps
# with nothing solid behind them by a shot, nails, a blow and a blast; a surface past 65535; a thrown axe's blade; no
# button's lamps broken.
A=$1
KIT=C:/OHWorkspace/qvr-kit
F="shootlights6_|shootlights_aim|ENGINE|exit=|TIMEOUT"
Q="shootlights6_[a-z]+: [0-9]+ passed"
V="shootlights_aim: [0-9]+ passed"
aim() { bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$V" -Timeout 240 -Script "vr_campaign_native $1;map start;wait15;god;vr_shootlights_test aimat $2"; }
aim mg3 "646.36 275.91 110.03 -57.41 39.90"
aim mg3 "337.03 1800.38 110.03 -39.97 124.67"
aim mg3 "71.57 1822.05 174.03 -49.52 179.01"
aim mg1 "419.10 -52.29 46.02 -52.37 27.20" # (lightbug6: where his gun points; his eyes' line passes 3 units under the lamp)
aim mg1 "186.40 315.85 46.00 25.68 50.18"
aim mg1 "186.40 315.85 46.00 -27.06 1.67"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "vr_campaign_native mg1;map start;wait15;god;vr_shootlights_test s6_loose"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "vr_campaign_native mg3;map start;wait15;god;vr_shootlights_test s6_loose"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "vr_campaign_native mg1;map start;wait15;god;vr_shootlights_test s6_many"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "map e4m1;wait15;god;vr_shootlights_test s6_button"
bash $KIT/run.sh "$A" -Filter "$F" -QuitOn "$Q" -Timeout 240 -Script "map e1m1;wait15;god;vr_shootlights_test s6_blade"
