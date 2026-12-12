#!/bin/bash
# mixstall pass 2: the PC tests. The pool's self-test (fitCpus's checks), the boards' menu paths, the sound suites with
# the device on (-Sound): the mix check, the hold test, the precache test under a fight (vrfiringrange, 48 monsters
# spawned and woken after it starts), the carved world's audio. Each ends on its verdict line.
# Usage: ms2_tests.sh [baseline]   (baseline: the targeted baseline and the release check too)
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
O=$T/scratch/ms2_tests.out
: > $O
one() { # <tag> <quit-on regex> <script>
  bash $KIT/run.sh docroll -Sound -Clean -Script "$3" -QuitOn "$2" -Filter "passed, [0-9]+ failed|FAIL|TIMEOUT|ENGINE|mix race|menu paths:|MENU PATH MISSING|vr_jobs: " -Timeout 300 > $T/scratch/ms2_tests_$1.log 2>&1
  echo "--- $1" >> $O
  grep -a "passed, [0-9]* failed\|FAIL\|TIMEOUT\|ENGINE\|menu paths:\|MENU PATH MISSING" $T/scratch/ms2_tests_$1.log | cut -c1-220 | tail -8 >> $O
}
one jobs "vr_jobs_test: [0-9]+ passed" "map e1m1;wait60;vr_jobs_test"
one menupath "menu paths: [0-9]+ found" "map e1m1;wait30;vr_menu_path_check maps/vrcalibration.map"
one mixcheck "vr_snd_mixcheck_test: [0-9]+ passed" "volume 0.5;vr_snd_spatial 2;map e1m1;wait150;god;wait30;vr_snd_mixcheck_test"
one hold "vr_snd_hold_test: [0-9]+ passed" "volume 0.5;vr_snd_spatial 2;map e1m1;wait150;god;wait30;vr_snd_hold_test"
F="volume 0.5;vr_snd_spatial 2;snd_mixasync 1;map vrfiringrange;wait150;god;notarget;wait30;vr_snd_precache_test 400;wait5"
for D in 150 200 250 300 350 400; do
  for L in -210 -150 -90 -30 30 90 150 210; do
    F="$F;vr_physics_spawn monster_army $D $L"
  done
  F="$F;wait2"
done
F="$F;notarget 0"
one precache "vr_snd_precache_test: [0-9]+ passed" "$F"
bash $T/Misc/quakevr/geomodaudio_test.sh docroll > $T/scratch/ms2_tests_geomodaudio.log 2>&1
echo "--- geomodaudio" >> $O
grep -a "passed, [0-9]* failed\|TIMEOUT\|ENGINE" $T/scratch/ms2_tests_geomodaudio.log | cut -c1-200 | tail -3 >> $O
if [ "$1" = "baseline" ]; then
  python $KIT/scratch/refactor/run_baseline.py docroll --groups suite,agrunt,console,scripts --targeted > $T/scratch/ms2_tests_baseline.log 2>&1
  echo "--- baseline" >> $O
  tail -6 $T/scratch/ms2_tests_baseline.log | cut -c1-240 >> $O
  bash $KIT/scratch/ship_relcheck.sh docroll > $T/scratch/ms2_tests_relcheck.log 2>&1
  echo "--- relcheck" >> $O
  tail -3 $T/scratch/ms2_tests_relcheck.log | cut -c1-200 >> $O
fi
echo "MS2 TESTS DONE" >> $O
