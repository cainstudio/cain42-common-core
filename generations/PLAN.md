# Plan: do generations improve the solver, and do they improve the improver?

**Status: frozen by the commit that adds this line. None of the 727 final tasks has been run by any version of this engine.** Questions, code, seeds and pass marks below do not change after this commit.

Two things are measured separately, because one can happen without the other:

- **The solver:** how many unseen tasks a generation solves.
- **The improver (the "editor"):** how good a solver an editor builds when every editor starts from the *same* original solver with the same work.

## Set-up
- **Learning tasks:** the 685 development tasks, split by task type into four groups, differently for each lineage: practice, promotion check, editor test practice, unused.
- **Scoring tasks:** all 727 final tasks, limit 1,000 search steps each. No final task shares a type with a development task. Nothing is learned from them.
- **Size:** 60 lineages (seeds 1 to 60), 8 generations, 15 proposed changes per generation. No seed is dropped or replaced.
- **What changes:** the solver is a list of rules made of 31 fixed facts about a cell. The editor is a set of weights that says which changes to try first. It learns from its own log of what worked. No language model is used.

| Arm | What it is |
|---|---|
| Original | Generation 0 |
| Evolving, generations 1 to 8 | Each generation starts from the last promoted one, and the editor learns too |
| Fixed editor | The same, but the editor never changes |
| Restart | Eight fresh starts from the original, same number of proposals, best one kept |
| Editor tests | The original editor, the evolved editor, the original editor with 9 times the proposals, a **hinted** editor given 7 useful facts by hand, and a **scrambled** copy of the evolved editor with the same preferences on the wrong facts. Each starts from generation 0, five luck draws each |

## Questions
| | Question | Comparison |
|---|---|---|
| **C1** | Gate: can this test see a better editor? | Hinted - original editor |
| **G1** | Do later generations solve more? | Generation 8 - original |
| **G2** | Are they still improving in the second half? | Generation 8 - generation 4 |
| **G3** | Does building on the last generation beat starting over? | Generation 8 - restart |
| **E1** | Is the evolved editor a better improver? | Evolved - original editor |
| **E2** | Does what it learned matter, or would any strong preferences do? | Evolved - scrambled copy |
| **E3** | Does it beat the original given all the work? | Evolved - original with 9 times the proposals |

**Supported** needs both: a one-sided sign-flip p below 0.05 over lineages (Holm-corrected over G1 to E3; C1 stands alone), **and** a 95% bootstrap interval over task types that lies above zero. The second condition is there because all lineages are scored on the same tasks.

## How to read it
- **G1 alone** means learning helped the solver. That is ordinary learning, not recursive self-improvement.
- **G1, G2 and G3** mean gains built on earlier gains. Still not a better improver.
- **E1 and E2 together** would mean the editor learned something that makes it a better improver: one step, in this small system. **E1 without E3** means the learning cost more than it returned, and the result must say so in the same sentence.
- **E1** is the main question about a better improver. **If C1 fails, E1 cannot be answered by this test,** and we say so instead of reading it as "no effect".
- Eight generations with a few dozen possible facts will run out of room. A flat second half would not show a general limit.

## Development rehearsal
60 lineages (seeds 901 to 960), scored on held-out development types, about a quarter of the development tasks.

| | Difference in tasks solved | 95% interval over lineages | Corrected p |
|---|---:|---|---:|
| C1 | +0.49 | +0.05 to +0.98 | 0.022 |
| G1 | +2.57 | +1.40 to +3.78 | 0.0004 |
| G2 | +1.18 | +0.48 to +2.00 | 0.004 |
| G3 | +1.87 | +0.85 to +2.97 | 0.002 |
| E1 | +0.57 | +0.21 to +0.98 | 0.005 |
| E2 | +0.50 | +0.16 to +0.87 | 0.006 |
| E3 | -1.11 | -1.69 to -0.56 | 1.000 |

The original solved 10.0 tasks, generation 8 solved 12.5 and the hand-picked rules 16.6. E2 and its scrambled copy were added after a first look at these 60 lineages, before the plan was frozen. Two earlier development runs with one luck draw per editor (30 lineages each) showed no gain in E1.

**Our guess for the final test:** C1, G1, G2 and G3 pass, E1 and E2 are uncertain, E3 fails.

This is a rehearsal on development tasks. Its numbers are not evidence.

## Known limits
- An AI agent (Claude) wrote the solver, the 31 facts, the editor and this plan. The system chooses among given facts; it does not invent new ones.
- The benchmarks are public, so the author model has probably seen some of them in training. The final tasks are unseen by the engine, not guaranteed unseen by its author.
- The hand-picked rules were chosen by the author after looking at development results.
- Our task split and limits differ from official rules. Scores must not be compared with leaderboards.

## Run it
`g++ -O2 -std=c++20 -o final final.cpp`, join the development files into `dev_all.txt` and the final files into `final_all.txt`, then `./final dev_all.txt final_all.txt 1 60 15 8 5 > final.tsv` and `python3 final.py final.tsv final_all.txt`. About 15 minutes and 1 GB of memory.
