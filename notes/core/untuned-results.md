# Main study with default parameters (untuned): results of 2026-11-19 to 2026-11-22

Cluster run of package v2 (commit 8fa3078): 167 instances x 20 methods x 10 seeds = 33,400 runs, all feasible, none below a reference
value. Budget 0.24 s per customer, converted into an iteration budget per instance and method. All tasks ran on the same CPU model
(Intel Xeon E5-2698 v3, 2.30 GHz; Grid Engine queue all.q). Reference solvers (HGS-CVRP, FILO, PyVRP) were not installed and did not run.
Raw data: the author's file `vrp_results_20261122.tgz` (205 MB unpacked; per instance bench_, trace_, routes_, ops_ files). Summaries:
`results/hpc_untuned_20261122/` in the private tree.

## Ranking

Average rank of the mean cost per instance (1 = best), and the mean gap to the best-known value (X 100, CMT 14, Golden 20 instances) or,
for the 33 multi-depot instances (no verified reference values), the mean deviation from the best cost found by any method.

| Method | All: rank | X: rank / gap % | CMT: rank / gap % | Golden: rank / gap % | MDVRP: rank / dev. % | Time used / budget (median) |
|---|---|---|---|---|---|---|
| sisr | 3.36 | 1.72 / 0.48 | 5.04 / 0.16 | 7.30 / 1.81 | 5.24 / 0.43 | 0.93 |
| alns-f | 4.86 | 4.97 / 1.04 | 4.82 / 0.16 | 5.60 / 1.26 | 4.11 / 0.31 | 0.83 |
| vns-f | 4.87 | 3.91 / 0.98 | 7.86 / 0.30 | 3.85 / 1.07 | 7.12 / 0.68 | 0.97 |
| scatter-f | 6.37 | 5.78 / 1.28 | 6.82 / 0.28 | 5.35 / 1.32 | 8.59 / 0.91 | 0.97 |
| ga-f | 6.62 | 7.71 / 1.51 | 4.82 / 0.14 | 5.55 / 1.48 | 4.70 / 0.51 | 0.42 |
| ig-f | 7.03 | 6.24 / 1.30 | 7.57 / 0.30 | 6.85 / 1.50 | 9.29 / 0.93 | 0.89 |
| grasppr-f | 7.14 | 6.70 / 1.44 | 6.04 / 0.21 | 8.25 / 2.02 | 8.27 / 0.97 | 0.96 |
| rtr | 7.43 | 6.60 / 1.24 | 12.64 / 0.61 | 3.90 / 1.11 | 9.88 / 0.88 | 0.99 |
| sa-f | 8.99 | 6.68 / 1.28 | 13.82 / 1.00 | 8.70 / 2.02 | 14.12 / 1.91 | 0.93 |
| ils-f | 9.29 | 10.09 / 1.96 | 9.18 / 0.47 | 6.85 / 1.74 | 8.41 / 1.00 | 1.07 |
| brkga-f | 10.93 | 12.64 / 2.54 | 6.46 / 0.32 | 10.90 / 2.74 | 7.67 / 0.85 | 0.80 |
| lns | 11.52 | 10.38 / 1.87 | 14.14 / 1.24 | 16.75 / 4.77 | 10.70 / 1.25 | 0.98 |
| aco | 11.90 | 12.58 / 2.42 | 9.54 / 0.58 | 11.60 / 2.86 | 11.00 / 1.34 | 0.88 |
| de-f | 12.83 | 14.52 / 2.78 | 8.89 / 0.54 | 12.45 / 2.94 | 9.61 / 1.17 | 0.82 |
| pso | 14.75 | 15.29 / 2.83 | 12.68 / 0.77 | 14.35 / 3.14 | 14.24 / 2.01 | 0.82 |
| grasp | 15.04 | 15.93 / 2.86 | 13.36 / 0.86 | 14.70 / 3.11 | 13.24 / 1.71 | 0.99 |
| tabu-f | 15.10 | 15.71 / 3.29 | 14.46 / 1.80 | 15.65 / 4.48 | 13.18 / 2.16 | 1.05 |
| msls | 15.37 | 16.43 / 2.98 | 13.50 / 0.90 | 13.10 / 3.02 | 14.32 / 2.08 | 0.97 |
| ta | 16.72 | 16.22 / 3.93 | 18.43 / 4.90 | 18.30 / 5.49 | 16.55 / 3.79 | 0.97 |
| rkrs | 19.89 | 19.90 / 5.91 | 19.93 / 7.54 | 20.00 / 11.94 | 19.77 / 12.76 | 0.93 |

Friedman test over the 167 instances: chi-square 1918.4 (19 d.f.), Iman-Davenport F = 253.8, p < 1e-300. Post-hoc against the best-ranked
method (sisr), Holm-adjusted: every other method differs significantly at 0.05 (closest: alns-f and vns-f, Holm-adjusted p = 0.04). Every method is
significantly better than the control baseline rkrs (Wilcoxon, Bonferroni). Families (average rank): destroy and repair 6.69, population
8.01, trajectory 10.40, random keys 14.60, multi-start 15.20.

## Limitation that must be fixed before the final (tuned) study: the time budget was not met equally

The iteration budgets come from two short timing runs. For most methods the run then took 0.8 to 1.07 times the budget (median), but:

* **ga-f used 0.42 of its budget** (0.39 to 0.45 in every size class): its first 100 individuals are expensive and later offspring cheap, so
  the short timing runs overestimate the cost of an iteration. Its rank (5th) is obtained with less than half the time of the others.
* **scatter-f used 0.19 of its budget on instances with more than 500 customers** (about 1.0 below), **ils-f 1.41** and **vns-f 1.17** there.
* alns-f, brkga-f, pso, de-f used about 0.8; the spread within a method is wide (10th to 90th percentile roughly 0.6 to 1.3).

Consequence: this table is not yet an equal-time comparison in the strict sense; differences between neighbouring ranks should not be
interpreted, and ga-f and (on large instances) scatter-f are underestimated. The data allow a correction for default parameters (new
budget = old budget x planned / measured time), but tuned parameters change the speed again, so the fix belongs in the code: stop by
the clock and drive the schedules (temperature, thresholds, inertia) by the elapsed share of the time limit instead of the iteration
count. To be decided with the author in the coding chat before the tuned rerun.

## Other observations

* Early stops at a proven optimum (single depot only): sisr 130 runs, alns-f 122, ga-f 115, brkga-f 105, ig-f 102, vns-f 101, ... rkrs 0.
* The start had to be repaired on pr05 and pr10 (fleet), as expected.
* tabu-f ranks 17th here although it beat the compact tabu clearly in the five-instance check: its neighbourhood evaluation does few
  iterations per second on large instances. A candidate for the tuning (kmax, beta0) or for keeping the compact variant.
* The compact rtr (kept because the upgrade was worse) is 8th overall and 4th on Golden.
