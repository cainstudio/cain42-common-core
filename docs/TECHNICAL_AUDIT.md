# Technical audit of CAIN-42, 17 December 2026

**CAIN-42 has a large, well-checked research record and a live control product. It does not yet have one intelligence system, broad results on outside tests, or public source code for its products.** Written by an AI agent (Claude) working for FIRME AI CORPORATION, so this is an internal audit. Counts were taken at 02:50 UTC from GitHub.

## What works, what is experimental, what is missing
| Part | State | What was checked |
|---|---|---|
| Research engines | **Working, separate.** Each study has its own task format, steps and memory | Code of eight earlier engine repositories; blind re-scoring of [CIE-1](https://github.com/cainstudio/cain42-cie-1-inheritance-study) gave the same 13 of 13 verdicts |
| Evidence packages | **Working.** Plans published before runs, manifests, offline checkers, failed results kept | Packages read and checkers run for the 2026 studies we cite. Not all 946 public repositories |
| Recursive improvement | **Experimental.** No pass mark met for improving the improver | [IMPROVER-1](https://github.com/cainstudio/cain42-improver-1-self-improvement-test) is running |
| General abilities | **7 of 20 shown, all in narrow settings** | [Capability ledger](https://github.com/cainstudio/cain42-agi-rsi-superorganism-evidence-2026-12-14/tree/e6250cc/evolution/capabilities) |
| CAIN Studio | **Live hosted service** for authorization and audit of AI agents. Not yet a research workspace | Public pages only. [Enforcement is off until a customer turns it on](https://cainstudio.online/not-yet) |
| MCPGate | **Evidence public, product source not.** 5 authorized calls ran and 12 chosen attacks were blocked | [Repository](https://github.com/cainstudio/cain-42-mcpgate/tree/21e91b8cec4ba55513f9ff7a1ee65ad42057318d), whose README says the same |
| ClawX | **Public evidence website.** No public repository carries its name | Public pages only |
| Studio, MCPGate and ClawX as one research platform | **Not built** | No code found that runs an experiment through all three |
| Outside security test or certification | **None** | [Stated by the product itself](https://cainstudio.online/not-yet) |

## Outside tests, with no language model
| Test | CAIN's own engines |
|---|---|
| ARC-AGI-1 public evaluation | 10 of 400 ([ledger](https://github.com/cainstudio/cain-42-arc-results-ledger)) |
| ARC-AGI-2 public evaluation | 0 of 120 ([ARC2-1](https://github.com/cainstudio/cain-42-frontier-arc2-1)) |

With a language model, CAIN added 0 solved tasks to one model and 1 to another on HumanEval. Those scores belong to the model.

## The three biggest gaps
1. **No common system.** Good ideas stay inside the study that found them. *Response: the common core in this repository.*
2. **Almost no broad outside evaluation.** Most results use task worlds built by CAIN. *Response: five outside benchmarks here, from four kinds of problem.*
3. **Nothing learned in one domain has been shown to help in another.** *Response: the transfer test in [PLAN.md](../PLAN.md), with shuffled memory as a control.*

## Other findings
- **Hard to find things.** 946 public repositories, about 500 of them studies or evidence, all created in December 2026. 27 have a release. No repository was pinned and the profile bio was empty.
- **Licences.** 55 public repositories have no licence GitHub recognises, so others may not know if they can reuse them.
- **Old claims that outrun the evidence.** The home page of cainstudio.online opens by calling CAIN-42 "the world's largest publisher of RSI evidence". We found no evidence for that and recommend removing it.
- **Outside checks are few.** Darla Brown signed a reproduction of one older engine, KSR-81R. Amanda signed a paid offline review of published files. Newer studies, including this one, were checked only internally.

## Not checked
Private repositories, product source code, customer data, revenue, and the contents of every one of the 946 public repositories.
