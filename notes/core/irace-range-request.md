# Wider irace ranges: what was changed and what the coding chat (Kodlama) should sync (2026-11-22)

Status: APPLIED on the tuning side, approved by the author (2026-11-21 22:16 Kuwait; ils-f pmin on 2026-11-22 07:08 Kuwait). The C++ table `methodParams` (`cpp/src/methods.cpp`) was NOT changed (no C++ changes in the tuning chat). Instead `tuning/ranges.tsv` (commits 2f26430 and 6883fe0) overrides the ranges of 14 parameters in every irace stage: `run_irace.sh` rewrites those lines of the parameter file, checks that the default lies inside, and writes the change to `env.txt`. Runs started from 2026-11-21 19:44 UTC use these ranges (ils-f rerun from 2026-11-22 04:09 UTC with the extra pmin row).

## Why

Five of the six methods tuned in the first pass (ga-f pilot, ils-f, sa-f, ta, tabu-f) had final elites at or near a range edge; only rtr was inside. A tuned value on the border means the optimum may lie outside. Widening a range invalidates the finished run of that method (the irace state stores the parameter space; seeding with old elites would favour that method; a shorter run would break the equal 2000-experiment budget), so ils-f, sa-f, ta and tabu-f are rerun in full; their first-pass results are kept in `tuning/results/<method>-narrow/`. ga-f has no full run yet (pilot at F=6 only); its ranges are widened in advance. Second widening: in the first wide ils-f run (`tuning/results/ils-f-wide1/`) all four elites had pmin = 4, the upper bound of 1-4, so pmin was widened to 1-10 and ils-f was rerun again.

## Ranges now used by irace (defaults unchanged)

| Method | Parameter | C++ table (default) | Used by irace | Evidence |
|---|---|---|---|---|
| ils-f | pmin (i) | 1-4 (2) | 1-10 | second pass: all four elites = 4 |
| ils-f | prange (i) | 1-6 (3) | 1-12 | first pass: both elites = 6 |
| ils-f | failfactor (r) | 1-20 (5) | 1-60, log scale | first pass: elites 17.0, 16.2 |
| ils-f | alpha (r) | 0.05-0.6 (0.3) | 0.01-0.6 | first pass: elites 0.089, 0.086 |
| sa-f | tfloor (r, log) | 0.0002-0.02 (0.002) | 0.0002-0.2 | elites 0.018, 0.0178, 0.0102; wide run 0.0308 (inside) |
| ta | th0 (r, log) | 0.005-0.3 (0.05) | 0.005-3 | elites 0.298, 0.295; wide run 0.586 (inside) |
| tabu-f | beta0 (r) | 1-2.5 (1.5) | 0.5-2.5 | elites 1.09-1.32 |
| tabu-f | tmin (i) | 2-15 (5) | 2-50 | elites 14-15 |
| tabu-f | tspan (i) | 0-15 (5) | 0-50 | elites 13-14 |
| tabu-f | h (i) | 5-30 (10) | 1-30 | elites 5-7 |
| ga-f | mu (i) | 10-60 (25) | 4-60 | pilot, best elite 13 |
| ga-f | lambda (i) | 10-100 (40) | 4-100 | pilot, one elite 11 |
| ga-f | nclose (i) | 2-10 (5) | 2-20 | pilot, elites 9, 9 |
| ga-f | divafter (i, log) | 500-20000 (4000) | 100-20000 | pilot, best elite 578 |

All other parameters (rtr.dev0, sa-f.resetfactor, tabu-f.betadiv, kmax, divfactor, ga-f.repair, and every parameter of the methods not run yet) keep the C++ range.

## Checks done in the tuning chat (no C++ change)

* 180 runs at all-lower, all-upper, mixed and random points of the new ranges (ils-f, sa-f, ta, tabu-f, ga-f; instances X-n101-k25, p01, X-n513-k21; F=1): all feasible, no crash; 36 more for ils-f with pmin 1-10: all feasible.
* Smoke chain on GitHub (ils-f, then tabu-f; 450 experiments each): all runs ok; the elites sample the widened parts of the ranges.

## For the coding chat (optional, no rerun needed because the values are the same)

* When convenient, put the same bounds into `methodParams` so that the C++ table, `vrp_experiments params` and the unit test (`tunable_parameters_have_valid_tables_and_take_effect`: lo <= default <= hi, both ends feasible) describe what the study used; then `tuning/ranges.tsv` can be emptied. Do not change defaults. A different range in C++ than in `ranges.tsv` would only matter for runs started afterwards, so tell the tuning chat before changing any range.
* Optional by analogy only (no result of those methods yet, not applied): grasp.alpha and grasppr-f.alpha lower bound 0.05 to 0.01 (same role as ils-f.alpha).

## Plan of the wide-range pass

Four parallel chains (A: ils-f, tabu-f, vns-f, lns, brkga-f; B: sa-f, grasp, grasppr-f, aco; C: ta, ig-f, scatter-f, de-f; D: ils-f rerun with pmin 1-10), started 2026-11-21 19:44 UTC (D: 2026-11-22 04:09 UTC), about 7 h per method. Held back until the author's go: alns-f, ga-f, pso, sisr. Results and edge checks: `irace-results.md`. The parameter table of the manuscript (`method-parameters.md`) shows the ranges used by irace.
