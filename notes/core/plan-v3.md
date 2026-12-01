# Plan v3 (decision of the author, 29 Nov 2026 12:45 Kuwait; supersedes plan v2.1 of `restart-plan.md` where they differ)

Author (Turkish, paraphrased): do not lengthen the runs; if the current irace parameters are suitable, keep them (our tuning practice is already ahead of the literature); main aim: improve the heuristics and compare them in a fair setting; side aim: new best-known values; possibly propose hybrid heuristics or a matheuristic ("you think"). 12:48: "yes, let us do it in order" (order: ga-f v2 and sisr v2 code, ladder, hybrid, matheuristic, x1 test and gate; estimate before every step).

## Decisions taken
* Run budget: F = 268 s per 100 customers (2.68 n s, literature length after CPU conversion), not longer.
* irace: no new campaign for the 17 unchanged methods; their final values (`tuned-params-handoff.md`, cluster runs, E = 2000, F_tune = 24, 28 training instances) are kept. Only methods whose parameter set changes (ga-f v2, sisr v2, hybrid, matheuristic) are tuned, with the SAME protocol (E = 2000, F_tune = 24, same training set, seed 1), so tuning effort stays equal: about 24 core-h per method (measured campaign mean, 15-30).
* Per-data-set irace: not done (`restart-plan.md`, literature check).

## Proposal (Claude, approved as an order of work)
1. Improve: ga-f v2 and sisr v2 (design-brief D1-D9), ablation ladder at F = 268 (186 core-h).
2. Hybrid (cross heuristic): HGS + ruin-and-recreate in education (HGSRR idea, Simensen et al. 2022), new method "hgsrr-f".
3. Matheuristic: set partitioning over a route pool. Routes of every local optimum of ga-f v2 / sisr v2 are stored (hashed, deduplicated, capped); periodically and in the last part of the budget a set-partitioning / set-covering MIP over the pool is solved with an open-source MIP solver (HiGHS, MIT licence) under a time limit, and its solution is fed back. Its time counts inside the same 2.68 n s budget (fairness). Needs code: today `routes_*.csv` holds only the best solution's routes, so a pool collector and a MIP interface are new. Solver availability on the cluster unchecked. Open question to the author: this study or a second paper.
4. Fair comparison rules: same budget per instance, same hardware and slot policy, same tuning protocol, realized / planned time reported, hybrids and matheuristic reported as a separate family next to the 20 single methods, reference solvers (HGS-CVRP, AILS-II, FILO) on the same nodes.
5. BKS side task: realistic only outside the main protocol (long runs on unproven instances, as Simensen's 16 h run); within 2.68 n s new X BKS are unlikely (no run of the earlier studies beat a reference value). Kept separate, needs its own approval.

## Step 1 done (29 Nov, sandbox only): ga-f v2 ladder steps V1-V2 as design switches
Patch `ga_f_v2_step1.patch` (sha256 17f3c013eeb840bbaaa6b8562cae8012bd6023ef2d0c47007b5c914ac59de200), on top of the source tree + `speed_engineering.patch` (checked: the scratch tree before the change equals base + that patch). Files: `cpp/src/methods.cpp`, `cpp/src/methods_full.inc`, `cpp/tests/test_methods.cpp`.
* Switches `--param x_NAME=VALUE`, legal only for ga-f, NOT in `methodParams` (so irace and the 68-parameter table are unchanged):
  `x_divmode` 0 legacy (counter reset on a new global best, keep mu/3), 1 counter reset on a new best feasible of the current restart and keep mu/3 (Vidal et al. 2012/2013), 2 as 1 with the populations cleared (HGS-CVRP restart); in 1 and 2 only offspring count. `x_split` 1 penalised split with load up to `x_splitload` x Q (default 1.5; also x the duration limit). `x_ox` 1 circular order crossover (start != end, segment may wrap). `x_peninit` 1 penalty start max(0.1, min(1000, maxDist / maxDemand)), bounds [0.1, 1e5] (duration [0.1, 1e5]).
* Tests: with all switches off, ga-f reproduces the pre-change program exactly (solution file and trace, 4 instances x 2 seeds: X-n101-k25, CMT6, p01, X-n148-k46, 3000 iterations); new unit test `ga_f_design_switches` (switches not tunable, explicit zeros = defaults, all 24 combinations feasible and deterministic on a CVRP and a 3-depot instance with duration limit, rejected for sisr); full suite 20 passed, 1 skipped. Bad names are rejected.
* Debug check of D1 (temporary print, not in the patch; X-n101-k25, divafter 500, 4000 iterations): legacy mode diversifies at iterations 1238, 2255, 2755, 3255, i.e. every 500 after the first, as predicted in design-brief D1; mode 2 restarts at 1238 and 2489.
* One-seed costs with the switches are not evidence of an effect.
* Next run (needs approval): V0 / V1 / V2 at F = 268 on the 15 X training instances (sum n 3,568), 10 seeds, HGS-CVRP parameters (mu 25, lambda 40, nelite 4, nclose 5, target 0.2, repair 0.5, divafter 20000): 3 variants 79.7 core-h (2.5 h at 32 slots); with the three V2 components separately 6 variants 159.4 (5.0 h). Caveat: with our slower local search ga-f makes few iterations at this budget, so divafter 20000 may rarely trigger; D1 may matter only after V3.

## Cost (core-h, wall = lower bound at 32 slots)
* Main study, all 167 instances, 20 methods + up to 3 new, 10 seeds, F = 268: 41.4 core-h per method and seed (sum n 55,577), 20 methods = 8,275 (about 10.8 days); each extra method 414.
* Staged as the author wants (x1 first): x1 test, 20 methods, 10 seeds = 336 core-h (10.5 h).
