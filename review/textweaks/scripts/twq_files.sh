#!/bin/bash
# textweaks: the three looks' files onto the headset (twq_none/some/all.txt, my own names: parked again by twq_restore.sh)
export MSYS_NO_PATHCONV=1
. C:/OHWorkspace/qvr-agents/fs6base/scratch/twq_dev.sh
DEV=/sdcard/Android/data/com.vittorioromeo.quakevr/files/quakevr
F=C:/OHWorkspace/qvr-agents/fs6base/scratch/twq_files
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire textweaks 40 | cut -c1-80 || exit 4
for n in twq_none twq_some twq_all twq_new twq_new2 twq_col; do
	$ADB push $F/$n.txt /data/local/tmp/$n.txt | tail -1
	$ADB shell "mv /data/local/tmp/$n.txt $DEV/$n.txt && chmod 0666 $DEV/$n.txt && md5sum $DEV/$n.txt" | cut -c1-34
	md5sum $F/$n.txt | cut -c1-34
done
echo "FILES DONE"
