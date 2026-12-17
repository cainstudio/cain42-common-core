# Plan: does one shared system beat its own parts, and does memory carry across domains?

**Status: frozen by the commit that adds this line. A second AI session reviewed it, and its four corrections are included. The 727 final tasks have not been run by any version of this engine.** Everything below was fixed on 685 development tasks.

## The system
One search engine solves four kinds of outside task: puzzle grids, coloured rows, number lists and text. It has the same steps everywhere, no language model at run time, and a fixed limit of **200,000 step applications per task**. Parts that can be switched on and off:

| Part | What it does |
|---|---|
| **Symbol matching** | Notices when an answer is right except for one fixed swap of colours or letters |
| **Joining** | Notices when two partial answers put together give the whole |
| **Step prices** | Steps that solved earlier tasks are tried sooner |
| **Library** | Pieces of earlier solutions, reused as one step |

The last two are the shared memory. It is learned only from solved development tasks, as plain text.

## Questions, fixed in advance
| | Question | Supported only if | Our guess |
|---|---|---|---|
| **H1** | Does one shared search do the work of two separate ones? | It solves more tasks than symbol matching alone, than joining alone, **and** than both run separately with half the work each | Yes |
| **H2** | Does memory from *other* domains help? | It beats no memory **and** scrambled memory | No |
| **H3** | Does memory from all development tasks help? | It beats no memory **and** scrambled memory | No |

"Better" means the corrected one-sided p is below 0.05. Each question takes the worst p of its comparisons. The test flips the sign of whole task types, not single tasks, because tasks of one type are alike. Holm correction covers the three questions.

## How to read a pass
- **H1 is about sharing work, not about synergy.** In development the joined system solved 90 tasks, exactly the number that at least one of the two parts solved when each had the full work limit. It reached the same answers for half the total work. We report that count ("either part, double work") next to H1, so readers can see whether any task needed both parts at once.
- **Wrong answers are reported beside H1.** In development they rose from 3 with neither part to 17 with both.
- **H2 or H3 passing would mean "helps when the learning cost is not charged".** The result must say so in the same sentence and give the number of tasks after which learning would have paid for itself.

## Fairness
- **Equal work.** Every arm has the same 200,000 steps per task. Processor time is reported for each run.
- **The memory arms get an advantage:** the cost of learning is not charged to them. If they fail anyway, the answer is clear. If they win, the cost is reported next to the gain.
- **First answer only.** The first program that fits the examples is submitted. A task counts only if every test output is exactly right.
- **Scrambled memory** deals the same prices to the wrong steps and fills the library with random pieces of the same sizes. Five versions, averaged.
- **"Other domains"** means: grids learn nothing from ARC or ConceptARC, rows nothing from 1D-ARC, numbers nothing from list functions, text nothing from text tasks. Rows and grids are close relatives, since 1D-ARC was modelled on ARC. We treat that as near transfer.
- **Two programs must agree.** `check_answers.py` is a separate implementation that re-runs every printed program. On development tasks it found a real fault in the engine, which was fixed before this plan.

## Development results
| Solved, of | ARC-AGI-1 (391) | ConceptARC (60) | 1D-ARC (100) | List functions (120) | Text (14) | All (685) |
|---|---:|---:|---:|---:|---:|---:|
| Neither part | 19 | 0 | 18 | 25 | 2 | 64 |
| Symbol matching only | 25 | 0 | 22 | 28 | 3 | 78 |
| Joining only | 19 | 0 | 21 | 33 | 4 | 77 |
| **Both joined** | 25 | 0 | 25 | 35 | 5 | 90 |

An earlier development run of the shared memory gave no gain on lists (35 without memory; 34 with memory from other domains) and lost tasks on 1D-ARC (25 without; 18 with). That is why we expect H2 and H3 to fail. The full memory rehearsal then gave:

| Solved, of 685 | Total |
|---|---:|
| No memory | 90 |
| Memory from all development tasks | 96 |
| The same, scrambled | 84.4 |
| Memory from other domains | 82 |
| The same, scrambled | 82.6 |

**The 96 is not evidence for H3:** that memory was learned from the same tasks it was then scored on. Only the final tasks can answer H3. Memory from other domains, which did not have this advantage, lost 8 tasks.

## Limits known now
- An AI agent (Claude) wrote both programs. It chose the steps with knowledge of what such puzzles look like, and these benchmarks are public, so it has probably seen many of these tasks in training. The final tasks are unseen **by the engine and its memory**, not guaranteed unseen by its author.
- Our split and test rules differ from the official ones. Scores must not be compared with leaderboards.
- Text has only 8 final tasks. Nothing can be concluded about text alone.
- This tests transfer of step prices and small program pieces, not of every kind of knowledge.

## Order of work
The 727 final tasks will also be used to test the [generations](generations/README.md). To keep that fair, the generational code and plan are published and frozen **before** any final task runs.

## After the run
All answers, times and scores are published whatever they show. Nothing is re-run to get a better number. If an error is found, the first result stays and the correction is added.

## Run it
`./fetch.sh`, then `g++ -O2 -std=c++20 -o core src/core.cpp`, `./run.sh final base`, `./run.sh final memory`, `python3 analyse.py final`. About 10 minutes of processor time and 100 MB of memory.
