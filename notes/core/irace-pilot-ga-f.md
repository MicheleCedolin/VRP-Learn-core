# irace pilot, ga-f (GitHub Actions, 2026-11-19)

Repository `MicheleCedolin/VRP-Learn-core`, workflow `irace-smoke`, mode pilot, run 44579487273, commit 3690f3a. irace 4.5.1, R 4.6.2, ubuntu-latest (4 vCPU).

Settings: ga-f, F = 6 s per 100 customers, maxExperiments 500, parallel 4, seed 1, 28 training instances (`tuning/split/train.txt`), default configuration (25 40 4 5 0.2 0.5 4000) given as initial candidate.

## Result
* 500 / 500 target-runner runs ok (no infeasible, timeout, crash); no alarms; irace finished with status 0 after 495 experiments (5 iterations, stopped: not enough budget left to race more than the minimum of 4 configurations).
* Wall time of the irace step 23.3 min (1381 s irace wall; 4645 CPU s = 1.29 core-hours; CPU use about 84 %). Predicted: about 35 min and 2 core-hours.
* Mean wall time per run 9.41 s (max 18.89 s); predicted 14.8 s. At most 15 of the 28 training instances were used (largest race table index 15) and apparently none above about 280 customers (max wall 18.9 s = 0.06 n + 2 s calibration gives n of about 280).
* Final elites (order of rank sum), `mu lambda nelite nclose target repair divafter`:
  24: 13 22 5 9 0.1004 0.8824 578 (best); 64: 20 34 4 9 0.1388 0.7783 550; 18: 14 11 3 5 0.0982 0.7948 1919; 51: 11 42 8 8 0.3291 0.3324 7333.
  The default configuration is not among the final elites.

## Reading
* The best configurations lie at the edges of the ranges (mu and lambda low, divafter close to its lower bound 500, nclose close to 10, repair close to 1). At F = 6 a short budget favours small populations and early diversification; this need not hold at F = 24. Whether the ranges should be wider is a question for the coding chat (tables are in C++).
* "Mean value" in the irace log rises from 9404 to 16347 because instances with larger costs enter later; raw costs of different instances are not comparable, the Friedman ranks are what irace uses.
* The pilot does not show that tuned beats default: no test-set comparison was run.
* Cost of the full run: with the instance mix of the pilot about 17.8 core-hours per method at F=24, E=2000 (about 320 core-hours for 18 methods); with the full training mix (mean 212.8 customers) 29.4 core-hours per method (531). The true value lies in between; a 4 vCPU runner would need 5.3 to 8.7 h per method, above or near the 6 h job limit. F=12 would need 2.8 to 4.5 h.
* Artifacts of GitHub runs cannot be downloaded from the tuning workspace; elites, status counts and alarms are read from the job log.

# Size-homogeneity check, ga-f (GitHub Actions, 2026-11-19)

Workflow `irace-smoke`, mode homog, run 44586277377 (18:17-18:39 UTC, about 22 min), script `tuning/homogeneity.sh ga-f -N 20 -F 6 -P 4 -O results/homog`. Question: does the ranking of parameter configurations depend on instance size, i.e. is one global tuning per method justified (single tuning vs size classes)?

Design: 20 configurations (id 1 = default, 19 random, uniform or log scale as in the parameter table), 10 X instances in two groups (small 100-199 customers, large 612-1000 customers; list `tuning/split/homog.txt`), F = 6, one seed, 200 runs. Rank 1 = lowest cost per instance, ties averaged; instances where all configurations tie are excluded (none were flat).

Result: 200 / 200 runs ok, 20 / 20 configurations complete. Mean pairwise Spearman correlation of the configuration rank vectors: within the large group 0.706, between small and large 0.646, within the small group 0.634. Correlation of the mean ranks of small vs large 0.878. Configuration 19 is the best in both groups.

Reading: the ranking of configurations for ga-f is not strongly size-dependent at F = 6 (between-group correlation is only slightly below within-group correlation), which supports one global tuning per method. This is a screening result, not a proof. Caveats: one method (ga-f), F = 6 and not 24, one seed, 20 configurations (of which 19 random), X instances only, group sizes 100-199 vs 612-1000, 5 instances per group. A repeat for one trajectory method (for example sisr) and at F = 24 would strengthen it if budget allows; in the paper it is reported as a pilot check (Section 5.3 of the draft, with Schneider and Hoos 2012 and Eggensperger et al. 2019 as references).
