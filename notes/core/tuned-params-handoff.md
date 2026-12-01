# Tuned parameters: hand-over from the tuning chat to the coding / main-study chat

Written 2026-11-22, rewritten 2026-11-25 about 08:30 Kuwait after the last cluster archive (sha256 `6ec5bcc4be26efb833986676b9edd254dd245a01824d2bbdc20ca36274d7918b`). **All 18 tunable methods are tuned on the institutional cluster (decision of the author, 2026-11-22 13:57 Kuwait) and all 18 values below are final: in every final run no parameter sits at a bound that we set ourselves (code floors and natural bounds excepted); nothing is running on the cluster.** The values of de-f, ils-f, tabu-f and grasppr-f changed in the fourth and fifth pass (2026-11-24); earlier values of these four are obsolete. The GitHub values are only a cross-check (suffix `-github` in the repository). Details, elites, edge checks and caveats: `claude/vrp-learn-core/irace-cluster-results.md`. Ranges, queue and open items: `claude/vrp-learn-core/irace-cluster-plan.md`. Source of every value: `MicheleCedolin/VRP-Learn-core`, `tuning/results/<method>/best_config.txt` (latest commit 164e707; `tuning/ranges.tsv` lists the ranges of the 18 final runs). The default-parameter study (cluster jobs 154555-154562, `vrp_hpc_v2`) must not be touched or overwritten.

Open points that do not block the main study: optional passes that the data do not require (about 5 h; the author decides): aco rho, sisr alpha and t0, ig-f temp, pso vmax and c2, tabu-f tspan (`irace-cluster-results.md`, section 4). Commit 6bbee1f of the repository (ga-f lambda row) still has the author "Claude" (fixing it needs a force push; the author decides).

## 1. Final tuned parameters (cluster; use these)

| method | parameter flags for `vrp_experiments` | default | irace range changed from the C++ table | note |
|---|---|---|---|---|
| alns-f | `--param w=0.0966 --param cool=0.0101 --param react=0.1355 --param eta=0.0633 --param xi=0.3906 --param qmax=83 --param s1=23.2075 --param s2=38.4836 --param s3=35.1109 --param seg=130` | w 0.05, cool 0.00193, react 0.1, eta 0.025, xi 0.4, qmax 100, s1 33, s2 9, s3 13, seg 100 | C++ table | five nearly tied elites (flat response); solver / planned 0.90 |
| aco | `--param alpha=3.5482 --param beta=6.0817 --param rho=0.2683 --param ants=11` | alpha 1, beta 3, rho 0.1, ants 10 | C++ table | no edge; four elites; 0.89 |
| lns | `--param qlo=0.1415 --param qhi=0.2506` | qlo 0.05, qhi 0.2 | C++ table | no edge; two elites agree; 0.99 |
| pso | `--param w0=0.7427 --param w1=0.3096 --param c1=1.2961 --param c2=2.101 --param vmax=0.197 --param swarm=42` | w0 0.9, w1 0.4, c1 1.5, c2 1.5, vmax 0.5, swarm 20 | w1 0.01-0.8 | no edge for the best; the four elites are spread (c1 0.83-1.30, c2 0.74-2.25, vmax 0.20-0.87): flat or multimodal; 0.83 |
| rtr | `--param dev0=0.0106` | dev0 0.02 | C++ table | no edge; flat response; 1.01 |
| sa-f | `--param resetfactor=7.3221 --param tfloor=0.0307` | resetfactor 20, tfloor 0.002 | tfloor 0.0002-0.2 log | no edge; three elites agree; 0.97 |
| scatter-f | `--param b=12 --param bdiv=6` | b 10, bdiv 4 | C++ table | no edge; flat response; 1.08 |
| sisr | `--param cbar=17.026 --param lmax=17 --param alpha=0.0024 --param blink=0.0249 --param t0=1.2649 --param tf=0.0103` | cbar 10, lmax 10, alpha 0.01, blink 0.01, t0 0.45, tf 0.0045 | lmax 5-40 | no edge (lmax 17 inside 5-40); 0.92 |
| ta | `--param th0=0.5893` | th0 0.05 | th0 0.005-3 log | no edge; two elites agree; 1.00 |
| grasppr-f | `--param alpha=0.2399 --param elite=64 --param pevo=0.4866` | alpha 0.2, elite 10, pevo 0.1 | alpha 0.01-0.5, elite 4-1000 log, pevo 0-1 | fifth pass, final; elite 64 and pevo 0.49 inside 4-1000 (log) and 0-1; the fourth pass had them at 80-92 % of 4-60 and 0-1; GitHub run alpha 0.376, elite 20, pevo 0.218; 0.92 |
| ga-f | `--param mu=7 --param lambda=19 --param nelite=3 --param nclose=14 --param target=0.2204 --param repair=0.438 --param divafter=1900` | mu 25, lambda 40, nelite 4, nclose 5, target 0.2, repair 0.5, divafter 4000 | mu 4-60, lambda 1-100, nclose 2-20, divafter 100-20000 log | mu 7 at the code floor (`max(4, mu)`), lambda 19 inside 1-100; ran at 0.52 of the planned time |
| brkga-f | `--param pop=7 --param pe=0.2832 --param pm=0.0566 --param restart=69` | pop 30, pe 0.2, pm 0.15, restart 30 | pop 6-80 | pop 7 at the code floor (`max(6, pop)`); pm 0.0566 gives zero mutants at pop 7 (pm < 0.0714); the first pass (pop 16, pm 0.21) was a different region; 0.85 |
| de-f | `--param np=10 --param cr=0.8071 --param fmin=0.0252 --param fspan=0.1152` | np 20, cr 0.9, fmin 0.4, fspan 0.5 | np 4-400 log, fmin 0-0.8 | fifth pass, final; np 10 (7-10 in the four elites, floor 4 of the code), fmin 0.0252 at its natural bound 0 (mean F 0.08-0.11); earlier passes: np 89 and 74 (same ranges), np 10 at our lower bound (np 10-200); 0.84 |
| grasp | `--param alpha=0.056` | alpha 0.2 | alpha 0.001-1 log | no edge; two elites agree; GitHub run 0.084; 1.01 |
| ig-f | `--param frac=0.1107 --param temp=0.2143` | frac 0.1, temp 0.05 | C++ table | no edge, three elites; the GitHub run agrees (frac 0.0972, temp 0.1688); resumed after a node memory failure; 0.94 |
| ils-f | `--param pmin=2 --param prange=47 --param failfactor=12.67 --param alpha=0.0011` | pmin 2, prange 3, failfactor 5, alpha 0.3 | pmin 1-20, prange 1-60, failfactor 0.2-2000 log, alpha 0.001-0.6 log | fifth pass, final; pmin and prange are bimodal (pmin 2 / 20 / 2 / 18) but pmin + prange - 1 is 48, 48, 51, 38; alpha 0.0011 at the RCL=1 limit; failfactor interior of 0.2-2000; 1.11 |
| tabu-f | `--param beta0=0.596 --param betadiv=7.0622 --param tmin=12 --param tspan=40 --param h=12 --param kmax=21 --param divfactor=3.148` | beta0 1.5, betadiv 3, tmin 5, tspan 5, h 10, kmax 40, divfactor 2 | beta0 0.2-2.5, betadiv 2-10, tmin 1-50, tspan 0-50, h 1-30, kmax 3-60, divfactor 0.1-10 log | fourth pass, final; betadiv 7.06 interior of 2-10; tmin at its natural bound in 2 of 4 elites; tspan 40 at 80 % of 0-50 (borderline, all elites at 78-88 %); 10 timeouts in 2000 tuning runs and solver / planned 1.16 |
| vns-f | `--param kmax=12 --param t0=0.3128` | kmax 6, t0 0.5 | kmax 2-30 | one elite; kmax 12 inside 2-30; 0.94 |

Tab-separated table (value and default per parameter; the defaults are those of `params/<method>_default.txt`):

```
method	param	value	default
alns-f	w	0.0966	0.05
alns-f	cool	0.0101	0.00193
alns-f	react	0.1355	0.1
alns-f	eta	0.0633	0.025
alns-f	xi	0.3906	0.4
alns-f	qmax	83	100
alns-f	s1	23.2075	33
alns-f	s2	38.4836	9
alns-f	s3	35.1109	13
alns-f	seg	130	100
aco	alpha	3.5482	1
aco	beta	6.0817	3
aco	rho	0.2683	0.1
aco	ants	11	10
lns	qlo	0.1415	0.05
lns	qhi	0.2506	0.2
pso	w0	0.7427	0.9
pso	w1	0.3096	0.4
pso	c1	1.2961	1.5
pso	c2	2.101	1.5
pso	vmax	0.197	0.5
pso	swarm	42	20
rtr	dev0	0.0106	0.02
sa-f	resetfactor	7.3221	20
sa-f	tfloor	0.0307	0.002
scatter-f	b	12	10
scatter-f	bdiv	6	4
sisr	cbar	17.026	10
sisr	lmax	17	10
sisr	alpha	0.0024	0.01
sisr	blink	0.0249	0.01
sisr	t0	1.2649	0.45
sisr	tf	0.0103	0.0045
ta	th0	0.5893	0.05
grasppr-f	alpha	0.2399	0.2
grasppr-f	elite	64	10
grasppr-f	pevo	0.4866	0.1
ga-f	mu	7	25
ga-f	lambda	19	40
ga-f	nelite	3	4
ga-f	nclose	14	5
ga-f	target	0.2204	0.2
ga-f	repair	0.438	0.5
ga-f	divafter	1900	4000
brkga-f	pop	7	30
brkga-f	pe	0.2832	0.2
brkga-f	pm	0.0566	0.15
brkga-f	restart	69	30
de-f	np	10	20
de-f	cr	0.8071	0.9
de-f	fmin	0.0252	0.4
de-f	fspan	0.1152	0.5
grasp	alpha	0.056	0.2
ig-f	frac	0.1107	0.1
ig-f	temp	0.2143	0.05
ils-f	pmin	2	2
ils-f	prange	47	3
ils-f	failfactor	12.67	5
ils-f	alpha	0.0011	0.3
tabu-f	beta0	0.596	1.5
tabu-f	betadiv	7.0622	3
tabu-f	tmin	12	5
tabu-f	tspan	40	5
tabu-f	h	12	10
tabu-f	kmax	21	40
tabu-f	divfactor	3.148	2
vns-f	kmax	12	6
vns-f	t0	0.3128	0.5
```

Methods with no tunable parameter (msls, rkrs): nothing to hand over; they run as in the default study.

## 2. What is not final

Nothing. Superseded runs in `tuning/results/` (not for the study): `*-narrow` (first pass of the same method on the cluster), `*-wide1`, `*-wide2`, `*-wide3` (second, third and fourth pass; for de-f and ils-f `-wide1` and `-wide2` are two runs with the same ranges), `ga-f-wide1` (first ga-f run, lambda 4-100) and `*-github` (GitHub cross-check). The directory named after the method is the final run (last pass).

## 3. How to run the tuned study (rules that keep the comparison valid)

1. `--param name=value` is a single map per call of `vrp_experiments`, so call once per method (several methods in one call would pass the same values to all of them). Everything else identical to the default study: same 167 instance files (md5 guard `tuning/data.md5`), same F = 24 s per 100 customers, same 10 seeds, same options; only `--methods` and `--param` differ. (The coding chat's `--params-file` takes the TSV table above as it is.)
2. Write tuned results to a separate output directory and mark them `tuned` (a column or directory name), so the default-parameter results stay intact and the two can be paired by instance and seed.
3. Hold-out: the parameters were fitted on the 28 training instances (`tuning/split/train.txt`). Running all 167 instances is fine (same size as the default study), but the paper's tuned-vs-default comparison must be reported separately for the 139 test instances (`tuning/split/test.txt`, the headline) and the 28 training instances (optimistic by construction).
4. A ranking of methods against each other should be computed with all methods tuned or all default, never a mixture; a study with only some methods tuned is a pilot.
5. Realized time: record the realized solver time of every run in the tuned study (as in `trlog.txt`: solver seconds against planned = F x n / 100) and report solver / planned for default and tuned runs of each method. During tuning on the cluster (final runs) the ratio was 0.52 (ga-f), 0.83 (pso), 0.84 (de-f), 0.85 (brkga-f), 0.89 (aco), 0.90 (alns-f), 0.92 (sisr, grasppr-f), 0.94 (vns-f, ig-f), 0.97 (sa-f), 0.99 (lns), 1.00 (ta), 1.01 (rtr, grasp), 1.08 (scatter-f), 1.11 (ils-f) and 1.16 (tabu-f); a tuned configuration that overshoots its budget has an advantage over the default in a tuned-vs-default comparison, and one that undershoots (ga-f, de-f) is disadvantaged. tabu-f timed out in 10 of 2000 tuning runs (7 on X-n308-k13, 3 on X-n513-k21): watch the hard timeout (3 x planned + 30 s) in the main study.
6. Rough cost (to confirm with the author before starting): all 18 tuned methods about 43 h on the resources of the default study (one method is about 1/20 of the default study). Replace this with the measured wall time of the finished default study.

## 4. Points for the paper (Section 5.3)

* Tuning: irace 4.5.1, 2000 experiments per method, F = 24, 28 training instances, seed 1, all 18 methods on the same platform (author's institutional cluster, 16 slots of a shared 64-thread node, Xeon E5-2698 v3, variable load; 1 h 19 min to 2 h 40 min and 15-30 core-hours per method). The time budget is converted to iterations per run, so budgets are equal in planned wall time, not in iterations. A first set of runs on GitHub-hosted runners (4 vCPU, recent AMD EPYC / Intel Xeon) is kept as a consistency check across CPU generations: ta, sa-f, scatter-f, grasp and ig-f agree closely; rtr, grasppr-f and the mean tenure of tabu-f agree in the region; ils-f and tabu-f disagree in parameter values (flat or ridge-shaped response; `irace-cluster-results.md`, section 5).
* Realized time: solver time / planned time (sum over ok runs of the solver seconds over the sum of the planned seconds) differs by method (item 5 above); a method was tuned for the time it actually ran; ga-f at about half and de-f at five sixths of the planned time were evaluated in the main study at the full time, so their tuned-vs-default gain is, if anything, understated, while for methods that overshoot (tabu-f 1.16, ils-f 1.11, scatter-f 1.08) part of a gain may be extra time (decision of the author: no `--pilot` for the tuning; the deviation is reported).
* Ranges that differ from the first proposals of the C++ table (table to range used): ga-f mu 10-60 to 4-60, lambda 10-100 to 1-100, nclose 2-10 to 2-20, divafter 500-20000 to 100-20000 (log); ils-f pmin 1-4 to 1-20, prange 1-6 to 1-60, failfactor 1-20 to 0.2-2000 (log), alpha 0.05-0.6 to 0.001-0.6 (log); sa-f tfloor 0.0002-0.02 to 0.0002-0.2 (log); ta th0 0.005-0.3 to 0.005-3 (log); tabu-f beta0 1-2.5 to 0.2-2.5, betadiv 2-5 to 2-10, tmin 2-15 to 1-50, tspan 0-15 to 0-50, h 5-30 to 1-30, kmax 10-60 to 3-60, divfactor 0.5-10 to 0.1-10 (log); pso w1 0.1-0.8 to 0.01-0.8; sisr lmax 5-20 to 5-40; grasp alpha 0.05-0.6 to 0.001-1 (log); grasppr-f alpha 0.05-0.5 to 0.01-0.5, elite 4-20 to 4-1000 (log), pevo 0-0.5 to 0-1; brkga-f pop 15-80 to 6-80; de-f np 10-50 to 4-400 (log) and fmin 0.1-0.8 to 0-0.8; vns-f kmax 2-10 to 2-30 (the C++ `methodParams` table itself is unchanged; the full list is `tuning/ranges.tsv`). Bounds that cannot or need not be moved: ga-f mu (code floor 4), brkga-f pop (code floor 6) and pm (zero mutants below 0.0714 at pop 7), de-f np (floor 4), cr (natural bound 1), fmin and fspan (natural bound 0), tabu-f h and tmin (natural bound 1), ils-f pmin (code floor 1) and alpha (restricted candidate list of size 1 below about 0.001). The ta and sa-f optima lay beyond the old bounds (ta th0 0.2976 to 0.586 and 0.589 on the cluster, sa-f tfloor 0.018 to 0.0308 and 0.0307); pso w1 moved from 0.129 (edge) to 0.31 after the widening; ils-f failfactor, de-f np, grasppr-f elite and tabu-f betadiv needed ranges up to 2000, 400, 1000 and 10 before their optima were interior (the four optima were first at bounds that we had set; this is the reason for the fourth and fifth pass).
* Reproducibility of irace: de-f and ils-f were run twice with identical ranges (the planned third pass did not receive its new ranges) and then twice more with wider ranges. The small scale factor of de-f (mean F 0.04-0.11) and the large perturbation of ils-f (mean 16-34 moves, upper end 48 in the final run) are stable; the de-f population (np 89, 74, 10 in three passes), the ils-f restart parameters (failfactor 27.8, 2.8, 12.7; alpha 0.23, 0.036, 0.0011) and the split of ils-f into pmin and prange are not: weakly identified at this budget (flat response). Report the runs; the final value is the last pass.
* ig-f: the first cluster job died of a node memory error after 998 runs and was resumed from irace's saved state (statistically equivalent to an uninterrupted run); 47 aborted rows stay in `trlog.txt` and are excluded from the realized-time statistics.
* Observations (training set; hypotheses unless stated): alns-f: the code default 33/9/13 has s2 < s3 and the code does not enforce an order; in the tuned best s1 is the smallest of the three and the three are close, so the adaptive weights probably discriminate little at this budget (ablation as further research). pso: inertia decreases (w0 0.74 > w1 0.31), social coefficient c2 above the default (2.1 against 1.5) but the elites are spread. grasppr-f: far larger elite pool (64 against 10; the pool only grows by insertions, so it fills slowly), about five times the default relinking probability (0.49 against 0.1), alpha 0.24 (default 0.2). scatter-f: slightly larger reference set (12 against 10) and stronger regeneration (6 against 4). sa-f: resetfactor 7.3 against 20 and tfloor fifteen times the default; ta: th0 twelve times the default. ga-f: smaller sub-population and generation (mu 7, lambda 19 against 25 and 40), nclose 14 against 5. sisr: longer strings (lmax 17 against 10), alpha 0.0024. aco: alpha 3.5 and beta 6.1 against 1 and 3, rho 0.27. lns: removal fractions 0.14-0.25 against 0.05-0.2. brkga-f: a population of 7 (code floor) without mutants (pm below the zero-mutant threshold), pe 0.28 against 0.2, restart parameter 69 against 30. de-f: a small population (10 against 20; the floor of the code is 4), a small scale factor (mean F 0.08 against 0.65 as default) and a crossover rate of 0.81 (default 0.9). grasp: a greedier restricted candidate list (alpha 0.056 against 0.2). ig-f: frac 0.11 against 0.1 (about the default), temp 0.21 against 0.05 (four times the default). ils-f: far larger perturbation (2 + U{0..46} moves, mean 25 against 3), restarts after n + 12.7 x routes failures (default 5) and purely greedy restart construction (alpha 0.0011 against 0.3). tabu-f: longer tenure (12-52, mean 32, against 5-10), betadiv 7.06 against 3, smaller beta0 (0.60 against 1.5), h 12 against 10, kmax 21 against 40, divfactor 3.1 against 2. vns-f: kmax 12 against 6, t0 0.31 against 0.5. Name the parameters per method (sisr.alpha, aco.alpha, grasp.alpha, grasppr-f.alpha, ils-f.alpha are different quantities).
* All values here are training-set results; tuned-vs-default on the test instances is still to be measured.
