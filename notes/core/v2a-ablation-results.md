# v2a part (1): ga-f v2 ablation, results (analysis of 30 Nov 2026)

Archive `vrp_v2a_abl_20261130.tar.gz` (547,125 bytes, sha256 a711b6a82c7f9b3c22708c40356691f52f4709cc1ab9f24516a5f2603fcf4e48, computed on the uploaded file), made on the cluster from job 155243 while part (2) was still running (460 of 630 tasks finished at 12:52 Kuwait). Contains only the 90 ablation tasks (`results/v2a_F268/*__ga-f__A*`) plus `configs.tsv`, `tasks_v2a.txt`, `tuned_params.tsv`, `VERSION`, `COMMIT`. Package: `vrp_hpc_v2a` (see `v2a-package.md`). Scripts and tables: `analysis_v2a_abl_20261130.zip` (given to the author in the chat: `analyze_abl.py`, `fair_abl.py`, `diag_abl.py`, `any_abl.py`).

## Integrity (checked)
900 runs = 15 X training instances (n 105-512) x 6 configurations x 10 seeds; no duplicate (instance, config, seed); all feasible; no NaN; 0 runs below the reference value; 346 runs equal to it (gap 0). Realized / planned time: mean 1.037, min 0.725, max 1.655; 175 runs above 1.10 and 61 above 1.25; by node compute-0-6 1.15, compute-0-2 1.12, compute-0-0 1.06, the others 0.98-1.01; by instance X-n237 1.235 and X-n261 1.171. Pilot last ratio mean 0.998, 6 of 90 outside 0.95-1.05. `c100` equals the final cost in all runs.

## Mean gap % (mean of 10 seeds per instance, then mean over 15 instances)
| | A0 | A1 | A2s | A2o | A2p | A2 |
|---|---|---|---|---|---|---|
| mean gap | 0.108 | 0.098 | 0.079 | 0.080 | 0.107 | 0.077 |
| median | 0.121 | 0.105 | 0.047 | 0.066 | 0.118 | 0.050 |
| runs with gap 0 | 0.373 | 0.360 | 0.387 | 0.387 | 0.367 | 0.433 |
| gap at 10 % of the time (c10) | 0.520 | 0.533 | 0.372 | 0.461 | 0.449 | 0.349 |
| mean SD over seeds | 0.085 | 0.066 | 0.037 | 0.043 | 0.053 | 0.038 |
| iterations per second | 174.8 | 175.1 | 186.5 | 179.7 | 174.6 | 196.6 |

Four instances (X-n120, X-n134, X-n148, X-n162) have gap 0 for every configuration, so the paired tests have 11 informative pairs.

## Paired Wilcoxon on the instance means (n = 15, two-sided; Holm over the first five rows)
| comparison | mean difference | better / worse / tied | p | Holm |
|---|---|---|---|---|
| A1 - A0 | -0.010 | 3 / 7 / 5 | 0.799 | 0.799 |
| A2s - A1 | -0.019 | 6 / 5 / 4 | 0.131 | 0.392 |
| A2o - A1 | -0.019 | 10 / 1 / 4 | 0.0099 | 0.0496 |
| A2p - A1 | +0.009 | 3 / 8 / 4 | 0.248 | 0.496 |
| A2 - A1 | -0.022 | 7 / 4 / 4 | 0.091 | 0.365 |
| A2 - A0 (information) | -0.031 | 8 / 3 / 4 | 0.075 | |

Robustness, time-fair gap (best cost found by the planned time, from the traces): A2o - A1 p = 0.0208, Holm 0.104; all other rows within 0.01-0.02 of the table above (A1 - A0 p 0.96, A2 - A0 p 0.075). So no single switch is significant after Holm when the overshoot of the time is removed; A2o - A1 is only nominally significant in the final-cost analysis.

Anytime (uncorrected, exploratory): A2s - A1 at c10 p = 0.0043 (12 better, 2 worse), at c20 p = 0.0037, at c50 p = 0.0099; A2 - A1 at c10 p = 0.016, at c20 p = 0.013; A2p - A1 never significant. SD over seeds: A2 against A0 p = 0.033, A2s against A1 p = 0.0033.

## Reading
* `x_divmode=2` (A1) changes nothing at the end of the run (p 0.80).
* `x_split` (A2s) and `x_ox` (A2o) each lower the final gap by about 0.02 percentage points (0.098 to 0.079 / 0.080); A2s clearly speeds the early part of the run (c10 0.53 to 0.37) and halves the seed variation; `x_peninit` (A2p) gives no benefit (0.107, slightly worse than A1 in 8 of 11 informative instances).
* All three together (A2) have the lowest mean gap (0.077) and the fastest early part, but the final-cost difference to A1 or A0 is not significant (p 0.09 / 0.075, uncorrected). A2 also does about 12 % more iterations per second than A0 (196.6 against 174.8), so part of its advantage at equal time is speed.
* The final gaps are near zero (0.08 to 0.11 %, 35 to 43 % of the runs at the reference value), so the end of the run is close to a ceiling; the differences are in convergence speed and stability.

## Caveats
15 training instances only (n 105-512, no test instance), one method (ga-f), one budget (F = 268); realized time up to 1.66 times the plan on loaded nodes (equal planned time, not equal realized time; the time-fair check is above); ties at gap 0 reduce the power of the rank tests; the anytime tests are many and uncorrected. The decision on which switches enter the main study is the author's; it is not made here. Part (2) (transfer check, def against tun) is still running; its choice rule is the lower mean gap over all 15 instances and must wait for the end.
