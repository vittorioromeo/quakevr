#!/bin/bash
# questr29b: the review folder (review/questr29b): the scripts, the tables as printed, the before/after shots.
T=C:/OHWorkspace/qvr-agents/docroll
S=$T/scratch
R=$T/review/questr29b
mkdir -p $R/scripts $R/results $R/shots
cp $S/qb_sync_patch.py $S/qb_look_patch.py $S/qb_look_patch2.py $S/qb_look_patch3.py $S/qb_scopes_patch.py $S/qb_sound_patch.py \
   $S/qb_shots.sh $S/qb_shotcmp.py $S/qb_shot_live.sh $S/qb_shotcmp_live.py $S/qb_before_after.sh $S/qb_sound_pc.sh \
   $S/qb_sound_variants.sh $S/qb29_mkscripts.py $S/qb29_mkcfg.py $S/qb29_adb.sh $S/qb29_apk.sh $S/qb29_backup.sh \
   $S/qb29_setup.sh $S/qb29_run.sh $S/qb29_session.sh $S/qb29_restore.sh $S/qb29_chain.sh $S/qb29_s4.sh $S/qb29_texab.py \
   $S/qb29_texsum.py $S/qb29_sound.py $S/qb29_vrapi.sh $S/qb29_review.sh $S/qb29_final.sh $R/scripts/ 2>&1 | head -3
for t in old new; do for f in rules_pc rules_es brick_pc brick_es; do cp $S/qb_shots/$t/$f.png $R/shots/${t}_$f.png; done; done
cp $S/qb_shots/live/brick_pc.png $R/shots/live_brick_pc.png
python $S/qb29_texsum.py $S/qb29_logs/S2_*_texab.log $S/qb29_logs/S4_*_texab.log > $R/results/carvetex_ab.txt 2>&1
bash $S/qb29_vrapi.sh $S/qb29_logs/S2_*_texab.log $S/qb29_logs/S4_*_texab.log >> $R/results/carvetex_ab.txt
python $S/qb29_sound.py $S/qb29_logs/S3_*_sound.log > $R/results/sound_quest.txt 2>&1
grep -a "QR T\|the worst:" $S/qb29_logs/S3_*_sound.log | sed 's/^.*qb29_logs\///; s/I\/QuakeVR *([ 0-9]*): //' | cut -c1-230 > $R/results/sound_quest_mixstats.txt
{ grep -a "old vs\|new vs\|qb_shotcmp" $S/qb_before_after.out; python $S/qb_shotcmp_live.py 2>&1 | grep -a "crater box"; } > $R/results/shots_compare.txt
grep -a "geomodrender: [0-9]\|gles_render: \(FAIL\|[0-9]\)\|shader errors" $S/qb_before_after.out > $R/results/pc_tests.txt
cp $S/qb29_session.log $R/results/sessions.txt
grep -a "plan:\|push:\|cache:\|verify" $S/qb29_setup.out > $R/results/data_sync.txt 2>/dev/null
grep -a -c "Couldn't load sound" $S/qb29_logs/S1_1_data.log >> $R/results/data_sync.txt
ls $R/results $R/shots | tr '\n' ' '
cat $R/results/carvetex_ab.txt | cut -c1-250
