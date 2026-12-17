#!/bin/bash
set -e; cd "$(dirname "$0")"; nice -n 19 ./run.sh dev base; ./learn_all.sh; nice -n 19 ./run.sh dev memory; for g in grid row numbers text; do python3 -I src/check_answers.py tasks/dev_$g.txt results/dev/*_$g.txt; done; python3 -I analyse.py dev; echo REHEARSAL DONE
