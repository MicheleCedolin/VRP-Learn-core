# Compact vs upgraded variants: equal-budget check and parameters

Private tree commit f825c51 (2026-11-19). Every method got the same wall-clock budget (5 s per run, converted to an iteration
budget per instance and method), 3 seeds, the same start solution. Instances: X-n101-k25, X-n200-k36, CMT6, p04, pr02. Values are the mean relative
deviation (%) from the best cost of any run of any method on the instance (X-n101-k25 and CMT6: this equals the proven optimum).
Raw data: `results/upgrade_check/bench_5s_3seeds.csv` in the private tree. **Indicative only**: five instances, three seeds, untuned
parameters; the decision is to be confirmed after parameter tuning on the cluster.

| Method (code id) | Compact, mean | Upgraded, mean | Instances better / worse | Decision |
|---|---|---|---|---|
| ils | 1.00 | 0.88 | 2 / 3 | adopt the upgraded variant (with the engine's descent instead of RVND it scored 0.63) |
| sa | 2.84 | 0.97 | 4 / 1 | adopt the upgraded variant |
| ta | 5.44 | 5.43 | 1 / 1 | no clear difference: decide after tuning |
| rtr | 0.79 | 3.04 | 0 / 5 | keep the compact variant (upgrade is worse) |
| tabu | 3.32 | 1.58 | 4 / 1 | adopt the upgraded variant |
| vns | 1.08 | 0.54 | 4 / 1 | adopt the upgraded variant |
| grasp | 1.42 | 1.38 | 2 / 2 | no clear difference: decide after tuning |
| alns | 1.47 | 0.70 | 3 / 2 | adopt the upgraded variant |
| lns | 1.75 | 2.24 | 0 / 5 | keep the compact variant (with regret-2 re-insertion instead of limited discrepancy search the upgrade scored 1.72) |
| ig | 3.21 | 1.04 | 5 / 0 | adopt the upgraded variant |
| ga | 0.74 | 0.12 | 3 / 0 | adopt the upgraded variant |
| aco | 1.01 | 1.64 | 0 / 3 | keep the compact variant (upgrade is worse) |
| grasppr | 1.12 | 0.81 | 4 / 0 | adopt the upgraded variant |
| scatter | 0.99 | 0.50 | 4 / 0 | adopt the upgraded variant |
| brkga | 1.46 | 0.82 | 4 / 0 | adopt the upgraded variant |
| pso | 1.37 | 1.39 | 2 / 2 | no clear difference: decide after tuning |
| de | 1.53 | 1.02 | 4 / 0 | adopt the upgraded variant |

## Per instance (compact -> upgraded, deviation %)

| id | X-n101-k25 | X-n200-k36 | CMT6 | p04 | pr02 |
|---|---|---|---|---|---|
| ils | 0.51 -> 1.21 | 0.98 -> 1.45 | 0.87 -> 0.00 | 0.48 -> 1.39 | 2.18 -> 0.38 |
| sa | 1.95 -> 1.78 | 1.34 -> 1.42 | 1.80 -> 0.00 | 4.60 -> 0.86 | 4.54 -> 0.82 |
| ta | 3.09 -> 3.10 | 1.70 -> 1.65 | 6.33 -> 6.33 | 8.64 -> 8.64 | 7.43 -> 7.43 |
| rtr | 0.50 -> 2.19 | 1.39 -> 3.86 | 0.00 -> 1.39 | 0.86 -> 4.03 | 1.18 -> 3.76 |
| tabu | 3.28 -> 1.88 | 2.99 -> 0.95 | 2.87 -> 0.00 | 5.22 -> 2.13 | 2.23 -> 2.94 |
| vns | 1.40 -> 0.87 | 1.37 -> 1.34 | 0.00 -> 0.21 | 1.34 -> 0.02 | 1.28 -> 0.28 |
| grasp | 1.94 -> 1.72 | 1.94 -> 1.75 | 0.00 -> 0.00 | 2.29 -> 2.35 | 0.91 -> 1.08 |
| alns | 0.10 -> 0.28 | 1.20 -> 1.48 | 1.52 -> 0.00 | 0.73 -> 0.69 | 3.78 -> 1.06 |
| lns | 1.36 -> 1.87 | 1.47 -> 1.91 | 0.29 -> 0.65 | 0.90 -> 1.74 | 4.71 -> 5.05 |
| ig | 1.07 -> 0.84 | 5.19 -> 1.21 | 4.18 -> 0.58 | 1.03 -> 0.39 | 4.60 -> 2.18 |
| ga | 1.25 -> 0.18 | 1.23 -> 0.28 | 0.00 -> 0.00 | 1.22 -> 0.15 | 0.00 -> 0.00 |
| aco | 1.20 -> 2.13 | 1.70 -> 1.71 | 0.00 -> 0.00 | 0.98 -> 1.73 | 1.17 -> 2.63 |
| grasppr | 1.40 -> 0.77 | 1.75 -> 1.46 | 0.00 -> 0.00 | 1.27 -> 1.11 | 1.18 -> 0.73 |
| scatter | 1.60 -> 0.02 | 1.50 -> 1.29 | 0.00 -> 0.00 | 0.97 -> 0.86 | 0.89 -> 0.35 |
| brkga | 2.06 -> 1.59 | 2.00 -> 1.85 | 0.00 -> 0.00 | 2.13 -> 0.56 | 1.14 -> 0.10 |
| pso | 2.06 -> 2.33 | 1.84 -> 1.96 | 0.00 -> 0.00 | 2.54 -> 2.37 | 0.44 -> 0.28 |
| de | 2.47 -> 1.80 | 1.87 -> 1.71 | 0.00 -> 0.00 | 2.75 -> 1.47 | 0.57 -> 0.10 |

## Parameters

| id | Name in the manuscript | Source | Compact variant | Upgraded variant (`-f`) |
|---|---|---|---|---|
| ils | ILS (ILS-RVND scheme) | Subramanian et al. (2010); Penna et al. (2013) | string-removal perturbation (c = 6, L = 6, blink 0.01), annealing acceptance 0.05 -> 0.001 x mean arc | 2-4 random swap / shift moves, randomised variable neighbourhood descent (shift 1 / 2, swap 1-1 / 2-x, 2-opt*, depot moves; intra-route 2-opt and Or-opt), improvements only, restart after n + 5 x routes failures, restart construction alpha = 0.3 |
| sa | Simulated annealing (Osman cooling) | Osman (1993) | T 0.1 -> 0.002 x mean arc, geometric, 3 cycles, reheat 0.5 | Ts / Tf = largest / smallest sampled cost change (5000 samples, Tf >= 0.2 % of mean arc), T <- T/(1 + beta T), reset after 20 n rejections |
| ta | Backtracking adaptive threshold accepting | Tarantilis et al. (2002) | threshold 0.05 x mean arc, linear to 0 | start 0.05 x mean arc, window n, lowered to 1 % over the run, raised (factor^-20) after a window without acceptance |
| rtr | Record-to-record travel (Li-Golden-Wasil) | Li, Golden & Wasil (2005) | band 2 % of the record, linear to 0, random moves | band 1 %, 30 uphill sweeps, descent, perturbation of max(3, n/50) moves after 5 rounds |
| tabu | Granular tabu search | Toth & Vigo (2003); Gendreau et al. (1994) | best of 30 sampled moves, tenure 8-16 | beta 1.5 (3.0 for max(25, n/2) iterations after max(100, 2n) without improvement), 3-40 neighbours, tenure 5-10, penalties x2 / /2 every 10 iterations, segments <= 3 (move), <= 2 (exchange) |
| vns | VNS with CROSS-exchange shaking | Hemmelmayr, Doerner & Hartl (2009) | shake 2k random moves, k <= 5, improvements only | segments <= k, k <= 6, start temperature 0.5 x mean arc, linear to 0 |
| grasp | Reactive GRASP with randomised savings | Prais & Ribeiro (2000) | randomised nearest neighbour, RCL 20 % | alpha in {0.05, 0.1, 0.2, 0.3, 0.4}, update every 50 iterations, exponent 10, 25 neighbours |
| alns | ALNS | Ropke & Pisinger (2006); Pisinger & Ropke (2007) | 3 removals, 2 insertions, 5-20 % removed (<= 60), T 0.1 -> 0.001 x mean arc, scores 33 / 9 / 3, segment 100, reaction 0.1 | 5 removals, 4 insertions x noise (0.025), 4..min(100, 0.4 n) removed, w = 5 %, end / start temperature 0.00193, scores 33 / 9 / 13, segment 100, reaction 0.1, p = 3 / 6 |
| lns | LNS (Shaw) | Shaw (1998) | ALNS operators chosen uniformly, 5-20 % removed, non-worsening accepted | relatedness 9 / 2 / 3, determinism 6, size 2..min(30, n/2), +1 after 100 failures, limited discrepancy search (2 discrepancies up to 6 removed, 1 up to 12, 0 above) |
| ig | Iterated greedy with local search | Ruiz & Stuetzle (2007) | 10 % removed, acceptance band 0.2 % | 10 % removed (2..60), descent, constant temperature 0.05 x mean arc |
| ga | Hybrid genetic search | Vidal et al. (2012); Vidal (2022) | population 20, tournament 2, mutation 0.1 | mu 25, lambda 40, elite 4, 5 closest, 20 % feasible target, penalties x1.2 / x0.85 every 100, repair 0.5 (x10), diversification after 4000 |
| aco | Savings-based ant system (rank-based) | Reimann et al. (2004); Bullnheimer et al. (1999) | MAX-MIN, 10 ants, alpha 1, beta 3, rho 0.1, 20 nearest | 10 ants, alpha = beta = 5, persistence 0.95, 6 elitists, k = n/4 merges, 25 neighbours |
| grasppr | GRASP with evolutionary path relinking | Resende & Ribeiro (2005) | elite 8, relinking at 25 / 50 / 75 % | alpha 0.2, elite 10, both directions at 20 / 40 / 60 / 80 %, elite-elite relinking with probability 0.1 |
| scatter | Scatter search (common-arc combination) | Russell & Chiang (2006); Marti et al. (2006) | reference set 6 + 4, pool 16, path-relinking midpoint | reference set 10, dynamic update, 4 worst replaced by the most distant of 8 new starts |
| brkga | Multi-parent BRKGA with local-search decoder | Andrade et al. (2021) | population 30, elite 20 %, mutants 15 %, bias 0.7, descent with probability 0.05 | population 30, elite 6, mutants 5, 3 parents (2 elite), bias 1/rank, descent + write-back, restart after 30 generations |
| pso | GLNPSO | Ai & Kachitvichyanukul (2009) | swarm 20, inertia 0.9 -> 0.4, c1 = c2 = 1.5, vmax 0.5 | swarm 20, inertia 0.9 -> 0.4, cp = cg = 0.5, cl = cn = 1.5, ring 5, vmax 0.5, descent on every particle |
| de | Differential evolution with local search | Teoh et al. (2015) | NP 20, F 0.5, CR 0.9 | NP 20, F in [0.4, 0.9], CR 0.9, descent + write-back |

**Fidelity to the papers (second pass, same budget).** `ils-f` and `lns-f` were first written with components of this library (the granular
descent; regret-2 re-insertion) and then changed to the components of the papers (RVND; limited discrepancy search). Both became worse
(0.63 -> 0.88 and 1.72 -> 2.24); the paper components are kept in the code because the manuscript names these methods, and the numbers above
are those of the paper components (`bench_5s_3seeds_ils_lns_paper_variants.csv`). Remaining deviations, with the reason: no set-partitioning
phase in `ils-f` (needs a mixed-integer solver); `pso-f` does not use the representation SR-2 (defined for one depot only); `sa-f` samples the
neighbourhood at random instead of scanning it in a fixed order; `ta-f` follows the backtracking idea, not the exact update rule;
`scatter-f`, `grasp-f`, `grasppr-f`, `brkga-f`, `de-f` are generic schemes that the cited papers apply with problem-specific components.

Not upgraded: `sisr` (already follows Christiaens & Vanden Berghe 2020: c = 10, L = 10, alpha = 0.01, blink 0.01, T 0.45 -> 0.0045 x mean arc),
`msls` and `rkrs` (control baselines). Common to all: granular neighbourhood of 12 nearest customers in the descents, operator preset
`hgs` (one depot) / `full` (several depots), fleet penalty 10^6 per surplus vehicle. The upgraded variants are our own implementations
written from the cited papers, not the published codes; deviations from the papers are stated in `cpp/src/methods_full.inc`.
