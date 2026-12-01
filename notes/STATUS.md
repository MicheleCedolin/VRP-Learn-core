# Project status: VRP-Learn (heuristic comparison paper + browser solver)

Snapshot: 2026-12-01, about 18:00 Kuwait time (written during the migration of the project notes into this repository; compiled from the notes of 1 Dec 2026, not from the cluster). Cluster clock is not Kuwait time. Update this file at the end of every session. Sources are named in brackets; estimates are marked as estimates.

## 1. Main path (the paper's study)

Study: 20 heuristics x 167 instances x 10 seeds, F = 268 s per 100 customers, pilot 3 (rules in `/CLAUDE.md`). Run in stages by instance group on the cluster. No gate threshold between stages for now (author, 1 Dec 15:07) [core/x1-package.md].

| Stage | Content | Tasks | State (1 Dec) |
|---|---|---|---|
| x1 | 15 X test instances with n < 200 (2,258 customers), 20 methods | 300 | submitted as job 155652 (cluster clock 07:45), 32 tasks running at the time of the note; estimate 13-15 h; no result seen yet [core/x1-package.md] |
| x2 | 22 X test instances with 200-330 customers (5,844 customers) | 440 | submitted as job 155653, held behind x1; estimate about 34-36 h [core/x2-package.md] |
| f1 | the 54 non-X test instances (CMT 10, Golden 18, Cordeau 26; 11,951 customers), same config as on X | 1,080 | package `vrp_hpc_next2.tar.gz` built, **not submitted** as far as known [core/next-stages-package.md] |
| x3 | 25 X test instances with 335-598 customers | 500 | package built, not submitted |
| x4 | 23 X test instances with 612-1000 customers | 460 | package built, not submitted; longest task about 10 h |
| v2c | optional diagnostic on 13 non-X training instances | 468 | optional, not in the recommended chain |

Recommended chain (order chosen by Claude, author has not confirmed): `scripts/next_chain.sh 155653 f1 x3 x4`. Estimates if x2 ends on the morning of 3 Dec: f1 about 6 Dec, x3 about 9 Dec, x4 about 13-14 Dec.
Cost estimate of the whole main study: 41.4 core-h per method and seed, 8,275 core-h for 20 methods x 10 seeds without pilots (about 10.8 days on 32 slots as a lower bound) [core/plan-v3.md]. The 28 irace training instances are in no stage list (reported separately).

Configuration per method: `tun` for aco, alns-f, brkga-f, de-f, grasp, grasppr-f, ig-f, ils-f, pso, rtr, sa-f, scatter-f, ta, tabu-f; `def` for lns, vns-f, ga-f, sisr (transfer tests v2a / v2b) and msls, rkrs (no parameters) [core/x1-package.md].

Reference solvers (HGS-CVRP, AILS-II, FILO) were run on the same 15 x1 instances (job 155378): see `core/reference-solvers-results.md`. At F = 268 on small X instances the earlier check had sisr 0.139 %, ga-f 0.198 % against HGS-CVRP 0.001 % [core/plan-v3.md].

## 2. Code state

* Repository `main` = `d21519f` (1 Dec, pushed by the author): tuned / pilot code (`ca0fb13`), faster local search and random-walk moves (`477840b`), ga-f v2 design switches `--param x_...`, off by default (`d21519f`) [core/repo-commit-packages.md].
* **Not in the repository yet:** the 64-bit iteration-budget fix (`iter64`). The v2b / x1 binaries contain a re-derived version (patch sha256 prefix `df8796e8`); the original is `369bf5ee`. Which one is the reference is an open choice. The paper's code must be in the repository before submission [core/repo-commit-packages.md, core/side-branches-status-20261201.md].
* Side lines, all sandbox-only and switched off by default (`x_` parameters), dropped for now by the author on 1 Dec (revisit only if he reopens them):
  * sisr v2 (`x_fast`, `x_init`, `x_rorder`): coded and tested in the sandbox [core/sisr-v2-implementation.md];
  * hgsrr-f (ga-f education with ruin-and-recreate): coded and tested in the sandbox [core/hgsrr-f-implementation.md];
  * V3 (ga-f with HGS-style local search): blocked, `v3_ls_engine.patch` (sha prefix `91fa60f7`) is not available [core/v3-implementation.md];
  * matheuristic (set partitioning over a route pool, HiGHS): only a preliminary measurement [core/matheuristic-spike-20261201.md, project/matheuristic-groundwork-20261201.md].
* Patch order if the side lines are reopened: iter64, then sisr v2, then hgsrr-f (patches conflict without `--3way`) [core/side-branches-status-20261201.md].

## 3. Paper

* Working draft: Docs artifact "VRP Manuscript Draft: Fair Heuristic Comparison and Browser-Based Solver" (link in `project/manuscript-status.md`), revision 176 on 1 Dec. Target: SCI-E journal, review times considered (`project/target-journals-jcr-2025.md`).
* Nine alignment suggestions with plan v3 were laid in the draft on 1 Dec; Sections 5.1, 5.2, 5.3, 5.4 and 7 still describe older plans or wait for results [project/manuscript-alignment-20261201.md].
* Results of the earlier study lines (F = 24, untuned and tuned) are not paper results (decision 2026-11-29).
* Literature and data: `project/literature-further-research-20261201.md`, `project/dataset-links-20261201.md`, `project/cordeau-bks-vidal2012-20261201.md`, `project/literature-zhou2025-takeaways.md`.

## 4. Browser application (repository VRP-Learn)

All 20 heuristics are to go into the browser application (author, 1 Dec). Today 9 JS twins exist (sisr, ta, rtr, grasp, msls, lns, aco, pso, rkrs; seven run with irace values); the 11 upgraded variants are decided to be ported (4-6 sessions, not started as of 25 Nov). Decisions: no batch benchmark mode, no asymmetric distances, English-only site, no experiment results on the pages. See the notes in the site repository, `notes/vrp-solver-*.md`.

## 5. Open decisions (author)

1. Confirm the stage chain after x2 (`f1 x3 x4`) and whether v2c is wanted [core/next-stages-package.md].
2. Large X instances (x3, x4): the tuning set has no instance above 513 customers, and alns-f and lns got worse above 500 customers in the earlier tuned study; extra alns-f `def` runs on x3 / x4 would cost about 5 % of a stage and give a paired check, not queued.
3. Time fidelity at large n: realized / planned time was 1.14 on the 32 largest X instances in the earlier tuned study (cause not established): check realized / planned per method first.
4. Analysis plan for f1 (Cordeau without reference values, test only, configuration fixed on X) to be agreed before the results are read.
5. plan-v3 ("no new irace for unchanged methods") against a possible "freeze the design, last irace for all methods" [core/x1-package.md].
6. Which `iter64` patch is the reference, and when the missing code goes into the repository.
7. Matheuristic: this study or a second paper; side lines in general [core/side-branches-status-20261201.md].
8. What happens with the other families of the 2026-11-19 plan (A, B, E, F, M, P, tai, Li, DIMACS, XML100, XL, Belgium): not part of the 167-instance study [project/manuscript-alignment-20261201.md].
