# Second cluster batch (commit 88990b5, 2026-11-23 19:39 Kuwait): independent check of 6 results

Checked 2026-11-23 about 22:30 Kuwait from the cloned repository (`tuning/results/<dir>/final_elites.tsv`, `trlog.txt`, `params/`, `irace.log`). Same edge rule as `irace-cluster-results.md` (best or at least half of the elites within 10 % of a bound, log scale for log parameters). This note does not replace `irace-cluster-results.md` or `tuned-params-handoff.md`; the tuning chat updates those. Not yet in the repository: the grasp rerun (alpha 0.001-1, log); no `tuning/results/grasp` directory at the time of the check.

## Runs (all: 2000 runs, no infeasible, no duplicate keys except ig-f)

| directory | stop | irace wall | solver / planned | iterations per run | timeouts | core-hours |
|---|---|---|---|---|---|---|
| brkga-f (pop 6-80) | budget exhausted | 1 h 31 min | 0.85 | 3,683 | 0 | 21.6 |
| de-f-wide1 (np 10-100, fmin 0.01-0.8) | minimum 4 | 1 h 25 min | 0.70 | 3,212 | 0 | 18.3 |
| ils-f-wide1 (prange 1-30) | budget exhausted | 2 h 08 min | 1.14 | 13,390 | 0 | 28.9 |
| tabu-f (kmax 3-60) | minimum 4 | 2 h 33 min | 1.21 | 30,166 | **44 (2.2 %)** | 34.7 |
| vns-f (kmax 2-30) | minimum 3 | 1 h 38 min | 0.94 | 57,426 | 0 | 23.7 |
| ig-f (resumed) | minimum 3 | 1 h 32 min (last segment) | 0.94 | 20,481 | 3 | 26.7 |

ig-f: 2047 rows, 47 duplicate keys = the aborted part of iteration 2 (as announced); the statistics above include those rows. Solver / planned and core-hours are recomputed here (planned = (limit - 30) / 3), they may differ in the last digit from the tuning chat's table.

Timeouts count as cost 1e9 in the target runner (`tuning/target-runner`, header and line 12), so a timeout is the worst rank on that instance. tabu-f: 44 timeouts (32 on X-n513-k21, 11 on X-n308-k13, 1 on X-n261-k13), 39 configurations, at most 2 per configuration, 4 of them in elite configurations (the elites ran 1.12-1.36 of planned time). Earlier runs had 5 (cluster first pass) and 2 (GitHub). To report in the paper; whether the penalty distorts the elite ranking was not examined.

## Final elites and edge check (best = first row)

| method | best configuration | edge status |
|---|---|---|
| brkga-f | pop 7, pe 0.2832, pm 0.0566, restart 69 | **pop 7 (1-4 % of 6-80; code floor 6, hard bound)**; **pm 0.0507-0.0566 at 0-3 % of 0.05-0.3 (4 of 4 elites): lower edge, natural bound 0, can be widened**; a different mode from the first pass (pop 16, pm 0.21) |
| de-f | np 89, cr 0.9361, fmin 0.0148, fspan 0.0836 | **fmin 0.0148-0.0155 at 1 % of 0.01-0.8 (3 of 3): lower edge again**; np 89-91 at 88-90 % of 10-100 (just inside the zone starting at 90 %); fspan 0.081-0.084 at 10 % (natural bound 0); three elites agree closely |
| ils-f | pmin 7, prange 27, failfactor 27.75, alpha 0.2298 | prange 27, 27 at 90 % of 1-30 (best and second; borderline), pmin 7-9; perturbation keeps growing with each widening (see below) |
| tabu-f | beta0 0.9279, betadiv 4.6048, tmin 7, tspan 25, h 6, kmax 34, divfactor 1.0212 | tmin 7, 2, 14, 6 (10, 0, 25, 8 %): three of four near the lower bound, but tmin and tspan trade (mean tenure tmin + tspan / 2 = 19.5, 16.5, 28, 22); betadiv 4.5-4.69 at 83-90 % of 2-5 (borderline upper); kmax 34 at 54 %: the kmax widening was not needed |
| vns-f | kmax 12, t0 0.3128 | **inside** (kmax 36 % of 2-30; first pass was at the bound 10); one elite only |
| ig-f | frac 0.1107, temp 0.2143 | **inside** (frac 32-38 %, temp 86 % of the log range 0.001-0.5, three elites agree); agrees with the GitHub run (frac 0.0972, temp 0.1688) |

ils-f perturbation size (mean moves pmin + (prange - 1) / 2; maximum pmin + prange - 1): first pass about 4.5 (7), GitHub wide1 8.5 (13), GitHub rerun 11.5 (14), cluster first pass 8.5 / 14 (pmin 3, prange 12), now best 20 (33) and second elite 21 (34); the third elite (pmin 3, prange 12) is 8.5 / 14. Rank sums 188.5, 204, 206.5, 207.5: the best leads clearly. The optimum has not been located; the range 1-30 is not the limit by the 10 % rule but the trend is monotone over four widenings.

## Reading

* Resolved: vns-f, ig-f (final).
* Still at an edge after the rerun: brkga-f (pm lower edge, pop at the code floor), de-f (fmin lower edge). brkga-f pop 7 means 1-2 elite individuals per generation at pe 0.28; whether this degenerate setting is a real optimum or an artefact of the short time per run is not examined.
* Borderline: ils-f (prange 90 %), tabu-f (tmin trade-off, betadiv 83-90 %).
* Options for the tuning chat (author's decision): (a) accept as final and report the edges; (b) third pass for brkga-f (pm 0.001-0.3) and de-f (fmin 0.001-0.8, log), about 21.6 and 18.3 core-hours (about 1.5 h each on 16 slots), a butik change under the author's rule.
* Paper: all numbers here are training-set results.
