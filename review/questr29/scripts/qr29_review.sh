#!/bin/bash
# questr29: the scripts and the results' summaries copied into review/questr29/ (tracked; scratch/ is not): the run
# scripts, the cfg maker, the parsers, the tables they printed, the xplat compare, the Quest's xplat log.
T=C:/OHWorkspace/qvr-agents/docroll
S=$T/scratch
R=$T/review/questr29
mkdir -p $R/scripts $R/results
cp $S/qr29_backup.sh $S/qr29_setup.sh $S/qr29_run.sh $S/qr29_session.sh $S/qr29_restore.sh $S/qr29_chain.sh $S/qr29_s6.sh \
   $S/qr29_s7.sh $S/qr29_mkcfg.py $S/qr29_parse.py $S/qr29_table.py $S/qr29_hitch_tally.py $S/qr29_texab.py \
   $S/qr29_smoke_sum.py $S/qr29_newdirs.py $S/qr29_revert_tex.py $S/qr29_apk.sh $S/qr29_apk_R.sh $S/qr29_xplat_pc.sh \
   $S/qr29_xplat_cmp.sh $S/qr29_pc_ref.sh $S/qr29_review.sh $R/scripts/
L=$S/qr29_logs
python $S/qr29_table.py $L/S2_1_perf_vrstart.log $L/S3_1_perf_vrstart.log $L/S3_5_perf_vrstart.log $L/S2_2_perf_e1m1.log \
   $L/S3_2_perf_e1m1.log $L/S2_3_sweep_e1m1.log $L/S3_3_sweep_e1m1.log $L/S3_6_sweep_e1m1.log $L/S2_4_sweep_vrstart.log \
   $L/S3_4_sweep_vrstart.log > $R/results/carve_quest.txt
python $S/qr29_hitch_tally.py $L/S2_1_perf_vrstart.log $L/S3_1_perf_vrstart.log $L/S3_5_perf_vrstart.log $L/S2_2_perf_e1m1.log \
   $L/S3_2_perf_e1m1.log $L/S2_3_sweep_e1m1.log $L/S3_3_sweep_e1m1.log $L/S3_6_sweep_e1m1.log $L/S2_4_sweep_vrstart.log \
   $L/S3_4_sweep_vrstart.log > $R/results/carve_quest_long_frames.txt
python $S/qr29_table.py $S/qr29_pc_ref.out > $R/results/carve_pc_reference.txt
python $S/qr29_texab.py $L/S5_1_B_texab.log $L/S5_2_R_texab.log $L/S5_3_B_texab.log $L/S5_4_R_texab.log $L/S5_5_B_texab.log \
   $L/S5_6_R_texab.log > $R/results/carvetex_ab.txt
ls $L/S8_*probe.log > /dev/null 2>&1 && python $S/qr29_texab.py $L/S8_*probe.log > $R/results/carvetex_probes.txt
cp $S/qr29_xplat_cmp.out $R/results/xplat_compare.txt
grep -a "QuakeVR" $S/xplat_q29_quest.log | grep -a "geomodnet_xplat\|passed, \|FAIL\|geomodnet_dump" | sed 's/^.*QuakeVR[^:]*: //' > $R/results/xplat_quest_reference.txt
grep -a "geomodnet_xplat\|^xplat:" $S/xplat_pc29.log | cut -c1-400 > $R/results/xplat_pc.txt
for f in S4_1_smoke_drill S7_1_smoke_drill2 S4_2_smoke_melee S4_3_smoke_save; do
  python $S/qr29_smoke_sum.py $L/$f.log "^drill_(sound|fx|fxcool|bore|approach):|noclip|geomodx: perf save" | grep -v "Couldn't load 'loc" | cut -c1-260 > $R/results/$f.txt
done
grep -a "session\|launch \|install\|proximity\|STOP" $S/qr29_session.log | cut -c1-160 > $R/results/sessions.txt
ls $R/scripts | wc -l; ls -la $R/results | awk '{print $5, $9}'
