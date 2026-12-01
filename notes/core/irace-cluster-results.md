# irace on the institutional cluster: final results of all 18 methods, edge check, reruns (final archive 2026-11-25 07:50 Kuwait)

Source of truth for the cluster results (state 2026-11-25 about 08:30 Kuwait; replaces the version of 2026-11-24 10:00, which still had four provisional methods). Final values for the study: `tuned-params-handoff.md`. Queue, ranges and open items: `irace-cluster-plan.md`. `irace-results.md` stays the record of the GitHub-era runs and the decisions up to 2026-11-22.

## 0. Summary

* **All 18 tunable methods are final (archive of 2026-11-25 07:50 Kuwait, no cluster job running).** In every final run, neither the best elite nor half of the elites sit within 10 % of a bound that we set ourselves; the parameters that are near a bound are at a code floor or a natural bound (section 3). The default-parameter study (jobs 154555-154562) was not touched.
* Final values of the four methods that needed further passes: tabu-f `beta0=0.596 betadiv=7.0622 tmin=12 tspan=40 h=12 kmax=21 divfactor=3.148`; de-f `np=10 cr=0.8071 fmin=0.0252 fspan=0.1152`; grasppr-f `alpha=0.2399 elite=64 pevo=0.4866`; ils-f `pmin=2 prange=47 failfactor=12.67 alpha=0.0011`. All other values are those listed in the hand-over document.
* How the four got there: a stricter edge check on 2026-11-24 (within 15 % of a bound that we set ourselves, or all elites in the same 20 % end) flagged de-f, ils-f, tabu-f and grasppr-f; the fourth pass (jobs 154838-154841) widened their ranges: tabu-f became final, but de-f (np 10 = our lower bound in all four elites, natural floor 4), grasppr-f (elite 49-52 at 80-86 % of 4-60, pevo 0.92 at 87-92 % of 0-1) and ils-f (failfactor at 90-92 % of the log range 0.2-60 in two of three elites) were again at our own bounds. The fifth pass (jobs 154848 ils-f, 154849 de-f, 154850 grasppr-f) moved those bounds to natural limits: ils-f failfactor 0.2-2000 (log; at 2000 about 97 % of the runs never restart), de-f np 4-400 (log; floor 4 of the code), grasppr-f elite 4-1000 (log; the pool never fills at that size). Result: failfactor, elite and the other parameters sit inside; de-f np settles at 7-10 (12-20 % of the log range, 1.75-2.5 times the code floor).
* ils-f pmin and prange are two descriptions of one distribution (perturbation moves = pmin + U{0..prange-1}). The four final elites form two families (pmin 2 with prange 47-50 and pmin 18-20 with prange 21-29), but pmin + prange - 1 is 48, 48, 51 and 38 in all four: the largest perturbation (about 40-50 moves) is what the data determine. The best configuration has pmin 2 (near the code floor 1) and prange 47 (78 % of 1-60); one elite sits at our bound pmin = 20 (the second elite, 8.5 rank-sum points behind the best) and one at 18, so pmin alone is weakly identified and is reported as such.
* Bounds that remain and cannot or need not be moved: ga-f mu (code floor 4), brkga-f pop (code floor 6) and pm (below 0.0714 at pop 7 the number of mutants is zero, so the lower part of the range is one configuration), de-f np (floor 4), cr (natural bound 1), fmin and fspan (scale factor near its natural bound 0), tabu-f h and tmin (natural bound 1), ils-f alpha (restart candidate list reaches size 1 at about 0.001) and pmin (code floor 1).
* Not rerun, because they are 1.5-2.4 times away from their bounds or confirmed by the GitHub run: aco rho (0.27 against the upper bound 0.5), sisr alpha (2.4 times above its lower bound) and t0 (1.26 against 2), ig-f temp (0.21 against 0.5; the GitHub run found 0.17), pso vmax and c2 (elites spread over both ends). They can be added (about 5 h) if the author wants an even stricter rule.
* **The planned third pass of de-f and ils-f did not run with the widened ranges** (jobs 154834 and 154835 ran with the second-pass ranges because the cluster `tuning/ranges.tsv` did not contain the new rows). They are independent repeats of the second pass (`de-f-wide2`, `ils-f-wide2`), used in section 4 as a measure of the reproducibility of irace; for the fourth and fifth pass the rows were verified in `env.txt` after the start.
* Realized time: solver / planned from 0.52 (ga-f) to 1.16 (tabu-f); report it for the tuned and the default runs (section 2).
* ig-f: the first job died after 998 runs of a node memory error and was resumed from the saved state; **47 rows** of the aborted part stay in `trlog.txt` (section 6).

## 1. Source and storage

* Archives of `cluster/collect.sh`, all uploaded by the author: 2026-11-23 13:05 Kuwait (`71df7b82b2cbe8ae52785848d4180fef7eb036ae60764cb23584e43f81ddb91b`, 21 directories), 2026-11-23 19:37 (`0b115dd70d4b5d5014ec57200505d04841377ba9111e1f6c4002743fc19933e6`, second pass), 2026-11-24 08:17 (`020751fba6329c4644ec1d58c817a894e8609380f726e2931336616ea1e4d03a`, 29 directories), 2026-11-24 12:17 (`caf66f6d027f28558ecbc10b332caa436d8b8174fa41c777a05ec4181f3c1e14`, fourth pass: tabu-f, ils-f), 2026-11-24 14:08 (`67df7f0b7a7e06db759056caf3a52fea1ac446e8ba33fe42adad2329922d2608`, fourth pass: de-f, grasppr-f) and 2026-11-25 07:50 (`6ec5bcc4be26efb833986676b9edd254dd245a01824d2bbdc20ca36274d7918b`, 3,398,943 bytes, 36 directories, final; the sha256 of the author's `sha256sum` and of the uploaded file are identical). Every directory that already existed in the repository was compared with the archive after sanitizing (`cmp` of `trlog.txt` and `final_elites.tsv`): identical.
* Repository `MicheleCedolin/VRP-Learn-core`, branch main, all commits authored MicheleCedolin without a Claude trailer: 7e6b944 (GitHub results renamed `-github`), 262bf8d (cluster results, first passes), 88990b5 (second pass: brkga-f, vns-f, tabu-f, ig-f; de-f-wide1 and ils-f-wide1), **f590a92** (grasp, de-f, ils-f of 2026-11-24), a4e3505 (`tuning/ranges.tsv` now lists every range the cluster runs used), **5deee8d** (fourth pass: tabu-f final, `ils-f-wide3`, `de-f-wide3`, `grasppr-f-wide1`; earlier runs renamed `de-f-wide2`, `ils-f-wide2`, `tabu-f-wide1`, `grasppr-f-narrow`) and **164e707** (final de-f, grasppr-f, ils-f; `tuning/ranges.tsv` with the ranges of the 18 final runs, 68 parameters checked against `params/<method>.txt`). The cluster user name is replaced by `~` in `scenario.txt` and `irace.log`; `irace.Rdata` is not kept. Open: commit 6bbee1f (ga-f lambda row) has the author "Claude"; fixing it needs a force push, awaiting the author's decision.
* Naming: `tuning/results/<method>` is the run used as the final value (the last pass); `<method>-narrow` is the first pass of the same method on the cluster, `-wide1` the second, `-wide2` the third, `-wide3` the fourth (de-f and ils-f: `-wide1` and `-wide2` have the same ranges, section 4); `ga-f-wide1` is the first ga-f run on the cluster (lambda 4-100; its name on the cluster is `ga-f-narrow`); `-github` marks the GitHub-hosted runs (cross-check only).
* Setup as for all runs: irace 4.5.1, E = 2000, F = 24 s per 100 customers, 28 training instances (`tuning/split/train.txt`), seed 1, 16 slots, Intel Xeon E5-2698 v3 @ 2.30 GHz (compute-0-0 to compute-0-5, shared nodes, variable load). Cluster clock EST = Kuwait - 8 h. Ranges: the C++ table plus the rows of `tuning/ranges.tsv`; `params/<method>.txt` in each result directory has the ranges actually used (and is the authority: it is what showed that the third pass did not get new ranges).
* All 36 runs: no infeasible solution and no crash. Timeouts (hard timeout 3 x planned + 30 s): tabu-f-wide1 44 of 2000, tabu-f 10 of 2000 (7 on X-n308-k13, 3 on X-n513-k21), tabu-f-narrow 5, ig-f 1 among the valid rows (plus 2 in the aborted rows); none elsewhere. Runs that stopped slightly below 2000 stopped at "not enough budget left to race more than the minimum (N)": the normal irace stop rule, not a failure (`progress.sh` shows 99 % then).

## 2. Overview of the 18 final runs (from `irace.log` and `trlog.txt`)

| directory | irace wall | experiments used | stop | runs (ok) | mean solver s | iterations per run | solver / planned | core-hours |
|---|---|---|---|---|---|---|---|---|
| alns-f | 2 h 14 min | 1995 | minimum 5 | 2000 (2000) | 41.6 | 305,080 | 0.90 | 24.2 |
| aco | 1 h 53 min | 1994 | minimum 4 | 2000 (2000) | 37.8 | 4,709 | 0.89 | 22.0 |
| lns | 1 h 51 min | 1998 | minimum 3 | 2000 (2000) | 44.6 | 142,308 | 0.99 | 25.9 |
| pso | 1 h 30 min | 1999 | minimum 4 | 1999 (1999) | 35.8 | 47,403 | 0.83 | 21.1 |
| rtr | 1 h 55 min | 1998 | minimum 2 | 2000 (2000) | 42.9 | 88,501,826 | 1.01 | 25.0 |
| sa-f | 1 h 38 min | 1993 | minimum 3 | 2000 (2000) | 41.0 | 83,617,928 | 0.97 | 23.8 |
| scatter-f | 1 h 57 min | 1996 | minimum 3 | 2000 (2000) | 48.0 | 14,580 | 1.08 | 27.8 |
| sisr | 1 h 38 min | 1994 | minimum 4 | 2000 (2000) | 39.6 | 1,669,786 | 0.92 | 23.1 |
| ta | 2 h 40 min | 1994 | minimum 2 | 2000 (2000) | 41.2 | 86,612,994 | 1.00 | 23.9 |
| grasppr-f | 1 h 33 min | 2000 | budget exhausted | 2000 (2000) | 38.6 | 6,409 | 0.92 | 22.6 |
| ga-f | 1 h 19 min | 2000 | budget exhausted | 2000 (2000) | 24.7 | 2,307 | 0.52 | 14.9 |
| brkga-f | 1 h 31 min | 2000 | budget exhausted | 2000 (2000) | 36.9 | 3,683 | 0.85 | 21.7 |
| de-f | 1 h 38 min | 1989 | minimum 4 | 1999 (1999) | 36.8 | 5,490 | 0.84 | 21.4 |
| grasp | 2 h 31 min | 2000 | budget exhausted | 2000 (2000) | 44.0 | 2,899 | 1.01 | 25.6 |
| ig-f | 1 h 27 min (resumed part; first part 94 min) | 1995 | minimum 3 | 2047 (2044) | 41.6 | 20,481 | 0.94 | n/a |
| ils-f | 2 h 28 min | 2000 | budget exhausted | 2000 (2000) | 48.1 | 10,827 | 1.11 | 27.9 |
| tabu-f | 2 h 19 min | 1990 | minimum 4 | 2000 (1990) | 51.9 | 48,682 | 1.16 | 29.6 |
| vns-f | 1 h 37 min | 1998 | minimum 3 | 2000 (2000) | 40.5 | 57,426 | 0.94 | 23.7 |

irace wall = the first "Wall-clock time" line after the stop message (core-hours = CPU user + system time of that line / 3600). Solver / planned = sum of solver seconds of the ok runs over the sum of planned seconds ((hard timeout - 30) / 3, last column of `trlog.txt`), definition in `irace-results.md`. ig-f: 2047 rows = 2000 valid + 47 aborted (section 6); the ratio 0.94 is the same with and without them (0.941 for the 2000 valid rows).

Tuned configurations ran below the planned time for ga-f (0.52), pso (0.83), de-f (0.84), brkga-f (0.85), aco (0.89), alns-f (0.90), sisr (0.92), grasppr-f (0.92), vns-f (0.94), ig-f (0.94), sa-f (0.97); about at it for lns (0.99), ta (1.00), rtr (1.01), grasp (1.01); above it for scatter-f (1.08), ils-f (1.11) and tabu-f (1.16; the tabu-f run before the last pass had 1.21 and 44 timeouts, the final run 10). Mean solver time per ok run: 24.7-51.9 s; one irace run took 1 h 19 min to 2 h 40 min on 16 slots (15-30 core-hours).

Other runs kept in `tuning/results/` (first to fourth passes and repeats):

| directory | what it is | best configuration |
|---|---|---|
| brkga-f-narrow | brkga-f first pass (pop 15-80, pop at the lower edge) | `--param pop=16 --param pe=0.1384 --param pm=0.2124 --param restart=77` |
| de-f-narrow | de-f first pass (np 10-50, fmin 0.1-0.8) | `--param np=47 --param cr=0.9342 --param fmin=0.1646 --param fspan=0.0974` |
| de-f-wide1 | de-f second pass (np 10-100, fmin 0.01-0.8): run 1 of two runs with the same ranges | `--param np=89 --param cr=0.9361 --param fmin=0.0148 --param fspan=0.0836` |
| de-f-wide2 | de-f third pass (planned np 10-200, but run with the second-pass ranges np 10-100, fmin 0.01-0.8): run 2 of two runs with the same ranges | `--param np=74 --param cr=0.9705 --param fmin=0.0199 --param fspan=0.0418` |
| de-f-wide3 | de-f fourth pass (np 10-200, fmin 0-0.8): np of all four elites at 10-14, our lower bound | `--param np=10 --param cr=0.858 --param fmin=0.0735 --param fspan=0.0069` |
| ga-f-narrow | ga-f first pass (lambda 4-100); stored in the repository as `ga-f-wide1` | `--param mu=12 --param lambda=5 --param nelite=3 --param nclose=7 --param target=0.4143 --param repair=0.7978 --param divafter=16074` |
| grasp-narrow | grasp first pass (alpha 0.01-0.6) | `--param alpha=0.0367` |
| ils-f-narrow | ils-f first pass (prange 1-12) | `--param pmin=3 --param prange=12 --param failfactor=1.8982 --param alpha=0.3587` |
| ils-f-wide2 | ils-f third pass (planned prange 1-60, run with the second-pass ranges prange 1-30): run 2 of two runs with the same ranges | `--param pmin=9 --param prange=15 --param failfactor=2.8469 --param alpha=0.0361` |
| ils-f-wide3 | ils-f fourth pass (pmin 1-20, prange 1-60, failfactor 0.2-60 log, alpha 0.001-0.6 log): failfactor at 90-92 % of the log range in 2 of 3 elites | `--param pmin=14 --param prange=37 --param failfactor=37.8413 --param alpha=0.0013` |
| tabu-f-wide1 | tabu-f second pass (kmax 3-60; betadiv 2-5, tmin 2-50): betadiv at 83-90 % of its range in all elites | `--param beta0=0.9279 --param betadiv=4.6048 --param tmin=7 --param tspan=25 --param h=6 --param kmax=34 --param divfactor=1.0212` |
| grasppr-f-narrow | grasppr-f first pass (alpha 0.01-0.5, elite 4-20, pevo 0-0.5) | `--param alpha=0.2442 --param elite=17 --param pevo=0.3833` |
| grasppr-f-wide1 | grasppr-f fourth pass (elite 4-60, pevo 0-1): elite 49-52 at 80-86 % of 4-60 | `--param alpha=0.3847 --param elite=49 --param pevo=0.9216` |
| ils-f-wide1 | ils-f second pass (prange 1-30, pmin 1-10, failfactor 1-60 log, alpha 0.01-0.6): run 1 of two runs with the same ranges | `--param pmin=7 --param prange=27 --param failfactor=27.7519 --param alpha=0.2298` |
| pso-narrow | pso first pass (w1 0.1-0.8) | `--param w0=0.9127 --param w1=0.1292 --param c1=1.083 --param c2=0.8627 --param vmax=0.5289 --param swarm=25` |
| sisr-narrow | sisr first pass (lmax 5-20) | `--param cbar=12.6242 --param lmax=19 --param alpha=0.0036 --param blink=0.0113 --param t0=1.1596 --param tf=0.0058` |
| tabu-f-narrow | tabu-f first pass (kmax 10-60) | `--param beta0=1.5033 --param betadiv=3.3604 --param tmin=9 --param tspan=9 --param h=3 --param kmax=13 --param divfactor=1.3686` |
| vns-f-narrow | vns-f first pass (kmax 2-10) | `--param kmax=10 --param t0=0.7446` |

## 3. Edge check and decisions (10 % rule: the best elite, or at least half of the elites, within 10 % of the range of a bound; the stricter scan used for the fourth and fifth pass: within 15 %, or all elites in the same 20 % end, for bounds that WE set; code floors and natural bounds are accepted; positions in the ranges actually used; the full output is in section 9)

| method | edge status after the last pass | decision |
|---|---|---|
| aco | none (rho: one elite at 90 % of the log range) | final |
| alns-f | none (single elites: cool, eta, qmax) | final |
| lns | none | final |
| pso | none (w1 4 % and c2 3 % in single elites only) | final; the widening of w1 to 0.01-0.8 moved the best w1 from 0.129 to 0.310 |
| rtr | none | final |
| sa-f | none | final |
| scatter-f | none | final |
| sisr | none (blink in one elite) | final; lmax 17 inside 5-40 |
| ta | none | final |
| grasppr-f | none (alpha 0.2399 at 47 % of 0.01-0.5; elite 64, 66, 39 at 50 %, 51 %, 41 % of the log range 4-1000; pevo 0.49, 0.53, 0.38 at 49 %, 53 %, 38 % of 0-1) | final (fifth pass); in the fourth pass (elite 4-60, pevo 0-1) elite 49 sat at 80-86 % and pevo 0.92 at 87-92 % of its range, so the upper bounds were removed, and the optimum moved to elite 64 with pevo about 0.5; elite has no natural upper bound (the pool only grows by insertions) |
| ga-f | mu: 2 of 4 elites at 2-12 % of 4-60 (best mu 7 at 5 %) | final; **mu cannot be widened** (code `max(4, mu)`); lambda 19 is inside 1-100; divafter one elite at 1 % (single) |
| brkga-f | **pop 7 (4 of 4 elites at 1-4 % of 6-80), pm 0.0566 (4 of 4 at 0-3 % of 0.05-0.3)** | final; pop is at the code floor (`max(6, pop)`); `nm = floor(pm x pop + 0.5)` is 0 for pm < 0.0714 at pop 7, so every pm in the lower part of the range is the same configuration (no mutants); the first pass (pop 16, pm 0.21) was a different region: flat or ridge-shaped response |
| de-f | np 10 (12-20 % of the log range 4-400 in the four elites: 10, 9, 7, 9); cr 0.8071 (53-62 % of 0.5-1); fmin 0.0252 (3-6 % of 0-0.8 in all four elites, natural bound 0); fspan 0.1152 (14-17 % of 0-0.8, 0.11-0.14) | final (fifth pass); fmin flagged by the 10 % rule but its bound is the natural bound 0 (a scale factor F = fmin + U(0, fspan) of 0.025-0.14); np lies 1.75-2.5 times above the code floor 4 and is a genuine choice: the fourth pass (np 10-200) had np 10 at our lower bound in all four elites, the fifth pass with the floor 4 selects 7-10 again; the earlier runs with np 74 (run 2) and 89 (run 1) were in a different region of a flat response, so np and cr are weakly identified across passes |
| grasp | none (alpha 0.056 and 0.0559 at 58 % of the log range 0.001-1) | final |
| ig-f | none (three elites) | final; resumed after a node memory failure (section 6) |
| ils-f | pmin 2 (elites 2, 20, 2, 18: bimodal, 5 %, 100 %, 5 %, 89 % of 1-20); prange 47 (78 %, 47 %, 83 %, 34 % of 1-60); failfactor 12.67 (45 %, 51 %, 48 %, 32 % of the log range 0.2-2000); alpha 0.0011 (1 % of the log range 0.001-0.6, 3 further elites at 12-50 %) | final (fifth pass); pmin flagged by the rule because of its two modes, but pmin and prange are two descriptions of one uniform distribution (moves = pmin + U{0..prange-1}) and the upper end pmin + prange - 1 is 48, 48, 51, 38 in the four elites; the best configuration (pmin 2, prange 47) is interior and uses the code floor side of pmin; alpha 0.0011 is the natural bound (RCL size 1, purely greedy restarts); failfactor is interior (the fourth pass had it at 90-92 % of 0.2-60, so the upper bound was extended to 2000, where about 97 % of the runs never restart) |
| tabu-f | beta0 0.596 (17 % of 0.2-2.5; elites 17 %, 8 %, 36 %, 44 %); betadiv 7.06 (52-64 % of 2-10); tmin 12 (elites 12, 5, 10, 2 at 22 %, 8 %, 18 %, 2 % of 1-50; natural bound 1); tspan 40 (80 %, 88 %, 78 %, 82 % of 0-50); h 12 (24-41 % of 1-30); kmax 21 (30-44 % of 3-60); divfactor 3.148 (75-78 % of the log range 0.1-10, one elite 30 %) | final (fourth pass); the 10 % rule flags tmin (2 of 4 elites at 2-8 %) but its bound is the natural bound 1; betadiv moved from 4.60 (83-90 % of 2-5) to 7.06 (interior of 2-10), so the old bound was an artefact of our range; **borderline by a weaker criterion: tspan 40 lies at 78-88 % of 0-50 (all four elites within the upper fifth), tenure tmin to tmin + tspan is 12-52 (mean 32; elites 22.5-32), longer than before (19.5); the 10 % and 15 % rules are met (the best at 80 %), an optional pass with tspan 0-150 would settle it (about 2.3 h)**; 10 timeouts of 2000 (7 on X-n308-k13, 3 on X-n513-k21) and solver / planned 1.16: report both |
| vns-f | none; one elite only (kmax 12 inside 2-30) | final |

## 4. Reruns and repeats

* Second pass (submitted 2026-11-23 13:10 Kuwait, jobs 154816-154821): rows added to the cluster `tuning/ranges.tsv`: brkga-f pop i 6 80; de-f np i 10 100; de-f fmin r 0.01 0.8; ils-f prange i 1 30; vns-f kmax i 2 30; tabu-f kmax i 3 60; grasp alpha r,log 0.001 1. Outcome: vns-f, tabu-f and ig-f without a relevant edge (final), brkga-f at the code floor (final), grasp final (ran 18:49-21:25 Kuwait on 2026-11-23), de-f and ils-f still flagged (np 89-91 at 88-90 % of 10-100; prange 27 at 90 % of 1-30).
* Third pass (submitted 2026-11-23 19:41 Kuwait, jobs 154834 de-f and 154835 ils-f, the latter held on grasp 154821; de-f ran 19:40-21:03 and ils-f 21:25-23:35 Kuwait): intended ranges de-f np 10-200 and fmin 0-0.8, ils-f prange 1-60. **Not applied**: `params/de-f.txt` has np (10, 100) and fmin (0.01, 0.8), `params/ils-f.txt` has prange (1, 30), and `env.txt` lists the same `[ranges]` lines as in the second-pass directories. Whether the rows were never saved or saved after the job start is not known (the check is `grep -E 'de-f|ils-f' tuning/ranges.tsv` on the cluster). The tuning chat confirmed the submission at 19:41 without checking the rows; it should have.
* Consequence: two independent irace runs with identical ranges, seed and instances exist for de-f and ils-f (the runs differ because the target runs are limited by wall-clock time, so the iterations and the noise differ). They give a measure of the reproducibility of a tuned value:

| | run 1 (second pass: `de-f-wide1`, `ils-f-wide1`) | run 2 (third pass: `de-f-wide2`, `ils-f-wide2`) |
|---|---|---|
| de-f best | np 89, cr 0.9361, fmin 0.0148, fspan 0.0836 (F mean 0.057) | np 74, cr 0.9705, fmin 0.0199, fspan 0.0418 (F mean 0.041) |
| de-f elites | np 89-91, cr 0.913-0.936, fmin 0.0148-0.0155, fspan 0.081-0.084 | np 74-78, cr 0.965-0.977, fmin 0.011-0.035, fspan 0.014-0.042 |
| ils-f best | pmin 7, prange 27, failfactor 27.75, alpha 0.2298 (mean moves 20, at most 33) | pmin 9, prange 15, failfactor 2.85, alpha 0.0361 (mean moves 16, at most 23) |
| ils-f elites, mean moves pmin + (prange - 1) / 2 | 20, 21, 8.5, 16 | 16, 15, 16, 23.5 |

  Reading: de-f agrees on a very small scale factor (F about 0.04-0.06), a high crossover rate (0.91-0.98) and a large population (74-91); ils-f agrees on the perturbation size (mean number of moves about 15-21 in the best elites of both runs; the first pass, limited to prange 12, had 8.5) but not on failfactor (27.8 against 2.8) or alpha (0.23 against 0.036), so these two parameters are weakly identified at this budget (flat response). For the paper: report both runs as a reproducibility check of irace on a wall-clock-limited target.
* Status of the two runs: they were superseded by the fourth and fifth pass (the last pass replaces the earlier one, as pre-specified in the plan), so neither is a final value; they stay in the repository as `de-f-wide1`, `de-f-wide2`, `ils-f-wide1`, `ils-f-wide2` and are the evidence for the reproducibility remark in the paper. The final values were not validated against them on instances outside the 28 training instances.
* Fourth pass (approved 2026-11-24 08:31 Kuwait, submitted 08:33; jobs 154838 tabu-f, 154839 de-f held on 154838, 154840 ils-f, 154841 grasppr-f held on 154840; tabu-f and ils-f ran from 08:33, de-f and grasppr-f followed; tabu-f and ils-f collected at 12:16 and de-f and grasppr-f at 14:08): ranges de-f np 10-200 (linear), fmin 0-0.8; ils-f pmin 1-20, prange 1-60, failfactor r,log 0.2-60, alpha r,log 0.001-0.6; tabu-f beta0 0.2-2.5, betadiv 2-10, tmin 1-50, divfactor r,log 0.1-10; grasppr-f elite 4-60, pevo 0-1 (all extreme corners of the ranges ran feasibly on X-n101-k25 and MDVRP p01; the `[ranges]` lines of `env.txt` were verified after the start). Outcome: **tabu-f final** (betadiv 7.06 interior of 2-10; section 3); de-f np 10 at our lower bound 10 in all four elites (`de-f-wide3`), grasppr-f elite 49 at 80-86 % of 4-60 and pevo 0.92 at 87-92 % (`grasppr-f-wide1`), ils-f failfactor 37.8 at 90-92 % of the log range 0.2-60 in two of three elites and alpha 0.0013 at the RCL=1 limit (`ils-f-wide3`).
* Fifth pass (approved 2026-11-24 12:19 Kuwait for ils-f, and after the author asked for generously wide ranges at 14:11 for the other two; jobs 154848 ils-f (started 13:03), 154849 de-f (14:19), 154850 grasppr-f (hqw behind 154849, about 15:45); all finished by 07:48 on 2026-11-25): the remaining bounds that we had set were moved to natural limits: ils-f failfactor r,log 0.2-2000 (at 2000 the restart never triggers in 97 % of the runs, i.e. "no restart" is inside the range); de-f np i,log 4-400 (floor 4 of the code; log scale because the earlier optima span 10-89) with fmin 0-0.8; grasppr-f elite i,log 4-1000, pevo 0-1. The ranges of the three directories were checked in `env.txt` and `params/<method>.txt`; `tuning/ranges.tsv` was checked against all 68 parameters of the 18 final `params/<method>.txt` (0 mismatches, commit 164e707). Outcome: no parameter at a bound that we set in any of the three (section 3); the three results are the final values. ils-f `pmin` and `prange` stay bimodal but the largest perturbation pmin + prange - 1 is 48, 48, 51, 38.
* Reproducibility seen across passes (for the paper): with identical ranges, de-f gave np 89 and np 74 (second and third pass); ils-f gave failfactor 27.8 and 2.8 and alpha 0.23 and 0.036; with the last ranges the two methods land at np 10 and failfactor 12.7 / alpha 0.0011, so these parameters are weakly identified at this budget (flat response), while the scale factor of de-f stays small (mean F 0.08-0.11 in the four final elites against 0.04-0.06 before, and 0.4-0.9 as default) and the large perturbation of ils-f is stable (mean moves 16-20 earlier, 25-34 in the four final elites).
* Optional passes that the data do not require (the author decides; about 5 h in total on the queue): aco rho (0.27 against the upper bound 0.5), sisr alpha (2.4 times above the lower bound) and t0 (1.26 of 2), ig-f temp (confirmed by the GitHub run), pso vmax and c2 (elites spread over both ends), tabu-f tspan (0-150; all four elites at 78-88 % of 0-50).

## 5. Cross-platform check: GitHub (4 vCPU runners) against the cluster

| method | GitHub best | cluster best | reading |
|---|---|---|---|
| ta | th0 0.586 | th0 0.5893 | agree |
| sa-f | resetfactor 10.22, tfloor 0.0308 | resetfactor 7.32, tfloor 0.0307 | agree (tfloor identical, resetfactor within the elite spread) |
| scatter-f | b 13, bdiv 7 | b 12, bdiv 6 | agree (flat response) |
| rtr | dev0 0.0353 | dev0 0.0106 | same region on the log scale (range 0.002-0.1), flat response; factor 3.3 |
| grasppr-f | alpha 0.376, elite 20, pevo 0.218 | alpha 0.2399, elite 64, pevo 0.4866 | agree on a large elite pool (GitHub: 20 at the bound of 4-20; cluster: 64 inside 4-1000) and on a moderate alpha; pevo differs (0.22 against 0.49) |
| grasp | alpha 0.084 (range 0.05-0.6) | alpha 0.056 (log range 0.001-1; first pass 0.0367) | agree (both about 0.05-0.08) |
| ig-f | frac 0.0972, temp 0.1688 | frac 0.1107, temp 0.2143 | agree (same region, table ranges, three elites on both) |
| tabu-f | beta0 1.00, betadiv 3.47, tmin 17, tspan 7, h 5, kmax 21, divfactor 0.70 | beta0 0.596, betadiv 7.06, tmin 12, tspan 40, h 12, kmax 21, divfactor 3.15 | agree on kmax 21 and a tmin of the same order; disagree in betadiv, tspan, h and divfactor and in the mean tenure tmin + tspan / 2 (20.5 against 32): ridge-shaped or flat response; the cluster range was widened (betadiv 2-10, divfactor 0.1-10) after the GitHub-era ranges had held the optimum at their bound |
| ils-f | pmin 9, prange 6, failfactor 14.0, alpha 0.089 (prange 1-12) | final: pmin 2, prange 47, failfactor 12.67, alpha 0.0011; earlier cluster runs: run 1 pmin 7, prange 27, failfactor 27.8, alpha 0.23; run 2 pmin 9, prange 15, failfactor 2.85, alpha 0.036 | failfactor 14.0 (GitHub) and 12.67 (final) are close; the perturbation upper end pmin + prange - 1 is 14 (GitHub) against 48 (final), 33 and 23 (earlier runs 1 and 2); alpha differs between all runs (0.089, 0.0011, 0.23, 0.036), so alpha is weakly identified (final value at the RCL=1 limit) |
| de-f, brkga-f, vns-f | duplicates cancelled, no GitHub run | | no cross-check |

Summary: ta, sa-f, scatter-f, grasp and ig-f agree closely; rtr and grasppr-f (large elite pool) agree in the region; ils-f (failfactor) and tabu-f (kmax) agree in single parameters only and otherwise differ (flat or ridge-shaped response; tuned-vs-default on the test instances decides whether it matters). For the paper: the cluster values are the study values, the GitHub values are a robustness check on another CPU generation, and the disagreements are reported.

## 6. ig-f: job died, resumed (2026-11-22/23)

* Job 154768 started 2026-11-22 21:11 EST (05:11 Kuwait) and died at 22:45 EST (06:45 Kuwait) after 94 minutes and 998 runs, in iteration 2: `Error in mcfork(detached): unable to fork, possible reason: Cannot allocate memory` (the shared node ran out of memory; not related to the parameters).
* The author resumed it as job 154815 (04:03 EST = 12:03 Kuwait; `tuning/run_irace.sh --recover` through the wrapper `tuning/run_irace_recover.sge`, `qsub -N irace_ig-f -pe smp 16`); it stopped at 05:50 EST (13:50 Kuwait) with 1995 experiments used ("minimum 3"). The last saved state was the end of iteration 1, so the part of iteration 2 that had already run was repeated: **47 rows** with timestamps 22:33:41-22:45:16 EST stay in `trlog.txt` (2047 rows in total; 2000 valid). Exclude those 47 rows when realized-time statistics are computed (the ratio solver / planned is 0.941 without them and 0.94 with them). Of the 2047 rows 3 are timeouts: one among the valid rows (p23, 22:07:46) and two in the aborted part.
* Paper: state that ig-f was resumed from irace's saved state after a node memory failure (statistically equivalent to an uninterrupted run).

## 7. Notes on the runs that need a sentence in the paper

* de-f and ils-f: two runs with the same ranges (section 4) and two further passes with wider ranges; the tuned values are reproducible for the small scale factor of de-f and the large perturbation of ils-f, not for the de-f population (np 89, 74, 10 in three passes) or the ils-f restart parameters and pmin / prange split.
* tabu-f: the tuned configuration overshoots the planned time (1.16; the configuration before the last pass had 1.21 and 44 timeouts) and times out in 10 of 2000 tuning runs (7 on X-n308-k13, 3 on X-n513-k21); the hard timeout is 3 x planned + 30 s. In the main study the same configuration can exceed the budget on large instances; record the realized time.
* brkga-f: the tuned configuration has no mutants (pop 7, pm below 0.0714).
* ga-f at 0.52 and de-f at 0.84 of the planned time (the de-f run before the last pass had 0.66): tuned for a shorter run than the main study gives them.
* ils-f: the final configuration uses very small restart alpha (0.0011, purely greedy restarts) and a failfactor of 12.7 with perturbations of up to about 48 moves; grasppr-f: a large elite pool (64) that is only filled slowly by insertions.

## 8. Final elites per method (from `final_elites.tsv`; best = first row)

### alns-f

Best: `--param w=0.0966 --param cool=0.0101 --param react=0.1355 --param eta=0.0633 --param xi=0.3906 --param qmax=83 --param s1=23.2075 --param s2=38.4836 --param s3=35.1109 --param seg=130`

| ID | w | cool | react | eta | xi | qmax | s1 | s2 | s3 | seg | rank sum | parent |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 100 | 0.0966 | 0.0101 | 0.1355 | 0.0633 | 0.3906 | 83 | 23.2075 | 38.4836 | 35.1109 | 130 | 49 | 5 |
| 222 | 0.0553 | 0.0244 | 0.3105 | 0.0679 | 0.3163 | 137 | 24.168 | 25.2451 | 26.8615 | 83 | 49.5 | 184 |
| 218 | 0.0423 | 0.0103 | 0.1116 | 0.0494 | 0.3291 | 90 | 27.484 | 37.4375 | 37.3899 | 194 | 52 | 100 |
| 256 | 0.0346 | 0.0303 | 0.2215 | 0.0863 | 0.2786 | 113 | 24.8107 | 24.0009 | 38.9782 | 130 | 52 | 203 |
| 200 | 0.029 | 0.0047 | 0.1059 | 0.0076 | 0.1754 | 107 | 8.2173 | 13.5809 | 20.0744 | 152 | 52.5 | 66 |

### aco

Best: `--param alpha=3.5482 --param beta=6.0817 --param rho=0.2683 --param ants=11`

| ID | alpha | beta | rho | ants | rank sum | parent |
|---|---|---|---|---|---|---|
| 179 | 3.5482 | 6.0817 | 0.2683 | 11 | 34.5 | 101 |
| 106 | 3.8304 | 3.5488 | 0.3395 | 27 | 35 | 20 |
| 158 | 3.6378 | 2.0719 | 0.2792 | 25 | 35 | 20 |
| 253 | 3.699 | 2.2619 | 0.2514 | 24 | 38 | 158 |

### lns

Best: `--param qlo=0.1415 --param qhi=0.2506`

| ID | qlo | qhi | rank sum | parent |
|---|---|---|---|---|
| 287 | 0.1415 | 0.2506 | 19.5 | 252 |
| 291 | 0.1415 | 0.2494 | 19.5 | 260 |

### pso

Best: `--param w0=0.7427 --param w1=0.3096 --param c1=1.2961 --param c2=2.101 --param vmax=0.197 --param swarm=42`

| ID | w0 | w1 | c1 | c2 | vmax | swarm | rank sum | parent |
|---|---|---|---|---|---|---|---|---|
| 230 | 0.7427 | 0.3096 | 1.2961 | 2.101 | 0.197 | 42 | 202 | 180 |
| 214 | 0.7775 | 0.488 | 0.8279 | 0.7383 | 0.8748 | 44 | 212.5 | 201 |
| 137 | 0.7465 | 0.0389 | 1.1394 | 2.2539 | 0.311 | 32 | 214 | 63 |
| 201 | 0.8297 | 0.3813 | 0.9097 | 0.5524 | 0.869 | 39 | 223.5 | 81 |

### rtr

Best: `--param dev0=0.0106`

| ID | dev0 | rank sum | parent |
|---|---|---|---|
| 4 | 0.0106 | 13 | NA |
| 244 | 0.0108 | 14 | 4 |

### sa-f

Best: `--param resetfactor=7.3221 --param tfloor=0.0307`

| ID | resetfactor | tfloor | rank sum | parent |
|---|---|---|---|---|
| 238 | 7.3221 | 0.0307 | 32 | 167 |
| 147 | 8.0446 | 0.0315 | 38 | 108 |
| 167 | 7.3374 | 0.0315 | 39 | 108 |

### scatter-f

Best: `--param b=12 --param bdiv=6`

| ID | b | bdiv | rank sum | parent |
|---|---|---|---|---|
| 156 | 12 | 6 | 24 | 10 |
| 134 | 10 | 4 | 24.5 | 86 |
| 221 | 9 | 5 | 25.5 | 134 |

### sisr

Best: `--param cbar=17.026 --param lmax=17 --param alpha=0.0024 --param blink=0.0249 --param t0=1.2649 --param tf=0.0103`

| ID | cbar | lmax | alpha | blink | t0 | tf | rank sum | parent |
|---|---|---|---|---|---|---|---|---|
| 156 | 17.026 | 17 | 0.0024 | 0.0249 | 1.2649 | 0.0103 | 30 | 89 |
| 261 | 14.7687 | 18 | 0.0139 | 0.0102 | 0.929 | 0.0225 | 32.5 | 173 |
| 248 | 15.4363 | 19 | 0.0275 | 0.0067 | 1.1001 | 0.0251 | 34.5 | 173 |
| 273 | 14.5743 | 17 | 0.0253 | 0.0258 | 0.8889 | 0.0236 | 35 | 173 |

### ta

Best: `--param th0=0.5893`

| ID | th0 | rank sum | parent |
|---|---|---|---|
| 283 | 0.5893 | 22.5 | 66 |
| 186 | 0.5565 | 25.5 | 66 |

### grasppr-f

Best: `--param alpha=0.2399 --param elite=64 --param pevo=0.4866`

| ID | alpha | elite | pevo | rank sum | parent |
|---|---|---|---|---|---|
| 136 | 0.2399 | 64 | 0.4866 | 247 | 42 |
| 226 | 0.217 | 66 | 0.5315 | 249 | 136 |
| 213 | 0.3873 | 39 | 0.3756 | 250.5 | 188 |

### ga-f

Best: `--param mu=7 --param lambda=19 --param nelite=3 --param nclose=14 --param target=0.2204 --param repair=0.438 --param divafter=1900`

| ID | mu | lambda | nelite | nclose | target | repair | divafter | rank sum | parent |
|---|---|---|---|---|---|---|---|---|---|
| 262 | 7 | 19 | 3 | 14 | 0.2204 | 0.438 | 1900 | 42.5 | 194 |
| 258 | 5 | 17 | 5 | 12 | 0.1567 | 0.7645 | 103 | 45 | 97 |
| 194 | 11 | 16 | 4 | 13 | 0.2196 | 0.4615 | 3577 | 45.5 | 145 |
| 264 | 13 | 7 | 4 | 14 | 0.2558 | 0.3872 | 2914 | 45.5 | 244 |

### brkga-f

Best: `--param pop=7 --param pe=0.2832 --param pm=0.0566 --param restart=69`

| ID | pop | pe | pm | restart | rank sum | parent |
|---|---|---|---|---|---|---|
| 158 | 7 | 0.2832 | 0.0566 | 69 | 202.5 | 47 |
| 255 | 7 | 0.2923 | 0.0507 | 69 | 202.5 | 158 |
| 230 | 8 | 0.316 | 0.0517 | 64 | 206.5 | 166 |
| 261 | 9 | 0.2854 | 0.0542 | 66 | 207 | 158 |

### de-f

Best: `--param np=10 --param cr=0.8071 --param fmin=0.0252 --param fspan=0.1152`

| ID | np | cr | fmin | fspan | rank sum | parent |
|---|---|---|---|---|---|---|
| 268 | 10 | 0.8071 | 0.0252 | 0.1152 | 46 | 157 |
| 157 | 9 | 0.7945 | 0.0345 | 0.1184 | 47.5 | 145 |
| 174 | 7 | 0.7662 | 0.0454 | 0.136 | 49 | 145 |
| 269 | 9 | 0.8109 | 0.0408 | 0.1108 | 49.5 | 157 |

### grasp

Best: `--param alpha=0.056`

| ID | alpha | rank sum | parent |
|---|---|---|---|
| 185 | 0.056 | 17.5 | 19 |
| 320 | 0.0559 | 18 | 185 |

### ig-f

Best: `--param frac=0.1107 --param temp=0.2143`

| ID | frac | temp | rank sum | parent |
|---|---|---|---|---|
| 282 | 0.1107 | 0.2143 | 27.5 | 197 |
| 197 | 0.1119 | 0.2129 | 30 | 38 |
| 144 | 0.1263 | 0.2118 | 30.5 | 38 |

### ils-f

Best: `--param pmin=2 --param prange=47 --param failfactor=12.67 --param alpha=0.0011`

| ID | pmin | prange | failfactor | alpha | rank sum | parent |
|---|---|---|---|---|---|---|
| 53 | 2 | 47 | 12.67 | 0.0011 | 187 | NA |
| 103 | 20 | 29 | 21.6071 | 0.0249 | 195.5 | 51 |
| 189 | 2 | 50 | 16.6131 | 0.0021 | 199.5 | 53 |
| 95 | 18 | 21 | 3.6627 | 0.0042 | 208.5 | 51 |

### tabu-f

Best: `--param beta0=0.596 --param betadiv=7.0622 --param tmin=12 --param tspan=40 --param h=12 --param kmax=21 --param divfactor=3.148`

| ID | beta0 | betadiv | tmin | tspan | h | kmax | divfactor | rank sum | parent |
|---|---|---|---|---|---|---|---|---|---|
| 201 | 0.596 | 7.0622 | 12 | 40 | 12 | 21 | 3.148 | 44 | 133 |
| 225 | 0.3924 | 6.4932 | 5 | 44 | 8 | 20 | 3.2879 | 44 | 201 |
| 133 | 1.0207 | 6.1712 | 10 | 39 | 13 | 28 | 3.5634 | 47.5 | 6 |
| 256 | 1.2023 | 7.1496 | 2 | 41 | 10 | 22 | 0.3924 | 48 | 26 |

### vns-f

Best: `--param kmax=12 --param t0=0.3128`

| ID | kmax | t0 | rank sum | parent |
|---|---|---|---|---|
| 245 | 12 | 0.3128 | 1 | 23 |

## 9. Appendix: output of `cluster/edgecheck.sh` on the 36 directories of the final archive of 2026-11-25 (positions in % of the range actually used; log scale for log parameters; the names are the cluster names, `ga-f-narrow` = `ga-f-wide1` in the repository)

```
== aco: 4 elites; 2000 runs, 2000 ok; mean 37.8 s, 4709 iterations per ok run; solver/planned 0.89 (max of a run 1.60)
  alpha       r     [0.5, 5]  best 3.5482    positions 68% 74% 70% 71%
  beta        r     [1, 8]  best 6.0817    positions 73% 36% 15% 18%
  rho         r,log [0.01, 0.5]  best 0.2683    positions 84% 90% 85% 82%   (single elite at an edge: 1 of 4)
  ants        i     [5, 30]  best 11        positions 24% 88% 80% 76%
  -> no parameter with the best or half of the elites within 10% of a bound; single elites only: rho
== alns-f: 5 elites; 2000 runs, 2000 ok; mean 41.6 s, 305080 iterations per ok run; solver/planned 0.90 (max of a run 1.71)
  w           r,log [0.005, 0.3]  best 0.0966    positions 72% 59% 52% 47% 43%
  cool        r,log [0.0001, 0.05]  best 0.0101    positions 74% 88% 75% 92% 62%   (single elite at an edge: 1 of 5)
  react       r     [0.01, 0.5]  best 0.1355    positions 26% 61% 21% 43% 20%
  eta         r     [0, 0.1]  best 0.0633    positions 63% 68% 49% 86% 8%   (single elite at an edge: 1 of 5)
  xi          r     [0.05, 0.5]  best 0.3906    positions 76% 59% 62% 51% 28%
  qmax        i     [20, 150]  best 83        positions 48% 90% 54% 72% 67%   (single elite at an edge: 1 of 5)
  s1          r     [1, 50]  best 23.2075   positions 45% 47% 54% 49% 15%
  s2          r     [1, 50]  best 38.4836   positions 76% 49% 74% 47% 26%
  s3          r     [1, 50]  best 35.1109   positions 70% 53% 74% 78% 39%
  seg         i     [50, 300]  best 130       positions 32% 13% 58% 32% 41%
  -> no parameter with the best or half of the elites within 10% of a bound; single elites only: cool, eta, qmax
== brkga-f: 4 elites; 2000 runs, 2000 ok; mean 36.9 s, 3683 iterations per ok run; solver/planned 0.85 (max of a run 2.83)
  pop         i     [6, 80]  best 7         positions 1% 1% 3% 4% <-- EDGE (4 of 4 elites)
  pe          r     [0.1, 0.4]  best 0.2832    positions 61% 64% 72% 62%
  pm          r     [0.05, 0.3]  best 0.0566    positions 3% 0% 1% 2% <-- EDGE (4 of 4 elites)
  restart     i     [10, 100]  best 69        positions 66% 66% 60% 62%
  -> EDGE: pop, pm
== brkga-f-narrow: 4 elites; 2000 runs, 2000 ok; mean 36.2 s, 3478 iterations per ok run; solver/planned 0.84 (max of a run 1.70)
  pop         i     [15, 80]  best 16        positions 2% 3% 3% 3% <-- EDGE (4 of 4 elites)
  pe          r     [0.1, 0.4]  best 0.1384    positions 13% 12% 71% 72%
  pm          r     [0.05, 0.3]  best 0.2124    positions 65% 66% 10% 5%   (single elite at an edge: 1 of 4)
  restart     i     [10, 100]  best 77        positions 74% 78% 61% 61%
  -> EDGE: pop; single elites only: pm
== de-f: 4 elites; 1999 runs, 1999 ok; mean 36.8 s, 5490 iterations per ok run; solver/planned 0.84 (max of a run 1.50)
  np          i,log [4, 400]  best 10        positions 20% 18% 12% 18%
  cr          r     [0.5, 1]  best 0.8071    positions 61% 59% 53% 62%
  fmin        r     [0, 0.8]  best 0.0252    positions 3% 4% 6% 5% <-- EDGE (4 of 4 elites)
  fspan       r     [0, 0.8]  best 0.1152    positions 14% 15% 17% 14%
  -> EDGE: fmin
== de-f-narrow: 4 elites; 2000 runs, 2000 ok; mean 34.4 s, 3902 iterations per ok run; solver/planned 0.79 (max of a run 1.48)
  np          i     [10, 50]  best 47        positions 92% 92% 95% 95% <-- EDGE (4 of 4 elites)
  cr          r     [0.5, 1]  best 0.9342    positions 87% 81% 84% 85%
  fmin        r     [0.1, 0.8]  best 0.1646    positions 9% 9% 6% 4% <-- EDGE (4 of 4 elites)
  fspan       r     [0, 0.8]  best 0.0974    positions 12% 3% 5% 4% <-- EDGE (3 of 4 elites)
  -> EDGE: np, fmin, fspan
== de-f-wide1: 3 elites; 2000 runs, 2000 ok; mean 30.9 s, 3212 iterations per ok run; solver/planned 0.70 (max of a run 1.59)
  np          i     [10, 100]  best 89        positions 88% 90% 90% <-- EDGE (2 of 3 elites)
  cr          r     [0.5, 1]  best 0.9361    positions 87% 83% 84%
  fmin        r     [0.01, 0.8]  best 0.0148    positions 1% 1% 1% <-- EDGE (3 of 3 elites)
  fspan       r     [0, 0.8]  best 0.0836    positions 10% 10% 10%
  -> EDGE: np, fmin
== de-f-wide2: 4 elites; 2000 runs, 2000 ok; mean 31.0 s, 3514 iterations per ok run; solver/planned 0.66 (max of a run 1.43)
  np          i     [10, 100]  best 74        positions 71% 74% 76% 73%
  cr          r     [0.5, 1]  best 0.9705    positions 94% 93% 94% 95% <-- EDGE (4 of 4 elites)
  fmin        r     [0.01, 0.8]  best 0.0199    positions 1% 0% 1% 3% <-- EDGE (4 of 4 elites)
  fspan       r     [0, 0.8]  best 0.0418    positions 5% 4% 3% 2% <-- EDGE (4 of 4 elites)
  -> EDGE: cr, fmin, fspan
== de-f-wide3: 4 elites; 2000 runs, 2000 ok; mean 38.3 s, 4317 iterations per ok run; solver/planned 0.77 (max of a run 1.45)
  np          i     [10, 200]  best 10        positions 0% 1% 2% 1% <-- EDGE (4 of 4 elites)
  cr          r     [0.5, 1]  best 0.858     positions 72% 71% 87% 81%
  fmin        r     [0, 0.8]  best 0.0735    positions 9% 8% 8% 14% <-- EDGE (3 of 4 elites)
  fspan       r     [0, 0.8]  best 0.0069    positions 1% 6% 3% 5% <-- EDGE (4 of 4 elites)
  -> EDGE: np, fmin, fspan
== ga-f: 4 elites; 2000 runs, 2000 ok; mean 24.7 s, 2307 iterations per ok run; solver/planned 0.52 (max of a run 1.89)
  mu          i     [4, 60]  best 7         positions 5% 2% 12% 16% <-- EDGE (2 of 4 elites)
  lambda      i     [1, 100]  best 19        positions 18% 16% 15% 6%   (single elite at an edge: 1 of 4)
  nelite      i     [1, 10]  best 3         positions 22% 44% 33% 33%
  nclose      i     [2, 20]  best 14        positions 67% 56% 61% 67%
  target      r     [0.05, 0.5]  best 0.2204    positions 38% 24% 38% 46%
  repair      r     [0, 1]  best 0.438     positions 44% 76% 46% 39%
  divafter    i,log [100, 20000]  best 1900      positions 56% 1% 68% 64%   (single elite at an edge: 1 of 4)
  -> EDGE: mu; single elites only: lambda, divafter
== ga-f-narrow: 3 elites; 2000 runs, 2000 ok; mean 25.0 s, 2856 iterations per ok run; solver/planned 0.51 (max of a run 1.95)
  mu          i     [4, 60]  best 12        positions 14% 12% 11%
  lambda      i     [4, 100]  best 5         positions 1% 0% 7% <-- EDGE (3 of 3 elites)
  nelite      i     [1, 10]  best 3         positions 22% 22% 22%
  nclose      i     [2, 20]  best 7         positions 28% 33% 22%
  target      r     [0.05, 0.5]  best 0.4143    positions 81% 75% 73%
  repair      r     [0, 1]  best 0.7978    positions 80% 78% 71%
  divafter    i,log [100, 20000]  best 16074     positions 96% 84% 99% <-- EDGE (2 of 3 elites)
  -> EDGE: lambda, divafter
== grasp: 2 elites; 2000 runs, 2000 ok; mean 44.0 s, 2899 iterations per ok run; solver/planned 1.01 (max of a run 1.77)
  alpha       r,log [0.001, 1]  best 0.056     positions 58% 58%
  -> no parameter with the best or half of the elites within 10% of a bound
== grasp-narrow: 2 elites; 1997 runs, 1997 ok; mean 44.8 s, 3028 iterations per ok run; solver/planned 1.01 (max of a run 1.71)
  alpha       r     [0.01, 0.6]  best 0.0367    positions 5% 77% <-- EDGE (1 of 2 elites)
  -> EDGE: alpha
== grasppr-f: 3 elites; 2000 runs, 2000 ok; mean 38.6 s, 6409 iterations per ok run; solver/planned 0.92 (max of a run 1.33)
  alpha       r     [0.01, 0.5]  best 0.2399    positions 47% 42% 77%
  elite       i,log [4, 1000]  best 64        positions 50% 51% 41%
  pevo        r     [0, 1]  best 0.4866    positions 49% 53% 38%
  -> no parameter with the best or half of the elites within 10% of a bound
== grasppr-f-narrow: 3 elites; 2000 runs, 2000 ok; mean 41.0 s, 4720 iterations per ok run; solver/planned 0.95 (max of a run 1.56)
  alpha       r     [0.01, 0.5]  best 0.2442    positions 48% 41% 47%
  elite       i     [4, 20]  best 17        positions 81% 94% 88%   (single elite at an edge: 1 of 3)
  pevo        r     [0, 0.5]  best 0.3833    positions 77% 94% 81%   (single elite at an edge: 1 of 3)
  -> no parameter with the best or half of the elites within 10% of a bound; single elites only: elite, pevo
== grasppr-f-wide1: 3 elites; 2000 runs, 2000 ok; mean 37.1 s, 6938 iterations per ok run; solver/planned 0.87 (max of a run 1.49)
  alpha       r     [0.01, 0.5]  best 0.3847    positions 76% 16% 20%
  elite       i     [4, 60]  best 49        positions 80% 86% 86%
  pevo        r     [0, 1]  best 0.9216    positions 92% 87% 92% <-- EDGE (2 of 3 elites)
  -> EDGE: pevo
== ig-f: 3 elites; 2047 runs, 2044 ok; mean 41.6 s, 20481 iterations per ok run; solver/planned 0.94 (max of a run 2.15)
  frac        r     [0.02, 0.3]  best 0.1107    positions 32% 33% 38%
  temp        r,log [0.001, 0.5]  best 0.2143    positions 86% 86% 86%
  -> no parameter with the best or half of the elites within 10% of a bound
== ils-f: 4 elites; 2000 runs, 2000 ok; mean 48.1 s, 10827 iterations per ok run; solver/planned 1.11 (max of a run 1.91)
  pmin        i     [1, 20]  best 2         positions 5% 100% 5% 89% <-- EDGE (3 of 4 elites)
  prange      i     [1, 60]  best 47        positions 78% 47% 83% 34%
  failfactor  r,log [0.2, 2000]  best 12.67     positions 45% 51% 48% 32%
  alpha       r,log [0.001, 0.6]  best 0.0011    positions 1% 50% 12% 22% <-- EDGE (1 of 4 elites)
  -> EDGE: pmin, alpha
== ils-f-narrow: 3 elites; 2000 runs, 2000 ok; mean 49.6 s, 20544 iterations per ok run; solver/planned 1.12 (max of a run 2.22)
  pmin        i     [1, 10]  best 3         positions 22% 0% 22%   (single elite at an edge: 1 of 3)
  prange      i     [1, 12]  best 12        positions 100% 100% 100% <-- EDGE (3 of 3 elites)
  failfactor  r,log [1, 60]  best 1.8982    positions 16% 72% 14%
  alpha       r     [0.01, 0.6]  best 0.3587    positions 59% 27% 57%
  -> EDGE: prange; single elites only: pmin
== ils-f-wide1: 4 elites; 2000 runs, 2000 ok; mean 49.5 s, 13390 iterations per ok run; solver/planned 1.14 (max of a run 2.31)
  pmin        i     [1, 10]  best 7         positions 67% 78% 22% 89%
  prange      i     [1, 30]  best 27        positions 90% 90% 38% 48%
  failfactor  r,log [1, 60]  best 27.7519   positions 81% 79% 68% 70%
  alpha       r     [0.01, 0.6]  best 0.2298    positions 37% 34% 19% 2%   (single elite at an edge: 1 of 4)
  -> no parameter with the best or half of the elites within 10% of a bound; single elites only: alpha
== ils-f-wide2: 4 elites; 1999 runs, 1999 ok; mean 49.8 s, 13140 iterations per ok run; solver/planned 1.13 (max of a run 2.05)
  pmin        i     [1, 10]  best 9         positions 89% 33% 89% 100%   (single elite at an edge: 1 of 4)
  prange      i     [1, 30]  best 15        positions 48% 76% 48% 93%   (single elite at an edge: 1 of 4)
  failfactor  r,log [1, 60]  best 2.8469    positions 26% 81% 26% 1%   (single elite at an edge: 1 of 4)
  alpha       r     [0.01, 0.6]  best 0.0361    positions 4% 10% 4% 6% <-- EDGE (4 of 4 elites)
  -> EDGE: alpha; single elites only: pmin, prange, failfactor
== ils-f-wide3: 3 elites; 2000 runs, 2000 ok; mean 49.5 s, 10132 iterations per ok run; solver/planned 1.14 (max of a run 2.14)
  pmin        i     [1, 20]  best 14        positions 68% 68% 63%
  prange      i     [1, 60]  best 37        positions 61% 63% 78%
  failfactor  r,log [0.2, 60]  best 37.8413   positions 92% 90% 76% <-- EDGE (2 of 3 elites)
  alpha       r,log [0.001, 0.6]  best 0.0013    positions 4% 4% 11% <-- EDGE (2 of 3 elites)
  -> EDGE: failfactor, alpha
== lns: 2 elites; 2000 runs, 2000 ok; mean 44.6 s, 142308 iterations per ok run; solver/planned 0.99 (max of a run 1.65)
  qlo         r     [0.01, 0.2]  best 0.1415    positions 69% 69%
  qhi         r     [0.05, 0.5]  best 0.2506    positions 45% 44%
  -> no parameter with the best or half of the elites within 10% of a bound
== pso: 4 elites; 1999 runs, 1999 ok; mean 35.8 s, 47403 iterations per ok run; solver/planned 0.83 (max of a run 1.87)
  w0          r     [0.5, 1.2]  best 0.7427    positions 35% 40% 35% 47%
  w1          r     [0.01, 0.8]  best 0.3096    positions 38% 61% 4% 47%   (single elite at an edge: 1 of 4)
  c1          r     [0.5, 2.5]  best 1.2961    positions 40% 16% 32% 20%
  c2          r     [0.5, 2.5]  best 2.101     positions 80% 12% 88% 3%   (single elite at an edge: 1 of 4)
  vmax        r     [0.1, 1]  best 0.197     positions 11% 86% 23% 85%
  swarm       i     [10, 50]  best 42        positions 80% 85% 55% 72%
  -> no parameter with the best or half of the elites within 10% of a bound; single elites only: w1, c2
== pso-narrow: 4 elites; 2000 runs, 2000 ok; mean 36.6 s, 40241 iterations per ok run; solver/planned 0.84 (max of a run 2.00)
  w0          r     [0.5, 1.2]  best 0.9127    positions 59% 49% 1% 41%   (single elite at an edge: 1 of 4)
  w1          r     [0.1, 0.8]  best 0.1292    positions 4% 14% 62% 21% <-- EDGE (1 of 4 elites)
  c1          r     [0.5, 2.5]  best 1.083     positions 29% 37% 43% 39%
  c2          r     [0.5, 2.5]  best 0.8627    positions 18% 17% 94% 20%   (single elite at an edge: 1 of 4)
  vmax        r     [0.1, 1]  best 0.5289    positions 48% 51% 99% 56%   (single elite at an edge: 1 of 4)
  swarm       i     [10, 50]  best 25        positions 38% 32% 18% 40%
  -> EDGE: w1; single elites only: w0, c2, vmax
== rtr: 2 elites; 2000 runs, 2000 ok; mean 42.9 s, 88501826 iterations per ok run; solver/planned 1.01 (max of a run 1.55)
  dev0        r,log [0.002, 0.1]  best 0.0106    positions 43% 43%
  -> no parameter with the best or half of the elites within 10% of a bound
== sa-f: 3 elites; 2000 runs, 2000 ok; mean 41.0 s, 83617928 iterations per ok run; solver/planned 0.97 (max of a run 1.63)
  resetfactor r,log [2, 100]  best 7.3221    positions 33% 36% 33%
  tfloor      r,log [0.0002, 0.2]  best 0.0307    positions 73% 73% 73%
  -> no parameter with the best or half of the elites within 10% of a bound
== scatter-f: 3 elites; 2000 runs, 2000 ok; mean 48.0 s, 14580 iterations per ok run; solver/planned 1.08 (max of a run 2.45)
  b           i     [6, 20]  best 12        positions 43% 29% 21%
  bdiv        i     [2, 8]  best 6         positions 67% 33% 50%
  -> no parameter with the best or half of the elites within 10% of a bound
== sisr: 4 elites; 2000 runs, 2000 ok; mean 39.6 s, 1669786 iterations per ok run; solver/planned 0.92 (max of a run 1.55)
  cbar        r     [5, 20]  best 17.026    positions 80% 65% 70% 64%
  lmax        i     [5, 40]  best 17        positions 34% 37% 40% 34%
  alpha       r,log [0.001, 0.5]  best 0.0024    positions 14% 42% 53% 52%
  blink       r     [0, 0.1]  best 0.0249    positions 25% 10% 7% 26%   (single elite at an edge: 1 of 4)
  t0          r,log [0.05, 2]  best 1.2649    positions 88% 79% 84% 78%
  tf          r,log [0.0005, 0.05]  best 0.0103    positions 66% 83% 85% 84%
  -> no parameter with the best or half of the elites within 10% of a bound; single elites only: blink
== sisr-narrow: 3 elites; 2000 runs, 2000 ok; mean 39.0 s, 1363848 iterations per ok run; solver/planned 0.89 (max of a run 1.86)
  cbar        r     [5, 20]  best 12.6242   positions 51% 87% 49%
  lmax        i     [5, 20]  best 19        positions 93% 73% 100% <-- EDGE (2 of 3 elites)
  alpha       r,log [0.001, 0.5]  best 0.0036    positions 21% 74% 18%
  blink       r     [0, 0.1]  best 0.0113    positions 11% 9% 18%   (single elite at an edge: 1 of 3)
  t0          r,log [0.05, 2]  best 1.1596    positions 85% 72% 83%
  tf          r,log [0.0005, 0.05]  best 0.0058    positions 53% 86% 50%
  -> EDGE: lmax; single elites only: blink
== ta: 2 elites; 2000 runs, 2000 ok; mean 41.2 s, 86612994 iterations per ok run; solver/planned 1.00 (max of a run 1.52)
  th0         r,log [0.005, 3]  best 0.5893    positions 75% 74%
  -> no parameter with the best or half of the elites within 10% of a bound
== tabu-f: 4 elites; 2000 runs, 1990 ok; mean 51.9 s, 48682 iterations per ok run; solver/planned 1.16 (max of a run 3.20)
  beta0       r     [0.2, 2.5]  best 0.596     positions 17% 8% 36% 44%   (single elite at an edge: 1 of 4)
  betadiv     r     [2, 10]  best 7.0622    positions 63% 56% 52% 64%
  tmin        i     [1, 50]  best 12        positions 22% 8% 18% 2% <-- EDGE (2 of 4 elites)
  tspan       i     [0, 50]  best 40        positions 80% 88% 78% 82%
  h           i     [1, 30]  best 12        positions 38% 24% 41% 31%
  kmax        i     [3, 60]  best 21        positions 32% 30% 44% 33%
  divfactor   r,log [0.1, 10]  best 3.148     positions 75% 76% 78% 30%
  -> EDGE: tmin; single elites only: beta0
== tabu-f-narrow: 2 elites; 2000 runs, 1995 ok; mean 49.4 s, 36254 iterations per ok run; solver/planned 1.15 (max of a run 3.19)
  beta0       r     [0.5, 2.5]  best 1.5033    positions 50% 66%
  betadiv     r     [2, 5]  best 3.3604    positions 45% 4% <-- EDGE (1 of 2 elites)
  tmin        i     [2, 50]  best 9         positions 15% 15%
  tspan       i     [0, 50]  best 9         positions 18% 32%
  h           i     [1, 30]  best 3         positions 7% 7% <-- EDGE (2 of 2 elites)
  kmax        i     [10, 60]  best 13        positions 6% 10% <-- EDGE (2 of 2 elites)
  divfactor   r,log [0.5, 10]  best 1.3686    positions 34% 19%
  -> EDGE: betadiv, h, kmax
== tabu-f-wide1: 4 elites; 2000 runs, 1956 ok; mean 53.7 s, 30166 iterations per ok run; solver/planned 1.21 (max of a run 3.28)
  beta0       r     [0.5, 2.5]  best 0.9279    positions 21% 21% 12% 14%
  betadiv     r     [2, 5]  best 4.6048    positions 87% 90% 84% 83%
  tmin        i     [2, 50]  best 7         positions 10% 0% 25% 8% <-- EDGE (2 of 4 elites)
  tspan       i     [0, 50]  best 25        positions 50% 58% 56% 64%
  h           i     [1, 30]  best 6         positions 17% 14% 21% 14%
  kmax        i     [3, 60]  best 34        positions 54% 67% 58% 46%
  divfactor   r,log [0.5, 10]  best 1.0212    positions 24% 12% 33% 0%   (single elite at an edge: 1 of 4)
  -> EDGE: tmin; single elites only: divfactor
== vns-f: 1 elites; 2000 runs, 2000 ok; mean 40.5 s, 57426 iterations per ok run; solver/planned 0.94 (max of a run 1.94)
  kmax        i     [2, 30]  best 12        positions 36%
  t0          r     [0, 2]  best 0.3128    positions 16%
  -> no parameter with the best or half of the elites within 10% of a bound
== vns-f-narrow: 3 elites; 1999 runs, 1999 ok; mean 40.5 s, 40707 iterations per ok run; solver/planned 0.94 (max of a run 1.71)
  kmax        i     [2, 10]  best 10        positions 100% 100% 100% <-- EDGE (3 of 3 elites)
  t0          r     [0, 2]  best 0.7446    positions 37% 27% 46%
  -> EDGE: kmax
```
