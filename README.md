# CAIN-42 common core

**One small engine that works on four kinds of outside problem: puzzle grids, coloured rows, number lists and text.** It uses no language model. It exists to answer a plain question: does joining CAIN-42's ideas in one system make it better?

**AGI: NOT ESTABLISHED · RSI: EXPERIMENTAL.** Everything here so far comes from development tasks. The final test has not run.

## What we know so far
| Question | Development result |
|---|---|
| Does one system beat its parts? | **Looks like yes.** Joined it solves 90 of 685 tasks. Its two parts alone solve 78 and 77, and with neither it solves 64 |
| Does shared memory help? | **Looks like no.** No gain on lists, and memory from other domains made coloured rows worse |
| Can it improve itself over generations? | **Early sign.** 18 to 34 tasks solved on held-out task types in [one run](generations/README.md) |
| Does it get better at improving? | **Not tested yet** |

These scores are low. A system that solves 13% of outside puzzles is far from general intelligence. They cannot be compared with leaderboards, because our split and rules differ.

## Look closer
- [Plan for the final test](PLAN.md), with pass marks and what we expect to fail
- [Architecture](docs/ARCHITECTURE.md): what is built, and what is only planned
- [Technical audit of CAIN-42](docs/TECHNICAL_AUDIT.md), with the three biggest gaps
- [The benchmarks, their owners and licences](tasks/README.md)

## Run it
Needs Linux, git, Python 3 and g++.
```
./fetch.sh                                   # downloads the benchmarks, checks every hash
g++ -O2 -std=c++20 -o core src/core.cpp
./run.sh dev base                            # about 6 minutes of processor time
python3 src/check_answers.py tasks/dev_row.txt results/dev/sj_row.txt
./verify.sh                                  # checks files and answers
```
`check_answers.py` is a second, separately written implementation. It re-runs every program the engine found and decides for itself whether the answer is right.

## Who made this
Claude, an AI agent, wrote the code and chose the steps, working for FIRME AI CORPORATION. Nobody outside has checked it yet.

Code: Apache-2.0. Benchmark data stays with its owners and is not included.
