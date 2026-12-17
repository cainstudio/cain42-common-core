#!/bin/bash
# Checks file hashes, then re-runs every published answer if the tasks were downloaded (./fetch.sh). Last, it damages one answer and expects the checker to notice.
set -e; cd "$(dirname "$0")"; sha256sum --quiet -c MANIFEST.sha256; echo "files match"
[ -s tasks/dev_row.txt ] || { echo "run ./fetch.sh to check the answers too"; exit 0; }
for s in dev final; do for g in text numbers row grid; do f=$(ls results/$s/*_$g.txt 2>/dev/null || true); [ -z "$f" ] || python3 -I src/check_answers.py tasks/${s}_$g.txt $f; done; done
t=$(mktemp); sed '0,/solved=1/s//solved=0/' results/dev/sj_row.txt > "$t"; if python3 -I src/check_answers.py tasks/dev_row.txt "$t" >/dev/null; then echo "TAMPER TEST FAILED"; exit 1; fi; echo "a damaged answer is caught"
