# Tuned study: results and run history (analysis of 2026-11-28)

Archive analysed: `vrp_tuned_light_20261128.tgz` (1,349,790 bytes, sha256 bf2e3184c7f16116a84347983c48f3f58ceec83e9bc58c9c30a5dd70d957689d, identical after the upload), made on the cluster from job 155154 (167 tasks, all exit status 0). Package: VRP-Learn-core 164e707 + tuned parameters (package v2, built 2026-11-25T09:53:46+03:00). Scripts and tables of this analysis: `analysis_tuned_20261128.zip` (given to the author in the chat; scripts `analyze.py`, `timing_analysis.py`, `stress.py`, `extra.py`, `last_checks.py`, `diff_bks.py`). This note supersedes the statements of `hpc-tuned-run.md` and `hpc-disk-full-incident.md` about the expected end and the unconfirmed resubmission.

## Integrity (checked)
* `bench_tuned_all.csv`: 33,400 rows, 29 columns, 167 instances (X 100, CMT 14, Golden 20, MDVRP 33), 20 methods, seeds 0-9, 200 rows per instance, 1,670 per method; no duplicate (instance, method, seed); all feasible; no NaN in cost; 0 runs below a reference value. `pilot_tuned_all.csv`: 3,341 lines (3,340 cells = 167 x 20). Split train/test (28 / 139) matches `tuning/split`. Solver time 778.5 core-hours (741 planned for the base study).
* `gap_pct` equals the gap against the full-precision value of `reference.csv` (largest difference 6e-5). The `best_known` column prints 6 significant digits (`%.6g`), so Golden_3, 4, 7, 8 show 10997.8, 13588.6, 10102.7, 11635.3 instead of 10997.76, 13588.65, 10102.68, 11635.34: a display rounding, the gaps are not affected. Proven flags agree with `reference.csv` (X 61, CMT 14, Golden 6).
* MDVRP rows have no reference value (gap empty). `scripts/summary.sh` reads the empty field as 0, so its MDVRP column (0.000) and the overall `mean_gap%` are artifacts: do not use them. Use the CVRP-only gaps below.
* `timing.sh` prints its header line inside the sorted table (cosmetic). Early stops at the proven optimum: 1,449 runs (CMT 1,052, X 397); they are left out of the time statistics.

## Mean gap % to the reference value (CVRP: X 100, CMT 14, Golden 20 = 134 instances; unit = mean of 10 seeds per instance)

| Method | CVRP 134 | X | CMT | Golden | best of 10 seeds (CVRP) | MDVRP dev. from best of study |
|---|---|---|---|---|---|---|
| sisr | 0.492 | 0.459 | 0.177 | 0.879 | 0.279 | 0.311 |
| ga-f | 0.568 | 0.642 | 0.063 | 0.551 | 0.372 | 0.134 |
| vns-f | 0.829 | 0.907 | 0.293 | 0.815 | 0.531 | 0.612 |
| scatter-f | 0.974 | 1.031 | 0.250 | 1.198 | 0.649 | 0.896 |
| ig-f | 1.098 | 1.217 | 0.153 | 1.164 | 0.806 | 0.662 |
| sa-f | 1.102 | 1.101 | 0.768 | 1.336 | 0.764 | 1.540 |
| rtr | 1.102 | 1.167 | 0.874 | 0.934 | 0.756 | 1.169 |
| grasppr-f | 1.118 | 1.185 | 0.098 | 1.496 | 0.877 | 0.858 |
| ta | 1.196 | 1.220 | 1.093 | 1.145 | 0.859 | 0.896 |
| ils-f | 1.471 | 1.534 | 0.309 | 1.968 | 1.121 | 0.699 |
| alns-f | 1.518 | 1.757 | 0.148 | 1.278 | 1.199 | 0.282 |
| tabu-f | 1.745 | 1.947 | 0.751 | 1.429 | 1.322 | 0.969 |
| aco | 1.810 | 2.017 | 0.387 | 1.767 | 1.509 | 1.245 |
| de-f | 1.968 | 2.170 | 0.265 | 2.151 | 1.651 | 0.692 |
| brkga-f | 2.081 | 2.288 | 0.276 | 2.312 | 1.746 | 0.767 |
| pso | 2.462 | 2.535 | 0.733 | 3.306 | 2.144 | 1.565 |
| lns | 2.499 | 2.192 | 1.118 | 5.005 | 1.990 | 1.212 |
| grasp | 2.523 | 2.659 | 0.708 | 3.113 | 2.204 | 1.586 |
| msls | 2.723 | 2.940 | 0.827 | 2.963 | 2.410 | 2.024 |
| rkrs | 6.982 | 5.914 | 7.536 | 11.939 | 6.982 | 12.801 |

MDVRP: deviation from the best cost found by any method and seed of this study (33 instances); not comparable with the CVRP gaps, no verified reference values. Test only (113 CVRP + 26 MDVRP) and train only (21 + 7) tables are in `gap_test.csv`, `gap_train.csv`; the test order is the same in the first positions (sisr 0.505, ga-f 0.596, vns-f 0.866, scatter-f 0.996).

Gap on X by number of customers (all 100 X instances): sisr 0.18 / 0.50 / 0.50 / 0.59 for n <= 200, 201-300, 301-500, 501-1000; ga-f 0.17 / 0.45 / 0.63 / 1.10; alns-f 0.39 / 0.89 / 1.83 / 3.21; lns 1.08 / 1.86 / 2.25 / 3.13; ta and rtr nearly flat (1.08-1.29).

## Ranks and tests (unit: instance; ranks of the mean cost over the 10 seeds; all 20 methods tuned)
* Test set, 139 instances: Friedman chi-square 1490.2 (19 d.f.), Iman-Davenport F = 178.7, p < 1e-300. Average ranks: ga-f 2.85, sisr 3.57, vns-f 5.48, grasppr-f 7.38, scatter-f 7.51, ig-f 7.55, sa-f 8.95, rtr 8.99, alns-f 9.23, ils-f 9.53, ta 9.82, aco 11.48, de-f 11.63, tabu-f 11.85, brkga-f 12.57, lns 14.10, pso 15.13, grasp 15.73, msls 16.76, rkrs 19.91. Against the best-ranked ga-f (z-test on average ranks, Holm): sisr NOT different (p = 0.308); every other method differs (p < 0.001; vns-f p < 0.001).
* Train set, 28 instances: Friedman 306.2, F = 36.6, best-ranked ga-f. All 167 (descriptive): ga-f first.
* By set (test): X (85) best sisr, CMT (10), Golden (18) and MDVRP (26) best ga-f.
* Split by size (test): n < 501 (108 instances): ga-f 2.57, sisr 4.23 (Holm p = 0.039 against ga-f), vns-f 6.05. n >= 501 (31 instances, all X): sisr 1.26, vns-f 3.48, ga-f 3.81 (vns-f and ga-f p = 0.18 against sisr), rtr 5.26 (p = 0.023), ta 5.58. So: ga-f leads on small and medium instances, sisr on the large X instances.
* Not done: Wilcoxon/Bonferroni against rkrs (secondary test of the protocol), tuned against default on paired instances (needs the default raw data, see below).

## Time fidelity (realized seconds / planned seconds per run, early-stopped runs excluded)
* Pilots: 84-100 % of the (instance, method) cells had their last pilot within 0.95-1.05; `last_ratio` mean 0.97-1.01 for every method, also on the 32 largest instances.
* Realized / planned (sum of seconds over sum of budgets): ta 0.998, rtr 1.000, vns-f 1.001, ils-f 1.002, sa-f 1.003, grasp 1.008, sisr 1.009, tabu-f 1.010, alns-f 1.046, msls 1.053, rkrs 1.077, ig-f 1.089, lns 1.099, pso 1.103, aco 1.110, de-f 1.114, ga-f 1.116, scatter-f 1.118, grasppr-f 1.130, brkga-f 1.130. Share of runs within 0.95-1.05: 36 % (brkga-f) to 79 % (ta); vns-f has a heavy tail (max 2.86, 3.3 % of runs above 1.25).
* The excess sits on the 32 largest X instances (n 502-1001): ratio 1.141 there against 1.002 on the other 135 instances (X overall 1.081, CMT 1.000, Golden 1.001, MDVRP 0.997). On those 32 instances: sisr 1.045, ils-f 0.994, sa-f 1.008, ta 0.998, rtr 0.997, tabu-f 1.015, vns-f 0.991, grasp 1.010, but msls 1.115, alns-f 1.104, rkrs 1.180, ig-f 1.210, lns 1.223, aco 1.253, pso 1.256, de-f 1.264, ga-f 1.272, scatter-f 1.276, grasppr-f 1.307, brkga-f 1.303. In the fixed method order of a task (sisr, ils-f, sa-f, ta, rtr, tabu-f, vns-f, grasp, msls, alns-f, lns, ...) the methods from msls on are the slow ones (example X-n1001-k43: first seven methods 0.90-1.04, msls 1.50, then 1.28-1.57). Method and position in the order are confounded; the cause is NOT established (candidates: load or hyper-threading neighbours changing during the 16-hour task, tasks resumed after the interruptions below; the pilot of a method runs right before its seeds, so a slow-down between pilot and seeds is what the data show). Task restarts do not explain it by themselves (ratio 1.18 for instances started twice, 1.11 three times).
* Consequence: the overshooting methods got up to about 30 % more time on the large X instances, which favours them (ga-f, scatter-f, grasppr-f, brkga-f, de-f, aco, pso, lns, ig-f). Sensitivity: runs with ratio > 1.05 (7,224 of 33,400) scored at 75 % of their own run time (about 0.8-1.0 of the planned time for ratios 1.1-1.3, so conservative): test ranks ga-f 2.80, sisr 3.53 (p = 0.303), vns-f 5.36; n >= 501: sisr 1.32, vns-f 3.19, ga-f 3.68; n < 501: ga-f 2.55, sisr 4.16 (p = 0.045). The top three and the statements above do not change. sisr stays first on the large instances although it received the least extra time among the leaders (+4.5 %) and ga-f +27 %. Caveat: the checkpoints c01-c100 are fractions of the run's own time, and for methods with a schedule over the iteration count (sa-f, ta, rtr, sisr) c75 is not the cost of a shorter run; the stress test therefore changes only runs above 1.05 and is a plausibility check, not a correction. A cheaper-than-rerun alternative is to report the realized / planned time per method and set (above) in the paper.
* Rerun option, not decided: 13 methods (msls, alns-f, rkrs, ig-f, lns, aco, pso, de-f, ga-f, scatter-f, grasppr-f, brkga-f and the like) x 32 instances n >= 501 x 10 seeds = about 200 core-hours (about 290 with pilots, about 9 h on 32 slots). The author decides; not proposed as necessary because the conclusions are stable.

## Tuned against default (indicative, from the aggregated default table in `untuned-results.md`; not paired, not split train/test)
Mean gap on X, default -> tuned: sisr 0.48 -> 0.46; alns-f 1.04 -> 1.76 (worse); vns-f 0.98 -> 0.91; scatter-f 1.28 -> 1.03; ga-f 1.51 -> 0.64; ig-f 1.30 -> 1.22; grasppr-f 1.44 -> 1.19; rtr 1.24 -> 1.17; sa-f 1.28 -> 1.10; ils-f 1.96 -> 1.53; brkga-f 2.54 -> 2.29; lns 1.87 -> 2.19 (worse); aco 2.42 -> 2.02; de-f 2.78 -> 2.17; pso 2.83 -> 2.54; grasp 2.86 -> 2.66; tabu-f 3.29 -> 1.95; ta 3.93 -> 1.22; msls 2.98 -> 2.94 and rkrs 5.91 -> 5.91 (no parameters: agreement of the two studies as a sanity check). Cautions: the default study had unequal time (ga-f 0.42 of its budget, so its 1.51 -> 0.64 mixes tuning and time), and alns-f and lns got worse on X above 500 customers (alns-f gap 3.21 for n > 500) while the tuning set (28 instances) has none above 512 customers: a hypothesis (extrapolation of the tuned values to larger n), not tested. A proper paired comparison, separately for the 139 test and 28 training instances, needs the merged default raw CSV (`hpc_untuned_20261122`, from `vrp_results_20261122.tgz`); not available in the project, the author is asked to upload it.

## Run history for the paper (cluster time is UTC-5, Kuwait UTC+3)
* 2026-11-25 03:47 (11:47 Kuwait): job 154963, 167 tasks, 32 at a time. The shared `/home` was full from about 10:20 to at least 19:43; package v1 did not detect failed writes, 8 tasks ended with exit status 0 holding only 110-138 of 200 rows, 15 tasks ended with exit status 2 (12:57-13:00), 30 tasks stayed in `Eqw`; the cause of the full disk is unknown. Details in `hpc-disk-full-incident.md`.
* 2026-11-26: job 155028 started with package v2 (waits for free space, resumes with `--resume`, fsync on every row; pilot budgets of the first 32 tasks kept). Killed at 01:41:18 cluster time (09:41 Kuwait): 81 task records of 6 users with failed 100 / exit 137 in the accounting file; a site-wide event (an administrator purge or reboot after an overload is the author's information, not established from our data; the master message log does not record `qdel`).
* After that: `resubmit_missing.sh`, job 155154 (167 tasks, at most 32 at a time, in practice 24 of ours running next to 8 slots of another job of the author), finished with all tasks exit status 0 on 2026-11-27 (last task line 07:13 cluster time) and the verification of 2026-11-28 08:00 Kuwait: 167 of 167 instances complete, 33,400 runs, 0 infeasible. `nodes.log`: 237 task starts, 113 instances started once, 35 twice, 18 three times (166 instances have a start line).
* Method for the paper: one protocol, same seeds and same budgets fixed by the pilots (stored in `pilot_*.csv` and reused on resume), with two interruptions and resumed tasks; report realized / planned time per method and set, nodes shared with other users and hyper-threading on.

## Open items
1. Author uploads the merged default CSV (`hpc_untuned_20261122`) for the paired tuned-versus-default test (train and test separately).
2. Decision: report time fidelity only, or rerun the overshooting methods on the 32 large X instances (about 290 core-hours).
3. Reference values against the CVRPLIB .sol files (`check_bks.py` of the reading pack); MDVRP values (NEO C-mdvrp-sol.zip, Vidal et al. 2012); X-n957-k87 date conflict.
4. Fix `timing.sh` (header sort) and `summary.sh` (empty gap read as 0) in the package; the draft Section 5.4 states the protocol, Section 7 tables are to be filled from this note; `manuscript-status.md` still says the results were expected on 26 Nov.
5. Optional letter to the cluster administrator: full `/home` on 25 Nov and the kill of 26 Nov 01:41:18.
