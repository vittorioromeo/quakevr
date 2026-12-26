#!/bin/bash
# btmenu_test.sh <agent> -- flat bullet time's look stays off the menu: screenshots of the menu (bullet time off),
# the world (on), the menu (on); compared by btmenu_test.py. Prints "btmenu_test: N passed, M failed".
source "$(dirname "$0")/vulkan/not_drawn.sh"
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
bash $KIT/run.sh $AGENT -Clean -ExtraArgs "-flatscreenmode -noudp" -Timeout 200 -Filter "ENGINE CRASH" \
    -Script "vr_bullettime_enabled 1; map e1m1; wait60; togglemenu; wait30; screenshot; wait3; togglemenu; wait5; vr_bullettime; wait90; screenshot; wait3; togglemenu; wait30; screenshot; wait3; toggleconsole; quit" > /dev/null 2>&1
python "$(dirname "$0")/btmenu_test.py" "$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/screenshots"
