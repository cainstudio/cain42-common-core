# Tasks
The benchmark data is not stored here: it belongs to its owners, and BIG-bench asks that its data stay out of training sets. Run `./fetch.sh` to download fixed versions and rebuild the exact task files (checked against `tasks.sha256`).

| Group | Source | Licence | Development / final tasks |
|---|---|---|---|
| grid | [ARC-AGI-1](https://github.com/fchollet/ARC-AGI/tree/399030444e0ab0cc8b4e199870fb20b863846f34) | Apache-2.0 | 391 / 409 |
| grid | [ConceptARC](https://github.com/victorvikram/ConceptARC/tree/0e67da6af879e4bad3d7cd3c196e8d551b445725) | MIT | 60 / 100 |
| row | [1D-ARC](https://github.com/khalil-research/1D-ARC/tree/1e74dc4cb4c58d8160e1fbd0ba638eb745f37147), ten tasks of each type | MIT | 100 / 80 |
| numbers | [BIG-bench list functions](https://github.com/google/BIG-bench/tree/092b196c1f8f14a54bbc62f24759d43bde46dd3b/bigbench/benchmark_tasks/list_functions) | Apache-2.0 | 120 / 130 |
| text | [SyGuS 2018 string track](https://github.com/SyGuS-Org/benchmarks/tree/13c8deb68a873635879c9a69bc78caebd340f646/comp/2018/PBE_Strings_Track) | None stated | 14 / 8 |

Each task type goes wholly to one half, chosen by a hash of its name. Written task descriptions are never read. Text and number tasks: the last examples are held back as tests, which is our split and not the official protocol.
