# Cluster plan: all 18 methods on one platform (decision 2026-11-22, 13:57 Kuwait); state 2026-11-25 08:30 Kuwait: all 18 runs are final, nothing is running on the cluster

Results, edge checks, elites, the repeats of de-f and ils-f and the cross-platform comparison: `irace-cluster-results.md` (source of truth for the cluster). Final values: `tuned-params-handoff.md`. `irace-results.md` is the record of the GitHub-era runs, the first passes and the decisions up to 2026-11-22; where it speaks about the cluster queue it is outdated. Raw results: `MicheleCedolin/VRP-Learn-core`, `tuning/results/` (latest commit 164e707).

## Decision

The author (2026-11-22 13:57 Kuwait): run every method on the institutional cluster, the ones that already finished on GitHub included, so that the paper reports one setup (Xeon E5-2698 v3 at 2.30 GHz, 16 slots per run, irace 4.5.1, E = 2000, F = 24, 28 training instances, seed 1) and no platform difference. The GitHub results stay in the repository (suffix `-github`) as a cross-platform consistency check only.

The author's aim from 2026-11-24 08:27: no parameter of a final run may sit at a bound that we set ourselves (only at code floors or natural bounds). On 2026-11-24 14:11 the author asked for generously wide ranges so that the last repeat would be the last.

## Cluster facts

* `qquota`: hard limit of 32 slots for user mc2061, i.e. two jobs of 16 slots at a time. The cluster is shared (other users' jobs, load 35-53 per 64-thread node); run times are budgeted by wall clock, so the load changes the iterations per run, not the duration of an irace run. Cluster clock EST = Kuwait - 8 h.
* Kit `~/vrp-irace-cluster` (on the cluster; the commands run from this directory): `cluster/{check,submit,collect,progress,edgecheck}.sh`, `cluster/rerun_wide.sh`, `cluster/rerun_ils.sh`, `cluster/rerun_de_gp.sh` (fourth and fifth pass; each adds the rows to `tuning/ranges.tsv`, verifies them, renames the old result directories and submits the jobs; backups `ranges.tsv.bak3`, `.bak4`, `.bak5`), `tuning/run_irace.sge` (no `--recover`; the wrapper `tuning/run_irace_recover.sge` was written on 2026-11-23 for the ig-f resume), `tuning/env.sh` (needed for python3). `cluster/progress.sh` estimates the end time from the first start of a run, so after a resume it is wrong; irace stops at 1989-1999 experiments when not enough budget is left for another race, which `progress.sh` shows as 99 %. The ranges of a run are read when the job starts; `params/<method>.txt` and `env.txt` `[ranges]` of the result directory are the authority on what was used.
* Measured per method (16 slots): 1 h 19 min (ga-f) to 2 h 40 min (ta), 15-30 core-hours (`irace-cluster-results.md`, section 2).

## Ranges used for the 18 final runs (`tuning/ranges.tsv` in the repository, commit 164e707 of 2026-11-25; 68 parameters of the 18 final `params/<method>.txt` checked against it, 0 mismatches)

Rows beyond the first proposals of the C++ table: ga-f mu i 4-60, lambda i 1-100, nclose i 2-20, divafter i,log 100-20000; ils-f pmin i 1-20, prange i 1-60, failfactor r,log 0.2-2000, alpha r,log 0.001-0.6; sa-f tfloor r,log 0.0002-0.2; ta th0 r,log 0.005-3; tabu-f beta0 r 0.2-2.5, betadiv r 2-10, tmin i 1-50, tspan i 0-50, h i 1-30, kmax i 3-60, divfactor r,log 0.1-10; pso w1 r 0.01-0.8; sisr lmax i 5-40; grasp alpha r,log 0.001-1; grasppr-f alpha r 0.01-0.5, elite i,log 4-1000, pevo r 0-1; brkga-f pop i 6-80; de-f np i,log 4-400, fmin r 0-0.8; vns-f kmax i 2-30. The C++ `methodParams` table is unchanged (sync requested in `irace-range-request.md`).

Code limits found on 2026-11-23/24 (no change possible in the tuning chat): ga-f `mu = max(4, mu)`, brkga-f `pop = max(6, pop)` and `nm = floor(pm x pop + 0.5)`, de-f `np = max(4, np)`, ils-f `pMin = max(1, pmin)`; natural bounds: tabu-f h >= 1 and tmin >= 1, de-f fmin and fspan >= 0 and cr <= 1, ils-f and grasp alpha is the candidate-list fraction (`rcl = max(1, ceil(alpha x candidates))`, size 1 below about 0.001), grasppr-f elite has no upper limit (the pool only grows by insertions), pevo <= 1.

## Queue (all finished)

| job | method | what ran | state |
|---|---|---|---|
| 154751-154768 | first jobs | 17 methods, first passes | finished 2026-11-22/23; ig-f 154768 died of a node memory error after 998 runs |
| 154815 | ig-f | resume from irace's saved state (04:03-05:50 EST) | finished; 47 aborted rows in `trlog.txt` |
| 154816-154821 | brkga-f, de-f, vns-f, ils-f, tabu-f, grasp | second pass with widened ranges (submitted 2026-11-23 13:10 Kuwait) | finished 2026-11-23 evening |
| 154834 | de-f | planned third pass (np 10-200, fmin 0-0.8); ran with the second-pass ranges (np 10-100, fmin 0.01-0.8) | finished 21:03 Kuwait; independent repeat (`de-f-wide2`) |
| 154835 | ils-f | planned third pass (prange 1-60); ran with the second-pass ranges (prange 1-30) | finished 23:35 Kuwait; independent repeat (`ils-f-wide2`) |
| 154838 | tabu-f | fourth pass (beta0 0.2-2.5, betadiv 2-10, tmin 1-50, divfactor r,log 0.1-10) | finished; **final** `tabu-f` (2.3 h) |
| 154839 | de-f | fourth pass (np 10-200, fmin 0-0.8) | finished; `de-f-wide3` (np 10 at our lower bound) |
| 154840 | ils-f | fourth pass (pmin 1-20, prange 1-60, failfactor r,log 0.2-60, alpha r,log 0.001-0.6) | finished; `ils-f-wide3` (failfactor at 90-92 % of the log range) |
| 154841 | grasppr-f | fourth pass (elite 4-60, pevo 0-1) | finished; `grasppr-f-wide1` (elite 80-86 %, pevo 87-92 %) |
| 154848 | ils-f | fifth pass (failfactor r,log 0.2-2000; other rows as in the fourth pass), started 13:03 Kuwait | finished (8883 s); **final** `ils-f` |
| 154849 | de-f | fifth pass (np i,log 4-400, fmin 0-0.8), started 14:19 | finished (about 6000 s); **final** `de-f` |
| 154850 | grasppr-f | fifth pass (elite i,log 4-1000, pevo 0-1), held on 154849, started about 15:45 | finished (5590 s); **final** `grasppr-f` |

Six archives were collected (2026-11-23 13:05 and 19:37; 2026-11-24 08:17, 12:17 and 14:08; 2026-11-25 07:50 Kuwait; sha256 in `irace-cluster-results.md`, section 1), and all results are in the repository.

## What happened to the third pass

The third-pass rows were not in the cluster `tuning/ranges.tsv` when jobs 154834 and 154835 started (`params/*.txt` and `env.txt` of `de-f-wide2` and `ils-f-wide2` show the second-pass ranges). The submission was confirmed in the tuning chat at 19:41 without checking the rows; for the fourth and fifth pass every submission script verified the rows and the author checked `env.txt` after the start. The two runs are independent repeats of the second pass and are kept as the reproducibility evidence for the paper.

## Fourth and fifth pass (2026-11-24 to 25): results

A stricter edge scan on 2026-11-24 (within 15 % of an own bound, or all elites in the same 20 % end) selected four methods; the ranges of the fourth pass are in the queue table. Outcome of the fourth pass: **tabu-f is final** (betadiv 7.06 is interior of 2-10); de-f (np 10 at our lower bound 10 in all four elites, so the code floor 4 was opened), grasppr-f (elite 49 at 80-86 % of 4-60; pevo 0.92 at 87-92 % of 0-1) and ils-f (failfactor 37.8 at 90-92 % of the log range 0.2-60; alpha 0.0013 at the RCL=1 limit) still sat at own bounds. The author approved the fifth pass for ils-f at 12:19 (failfactor up to 2000, where about 97 % of the runs never restart) and asked at 14:11 for generous ranges for the rest (de-f np 4-400 log, grasppr-f elite 4-1000 log). Outcome of the fifth pass: no parameter at a bound that we set in any of the three; final values `de-f np=10 cr=0.8071 fmin=0.0252 fspan=0.1152`, `grasppr-f alpha=0.2399 elite=64 pevo=0.4866`, `ils-f pmin=2 prange=47 failfactor=12.67 alpha=0.0011`, `tabu-f beta0=0.596 betadiv=7.0622 tmin=12 tspan=40 h=12 kmax=21 divfactor=3.148`. Judgments recorded in `irace-cluster-results.md`, section 3: ils-f pmin is bimodal (2 against 18-20) but pmin + prange - 1 is 48, 48, 51, 38, so the perturbation upper end is stable; de-f np 10 is a genuine choice (selected independently in the fourth and the fifth pass, 20 % of the log range); ils-f alpha 0.0011 is the natural RCL=1 bound; tabu-f tspan 40 sits at 78-88 % of 0-50 in all four elites (borderline by a weaker criterion; the 10 % and 15 % rules are met).

Not rerun (1.5-2.4 times away from their bounds, or confirmed by another run): aco rho (0.27 against the upper bound 0.5), sisr alpha (2.4 times above its lower bound) and t0 (1.26 against 2), ig-f temp (0.21 against 0.5; the GitHub run found 0.17), pso vmax and c2 (elites spread over both ends), tabu-f tspan (0-150 would settle it). An optional pass with these ranges takes about 5 h; the author decides.

## Open items

* Decision of the author: optional extra pass (list above); not required by the data.
* Commit 6bbee1f (ga-f lambda row) has the author "Claude" instead of MicheleCedolin; fixing it needs a force push, which the permission check blocked; awaiting the author's decision.
* Repository naming: `ga-f-wide1` is the first cluster ga-f run (its cluster name is `ga-f-narrow`); renaming it to `ga-f-narrow` would match the other first passes (optional, `git mv`). All other directory names equal the cluster names.
* Manuscript (Docs artifact, Section 5.3): irace section and the parameter range and value table (68 rows) are written; the status of the open suggestion cards is tracked in `manuscript-status.md`.
* Next: the main study with the tuned values in the coding chat (`tuned-params-handoff.md`), record the realized time; tuned-vs-default on the 139 test instances; stale documents to update: `irace-results.md`, `irace-plan.md`, `manuscript-status.md`.

## GitHub side (finished; nothing runs on GitHub)

* Harvested and committed as a cross-check: ils-f rerun (44983789717), tabu-f wide (44978293053), grasppr-f (45004144308), scatter-f (45000715502), ig-f (44972960438), plus the earlier ta, sa-f, rtr, grasp results. Duplicates cancelled: vns-f (45017902856), aco (45035207498), de-f (45040927480), no results.
* Repository naming: `grasp-github`, `grasppr-f-github`, `ils-f-github`, `ig-f-github`, `rtr-github`, `sa-f-github`, `scatter-f-github`, `ta-github`, `tabu-f-github` and the GitHub first passes `ils-f-github-narrow`, `ils-f-github-wide1`, `sa-f-github-narrow`, `ta-github-narrow`, `tabu-f-github-narrow`.

## For the paper (Section 5.3)

One platform for all 18 methods (cluster node, 16 slots, Xeon E5-2698 v3, shared, variable load); realized time / planned time per method from `trlog.txt` (table in `irace-cluster-results.md`); the same budget in planned wall time, not in iterations; ranges widened after the first pass for ils-f, sa-f, ta, tabu-f, ga-f, pso, sisr, grasp, grasppr-f, brkga-f, de-f, vns-f, and in a fourth and fifth pass until no optimum sat at a bound that we had set (ils-f failfactor up to 2000, de-f np 4-400, grasppr-f elite up to 1000, tabu-f betadiv up to 10); bounds that cannot be moved (ga-f mu, brkga-f pop and pm, de-f np floor, cr, fmin, fspan, tabu-f h and tmin, ils-f pmin and alpha); tabu-f timed out in 10 of 2000 tuning runs and runs at 1.16 of the planned time; one ig-f job died of a node memory error and was resumed from irace's saved state (47 aborted rows excluded); de-f and ils-f were run several times (same ranges twice, then wider ranges): the small scale factor of de-f and the large perturbation of ils-f are reproducible, the de-f population and the ils-f restart parameters are not (weakly identified at this budget); the GitHub results as a consistency check on a different CPU generation (summary in `irace-cluster-results.md`, section 5).
