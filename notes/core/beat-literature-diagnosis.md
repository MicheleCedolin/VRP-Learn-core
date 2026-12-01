# Why ga-f and sisr stay behind HGS-CVRP / SISR, and what could close the gap (diagnosis, 2026-11-29; speed engineering added the same day)

Question of the author (29 Nov, after `long-budget-results.md`): is the coding of the heuristics weak or is something missing; how do we get past the reference solvers. Sections 1-8 are the diagnosis (existing results, a code reading of `cpp/src/methods_full.inc`, `metaheuristics.cpp`, `localsearch.cpp`, a gprof profile and three short equal-time runs on the sandbox, 2 vCPU Xeon 2.1 GHz). Section 9 records what was done afterwards (decision: options 0 and 1 together, improved ga-f / sisr replace the old ones in the main study).

## 1. Where we stand (same 20 X instances, mean gap %, literature at Tmax, ours F = 268 read at 2.69 n s)
HGS-CVRP 0.156, SISR (Guillen et al. reproduction, Java, run at the same Tmax in Vidal 2022) 0.175, FILO 0.240, **ours sisr 0.251**, HGS-2012 0.283, **ours ga-f 0.446**. So sisr is at the level of FILO / HGS-2012; ga-f is 2.9 x HGS-CVRP although it is built on the same scheme.

## 2. The loss has two different causes (F = 268 runs, `bench_*.csv`, columns c50 / c75 / c100 / seconds_to_best)
| group | ga-f gap | HGS-CVRP gap | ga-f: no improvement after 50 % / 75 % of the time | ga-f: median time of best / budget | sisr gap | sisr no improvement after 75 % |
|---|---|---|---|---|---|---|
| S (n <= 250, 6 inst.) | 0.198 | 0.001 | 67 % / 87 % | 0.17 | 0.139 | 80 % |
| M (251-500, 7 inst.) | 0.365 | 0.131 | 27 % / 56 % | 0.69 | 0.257 | 44 % |
| L (> 500, 7 inst.) | 0.717 | 0.313 | 6 % / 17 % | 0.96 | 0.336 | 1 % |
* Small instances: ga-f stops improving early and ends 0.2 % above the best known where HGS-CVRP is at the optimum: stagnation, not lack of time.
* Large instances: both still improve at the end of the budget: limited by time (throughput).
* Instance specific: ga-f F = 268 gaps X-n247-k50 0.607 (HGS-CVRP 0.008), X-n359-k29 0.663 (0.223), X-n670-k130 1.226 (0.305), X-n1001-k43 1.154 (0.576), but X-n167-k10 0.013, X-n275-k28 0.072.

## 3. Parameters were tuned at F = 24 and used at F = 268
ga-f tuned: mu 7, lambda 19, nclose 14, nelite 3, divafter 1900 (HGS-CVRP defaults: 25, 40, 5, 4, restart after 20,000 iterations without improvement). sisr tuned: cbar 17, lmax 17, alpha 0.0024, blink 0.0249, t0 1.265, tf 0.0103. A small population converges fast (good at 0.24 n s) and may stagnate at 11 x the budget. **Hypothesis, not tested.** Test: ga-f with the HGS-CVRP parameters at F = 268 (package `vrp_hpc_gapar`, submitted 29 Nov 01:07 cluster time as job 155229, results pending, see section 9).

## 4. Code reading (facts)
* ga-f follows HGS-CVRP in structure (feasible / infeasible sub-populations, penalty adaptation every 100 offspring to 20 % feasible, biased fitness with broken-pairs distance, 4 mu random start individuals, repair x10 with probability 0.5, order crossover + optimal split, SWAP*). Differences: granular neighbourhood k = 12 (HGS-CVRP 20), SWAP* recomputes the top-3 insertion lists for every route pair (sort + vector allocations inside the pair loops; HGS-CVRP caches them per route and prunes route pairs by overlapping polar sectors), after every applied move all customers of the touched routes are re-queued (HGS-CVRP skips pairs whose routes did not change since the last test), restart keeps the best third of each sub-population instead of starting a new population.
* sisr follows Christiaens and Vanden Berghe (string ruin, split string, blink, SA; recreate orders random 4 / demand 4 / far 2 / close 1). No fleet-minimisation phase.
* Library header: "Teaching-grade: not tuned to reproduce published results"; build flags keep results bit-for-bit reproducible (`-ffp-contract=off`; no `-march=native`, no `-ffast-math`).

## 5. Profile (gprof, flat; ga-f default parameters on X-n275-k28, about 9 s of CPU; sisr default on X-n1001-k43, 2e6 iterations)
Caveat: the profiled tree (sandbox clone of the repository) is older than the delivered binary (no `--tuned`, no `--pilot`); shares may differ slightly.
* ga-f: generic move evaluator `eval` 30.6 %, `bestPair` 20.3 %, `delta1` 13.0 %, `delta2` 7.2 % = 71 % (350 M `eval` calls in 2,470 local searches: about 16 candidate moves per ordered pair (u, v)); SWAP* about 17 % (swapStar 5.3, top3 3.8, std::sort internals 6.6, vector reallocation 1.8). So the earlier suspicion "SWAP* is the bottleneck" is only partly right.
* sisr: `recreate` 87.7 %, `ruin` 4.6 %, `recompute` 2.2 %, state copy 0.5 %. The per-iteration copy of the state is not a problem; the position scan of the insertion is.

## 6. Equal-time check against PyVRP 0.14.1 (pip; default parameters; HGS-CVRP source build was blocked by the environment, so the open-source reference is PyVRP, not HGS-CVRP itself)
| instance, time | PyVRP cost (iterations) | ga-f tuned cost (iterations) | ga-f default parameters |
|---|---|---|---|
| X-n101-k25, 60 s, seeds 1, 2 | 27591, 27591 (145,738; 158,049) | 27591, 27591 (76,724; 78,501) | not run |
| X-n275-k28, 164 s, seed 1 | 21293 (+0.226 %; 220,037) | 21245 = optimum (34,851) | 21245 = optimum (30,117) |
Throughput: PyVRP 2,430 it/s (n = 100) and 1,338 it/s (n = 274); ga-f 1,266 and 206 it/s: 1.9 x and 6.5 x slower per iteration (not the same parameters, the same wall time). Only three runs: no evidence about the average, only that the quality per iteration of ga-f is not poor on these instances and that its throughput is the lower one.

## 7. Options (costs are estimates, scaled from the F = 268 package: 483 core-h for 5 methods x 20 instances x 10 seeds with pilots, i.e. about 97 core-h per method)
0. ga-f with HGS-CVRP parameters at F = 268, 13 instances with n <= 491 (sum n 3,657), 5 seeds, pilots: about 21.8 core-h, about 3 h wall on 13 slots (longest cell X-n491-k59 dominates). No code change. Tests section 3. **Submitted (section 9).**
1. Speed engineering without changing the search. **Done in a scratch copy (section 9).**
2. Re-tuning at F = 96 or 268 (scaled from 437 core-h for the F = 24 tuning of 18 methods, about 24 core-h per method): sisr + ga-f at F = 96 about 200 core-h (6-7 h on 32 slots), at F = 268 about 540 core-h. Not started; to be re-estimated with the faster code (more iterations per second changes the budgets).
3. Hybrid ga-f with ruin-and-recreate in the education (HGSRR: Simensen, Hasle and Stalhane 2022, Journal of Heuristics 28, 2022; reported to beat existing algorithms in final gap and primal integral under limited time); our library has both parts (`RRState` of sisr, education of ga-f). The only route with a real chance to pass HGS-CVRP; success not guaranteed.
Paper decision (29 Nov): improved ga-f / sisr replace the old ones in the main study (so those two methods must be re-tuned and re-run; cost estimate to be shown and approved first).

## 8. Open
* ga-f HGS-parameter run (job 155229): analyse with `analysis/compare_gapar.py --new results/gapar_F268 --old <long>/results/long_F268`; decides between re-tuning (hypothesis supported) and the hybrid (not supported).
* Fairness of the main study after speed engineering (section 9.4): needs a decision of the author.
* DIMACS CVRP-track papers and the HGSRR paper itself not read in full (abstract level only). The author can supply: HGS-CVRP built on the cluster and run on the same instances / times (same-hardware reference), FILO and AILS-II likewise, and PDFs of the papers.

## 9. Speed engineering (29 Nov, scratch copy `/tmp/eng`, repository not touched; deliverable `speed_engineering.patch`)
Patch: 8 files (`localsearch.hpp/.cpp`, `metaheuristics.hpp/.cpp`, `methods.hpp/.cpp`, `methods_full.inc`, `tests/test_methods.cpp`), 1,274 lines, applies cleanly with `patch -p1` on the baseline (HEAD 164e707 + the uncommitted tuned / pilot patch); sha256 dfb30f08...fb914a1. Unit tests 19 passed, 0 failed, 1 skipped (new: 4 equality tests).

### 9.1 What changed (search logic unchanged)
* `LSState::bestPairFast`: same candidate order and the same floating-point operations as the generic evaluator, but the route sides shared by several candidates (prefixes of A and B, the A side of a relocate) are accumulated once. **Bit-identical by construction and by test**; on by default, `VRP_LS_REF=1` selects the original code.
* `LSState::swapStarFast`: no per-customer vectors, top-3 lists in fixed arrays; same order, bit-identical; same switch.
* `Walk::randomMoveFast` (sa-f, ta, rtr and the compact sa): same random draws and the same feasibility and delta, but the candidate route lists are built only when the move is applied; costs from the changed edges and prefix sums. Used only when every distance, demand and service time is an integer and the matrix is symmetric (`LSContext::intExact()`, true for the X instances), because then every sum is exact and the order of additions cannot matter; otherwise the original generator. `VRP_WALK_REF=1` selects the original code.
* sisr: `FastRR` (cached edge costs, row access, allocation-free ruin, geometric blink skipping). **Not bit-identical** (the blink is sampled as a geometric gap, equal in distribution); opt-in via `VRP_SISR_FAST=1`.
* Not changed: alns-f, lns (regret repair / `bestPos`), rkrs (`splitTour`, sorts): no gain measured (about 1.0 x). Profile: repairRegretFull 71 % + bestPos 18 % (alns-f); splitTour 40 % + merge sorts (rkrs).

### 9.2 Verification
* Pair evaluation and SWAP*: for random, capacity-violating, multi-depot and duration-limited states, soft and hard mode, every (u, v) pair and several operator sets: best move equal bit for bit (op, routes, pieces, delta). A deliberately changed order of two operations is caught by the test.
* Walk: 30,000 random moves on six instances (single depot, 2 and 3 depots, duration limits): same random stream, same feasibility, same delta bits, same route lists, same states after applying.
* End to end: all 20 methods x X-n101-k25, X-n275-k28, same seed and iterations, reference (`VRP_LS_REF=1 VRP_WALK_REF=1`) against default: **40 of 40 solution files identical**.

### 9.3 Measured speed-up (equal iterations, single runs on the 2-vCPU sandbox; timings of runs shorter than 1 s are noisy)
| method | X-n275 | other | method | X-n275 | other |
|---|---|---|---|---|---|
| ils-f | 1.37 | | aco | 1.72 | |
| tabu-f | 1.94 | | grasppr-f | 2.30 | |
| vns-f | 2.82 | | scatter-f | 2.23 | |
| grasp | 2.03 | | brkga-f | 1.66 | |
| msls | 1.48 | | pso | 1.97 | |
| ig-f | 2.08 | | de-f | 2.17 | |
| ga-f | 1.67-1.90 | n101 1.60-1.63, n502 1.82 | | | |
| sa-f | 2.09 | n1001 2.90 | ta | 2.84 | n1001 3.02 |
| rtr | 1.98 | n1001 2.93 | | | |
| sisr (opt-in) | 1.60 | n101 1.38, n1001 2.43 | alns-f, lns, rkrs | about 1.0 | |
sisr quality at equal iterations (20 seeds, tuned parameters): X-n101 +0.06 %, X-n275 +0.07 %, X-n1001 -0.09 % mean cost difference, Welch t +0.58 / +0.95 / -1.18, Mann-Whitney z -1.14 / -1.01 / +1.05: no detectable difference (standard error about 0.1 %, so a difference below about 0.2 % is not excluded; no formal equivalence test).

### 9.4 Consequence for the paper (decision needed)
The 17 faster methods now do more iterations in the same wall time. The main study (F = 24, iteration budgets fixed by pilots with the old code) and the irace tuning (437 core-h) were done with the old speed. Results of the old binary stay reproducible (`VRP_LS_REF=1 VRP_WALK_REF=1`, sisr without `VRP_SISR_FAST`). Options: (a) keep the old study as is and report the engineering as a separate speed table; (b) rerun the main study with the faster code for all methods (equal time, same parameters; re-tuning only for ga-f / sisr as decided); (c) re-tune everything (not recommended). Cost estimates to be shown before any run.
