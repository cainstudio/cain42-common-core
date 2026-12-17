#!/bin/bash
# usage: run.sh dev|final base|memory
set -e; cd "$(dirname "$0")"; S=$1; mkdir -p results/$S
for g in text numbers row grid; do T=tasks/${S}_$g.txt; [ -s $T ] || { echo "missing $T (see tasks/README.md)"; continue; }
 if [ $2 = base ]; then for p in none s j sj; do q=$p; [ $p = none ] && q=-; ./tests.sh $T results/$S/${p}_$g.txt - $q; done
 else ./tests.sh $T results/$S/all_$g.txt memory/all.txt clsj; ./tests.sh $T results/$S/allprices_$g.txt memory/all.txt csj; ./tests.sh $T results/$S/alllibrary_$g.txt memory/all.txt lsj; ./tests.sh $T results/$S/off_$g.txt memory/off_$g.txt clsj
  for k in 1 2 3 4 5; do ./tests.sh $T results/$S/allshuf${k}_$g.txt memory/allshuf$k.txt clsj; ./tests.sh $T results/$S/offshuf${k}_$g.txt memory/offshuf${k}_$g.txt clsj; done; fi; done
