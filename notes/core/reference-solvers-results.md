# Reference solvers (HGS-CVRP, AILS-II, FILO) at F = 268: results, analysis of 1 Dec 2026

Archive `ref_F268_20261201.tar.gz` (2,415,852 bytes), sha256 d70e36cbfea907f67b58f8fdde71f1fabb203f8dc0a751bbf980aa322961e857, computed on the uploaded file and equal to the cluster's `.sha256`. Made by `scripts/ref_collect.sh` after job 155378 (`vrp_ref`, 45 tasks, package sha256 45087b16..., `reference-solvers-package.md`) left the queue. Analysis files: `ref_analysis_20261201.zip` (`ref_verify.py`, `compare_20.py`, tables `runs_checked.tsv`, `by_instance.tsv`, `summary.tsv`, `pairwise.tsv`, `integrity.txt`, `compare_20.txt`), given to the author in the chat. Run: `python3 -I ref_verify.py RESULTS/ref_F268 DATA/external/cvrp DATA/bks/reference.csv OUT`.

## Integrity (checked, independent of the solvers)
450 runs = 15 X test instances (n < 200, 2,258 customers; data md5 equal to the v2a files) x 3 solvers x 10 seeds; 45 of 45 cells with 10 seeds, no duplicate, `missing.txt` empty, every `exit` 0. Every `.sol` file was parsed and re-evaluated: each customer exactly once, load <= capacity, cost recomputed with rounded Euclidean distances equal to `runs_*.csv` and to the cost line of the `.sol`: **0 problems in 450**. 0 runs below the reference value; all 15 reference values are proven optima, so the gaps are optimality gaps. Wall time / budget: hgs 1.0001 (max 1.0004), filo 1.0001 (max 1.0007), ails2 1.0032 (1.0023 to 1.0056; includes the JVM start-up of about 1 s outside AILS-II's own clock). All tasks on Xeon E5-2698 v3 (41 of 45 `start` lines in `nodes.log` show the model; 4 `start` lines are missing, the 45 `end, status 0` lines and 450 seed lines are all present). Speed probe (SISR probe before every seed): median 0.936 s, 12 of 490 above 1.15 x median (max 1.42 s on compute-0-0, 1.37 on compute-0-5); no correction applied (the reference solvers stop on the clock, so a slow moment costs them iterations; the effect was not quantified per run).

## Result: gap % to the proven optimum (mean of 10 seeds per instance, then mean over the 15 instances)
| solver | mean gap | median | max instance | runs at optimum | instances with all 10 seeds at optimum | mean sd over seeds |
|---|---|---|---|---|---|---|
| HGS-CVRP | 0.0022 | 0.0000 | 0.0236 (X-n153-k22) | 92.0 % | 12 / 15 | 0.0019 |
| AILS-II | 0.0158 | 0.0051 | 0.0803 (X-n195-k51) | 68.7 % | 6 / 15 | 0.0176 |
| FILO | 0.0724 | 0.0107 | 0.3708 (X-n200-k36) | 57.3 % | 6 / 15 | 0.0558 |

Paired Wilcoxon on the 15 instance means (zeros dropped), Holm over the 3 pairs: HGS better than AILS-II on 8 instances, worse on 0, tied 7 (p = 0.0117, Holm 0.023); HGS better than FILO on 9 / 0 / 6 tied (p = 0.0077, Holm 0.023); AILS-II vs FILO 6 better / 4 worse / 5 tied (p = 0.093, not significant). The ranking HGS < AILS-II < FILO in mean gap rests on a few instances (FILO: X-n200-k36 0.371, X-n125-k30 0.325, X-n143-k7 0.148; AILS-II: X-n195-k51 0.080); on 6 of 15 instances all three are at the optimum for all seeds or nearly so (ceiling effect, n < 200).

## Comparison with the 20 methods (tuned, F = 24, same 15 instances, 10 seeds, from the author's tuned run `results/tuned/bench_*.csv`)
The 20 methods at F = 268 do not exist yet (the 64-bit iteration budget, `iter64-cap-fix.md`, comes first), so an equal-time comparison with the three solvers at F = 268 is not possible. What is possible: HGS-CVRP has no time-dependent schedule, so its cost can be read from its own trace (`sol/*.PG.csv`, CPU seconds) at 0.24 n s, the budget of the 20-method study (F = 24). AILS-II cannot be read this way (its acceptance threshold eta decays with elapsed time / limit, visible in the logs) and FILO writes no trace.

Mean gap % at 0.24 n s on the 15 instances: **HGS-CVRP 0.010**; ga-f 0.114, sisr 0.169, ig-f 0.429, scatter-f 0.456, alns-f 0.476, grasppr-f 0.565, ils-f 0.637, vns-f 0.754, tabu-f 0.794, aco 0.803, sa-f 0.889, de-f 0.944, brkga-f 1.059, lns 1.087, ta 1.143, rtr 1.224, grasp 1.408, pso 1.547, msls 1.800, rkrs 6.128. HGS-CVRP is better than each of the 20 methods on 13 to 15 of 15 instances (never worse); Wilcoxon p <= 0.0079 after Holm over 20. The order of the 20 methods differs from the full-set study (tuned-results.md) because these 15 instances are n < 200 only (ga-f before sisr, as in the test table there). At the full budget (F = 268) the three solvers are at 0.002 (HGS), 0.016 (AILS-II), 0.072 (FILO); the numbers are for context, not an equal-time comparison with the 20 methods.

## Caveats
* Budget: F = 24 (20 methods) against F = 268 (references) is not equal time; only the HGS reading at 0.24 n is.
* HGS reading: justified by the absence of a time schedule (restarts depend on iteration counts), not tested against a separate F = 24 HGS run.
* The 20-method runs stop early at a proven optimum (all 15 instances have one; share of runs that reached it: ga-f 0.35, sisr 0.20, others lower); the references run the full budget. This does not change the gap, only the time used.
* The tuned parameters were fitted on the 28 training instances; these 15 are test instances (no in-sample effect).
* Differences between solver implementations (HGS CPU time, FILO and AILS-II wall time, JVM threads, FILO integer seconds) as listed in `reference-solvers-package.md`.

## Open items (author, other chat)
1. 20-method main study at F = 268 with the 64-bit budget, then the equal-time comparison with the three solvers (this table is the reference side).
2. Whether to report AILS-II and FILO only at the full budget and HGS also at 0.24 n.
