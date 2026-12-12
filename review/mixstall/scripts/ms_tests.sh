#!/bin/bash
# mixstall: the PC tests: the targeted baseline, then the sound suites with the device on (-Sound): the carved world's
# audio, the no-wait test, the precache-under-a-mix test, the mix check, the pool's self-test. Each ends on its verdict.
T=C:/OHWorkspace/qvr-agents/docroll
KIT=C:/OHWorkspace/qvr-kit
O=$T/scratch/ms_tests.out
: > $O
python $KIT/scratch/refactor/run_baseline.py docroll --groups suite,agrunt,console,scripts --targeted > $T/scratch/ms_tests_baseline.log 2>&1
tail -6 $T/scratch/ms_tests_baseline.log | cut -c1-240 >> $O
one() { # <tag> <quit-on regex> <script>
  bash $KIT/run.sh docroll -Sound -Clean -Script "$3" -QuitOn "$2" -Filter "passed, [0-9]+ failed|FAIL|TIMEOUT|ENGINE|mix race" -Timeout 300 > $T/scratch/ms_tests_$1.log 2>&1
  echo "--- $1" >> $O
  grep -a "passed, [0-9]* failed\|FAIL\|TIMEOUT\|ENGINE" $T/scratch/ms_tests_$1.log | cut -c1-200 | tail -6 >> $O
}
one geomodaudio "vr_geomodaudio_test: [0-9]+ passed" "volume 0.5;vr_snd_spatial 2;vr_geomod 1;map vrstart;wait150;god;notarget;wait30;vr_geomodaudio_test"
one nowait "vr_snd_nowait_test: [0-9]+ passed" "volume 0.5;vr_snd_spatial 2;map e1m1;wait150;god;notarget;wait30;vr_snd_nowait_test"
one precache "vr_snd_precache_test: [0-9]+ passed" "volume 0.5;vr_snd_spatial 2;map e1m1;wait150;god;notarget;wait30;vr_snd_precache_test 300"
one mixcheck "vr_snd_mixcheck_test: [0-9]+ passed" "volume 0.5;vr_snd_spatial 2;map e1m1;wait150;god;wait30;vr_snd_mixcheck_test"
one hold "vr_snd_hold_test: [0-9]+ passed" "volume 0.5;vr_snd_spatial 2;map e1m1;wait150;god;wait30;vr_snd_hold_test"
one jobs "vr_jobs_test: [0-9]+ passed|vr_jobs_test: .*failed" "map e1m1;wait60;vr_jobs_test"
one menupath "vr_menu_path_check: .*missing" "vr_menu_path_check maps/vrcalibration.map"
bash $KIT/scratch/ship_relcheck.sh docroll > $T/scratch/ms_tests_relcheck.log 2>&1
echo "--- relcheck" >> $O
tail -3 $T/scratch/ms_tests_relcheck.log | cut -c1-200 >> $O
echo "MS TESTS DONE" >> $O
