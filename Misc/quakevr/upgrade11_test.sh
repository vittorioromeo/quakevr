#!/bin/bash
# upgrade11_test.sh <agent> -- upgrading from 1.1.0 (upgrade11; docs/vr-port/archive/ROUND26.md, "Upgrading from 1.1"): the 1.1.0
# release's own config and saves (Misc/quakevr/upgrade11/fixtures.zip; make_fixtures.py says how they were made) loaded
# by this build, headless, the VR mock:
#   1.1's saves (e1m1 with every weapon; armed grunts mid-fight with crates and shot-out guns; Quake's and AD's monsters
#   mid-fight; AD's ad_crucial with its delayed monsters) each loaded, played a moment and saved again: the player's
#   inventory, the monsters, guns and props as they were, AD's waiting monsters still waiting for their triggers;
#   1.1's config with a player's changes executed and migrated as the game does at start (exec, vr_migrate_config,
#   vr_checkbindings): each setting as 1.1 held it, or as its migration says; the binds kept, the gone reload binds
#   cleared; then 1.1's scrambled config (every plain vr_ setting off its default) the same way.
#   No unknown command, missing function or error on the console. Checks: upgrade11/check.py.
# Ends: `upgrade11_test: <p> passed, <f> failed`; exits 1 on a failure.
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
TREE=C:/OHWorkspace/qvr-agents/$AGENT
[ "$AGENT" = cleanup ] && TREE=C:/OHWorkspace/quakevr-iw-cleanup
CHECK=$TREE/Misc/quakevr/upgrade11/check.py
python "$CHECK" --extract "$TREE" || exit 1
mkdir -p "$TREE/scratch"
LOG=$TREE/scratch/upgrade11_console.txt
SAVES=""
for s in e1m1 agrunts adcrowd adcrucial; do
    SAVES="${SAVES}load upg11_$s;wait60;save upg12_$s;echo UPG11 saved $s;"
done
bash $KIT/run.sh $AGENT -Games "-game hipnotic -game rogue -game ad -game quakevr" \
    -Script "exec upg11_user.cfg;vr_migrate_config;vr_checkbindings;vr_config_test dumpfull upg12_user_full.cfg;writeconfig upg12_user_written;echo UPG11 user config;${SAVES}disconnect;exec upg11_scrambled.cfg;vr_migrate_config;vr_checkbindings;vr_config_test dumpfull upg12_scrambled_full.cfg;echo UPG11 END;toggleconsole;quit" \
    -Filter "UPG11|Unknown command|names a function|Host_Error|couldn't exec|not loaded|different mission-pack|SV_Error|CRASH|is not a field|exit=" \
    -QuitOn "^UPG11 END" -Timeout 400 > "$LOG" 2>&1
grep -c "^UPG11 saved" "$LOG" | sed "s/^/upgrade11_test: saves loaded and saved again: /"
python "$CHECK" "$TREE" "$LOG"
