#!/bin/bash
# One job. usage: tests.sh TASKS OUT MEMORY|- PARTS   (budget 200000 steps)
set -e; cd "$(dirname "$0")"; ulimit -v 2500000; [ -s "$2" ] && exit 0
/usr/bin/time -f "$2 cpu_seconds=%U max_kb=%M" -a -o results/time.txt ./core "$1" "$3" 200000 "$4" > "$2.part"; mv "$2.part" "$2"
