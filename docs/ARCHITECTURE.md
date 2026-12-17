# One architecture for CAIN-42 research

**Goal: every ability works on the same tasks, through the same memory, and has to prove that it adds something.** Parts marked *built* run today in this repository. The others are named with the study they would come from.

```mermaid
flowchart LR
  T[Outside tasks<br/>grids, rows, numbers, text] --> S[Solver<br/>one search, one set of steps]
  M[(Shared memory<br/>step prices + library)] --> S
  S --> C[Checker<br/>second implementation]
  C --> E[(Evidence<br/>every answer and its cost)]
  E --> L[Learner]
  L --> M
  E --> I[Improver<br/>changes solver or learner]
  I -. people approve .-> S
```

| Part | Job | Interface | State |
|---|---|---|---|
| **Tasks** | Turn outside benchmarks into one format | `task`, `const`, `train`, `test` lines; values are a number, a sequence or a grid | *Built*: `fetch.sh`, `src/convert.py` |
| **Solver** (reasoning) | Find a short program that fits the examples | Tasks + memory file + work limit → one answer line per task | *Built*: `src/core.cpp` |
| **Memory** | Carry what was learned to the next task or domain | Plain text: `price STEP N`, `item PRICE TYPE EXPRESSION` | *Built*: text files in `memory/` |
| **Learner** | Turn solved tasks into memory | Answer lines → memory file | *Built*: `src/learn.py` |
| **Checker** (evaluation) | Decide independently whether an answer is right | Tasks + answer lines → agree or fail | *Built*: `src/check_answers.py` |
| **Evidence** | Keep every answer, cost and hash | Answer lines, `MANIFEST.sha256` | *Built* |
| **Invention** | Propose new steps, not only new combinations | A new step with a test | *Not built here.* Tried in separate studies |
| **Planning** | Decide which task or experiment gets the next unit of work | Costs and past results → order of work | *Not built here* |
| **Improver** | Change the solver or learner, judged from the same start at equal work | Candidate version → matched test | *Not built here.* Tested separately in [IMPROVER-1](https://github.com/cainstudio/cain42-improver-1-self-improvement-test) |
| **Authorization** | Stop any change nobody approved | MCPGate permit | *Not connected here.* People approve changes today |

## Why one solver can serve four domains
Text is a sequence of character codes, a row is a sequence, and a grid is a sequence of rows. So "reverse", "remove" and "take the first three" are the same steps everywhere, and a step that works on one sequence can be run on every row of a grid. This is what makes a fair transfer test possible: memory from one domain can be used unchanged in another.

## Rules for adding a part
1. It must beat the system without it, at equal work, on tasks it was not developed on.
2. If it does not, it stays out of the default system and the result is published.
3. The check is done by separately written code.
4. No part can approve its own promotion.
