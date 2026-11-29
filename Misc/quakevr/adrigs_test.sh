#!/usr/bin/env bash
# adrigs_test.sh <tree> (adrigs, 2026-11-29; needs AD's data in the test base): every armed kind with each two-handed gun
# (scene adrigs_twohand), the AD Knight kind's keys as he set them (quakevr/adrigs_test_poses.cfg), then vr_adrigs_test:
# AD's death guard and crossbow knight hold one gun the same way, each off hand on its gun's second grip, the Grips tab's
# Second Grip global moves the AD knights' off hands. Ends on "adrigs: N passed, M failed".
# (The waits: the scene's armed humanoids drawn and their holds eased in, then the moved grip's ease, secondEase.)
tree=${1:-dagger}
exec bash C:/OHWorkspace/qvr-kit/run.sh "$tree" -Script "exec adrigs_test_poses.cfg;vr_campaign_native ad;vr_scenario adrigs_twohand;wait300;vr_adrigs_test;wait60;vr_adrigs_test check;toggleconsole;quit" -Filter "adrigs" -QuitOn "adrigs: [0-9]+ passed" -Timeout 300
