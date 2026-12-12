#!/bin/bash
# questr29b: the round notes appended, the review folder committed, origin/next merged. Ends on "QB MERGE END".
T=C:/OHWorkspace/qvr-agents/docroll
if ! grep -q "^## questr29b:" $T/docs/vr-port/ROUND28.md; then cat $T/scratch/qb29_round.md >> $T/docs/vr-port/ROUND28.md; fi
cp $T/scratch/qb29_final.out $T/review/questr29b/results/headset_final.txt
cp $T/scratch/qb29_restore.out $T/review/questr29b/results/headset_restore.txt
cp $T/scratch/qb29_merge.sh $T/scratch/qb29_round.md $T/review/questr29b/scripts/
git -C $T add docs/vr-port/ROUND28.md review/questr29b
git -C $T commit -q -m "questr29b: ROUND28 and the review folder: the Quest A/B of carvetex's look (N at R on e1m1, +0.27 of B's +0.99 ms left on vrstart), the first blast's sound hitch 16 -> 2.4 ms, the grenade's long mix left open, the data sync's folders, the headset given back

Co-Authored-By: Claude Fable 5.2 <noreply@anthropic.com>"
git -C $T fetch -q origin
echo "origin/next: $(git -C $T rev-parse --short=10 origin/next)"
git -C $T merge --no-edit origin/next 2>&1 | tail -4
git -C $T status --short | grep -v "^??" | head -10
git -C $T log --oneline -3 | cut -c1-110
echo "QB MERGE END"
