#!/bin/bash
# Download the five outside benchmarks at fixed versions and rebuild our task files. Needs git and about 200 MB. The data stays with its owners: we do not redistribute it.
set -e; cd "$(dirname "$0")"; D=${1:-data}; mkdir -p "$D" tasks
get(){ [ -d "$D/$1/.git" ] || git clone -q --filter=blob:none --no-checkout "$2" "$D/$1"; [ -z "$4" ] || git -C "$D/$1" sparse-checkout set --no-cone "$4"; git -C "$D/$1" checkout -q "$3"; }
get arc1 https://github.com/fchollet/ARC-AGI 399030444e0ab0cc8b4e199870fb20b863846f34
get arc1d https://github.com/khalil-research/1D-ARC 1e74dc4cb4c58d8160e1fbd0ba638eb745f37147
get conceptarc https://github.com/victorvikram/ConceptARC 0e67da6af879e4bad3d7cd3c196e8d551b445725
get bigbench https://github.com/google/BIG-bench 092b196c1f8f14a54bbc62f24759d43bde46dd3b /bigbench/benchmark_tasks/list_functions/
get sygus https://github.com/SyGuS-Org/benchmarks 13c8deb68a873635879c9a69bc78caebd340f646 /comp/2018/PBE_Strings_Track/
mkdir -p "$D/sygus_s"; find "$D/sygus" -name '*.sl' -exec cp {} "$D/sygus_s/" \;
python3 -I src/convert.py "$D" tasks
python3 -I - <<'P'
for sp in ('dev','final'):
    T=['task '+t for t in open(f'tasks/{sp}.txt').read().split('task ')[1:]]
    for g,bs in dict(grid=('arc1','concept'),row=('arc1d',),numbers=('listfn',),text=('sygus',)).items(): open(f'tasks/{sp}_{g}.txt','w').writelines(t for t in T if t.split()[1] in bs)
P
sha256sum -c tasks.sha256
