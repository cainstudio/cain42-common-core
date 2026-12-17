#!/bin/bash
# Memory is learned from solved DEVELOPMENT tasks only.
set -e; cd "$(dirname "$0")"; R=$(ls results/dev/sj_*.txt)
declare -A B=([grid]=arc1,concept [row]=arc1d [numbers]=listfn [text]=sygus)
python3 -I src/learn.py memory/all.txt $R; for k in 1 2 3 4 5; do python3 -I src/learn.py memory/allshuf$k.txt --shuffle $k $R; done
for g in grid row numbers text; do python3 -I src/learn.py memory/off_$g.txt --not ${B[$g]} $R; for k in 1 2 3 4 5; do python3 -I src/learn.py memory/offshuf${k}_$g.txt --not ${B[$g]} --shuffle $k $R; done; done
