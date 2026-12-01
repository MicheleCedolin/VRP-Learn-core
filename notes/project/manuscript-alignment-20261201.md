# Manuscript draft: alignment with plan v3 (1 Dec 2026, 14:44 Kuwait; draft rev 156 -> 176)

Nine suggestion cards were laid in the Docs draft (accepted or rejected whole by the author; nothing was written into the text directly). Source of each change: `plan-v3.md`, `reference-solvers-results.md`, Section 5.4 of the draft, `x1-package.md`.
| # | place | change | basis |
|---|---|---|---|
| 1 | Abstract | reference solvers "HGS-CVRP, FILO and PyVRP" -> "HGS-CVRP, AILS-II and FILO" | plan-v3 item 4 and the reference-solver run 155378 (PyVRP was not run) |
| 2 | Abstract | instance list -> 167 literature instances (X, Christofides et al., Golden et al., Cordeau MDVRP); XL, Belgium, XML100, DIMACS removed | Section 5.4 table and plan-v3 cost section |
| 3 | Abstract | "61 of the 100 X instances" -> "81 of the 134 single-depot instances" | 61 X + 14 CMT + 6 Golden proven (5.4) |
| 4 | Contributions, first bullet | bracket note "design agreed 2026-11-19; Tier C budget pending" -> "plan v3 of 2026-11-29: 167 instances, 2.68n s per run, 10 seeds" | plan-v3 |
| 5 | Heading of Section 5 | "(design agreed 2026-11-19; Tier C budget pending)" -> "(plan v3, 2026-11-29)" | plan-v3 |
| 6 | Section 5, Platform | "no other load" -> nodes shared with other users, hyper-threading on, speed probe before every run | decision of the author in `hpc-tuned-run.md`; probe in the v2a / v2b / x1 scripts |
| 7 | Section 5, Budget | PassMark-scaled wall-clock limit -> 2.68n s per run (268 s per 100 customers), iteration budget calibrated with pilots | plan-v3; calibration as in 5.4 |
| 8 | Section 5, Seeds | "(3 in Tier C)" deleted | Tier C is not part of the study |
| 9 | Section 5, Instances | list of all families -> the 167 instances of 5.4, run in stages, first the 15 X test instances with n < 200 (2,258 customers) | plan-v3, `x1-package.md` |

## Deliberately NOT changed (author's decision needed)
* 5.1 (tier table with XL and Belgium) and 5.2 (compute table for 23 methods at 2.4n, about 21,600 core-hours): the tables describe the 2026-11-19 plan; what happens with the other families (A, B, E, F, M, P, tai, Li, DIMACS, XML100, XL, Belgium) is still open. Numbers for a replacement 5.2 from plan-v3: 55,577 customers x 2.68 s = 41.4 core-h per method and seed; 20 methods x 10 seeds = 8,275 core-h (about 10.8 days on 32 slots, lower bound); each extra method 414; x1 stage 336 core-h for 20 methods (pilots extra). Reference solvers at the same budget on x1: 3 x 16.8 core-h (run 155378).
* "With 23 methods there are 253 pairs" (statistics paragraph): the method set changes with V3 (ga-f v2, sisr v2, hgsrr-f, matheuristic), so the count waits.
* Sections 5.3, 5.4 and 7: 5.4 still describes the F = 24 study (0.24n); how it relates to the F = 268 main study (short-budget study or replaced) is the author's decision; Section 7 waits for results.
* Abstract still says "equal wall-clock budgets": the budgets are iteration counts calibrated to equal wall-clock time (pilot ratio 0.95-1.05); acceptable, but the realized / planned time must be reported (it was 0.995 for ta, rtr, sa-f in v2b).
* The abstract and contributions do not mention tuning; no card was laid (author's wording).
Pending cards from before (sg_jff4xpsxoq, sg_vspo1s4wfb and the 2026-11-19 cards) are untouched.
