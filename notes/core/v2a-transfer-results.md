# v2a part (2): transfer check, default against irace values at F = 268 (analysis of 30 Nov 2026)

**UPDATE 1 Dec 2026: the rows of ta, rtr and sa-f below are superseded by `v2b-results.md`** (same test with the 64-bit iteration budget, 450 runs, realized / planned time 0.995 instead of 0.5-0.6): sa-f def 0.664 / tun 0.512 (tun, p 0.00085), ta 5.745 / 1.151 (tun, p 0.00006), **rtr 0.833 / 0.717 (now tun, 12 of 15 instances, p 0.0067; was def under the cap)**. The choice table becomes 14 tuned and 4 default (ga-f, lns, sisr, vns-f). The other 15 methods of the table are unchanged.

Archive `v2a_F268_20261130.tar.gz` (4,667,172 bytes, sha256 2ee1a86835ccf4410cd7690bc64c1e4b3cf0f4c9f761ba5d4737be913bae5b33, computed on the uploaded file and equal to the cluster's `sha256sum`), made by `scripts/v2a_collect.sh` after job 155243 finished (630 of 630 tasks, all `exit_status 0`, `missing.txt` empty). Package `vrp_hpc_v2a` (`v2a-package.md`); the ablation part is in `v2a-ablation-results.md`. Script and tables: `analysis_v2a_transfer_20261130.zip` (`analyze_transfer.py`, `transfer_choice.tsv`, `transfer_full.tsv`, `transfer_robustness.tsv`, `analysis_output.txt`), given to the author in the chat. Run: `python3 -I analyze_transfer.py results/v2a_F268 OUT`.

## Integrity (checked)
3,600 runs = 900 ablation + 2,700 transfer (15 X training instances x 18 methods x {def, tun} x 5 seeds); no duplicate (instance, method, config, seed); all feasible; no NaN; `gap_pct` equals the recomputed gap; 0 runs below the reference value, 602 runs equal to it. Realized / planned time: ablation 1.037 (as in the ablation analysis), transfer 0.944 (min 0.20, max 1.85); share above 1.10: 0.145, above 1.25: 0.041; by node 0.91-1.03 (compute-0-2 highest). Pilot last ratio mean 0.936, 122 of 630 outside 0.95-1.05.

## Finding: iteration cap 1.9e9 breaks the equal-time budget for ta, rtr and sa-f
`cpp` code `apps/experiments.cpp` lines 425 and 650 clamp the iteration budget to `min(1.9e9, ...)` and store it as `int`. At F = 268 the three methods whose iterations are cheap reach the cap: **rtr 150 of 150 runs, ta 145 of 150, sa-f 140 of 150 (iters = 1,900,000,000 exactly)**; no other method (next largest: sisr 70.5 M, lns 6.1 M). They stop early: realized / planned time rtr 0.55 (def) / 0.52 (tun), sa-f 0.58 / 0.62, ta 0.49 / 0.62; pilots show 0.20 on X-n513-k21 for ta. All other methods: mean 1.019. So at F = 268 these three methods do NOT get the equal time budget the protocol claims; their results are equal-iteration (1.9e9) results. In the earlier F = 24 studies the cap did not bind (ta 139 M iterations per run). Consequence: the 20-method main study at F = 268 needs a 64-bit iteration budget (type of the loop counters and the budget plumbing for ta, rtr, sa-f, the `iters` column, the trace `iter` column) before it is run. Fixed in `iter64-cap-fix.md`, repeated in `v2b-results.md`.

## Result (mean gap %, mean of 5 seeds per instance, then mean over the 15 instances; paired Wilcoxon on instance means, two-sided; Holm over the 18 methods)
(ta, rtr and sa-f rows: capped runs, superseded, see the update above.)
| method | def | tun | choice (lower mean gap) | tun better / worse / tied | p | Holm |
|---|---|---|---|---|---|---|
| aco | 1.470 | 1.224 | tun | 12 / 3 / 0 | 0.0009 | 0.013 |
| alns-f | 0.210 | 0.187 | tun | 5 / 6 / 4 | 0.76 | 1 |
| brkga-f | 1.313 | 1.100 | tun | 12 / 2 / 1 | 0.0031 | 0.040 |
| de-f | 1.710 | 0.891 | tun | 13 / 2 / 0 | 0.0034 | 0.040 |
| ga-f | 0.098 | 0.197 | **def** | 5 / 8 / 2 | 0.057 | 0.52 |
| grasp | 1.854 | 1.762 | tun | 12 / 3 / 0 | 0.026 | 0.26 |
| grasppr-f | 0.650 | 0.465 | tun | 13 / 1 / 1 | 0.0006 | 0.010 |
| ig-f | 0.517 | 0.472 | tun | 8 / 7 / 0 | 0.36 | 1 |
| ils-f | 1.344 | 0.999 | tun | 14 / 1 / 0 | 0.0001 | 0.0021 |
| lns | 1.501 | 1.579 | **def** | 8 / 7 / 0 | 0.52 | 1 |
| pso | 1.860 | 1.735 | tun | 9 / 6 / 0 | 0.12 | 0.96 |
| rtr (capped) | 0.767 | 0.799 | **def** | 4 / 10 / 1 | 0.36 | 1 |
| sa-f (capped) | 0.749 | 0.558 | tun | 13 / 2 / 0 | 0.0084 | 0.092 |
| scatter-f | 0.481 | 0.475 | tun | 9 / 5 / 1 | 0.63 | 1 |
| sisr | 0.250 | 0.260 | **def** | 4 / 10 / 1 | 0.36 | 1 |
| ta (capped) | 5.789 | 1.132 | tun | 15 / 0 / 0 | 0.00006 | 0.0011 |
| tabu-f | 3.370 | 1.311 | tun | 13 / 2 / 0 | 0.0026 | 0.037 |
| vns-f | 0.323 | 0.353 | **def** | 7 / 7 / 1 | 0.76 | 1 |

By the rule fixed before the results (lower mean gap over the 15 instances): 13 methods tuned, 5 default (ga-f, lns, rtr, sisr, vns-f) in the v2a table; **with the v2b rows 14 tuned, 4 default (ga-f, lns, sisr, vns-f)**. Significant after Holm (tuned better): aco, brkga-f, de-f, grasppr-f, ils-f, ta, tabu-f (v2a); none of the default choices is significant (smallest p: ga-f 0.057). The unweighted mean over the 18 methods (def 1.347, tun 0.861) is dominated by ta, tabu-f and de-f and is not a ranking.

Robustness: with the time-fair gap (best cost from the traces by the planned time) no choice changes (`transfer_robustness.tsv`); the gap at 10 % of the time (c10) would change the choice for alns-f, ga-f, rtr, sa-f, ta, vns-f, but c10 is not a shorter run for methods with a schedule over the iteration count (sa-f, ta, rtr, sisr), so it is exploratory only. ga-f in both parts: def 0.098 (divafter 4000), tun 0.197, A0 (HGS-CVRP values, divafter 20000) 0.108, A2 0.077 (`v2a-ablation-results.md`): consistent with `gapar-results.md` (the irace values of ga-f do not transfer from F_tune = 24 to F = 268).

## Caveats
* The 15 instances are part of the 28-instance irace training set, so tuned values are evaluated in-sample on the instances (the test is of transfer across the budget, F_tune = 24 to 268, not across instances); this favours tun. No test instance in this package.
* For ta, rtr and sa-f the v2a choice was made under the iteration cap (about 50-60 % of the planned time); repeated in v2b with the 64-bit budget (done, see the update).
* The choice rule uses the mean gap, which is dominated by the instances with large gaps; the counts better / worse are given next to it.
* Realized time up to 1.85 times the plan on loaded nodes (mostly the capped methods are below 1); one program, one budget, 5 seeds.

## Open decisions (author)
1. ~~Fix the iteration cap and repeat the transfer check for ta, rtr, sa-f~~ done (`iter64-cap-fix.md`, `v2b-package.md`, `v2b-results.md`).
2. Which ablation switches enter ga-f v2 (`v2a-ablation-results.md`).
3. For ga-f the transfer choice is moot if ga-f v2 is re-tuned (plan v3).

## Source for the next patches
`vrp_hpc_tuned.tar.gz` (sha256 93967abea3d4..., the declared base `src/`) was uploaded on 30 Nov (checked); the later `vrp_hpc_tuned` v2 package (26 Nov: fsync, resumable scripts, `src/apps/experiments.cpp` differs) was uploaded too and differs only in `experiments.cpp` and scripts. `vrp_hpc_v2a.tar.gz` (the patches `speed_engineering.patch` and `ga_f_v2_step1.patch`; sha256 b89700af...) is inside the cleanup archive path and `v2a_patches.tar.gz`; the v2b chat rebuilt the source from the cleanup archive `vrp_arsiv_20261130_0841.tar.gz` (`vrp_tuned_run/vrp_hpc_tuned/src/`) plus these patches.
