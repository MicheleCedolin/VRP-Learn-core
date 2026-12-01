# irace tuning results (F=24, E=2000, 28 training instances, seed 1; GitHub-hosted runners and the author's institutional cluster)

Current state of the full tuning (this file is the source of truth for finished methods; `irace-plan.md` has decisions, pipeline and caveats; `irace-range-request.md` the range decision; `tuned-params-handoff.md` the final values for the study; `irace-cluster-plan.md` the cluster queue). Raw results of every finished run are committed in `MicheleCedolin/VRP-Learn-core` under `tuning/results/<method>/` (final_elites.tsv, best_config.txt, scenario.txt, env.txt, irace.log, irace.Rdata, trlog.txt, params/). Logs and artifacts on GitHub are deleted after 90 days at the latest; the repository copy is the record. For the cluster results (commit 03827ed) the cluster user name was replaced by `~` in `scenario.txt` and `irace.log` and `irace.Rdata` was not kept.

## Current state (2026-11-22, 19:40 Kuwait)

* **First pass (narrow ranges) finished** for ils-f, sa-f, ta, rtr, tabu-f (sections below). In five of six methods (ga-f pilot, ils-f, sa-f, ta, tabu-f) an elite sat at or near a range edge; rtr did not. On the author's instruction (2026-11-21 17:00 Kuwait) the queue was stopped (vns-f run 44908268590 cancelled after about 2 h 40 min, no results) and the ranges were widened.
* **Wide-range pass.** Ranges are applied by `tuning/ranges.tsv` (read by `run_irace.sh` in every stage; the C++ table `methodParams` is unchanged, so `params/table.txt` in a result directory shows the old C++ ranges and `params/<method>.txt` the ranges actually used; sync requested from the coding chat, see `irace-range-request.md`). Commit 2f26430 (first-pass results of ils-f, sa-f, ta, tabu-f moved to `tuning/results/<method>-narrow/`). Tested before the start: 180 runs at all-lower / all-upper / mixed / random points of the new ranges: all feasible, no crash.
* **GitHub chains: finished, nothing runs on GitHub any more** (2026-11-22 15:55 UTC; free plan; each chain used one 4 vCPU runner at a time; about 6-8 h per method):

| chain | methods in order | done (harvested) | duplicates cancelled |
|---|---|---|---|
| A | ils-f, tabu-f, vns-f, lns, brkga-f | ils-f (44942512818, pmin 1-4, superseded by chain D), tabu-f (44978293053, finished 11:33 UTC, commit 5272c83) | vns-f (run 45017902856, started 11:33 UTC, cancelled 12:25 UTC; duplicate of cluster job 154755; no results harvested) |
| B | sa-f, grasp, grasppr-f, aco | sa-f (44942520375), grasp (44974810559, commit aa88b47; alpha at the lower edge), grasppr-f (45004144308, finished 14:52 UTC, commit c13b324; elite at the upper edge) | aco (run 45035207498, started 14:52 UTC, cancelled 15:31 UTC; duplicate of cluster job 154753) |
| C | ta, ig-f, scatter-f, de-f | ta (44942527278), ig-f (44972960438, commit ea63dbd), scatter-f (45000715502, finished 15:55 UTC, commit d02b27b; no edge) | de-f (run 45040927480, started 15:55 UTC, cancelled about 16:31 UTC; duplicate of cluster job 154754) |
| D | ils-f (rerun, pmin 1-10) | ils-f (44983789717, finished 11:24 UTC, commit 394687c) | – |

* **Cluster (Grid Engine, user's institutional HPC; decision of the author 2026-11-22 08:26 Kuwait).** Same protocol (E = 2000, F = 24, 28 training instances, seed 1, irace 4.5.1). Kit `vrp-irace-cluster-6883fe0.tar.gz` (static builds of commit 6883fe0, `tuning/` scripts, `cluster/{check,submit,collect}.sh`; later also `cluster/progress.sh` and `cluster/edgecheck.sh`); irace environment from the author's micromamba (`~/micromamba_root/envs/irace`, from the LLRP project; python added); CPU Intel Xeon E5-2698 v3 @ 2.30 GHz (64 threads per node, shared; 16 slots per job). About 4-5 times faster per method than a GitHub runner.
  * **Finished and committed (03827ed; archive sha256 a52d8dd2...614c): alns-f, ga-f first run, pso, sisr** (sections below). Edge check: alns-f no edge; ga-f lambda at the lower bound (rerun); pso w1 at the lower edge; sisr lmax at the upper edge. The first ga-f run used the wide ranges of `ranges.tsv` (mu 4-60, lambda 4-100, nclose 2-20, divafter 100-20000) and is stored as `tuning/results/ga-f-wide1/` (it was called `ga-f-narrow` on the cluster, which is a misnomer: the narrow first pass of ga-f was only the GitHub pilot). The author's own run of `cluster/edgecheck.sh` on the cluster (14:46 Kuwait) reproduced the positions in the sections below exactly.
  * **Decision (author, 2026-11-22 12:24 Kuwait): rerun ga-f with lambda 1-100** (no `--pilot`; the time-budget deviation is reported in the paper). `tuning/ranges.tsv`: ga-f lambda i 1 100 (commit 6bbee1f; its author is recorded as "Claude" because of the git configuration of the session; rewriting it needs a force push that was blocked, so it awaits the author's decision).
  * **Decision (author, 2026-11-22 13:57 Kuwait): all 18 methods are run on the cluster**, the ones finished on GitHub included, so that the paper has one setup; the widenings of pso w1 (0.01-0.8), sisr lmax (5-40), grasp alpha (0.01-0.6) and grasppr-f alpha (0.01-0.5) are applied in the cluster copy of `ranges.tsv` only (not committed yet). Queue: `irace-cluster-plan.md` (17 jobs, 154751-154768, two chains of 16 slots; the quota is 32 slots). End of the whole queue estimated 2026-11-23 about 05:20 Kuwait (progress script at 14:44; range 05:00-08:00). GitHub results of the same methods stay as a cross-platform check only (renamed `<method>-github` when the cluster result arrives). **The grasppr-f GitHub result shows that the grasppr-f.alpha widening was not needed (alpha 0.376 inside 0.05-0.5) and that `elite` sits at its upper bound 20 (see below); a change of the cluster ranges for grasppr-f is proposed (pending the author's go).**
  * Paper: say that the methods were tuned on the cluster (16 slots, Xeon E5-2698 v3, a 2014 CPU, shared, variable load) and that GitHub-hosted 4 vCPU runners with recent AMD EPYC / Intel Xeon CPUs (CPU models in `env.txt`) served as a consistency check; the budget is equal in planned wall time, not in iterations, so the iterations per run of the same method differ between platforms.
* **Realized time / planned time.** Definition (fixed here for the paper): sum of the solver seconds (column 9 of `trlog.txt`) of the runs with status ok over the sum of the planned seconds, where planned = (timeout - 30) / 3 and the timeout is the last column (hard limit 3 x planned + 30 s; planned = F x n / 100). `cluster/edgecheck.sh` prints it. Values: ga-f (cluster, first run) 0.51, pso 0.84, sisr 0.89, alns-f 0.90, grasppr-f 0.93, ig-f 0.96, ta 0.96, rtr 0.98, grasp 0.99, sa-f 1.00, ils-f first pass 1.08, scatter-f 1.10, ils-f wide1 1.11, ils-f rerun 1.12, tabu-f first pass 1.06, **tabu-f wide 1.18** (the best configuration 1.26 on average, one run 2.37; maximum run of the method 3.35). The conversion of planned time to iterations in the target runner is the cause (coding chat, `time-budget-fix.md`); decision of the author: no `--pilot` for the tuning, report the ratios in the paper (table from `trlog.txt` when all runs are in). Consequences to state: ga-f was tuned at about half the planned time and is evaluated in the main study at the full time, so its tuned-vs-default gain is, if anything, understated; for ils-f, scatter-f and tabu-f the opposite holds: the tuned configurations got more solver time than planned (tabu-f best 1.26), so part of a tuned-vs-default gain may be extra time (a possible bias in favour of configurations that overshoot; check the realized times of default and tuned runs in the main study). (An earlier version of this file gave 0.96 for both ils-f runs; that used the wrong columns and is corrected.)
* **Decision taken (author, 2026-11-22 07:08 Kuwait: "run ils-f"):** all four elites of the first wide ils-f run had pmin = 4, the upper bound of the pmin range (1-4); `tuning/ranges.tsv` has pmin 1-10 (commit 6883fe0) and ils-f was rerun from scratch (chain D). The first wide result is kept in `tuning/results/ils-f-wide1/` (commit 8056b5c); the rerun is in `tuning/results/ils-f/` (commit 394687c): all four elites have pmin = 9 (see the section below).
* A finished GitHub run has to be harvested (`tuning/harvest.sh RUN_ID METHOD`, commit `tuning/results/METHOD` as MicheleCedolin without a Claude trailer, with `git -c user.name=MicheleCedolin -c user.email=81178904+MicheleCedolin@users.noreply.github.com commit`) and a section added here; for the cluster results the same follows from the uploaded archive.
* Stop rule (commit c8b17fa): the stage watchdog scales the needed time by the budget ratio of the next iteration; no lost iterations since. A short extra last stage that only writes the final output is normal and harmless.
* Scheduled follow-ups that mention run 44750865625 or "vns-f 44908268590" are stale (deleting them was denied by the permission check).

## Wide-range pass: results

Edge-check rule: an elite counts as "at an edge" if it lies within about 10 % of the range (log range for log scales) of a bound. Training-set results only (28 instances, 106-513 customers); no test-set comparison yet.

### ils-f (wide range 1, pmin 1-4; superseded by the rerun with pmin 1-10)

Run 44942512818 (commit 8056b5c; files in `tuning/results/ils-f-wide1/`), 2026-11-21 19:44 to 2026-11-22 02:55 UTC (7 h 11 min, 2 stages). Ranges used: prange i (1, 12) instead of (1, 6); failfactor r,log (1, 60) instead of r (1, 20); alpha r (0.01, 0.6) instead of (0.05, 0.6); pmin i (1, 4) unchanged; defaults 2, 3, 5, 0.3.

* Stage 1: 3 h 29 min (Intel Xeon 6975P-C), iterations 1-2 (498 and 494 experiments; 95 and 113 min), stopped by the rule (next iteration needs about 132 min, 111 left). Stage 2: 3 h 38 min (AMD EPYC 7763), iterations 3-4 (500 and 508 experiments; 110 and 108 min); irace: "Stopped because budget is exhausted" at 2000 of 2000 experiments. No lost iteration.
* Runs: trlog.txt has 2000 runs, all ok, no duplicates, no alarms. Mean 48.3 s per run, 43,079 iterations per run (first pass 66,976: the tuned configurations perturb more, so one iteration costs more), 26.8 core-hours.
* Final elites (four; rank sums 187, 195, 206, 208.5):

| ID | pmin | prange | failfactor | alpha | parent |
|---|---|---|---|---|---|
| 261 | 4 | 10 | 22.9328 | 0.1197 | 64 |
| 192 | 4 | 9 | 45.6575 | 0.2309 | 31 |
| 262 | 4 | 5 | 14.7232 | 0.0527 | 196 |
| 61 | 4 | 6 | 13.6253 | 0.0534 | none |

* Best: `--param pmin=4 --param prange=10 --param failfactor=22.9328 --param alpha=0.1197`.
* Edge check: **pmin = 4 in all four elites, the upper bound of its range (1-4): at an edge** (this range was not widened because the first pass had pmin = 2). prange 10 and 9 (82 % and 73 % of 1-12; the other two elites 5 and 6), failfactor 22.9 (77 % of the log range) with the second elite at 45.7 (93 %, within 10 % of the upper bound 60), alpha 0.12 (19 % of the range) with the third and fourth elites at 0.053 (7 % above the lower bound 0.01). So prange, failfactor and alpha are no longer clear edge cases; the elites differ more among themselves than in the first pass and agree only on pmin.
* Reading: compared with the first pass (pmin 2, prange 6, failfactor 17.0, alpha 0.089) the best configuration perturbs harder: pmin 4 and prange 10 give 4 to 13 perturbation moves instead of 2 to 7 (pmin + U{0..prange-1}). Followed by the rerun with pmin 1-10 (next section).

### ils-f (rerun, pmin 1-10; GitHub)

Run 44983789717 (commit 394687c; files in `tuning/results/ils-f/`), 2026-11-22 04:09 to 11:24 UTC (7 h 15 min, 2 stages; s3 and s4 skipped; runner AMD EPYC 9V74, 4 vCPU). Ranges used: pmin i (1, 10) instead of (1, 4); prange i (1, 12); failfactor r,log (1, 60); alpha r (0.01, 0.6); defaults 2, 3, 5, 0.3.

* Stage 1: 04:09-07:49 UTC (3 h 40 min), iterations 1-2 (498 and 494 experiments; 100 and 117 min). Stage 2: 07:49-11:24 UTC (3 h 35 min), iterations 3-4 (500 and 508 experiments; 109 and 104 min); irace: "Stopped because budget is exhausted" at 2000 of 2000 experiments. No lost iteration.
* Runs: trlog.txt has 2000 runs, all ok, 2000 distinct (configuration, instance, seed) keys, no alarms file. Mean 48.6 s per run, 31,074 iterations per run (wide1 43,079; first pass 66,976: one iteration costs more the more perturbation moves it makes), 27.0 core-hours; solver / planned 1.12.
* Final elites (four; rank sums 187.5, 192, 199.5, 210.5):

| ID | pmin | prange | failfactor | alpha | parent |
|---|---|---|---|---|---|
| 193 | 9 | 6 | 14.0152 | 0.0888 | 61 |
| 247 | 9 | 5 | 16.0563 | 0.0296 | 200 |
| 200 | 9 | 5 | 16.4086 | 0.0193 | 61 |
| 219 | 9 | 6 | 14.7294 | 0.0638 | 193 |

* Best: `--param pmin=9 --param prange=6 --param failfactor=14.0152 --param alpha=0.0888`.
* Edge check (positions in the range): **pmin = 9 in all four elites, 89 % of 1-10**: by the 10 % rule just outside the edge zone (it starts at 9.1), but all four sit one step below the bound and pmin rose with every widening (2, 4, 9): a borderline edge case. **alpha at the lower edge in three of four elites** (0.0296, 0.0193, 0.0638 at 3 %, 2 % and 9 % of 0.01-0.6; the best 0.0888 at 13 %). prange 5-6 (36-45 % of 1-12) and failfactor 14.0-16.4 (64-68 % of the log range 1-60) are inside.
* Reading: the elites form one cluster (more agreement than in wide1). The perturbation is stronger again: mean number of moves pmin + (prange - 1)/2 is 11-11.5 (best 11.5) against 8.5 for the best of wide1, 4.5 for the first pass and 3 for the default; the maximum is 13-14 moves (best 14; wide1 best 13). prange fell from 10 to 5-6 while pmin rose, i.e. the elites trade the two parameters and avoid weak perturbations (at least 9 moves) rather than lengthening the spread. The mean strength is not capped by a range (pmin 9 with prange 12 would allow up to 20 moves); the cap acts on the minimum (pmin 10) and on the lower end of alpha (restart construction nearly greedy; 0 would be fully greedy). failfactor is three times the default (5), the same region as in the first pass (17.0) and wide1 (13.6-22.9).
* Proposal (no change made; needs the author's go): for the cluster run of ils-f (job 154766, queued, not started; no extra compute because it is queued anyway) widen pmin to 1-20 and alpha to 0.001-0.6 in the cluster copy of `ranges.tsv` before the job starts (expected 2026-11-23 01:00-04:00 Kuwait); the GitHub result then remains the cross-check with the narrower range. If the author prefers one setup without further widening, 154766 runs with 1-10 as queued.

### tabu-f (wide range; GitHub)

Run 44978293053 (commit 5272c83; files in `tuning/results/tabu-f/`), 2026-11-22 02:55 to 11:33 UTC (8 h 38 min, 3 stages: 02:55-06:31, 06:31-10:45, 10:45-11:33; s4 skipped; runner AMD EPYC 7763 in `env.txt`, others vary). Ranges used: beta0 r (0.5, 2.5) instead of (1, 2.5); tmin i (2, 50) instead of (2, 15); tspan i (0, 50) instead of (0, 15); h i (1, 30) instead of (5, 30); betadiv r (2, 5), kmax i (10, 60), divfactor r,log (0.5, 10) unchanged; defaults 1.5, 3, 5, 5, 10, 40, 2.

* irace: 5 iterations (498, 430, 368, 547, 147 experiments; 102, 109, 84, 170, 46 min), stopped with "not enough budget left to race more than the minimum (4)" at 1990 of 2000 experiments. No lost iteration.
* Runs: trlog.txt has 2000 runs, 2000 distinct keys, no alarms file; **1998 ok and 2 timeouts**: configurations 224 and 247 on X-n513-k21 (the 399 s limit = 3 x planned + 30 s was hit); both configurations ran normally on four other instances each and neither became an elite. Mean 57.2 s solver time per ok run (first pass 48.9), 55,375 iterations (63,080), 31.7 core-hours (27.2); **solver / planned 1.18** (first pass 1.06); the best configuration 198 ran 1.26 times its planned time on average (maximum run 2.37), elite 261 1.35 (maximum 2.43), elite 276 1.10.
* Final elites (four; rank sums 57.5, 70, 72, 72.5):

| ID | beta0 | betadiv | tmin | tspan | h | kmax | divfactor | parent |
|---|---|---|---|---|---|---|---|---|
| 198 | 0.9995 | 3.4741 | 17 | 7 | 5 | 21 | 0.7001 | 129 |
| 230 | 0.9489 | 3.2562 | 18 | 7 | 4 | 22 | 0.8598 | 198 |
| 276 | 1.007 | 3.2804 | 14 | 5 | 3 | 22 | 0.8386 | 230 |
| 261 | 0.896 | 2.9307 | 15 | 9 | 5 | 29 | 0.9385 | 129 |

* Best: `--param beta0=0.9995 --param betadiv=3.4741 --param tmin=17 --param tspan=7 --param h=5 --param kmax=21 --param divfactor=0.7001`.
* Edge check (`cluster/edgecheck.sh` rule): **no parameter has the best or half of the elites within 10 % of a bound.** Positions: beta0 20-25 % of 0.5-2.5; betadiv 31-49 %; tmin 25-33 % of 2-50; tspan 10-18 % of 0-50 (one elite at 10 %); h 7-14 % of 1-30 (one elite at 7 %, one at 10 %); kmax 22-38 %; divfactor 11-21 % of the log range 0.5-10 (best 11 %, borderline). Lower bounds of tspan (0) and h (1) are natural bounds (no random tenure spread; penalty update every iteration), divfactor 0.5 is not. No widening is proposed.
* Reading: compared with the first pass (beta0 1.23, tmin 14, tspan 13, h 6, kmax 30, divfactor 1.59): the widening of beta0 (below the old bound 1) and of h (below the old bound 5) was needed (beta0 0.90-1.01 in all elites, h 3-5 in three elites below or at the old bound), while the widening of tmin and tspan to 50 was not: the mean tenure tmin + tspan/2 is about 20.5 for the best (first pass 20.5, default 7.5), elites 16.5-21.5, with a narrower spread (tspan 5-9 instead of 13); the first-pass elites were against the old bound 15 only because tmin and tspan traded against each other. kmax is lower (21-29 against 30-32), divfactor lower (0.70-0.94 against 0.99-1.82), betadiv about the default. The elites are less tied than in the first pass (rank sums 57.5 to 72.5: the best is clearly ahead).
* Caution: the tuned tabu-f runs 18 % over its planned time (best 26 %), more than the first pass; see the paragraph on realized time above. Two timeouts (0.1 %) are reported in the paper as part of the tuning log.

### grasppr-f (first tuning; ranges of the C++ table, no widening; GitHub)

Run 45004144308 (commit c13b324; files in `tuning/results/grasppr-f/`), 2026-11-22 08:43 to 14:52 UTC (6 h 09 min, 2 stages: 08:43-12:45 and 12:45-14:52; s3 and s4 skipped; runner AMD EPYC 7763, 4 vCPU). Ranges used: alpha r (0.05, 0.5) ("skip probability of the randomised savings"), elite i (4, 20) (elite pool size), pevo r (0, 0.5) (probability of an elite-elite relinking); defaults 0.2, 10, 0.1.

* irace: 4 iterations (666, 661, 553, 113 experiments; 110, 128, 102, 22 min), stopped with "not enough budget left to race more than the minimum (3)" at 1993 of 2000 experiments. No lost iteration.
* Runs: trlog.txt has 2000 runs, all ok, 2000 distinct keys, no alarms file. Mean 40.6 s solver time per run, 5,636 iterations per run (one iteration = one construction or one elite pair), 22.6 core-hours; solver / planned 0.93 (best configuration 0.76 on average, maximum run 0.98).
* Final elites (three; rank sums 35, 35.5, 39):

| ID | alpha | elite | pevo | parent |
|---|---|---|---|---|
| 288 | 0.376 | 20 | 0.2181 | 77 |
| 244 | 0.3858 | 20 | 0.253 | 77 |
| 134 | 0.4227 | 15 | 0.2088 | 36 |

* Best: `--param alpha=0.376 --param elite=20 --param pevo=0.2181`.
* Edge check: **elite at the upper edge** (20 and 20 of 4-20 in two of three elites, the best included, 100 %; the third has 15 at 69 %). alpha 0.376-0.423 at 72-83 % of 0.05-0.5 and pevo 0.21-0.25 at 42-51 % of 0-0.5 are inside; the three elites agree.
* Reading: a larger elite pool (20 against the default 10), more skipping in the randomised savings (alpha 0.38 against 0.2, i.e. more diversified construction), and about twice the default probability of elite-elite relinking (0.22 against 0.1). Unlike grasp.alpha (lower edge, 0.084), grasppr-f.alpha moved up: **the widening of alpha to 0.01 on the cluster (by analogy with grasp, decided before this result) is not needed**; the two alphas are different quantities, do not transfer.
* Proposal (no change made; needs the author's go, before the cluster job 154764 starts: chain 2, after pso, expected about 21:00-23:00 Kuwait): in the cluster copy of `ranges.tsv` set grasppr-f alpha back to the table range (0.05-0.5) and widen elite to 4-60 (type i); 60 leaves room for an optimum at 30-40. No extra compute (the job is queued anyway).

### scatter-f (first tuning; ranges of the C++ table, no widening; GitHub)

Run 45000715502 (commit d02b27b; files in `tuning/results/scatter-f/`), 2026-11-22 07:59 to 15:55 UTC (7 h 56 min, 3 stages: 07:59-10:32, 10:32-15:24, 15:24-15:55; s4 skipped; runner Intel Xeon Platinum 8573C in `env.txt`). Ranges used: b i (6, 20) (reference set size), bdiv i (2, 8) (members replaced at regeneration); defaults 10 and 4.

* irace: 5 iterations (651, 585, 716, 35, 13 experiments; 149, 125, 167, 18, 12 min), "Stopped because budget is exhausted" at 2000 of 2000 experiments. No lost iteration.
* Runs: trlog.txt has 2000 runs, all ok, 2000 distinct keys, no alarms file. Mean 51.4 s solver time per run, 34,942 iterations per run, 28.5 core-hours; **solver / planned 1.10** (the three elites 1.11, 1.11, 1.17 on average; maximum run 1.89).
* Final elites (three; rank sums 26, 32, 33):

| ID | b | bdiv | parent |
|---|---|---|---|
| 170 | 13 | 7 | 20 |
| 102 | 17 | 6 | 81 |
| 188 | 12 | 4 | 159 |

* Best: `--param b=13 --param bdiv=7`.
* Edge check: **no edge** (b 13, 17, 12 at 50 %, 79 %, 43 % of 6-20; bdiv 7, 6, 4 at 83 %, 67 %, 33 % of 2-8). The best has bdiv at 83 % (the 10 % zone starts at 90 %), i.e. 7 of at most 8 replaced members; one step from the bound, a mild upper trend, not an edge case under the rule. No widening is proposed.
* Reading: a somewhat larger reference set than the default (13 against 10), and a strong regeneration (7 of 13 members replaced against 4 of 10). The elites are spread (b 12-17, bdiv 4-7): flat response; the best leads by 6 rank-sum points. The tuned runs use 10 % more solver time than planned (see the paragraph on realized time).

### ta (wide range)

Run 44942527278 (commit 1c93767), 2026-11-21 19:44 to 2026-11-22 01:45 UTC (6 h 01 min, 3 stages). Range used: th0 r,log (0.005, 3) instead of (0.005, 0.3); default 0.05.

* Stage 1: 2 h 42 min (AMD EPYC 7763), iteration 1 (936 experiments); stage 2: 3 h 15 min (Intel Xeon 6973P-C), iteration 2 (1058 experiments); stage 3: 2 min (AMD EPYC 9V74) writing the final output. irace stopped with "not enough budget left to race more than the minimum (2)" at 1994 of 2000 experiments. No lost iteration.
* Runs: trlog.txt has 2000 runs, all ok, no duplicates, no alarms. Mean 40.2 s per run, 138.7 M iterations per run, 22.3 core-hours.
* Final elites (two; rank sums 25.5 and 27):

| ID | th0 | parent |
|---|---|---|
| 177 | 0.586 | 41 |
| 174 | 0.5649 | 41 |

* Best: `--param th0=0.586`.
* Reading: **inside the range now** (0.586 of 0.005-3: about 75 % of the log range; upper bound 3 is five times higher). First pass (narrow) found 0.2976 at the upper bound 0.3, so the optimum was beyond it: about twice as high, and about twelve times the default (0.05). Both elites agree. The widening was needed and sufficient for ta.

### sa-f (wide range)

Run 44942520375 (commit d115f91), 2026-11-21 19:44 to 2026-11-22 02:10 UTC (6 h 26 min, 2 stages). Range used: tfloor r,log (0.0002, 0.2) instead of (0.0002, 0.02); resetfactor r,log (2, 100) unchanged; defaults 0.002 and 20.

* Stage 1: 4 h 08 min (AMD EPYC 7763), iterations 1-2 (625 and 682 experiments); stage 2: 2 h 15 min (AMD EPYC 9V74), iteration 3 (691 experiments); irace stopped with "not enough budget ... minimum (3)" at 1998 of 2000 experiments. No lost iteration.
* Runs: trlog.txt has 2000 runs, all ok, no duplicates, no alarms. Mean 42.9 s per run, 137.5 M iterations per run, 23.8 core-hours.
* Final elites (two; rank sums 13.5 and 13.5):

| ID | resetfactor | tfloor | parent |
|---|---|---|---|
| 163 | 10.2227 | 0.0308 | 108 |
| 217 | 9.8476 | 0.0324 | 163 |

* Best: `--param resetfactor=10.2227 --param tfloor=0.0308`.
* Reading: **inside the ranges** (tfloor 0.0308 is at about 73 % of the log range, upper bound 0.2 is six times higher; resetfactor 10.2 at about 42 %). Compared with the first pass (resetfactor 6.0, tfloor 0.018 near the old upper bound 0.02) tfloor moved up by about 70 %, resetfactor from 6 to 10 (default 20); the second elite agrees. tfloor is fifteen times the default.

### ig-f (first tuning; ranges of the C++ table, no widening)

Run 44972960438 (commit ea63dbd; files in `tuning/results/ig-f/`), 2026-11-22 01:45 to 07:59 UTC (6 h 14 min, 2 stages; s3 and s4 skipped). Ranges used: frac r (0.02, 0.3), temp r,log (0.001, 0.5); defaults 0.1 and 0.05.

* Stage 1: about 4 h 06 min (AMD EPYC 9V45), iterations 1-2 (666 and 661 experiments; 108 and 134 min), stopped by the rule. Stage 2: about 2 h 08 min (Intel Xeon 6975P-C), iteration 3 (667 experiments; 124 min) and a short last iteration; irace stopped with "not enough budget left to race more than the minimum (3)" at 1994 of 2000 experiments. No lost iteration.
* Runs: trlog.txt has 2000 runs, all ok, no duplicates, no alarms. Mean 43.5 s per run (41.5 s in the solver), 68,083 iterations per run, 24.2 core-hours.
* Final elites (three; rank sums 25.5, 28, 28):

| ID | frac | temp | parent |
|---|---|---|---|
| 284 | 0.0972 | 0.1688 | 112 |
| 112 | 0.0965 | 0.1683 | 38 |
| 245 | 0.09 | 0.1805 | 173 |

* Best: `--param frac=0.0972 --param temp=0.1688`.
* Edge check: **inside both ranges.** frac 0.097 is at 27.6 % of 0.02-0.3 (the other elites 27.3 % and 25.0 %); temp 0.169 is at 82.5 % of the log range 0.001-0.5 (the other elites 82.5 % and 83.6 %), about 17 % of the log range below the upper bound 0.5. No widening is proposed.
* Reading: frac stays at its default (0.1), only temp moved, to 3.4 times the default (0.05). The three elites agree closely.

### grasp (first tuning; range of the C++ table, no widening)

Run 44974810559 (commit aa88b47; files in `tuning/results/grasp/`), 2026-11-22 02:10 to 08:43 UTC (6 h 33 min; stage 1 02:10-05:07, stage 2 05:07-08:35, stage 3 08:35-08:43 writing the final output; GitHub runner Intel Xeon Platinum 8370C, 4 vCPU). Range used: alpha r (0.05, 0.6); default 0.2.

* irace stopped with "not enough budget left to race more than the minimum (2)" at 1999 of 2000 experiments (4 iterations, 3 stages). Runs: trlog.txt has 1999 runs, all ok, no alarms. Mean 45.4 s per run (43.4 s in the solver; solver time / planned about 0.99), 5,988 iterations per run (one iteration = one construction plus descent), about 25.2 core-hours.
* Final elites (two; rank sums 17.5 each):

| ID | alpha | parent |
|---|---|---|
| 271 | 0.084 | 120 |
| 310 | 0.0845 | 197 |

* Best: `--param alpha=0.084`.
* Edge check: **both elites at the lower edge.** 0.084 is at 6.2 % of the linear range 0.05-0.6 (the 10 % zone ends at 0.105), against a default of 0.2 (best = 0.42 times the default); the response is probably still falling towards smaller alpha. The two elites agree.
* Proposal (accepted as part of the cluster decision of 13:57 Kuwait): lower bound to 0.01 (as for ils-f.alpha) and rerun grasp from scratch on the cluster (job 154758), about 2.3 h with 16 slots. (For grasppr-f the analogous widening turned out unnecessary, see above.)

### Cluster results (2026-11-22; commit 03827ed; archive from `cluster/collect.sh`, sha256 a52d8dd268974e5d75acba2126c3e3566c702fe86dfbd539a434f186ac18614c)

All four runs on compute-0-1 or compute-0-5 (Intel Xeon E5-2698 v3 @ 2.30 GHz, 64 threads, 125 GB, shared), 16 slots, started 2026-11-22 01:46 EST (alns-f, ga-f) and 03:08 / 04:01 EST (sisr, pso) (EST = Kuwait - 8 h). Per run 2000 runs, all ok, no alarms, no duplicates.

| method | wall (irace) | iterations of irace | experiments used | stop message | mean wall / solver per run | iterations per run | solver / planned | core-hours |
|---|---|---|---|---|---|---|---|---|
| alns-f | 2 h 14 min | 7 | 1995 | not enough budget ... minimum (5) | 43.6 / 41.6 s | 305,079 | 0.90 | 24.2 |
| ga-f (wide1) | 1 h 22 min | 6 | 1997 | minimum (4) | 27.1 / 25.0 s | 2,856 | 0.51 | 15.1 |
| pso | 1 h 31 min | 4 | 2000 | budget exhausted | 38.8 / 36.6 s | 40,240 | 0.84 | 21.5 |
| sisr | 1 h 47 min | 5 | 1997 | minimum (4) | 41.1 / 39.0 s | 1,363,847 | 0.89 | 22.8 |

#### alns-f (ranges of the C++ table; defaults 0.05, 0.00193, 0.1, 0.025, 0.4, 100, 33, 9, 13, 100)

Final elites (five; rank sums 49, 49.5, 52, 52, 52.5, i.e. nearly tied):

| ID | w | cool | react | eta | xi | qmax | s1 | s2 | s3 | seg | parent |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 100 | 0.0966 | 0.0101 | 0.1355 | 0.0633 | 0.3906 | 83 | 23.2075 | 38.4836 | 35.1109 | 130 | 5 |
| 222 | 0.0553 | 0.0244 | 0.3105 | 0.0679 | 0.3163 | 137 | 24.168 | 25.2451 | 26.8615 | 83 | 184 |
| 218 | 0.0423 | 0.0103 | 0.1116 | 0.0494 | 0.3291 | 90 | 27.484 | 37.4375 | 37.3899 | 194 | 100 |
| 256 | 0.0346 | 0.0303 | 0.2215 | 0.0863 | 0.2786 | 113 | 24.8107 | 24.0009 | 38.9782 | 130 | 203 |
| 200 | 0.029 | 0.0047 | 0.1059 | 0.0076 | 0.1754 | 107 | 8.2173 | 13.5809 | 20.0744 | 152 | 66 |

* Best: `--param w=0.0966 --param cool=0.0101 --param react=0.1355 --param eta=0.0633 --param xi=0.3906 --param qmax=83 --param s1=23.2075 --param s2=38.4836 --param s3=35.1109 --param seg=130`.
* Edge check: **no edge for the best configuration** (positions in the range: w 72 % log, cool 74 % log, react 26 %, eta 63 %, xi 76 %, qmax 49 %, s1 45 %, s2 77 %, s3 70 %, seg 32 %). Single elites touch an edge: cool in elite 256 (92 % of the log range), eta in elite 200 (7.6 %), qmax in elite 222 (90.0 %); no parameter has the majority of the elites at an edge. No widening proposed.
* Reading: the elites are nearly tied and spread (w 0.029-0.097, cool 0.005-0.030, qmax 83-137), i.e. a flat response around the optimum; the gain over the default has to be measured on the test instances. w is about twice and cool about five times the default, eta 2.5 times. The scores s1, s2, s3 are close to each other in the best (23/38/35) and in elites 222 and 256 (24-27 and 24-39), so the adaptive operator weights probably discriminate little under this budget (hypothesis; an ablation would be further research). Correction of an earlier note: the code does not enforce an order of s1, s2, s3, and the default 33/9/13 itself has s2 < s3.

#### ga-f, first cluster run (wide ranges of `ranges.tsv`: mu 4-60, lambda 4-100, nelite 1-10, nclose 2-20, target 0.05-0.5, repair 0-1, divafter 100-20000 log; defaults 25, 40, 4, 5, 0.2, 0.5, 4000; stored as `ga-f-wide1`)

Final elites (three; rank sums 37, 38.5, 38.5):

| ID | mu | lambda | nelite | nclose | target | repair | divafter | parent |
|---|---|---|---|---|---|---|---|---|
| 199 | 12 | 5 | 3 | 7 | 0.4143 | 0.7978 | 16074 | 161 |
| 244 | 11 | 4 | 3 | 8 | 0.3858 | 0.7834 | 8649 | 199 |
| 254 | 10 | 11 | 3 | 6 | 0.3784 | 0.7125 | 18683 | 199 |

* Edge check: **lambda at the lower edge in all three elites** (positions 1.0 %, 0.0 % and 7.3 % of 4-100; lambda 4 is the bound itself). mu 10-12 (11-14 % of 4-60) just outside the zone but close; divafter in the upper zone in two elites (96 %, 99 %; 84 % in the third) but without effect: with 2,856 iterations per run (one iteration = one educated individual) a diversification after 8,649-18,683 offspring without a new best never fires, so the parameter is effectively off; widening it would change nothing. nelite 3 (all elites), nclose 6-8, target 0.38-0.41 (73-81 % of its range), repair 0.71-0.80 inside and consistent.
* Time: solver / planned 0.51, i.e. ga-f ran at about half the planned time (conversion of the budget to iterations, see `time-budget-fix.md`); small mu and lambda are the expected consequence. Extreme-value test of lambda 1-3 with mu 4-12 (3 instances, F=1): all feasible.
* Decision: rerun with lambda 1-100 (job 154751; at 14:44 Kuwait it had 1966 of 2000 runs, about 70 min). The paper reports the rerun and mentions this run as the reason for the wider range.

#### pso (ranges of the C++ table; defaults w0 0.9, w1 0.4, c1 1.5, c2 1.5, vmax 0.5, swarm 20)

Final elites (four; rank sums 150.5, 172, 182, 184):

| ID | w0 | w1 | c1 | c2 | vmax | swarm | parent |
|---|---|---|---|---|---|---|---|
| 240 | 0.9127 | 0.1292 | 1.083 | 0.8627 | 0.5289 | 25 | 179 |
| 255 | 0.8461 | 0.1977 | 1.2468 | 0.8493 | 0.5566 | 23 | 179 |
| 67 | 0.51 | 0.5331 | 1.354 | 2.3816 | 0.9865 | 17 | none |
| 167 | 0.7879 | 0.2468 | 1.276 | 0.9077 | 0.6031 | 26 | 4 |

* Best: `--param w0=0.9127 --param w1=0.1292 --param c1=1.083 --param c2=0.8627 --param vmax=0.5289 --param swarm=25`.
* Edge check: **w1 at the lower edge** (best at 4.2 % of 0.1-0.8; the three elites that agree have w1 0.13, 0.20, 0.25 at 4 %, 14 % and 21 %, a trend towards the bound). The other three elites 240, 255, 167 agree (w0 0.79-0.91, c1 1.08-1.28, c2 0.85-0.91, vmax 0.53-0.60, swarm 23-26); elite 67 is an outlier in another region (w0 0.51 at 1.4 %, c2 2.38 at 94 %, vmax 0.99 at 98.5 %, a random initial configuration that survived), not a second consensus. Note that the best has w0 > w1 (inertia decreasing), so the open point "w1 < w0 not verified" is closed for the best configuration.
* Reading: compared with the default, final inertia is a third (0.13 against 0.4), c1 and c2 are about 0.6-0.7 times the defaults (1.08 and 0.86 against 1.5); social pull weaker than expected. Proposal (accepted with the cluster decision): widen w1 to 0.01-0.8 and rerun on the cluster (job 154763), about 1.5 h on 16 slots.

#### sisr (ranges of the C++ table; defaults cbar 10, lmax 10, alpha 0.01, blink 0.01, t0 0.45, tf 0.0045)

Final elites (three; rank sums 24, 25.5, 28.5):

| ID | cbar | lmax | alpha | blink | t0 | tf | parent |
|---|---|---|---|---|---|---|---|
| 182 | 12.6242 | 19 | 0.0036 | 0.0113 | 1.1596 | 0.0058 | 91 |
| 192 | 17.9816 | 16 | 0.0988 | 0.0087 | 0.7199 | 0.0257 | 117 |
| 223 | 12.3626 | 20 | 0.0031 | 0.0177 | 1.06 | 0.005 | 182 |

* Best: `--param cbar=12.6242 --param lmax=19 --param alpha=0.0036 --param blink=0.0113 --param t0=1.1596 --param tf=0.0058`.
* Edge check: **lmax at the upper edge** (19 and 20 of 5-20 in two of three elites, 93 % and 100 %; the second elite has 16 at 73 %). blink 0.009-0.018 sits low in 0-0.1 (9-18 %) but 0 is a natural bound (no blinking) and the values are around the default 0.01, so it is not a range problem. t0 1.06-1.16 at 72-85 % of the log range (upper bound 2) and cbar, alpha, tf inside. The elites form two groups: 182 and 223 (cbar 12.4-12.6, lmax 19-20, alpha 0.003, t0 1.1, tf 0.005) and 192 (cbar 18, lmax 16, alpha 0.099, t0 0.72, tf 0.026), almost tied in rank sum (24 against 25.5).
* Reading: longer strings (lmax 19-20 against 10) and a split-string preservation probability alpha of 0.003 (one third of the default), i.e. a shallower split depth. Proposal (accepted with the cluster decision): lmax range 5-40 and rerun on the cluster (job 154759), about 1.8 h on 16 slots.

### vns-f, lns, brkga-f, aco, de-f, ga-f rerun (cluster, running or queued)

(one section per method is added when its run is harvested from the uploaded archive: runs, stages, ranges used, elites, edge check against the new ranges, comparison with the earlier result)

## First-pass summary table (narrow ranges; ils-f, sa-f, ta, tabu-f are archived as `<method>-narrow`, rtr stays `rtr`)

| method | run id | finished (UTC) | wall | experiments / runs | CPUs per stage | commit |
|---|---|---|---|---|---|---|
| ils-f | 44612323425 | 2026-11-20 03:42 | 6 h 54 min (2 stages) | 1998 / 2000 | s1 EPYC 9V74, s2 EPYC 9V45 | d2f97af |
| sa-f | 44691042717 | 2026-11-20 12:52 | 5 h 58 min (2) | 1999 / 1999 | s1 Xeon 6975P-C, s2 EPYC 7763 | ebebc4d |
| ta | 44754753117 | 2026-11-20 23:31 | 8 h 57 min (3) | 1996 / 3013 (1006 runs of a lost iteration) | s1 EPYC 9V74, s2 EPYC 7763, s3 Xeon 6975P-C | 5a15417 |
| rtr | 44837425207 | 2026-11-21 05:48 | 6 h 17 min (3) | 1998 / 2000 | s1 EPYC 7763, s2 EPYC 9V74, s3 Xeon Platinum 8573C | ee6d847 |
| tabu-f | 44872604287 | 2026-11-21 13:19 | 7 h 31 min (3) | 1995 / 2000 | s1 EPYC 9V74, s2 EPYC 9V74, s3 EPYC 7763 | 427ff1b |

All runs ok in every first-pass run (no infeasible, crash, timeout, alarm); no duplicate runs except the repeated lost iteration of ta (885 duplicate keys).

## ils-f (first pass)

Run 44612323425. Stage 1: iterations 1-2 (498, 494 experiments; 98, 112 min), stopped at the iteration end; stage 2: iterations 3-4 (482, 524; 92, 103 min), irace stopped at 1998 of 2000 ("not enough budget ... minimum (4)"). Mean 46.2 s per run, 66,976 iterations per run, 26.8 core-hours.

Parameters (range, default): pmin i (1,4) 2; prange i (1,6) 3; failfactor r (1,20) 5; alpha r (0.05,0.6) 0.3.

| ID | pmin | prange | failfactor | alpha | parent |
|---|---|---|---|---|---|
| 213 | 2 | 6 | 17.0217 | 0.089 | 71 |
| 71 | 2 | 6 | 16.238 | 0.0862 | none |

Best: `--param pmin=2 --param prange=6 --param failfactor=17.0217 --param alpha=0.089`. Reading: elites agree; prange on its upper bound, failfactor and alpha near their bounds, so wider ranges (then applied: prange 1-12, failfactor 1-60 log, alpha 0.01-0.6).

## sa-f (first pass)

Run 44691042717. Stage 1: iterations 1-2 (666, 661), stage 2: iteration 3 (655) and a short iteration 4 (17); 1999 of 2000. Mean 38.8 s per run, 142.9 M iterations (one iteration = one random move), 22.7 core-hours.

Parameters: resetfactor r,log (2,100) 20; tfloor r,log (0.0002,0.02) 0.002.

| ID | resetfactor | tfloor | parent |
|---|---|---|---|
| 88 | 6.0118 | 0.018 | none |
| 289 | 5.9608 | 0.0178 | 88 |
| 260 | 6.7058 | 0.0102 | 139 |

Best: `--param resetfactor=6.0118 --param tfloor=0.018`. Reading: resetfactor consistent (6.0-6.7, about three times smaller than the default); tfloor 5-9 times the default and the best two near the upper bound (then widened to 0.0002-0.2).

## ta (first pass)

Run 44754753117 (3 stages, 8 h 57 min). Stage 1 lost iteration 2 (hit the 320 min limit mid-iteration, about 1006 runs and 3 h; the old stop rule had only scaled by the previous iteration), which led to the stop-rule fix; stage 2 repeated it, stage 3 finished at 1996 of 2000. Mean 39.0 s per run, 141.4 M iterations, 34.3 core-hours including the lost attempt (22-23 without).

Parameter: th0 r,log (0.005,0.3) 0.05.

| ID | th0 | parent |
|---|---|---|
| 190 | 0.2976 | 39 |
| 298 | 0.2948 | 280 |

Best: `--param th0=0.2976`. Reading: both elites against the upper bound at about six times the default, the clearest edge case (then widened to 0.005-3; the wide run gave 0.586).

## rtr (first pass, stays valid: not at an edge)

Run 44837425207. Stage 1: iteration 1 (925 experiments, 153 min), stopped by the new rule; stage 2: iteration 2 (1073); stage 3: 2 min writing the final output. 1998 of 2000. Mean 41.8 s per run, 144.5 M iterations, 24.4 core-hours.

Parameter: dev0 r,log (0.002,0.1) 0.02.

| ID | dev0 | parent |
|---|---|---|
| 293 | 0.0353 | 136 |
| 253 | 0.0158 | 159 |

Best: `--param dev0=0.0353`. Reading: inside the range; best is 1.8 times the default, the second elite below it, so the response is flat around the default and the gain from tuning may be small.

## tabu-f (first pass)

Run 44872604287 (3 stages, 7 h 31 min). Stage 1: iterations 1-2 (478, 447 experiments; 89, 98 min); stage 2: iterations 3-4 (511, 426; 101, 102 min); stage 3: iterations 5-6 (95, 38) and the final output; 1995 of 2000 experiments, 2000 runs. Mean 48.9 s per run, 63,079 iterations per run (one iteration = one executed move), 27.2 core-hours.

Parameters (range, default): beta0 r (1,2.5) 1.5; betadiv r (2,5) 3; tmin i (2,15) 5; tspan i (0,15) 5; h i (5,30) 10; kmax i (10,60) 40; divfactor r,log (0.5,10) 2.

| ID | beta0 | betadiv | tmin | tspan | h | kmax | divfactor | parent |
|---|---|---|---|---|---|---|---|---|
| 261 | 1.2314 | 3.104 | 14 | 13 | 6 | 30 | 1.5885 | 203 |
| 281 | 1.2563 | 2.9279 | 14 | 13 | 5 | 32 | 1.2261 | 261 |
| 252 | 1.3196 | 3.3627 | 15 | 13 | 7 | 25 | 1.8215 | 203 |
| 275 | 1.0906 | 3.5731 | 14 | 14 | 6 | 23 | 0.9906 | 269 |

Best: `--param beta0=1.2314 --param betadiv=3.104 --param tmin=14 --param tspan=13 --param h=6 --param kmax=30 --param divfactor=1.5885`. Reading: tabu tenure up to about 27 instead of 10 (tmin and tspan against their upper bound 15), h against its lower bound 5, beta0 leaning to its lower bound 1; betadiv, kmax, divfactor inside (then widened: tmin 2-50, tspan 0-50, h 1-30, beta0 0.5-2.5).
