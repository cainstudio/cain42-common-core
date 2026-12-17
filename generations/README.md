# First generations on outside tasks (development run)

**A solver that only knew one rule improved itself over three generations, and the gain held on task types it had not practised on.** One run on development tasks, so this is an early sign and not a result.

| | Solved, practised types | Solved, held-out types |
|---|---:|---:|
| G0: one rule | 21 | 18 |
| G1 | 26 | 27 |
| G2 | 29 | 33 |
| G3 | 29 | 34 |
| G4 | 32 | 34 |
| Rules picked by hand, for comparison | 27 | 34 |

**The final test is planned in [PLAN.md](PLAN.md), published before any final task was run.**

## How it works
A rule says which facts about a cell decide its new colour, for example "its own colour and the size of its shape". The table itself is learned fresh from each task's examples. An editor changes the rule list at random, 80 changes per generation, and keeps a change only if practised tasks are solved better. The child replaces its parent only if it is no worse on the held-out types.

## What this does not show
- **Not a better improver.** The editor also learned which changes worked, but it was not compared with the original editor from the same start. That test comes next.
- **The held-out types helped decide promotion,** so they are not fully unseen. The final test needs separate tasks.
- **People and an AI agent chose the 31 facts** a rule can use. The system chose among them and did not invent them.
- Learning took 261 evaluations and 85 million steps. Whether that pays back has not been measured.
- ARC-style puzzles make up most of these tasks. This is narrow problem-solving, not general intelligence.

Files: `g.cpp` (solver), `evolve.py` (editor and generations), `dev_seed1.txt` (full output).
