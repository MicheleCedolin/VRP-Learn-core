# ga-f with HGS-CVRP parameters at F = 268 (job 155229), analysed 29 Nov 2026

Archive `gapar_F268_20261129.tar.gz` (79,113 bytes, sha256 35496e0f52974aca7b45f2ae3eb4585791310b228134024c6c931d43bdb7fbd3, identical to the author's `sha256sum`). Package `vrp_hpc_gapar`: ga-f code unchanged (no design switches), `--param mu=25 lambda=40 nelite=4 nclose=5 target=0.2 repair=0.5 divafter=20000`, F = 268, 5 seeds (0-4), pilot 3, 13 X instances (X-n101 ... X-n491, all in the test split). Compared with ga-f with the irace values (tuned at F_tune = 24) from the long-budget job 155211 (F = 268, seeds 0-9), script `analysis/compare_gapar.py`.

## Integrity
13 of 13 tasks finished, 65 runs, all feasible, none below the reference value, 23 runs equal to it; realized / planned time mean 0.995, max 1.072; probes on compute-0-2, 0-4, 0-7, 0-8.

## Result (mean gap % per instance, mean over seeds)
| instance | HGS parameters | tuned (F_tune 24) |
|---|---|---|
| X-n101-k25 | 0.000 | 0.123 |
| X-n129-k18 | 0.015 | 0.035 |
| X-n167-k10 | 0.000 | 0.013 |
| X-n195-k51 | 0.021 | 0.196 |
| X-n223-k34 | 0.081 | 0.215 |
| X-n247-k50 | 0.330 | 0.607 |
| X-n275-k28 | 0.000 | 0.072 |
| X-n298-k31 | 0.116 | 0.163 |
| X-n322-k28 | 0.217 | 0.281 |
| X-n359-k29 | 0.726 | 0.663 |
| X-n401-k29 | 0.344 | 0.343 |
| X-n449-k29 | 0.442 | 0.554 |
| X-n491-k59 | 0.347 | 0.481 |
| mean | 0.203 | 0.288 |

HGS parameters better on 11 of 13 instances, paired Wilcoxon p = 0.0034 (tuned: all 10 seeds). Same seeds 0-4 only: 0.203 against 0.276, better on 10, worse on 2, p = 0.0024. Share of runs without improvement in the last 25 % of the time: 0.62 against 0.70; median time of the best / budget 0.48 against 0.54. Mean iterations per run 78,957 (HGS parameters) against 90,916 (tuned), so divafter = 20,000 does trigger at this budget (earlier caveat in `plan-v3.md` was wrong), with the legacy counter (D1 not fixed in this package).

## Reading
* The parameter hypothesis is confirmed for ga-f: at the study budget the HGS-CVRP values beat the values irace selected at F_tune = 24 (small population mu 7, lambda 19, divafter 1900). The tuned values do not transfer from 24 to 268 s per 100 customers for this method.
* Consequence for plan v3 ("keep the existing irace values"): at least for population methods the transfer from F_tune = 24 to F = 268 is doubtful. Not known for the other 16 methods. Options: (a) keep, and report this as a limitation; (b) check transfer for each method cheaply (default against tuned at F = 268 on a few training instances); (c) re-tune at a longer F_tune (F_tune = 96: about 4 times the 24 core-h per method; F_tune = 268: about 11 times).
* Limits: one method, 13 instances, 5 against 10 seeds, D1 and the other design differences still present; the position against HGS-CVRP on the same instances and hardware is not measured yet.
