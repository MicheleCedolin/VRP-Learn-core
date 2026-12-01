# v2b results: transfer check of ta, rtr and sa-f with the 64-bit iteration budget (analysis of 1 Dec 2026)

Archive `v2b_F268_20261201.tar.gz` (1,262,183 bytes, sha256 b51659cddff61085c782603efcaea9f2c464b3acbc94a9a475ac42b19a664702, computed on the uploaded file and equal to the one the author sent), made by `scripts/v2b_collect.sh` after job 155532 finished (90 of 90 tasks, all `exit_status 0`, `missing.txt` empty). Package `vrp_hpc_v2b` (`v2b-package.md`). Script and tables: `analysis_v2b_transfer_20261201.zip` (`integrity_v2b.py`, `analyze_transfer_v2b.py`, `transfer_choice.tsv`, `transfer_full.tsv`, `transfer_robustness.tsv`, `analysis_output.txt`), given to the author in the chat. Run: `python3 -I integrity_v2b.py RESULTS DATA` and `python3 -I analyze_transfer_v2b.py RESULTS OUT`.
Run: submitted 09:28 Kuwait, last task ended 12:54 Kuwait (cluster clock 01:28:44 to 04:54:39), 3 h 26 min on 32 slots. Core-hours: runs 79.1, pilots 30.2, total 109.3 (estimate was 79 / about 125).

## Integrity (checked)
450 runs = 15 X training instances x {sa-f, ta, rtr} x {def, tun} x 5 seeds (0-4); 90 cells with 5 rows each; no duplicate (instance, method, config, seed); all feasible; `gap_pct` equals the recomputed gap, `best_known` equals `reference.csv`; 0 runs below the reference value, 3 equal to it. **All 450 stored solutions re-checked from the routes files against the instance files: every customer once, capacity respected, cost recomputed (rounded Euclidean) equals the bench cost.** Traces: minimum equals the cost, iterations non-decreasing and not above `iters`, times not above the run time (0 problems). Every run's `iters` equals the pilot budget of its cell. `nodes.log`: 90 end lines, all `exit status 0`; 4 start lines are missing (concurrent appends in the same second, one cut line "aults)"), cosmetic, no data lost.

## The cap is gone
All 450 runs have more than 1.8e9 iterations; 435 have more than 2^31 (up to 9.64e9, ta def). Realized / planned time: mean 0.995 (min 0.861, max 1.144); outside 0.95-1.05: 15.8 %; above 1.10: 1.8 %; above 1.25: 0. By method / config: sa-f def 1.003, tun 0.998; ta def 0.982, tun 0.996; rtr def 0.995, tun 0.997. In v2a the same three methods had 0.49-0.62. Pilots: 2.01 runs per cell (1: 16, 2: 57, 3: 17 cells), last ratio mean 0.992, 9 of 90 outside 0.95-1.05. Speed probe by host 0.915-1.007 s (min of 3, SISR 100,000 iterations), max 1.25 s on a loaded core; no node stands out.

## Result (mean gap %, mean of 5 seeds per instance, then mean over the 15 instances; paired Wilcoxon on instance means, two-sided, exact; Holm over the 3 methods of this package)
| method | def | tun | choice (lower mean gap) | tun better / worse / tied | p | Holm (3) | v2a (capped): def / tun / choice / p |
|---|---|---|---|---|---|---|---|
| rtr | 0.833 | 0.717 | **tun** | 12 / 3 / 0 | 0.0067 | 0.0067 | 0.767 / 0.799 / **def** / 0.36 |
| sa-f | 0.664 | 0.512 | tun | 14 / 1 / 0 | 0.00085 | 0.0017 | 0.749 / 0.558 / tun / 0.0084 |
| ta | 5.745 | 1.151 | tun | 15 / 0 / 0 | 0.00006 | 0.00018 | 5.789 / 1.132 / tun / 0.00006 |

By the rule fixed before the results (lower mean gap over the 15 instances) all three use the irace values. **rtr changes from default to tuned**; in the 18-method table of v2a this makes **14 tuned, 4 default (ga-f, lns, sisr, vns-f)**. Holm over the 18-method family (approximate, with the rounded v2a p-values for the other 15): sa-f about 0.013 (was 0.092 under the cap), rtr about 0.067 (not significant), ta about 0.0011.

Robustness (`transfer_robustness.tsv`): the time-fair gap (best cost in the trace by the planned time) gives the same choice for all three (sa-f 0.664 / 0.513, ta 5.745 / 1.165, rtr 0.845 / 0.717). The anytime gap (mean of c01..c100, a discrete primal integral) goes the other way for sa-f (def 3.576, tun 5.428, def lower in 15 of 15 instances) and ta (def 5.784, tun 6.795, def lower in 14 of 15), and for rtr tun is better (6.466 / 4.792, 15 of 15): the tuned sa-f and ta values converge later but end lower, as expected for schedules over the iteration count, so the choice of the final gap and the anytime picture must both be reported (the c-values of schedule methods are not shorter runs). Difference def minus tun by size (n < 250: 9 instances, n >= 250: 6): sa-f 0.197 / 0.084, ta 4.253 / 5.105, rtr 0.120 / 0.110, so the advantage of tun does not come from the large instances alone.

## Change against v2a (capped runs) and its noise
The seed spread of one 15-instance mean (SE from the 5 seeds) is 0.02-0.06 percentage points. Changes of the means: sa-f def -0.085, tun -0.046 (both lower with the full time, about -2 and -1.8 SE of the difference); ta def -0.044, tun +0.019 (within noise: ta does not profit from 1.9e9 to 2-10e9 iterations); rtr def +0.066 (+1.3 SE), tun -0.082 (-1.8 SE). The flip of the rtr choice rests on a change of the tun-minus-def difference from +0.032 to -0.116, about 2 SE: supported, not a seed-noise artefact alone, but no explanation of why rtr def is worse with more iterations is established (not investigated).

## Caveats
* The 15 instances are part of the 28-instance irace training set (in-sample); the test is of transfer across the budget (F_tune = 24 to 268), not across instances; no test instance. Same caveat as v2a.
* The choice rule uses the mean gap, which ta def dominates (5.7 %); the counts and p are given next to it.
* One program (v2a line + the re-derived iter64 patch `df8796e8...`, see `v2b-package.md`), one budget, 5 seeds. Realized time up to 1.144 times the plan on 1.8 % of the runs above 1.10; no early stops.
* The v2a rows for ta, rtr and sa-f in `v2a-transfer-results.md` are superseded by this table; the other 15 methods of that table are unchanged.

## Consequences
* The 20-method main study must use the 64-bit program (this package shows it works at F = 268: all three cheap-iteration methods use the planned time).
* For the main study the three methods ta, rtr and sa-f use the irace values.
* Decided 1 Dec 2026 (author, 14:04 Kuwait): the code line of the main study is the v2b line, patch `df8796e8...` (re-derived, 698 lines), validated here on the cluster; the coding chat's original (`369bf5ee...`) is not used and no byte comparison is made (`iter64-cap-fix.md`).
