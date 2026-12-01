# Tuned irace parameters in the C++ code and the HPC package for the tuned study (2026-11-25)

Written after repository commit `164e707` (MicheleCedolin/VRP-Learn-core): all 18 tunable methods are final. **The four rows of `tuned-params-handoff.md` for de-f, ils-f, tabu-f and grasppr-f (marked provisional there) are superseded by the values below.** Source of every value: `tuning/results/<method>/best_config.txt`. Decision of the author (2026-11-25): nothing is pushed to GitHub; the tuned study runs on the institutional cluster as one array job, 32 tasks at a time, over all 167 instances.

## What changed in the code (patch on top of 164e707, kept local, not pushed; also in the package under `src/`)
* `tunedParams(id)` in `cpp/src/methods.cpp` (declared in `methods.hpp`): the final configuration of the 18 methods, 68 parameters; empty for msls and rkrs. **The method defaults are unchanged** (reference of the default-parameter study).
* `vrp_experiments --tuned` (for `bench` and `run`): every method gets its own tuned set in one call; explicit `--param name=value` wins. `bench` writes `params_<tag>.tsv` and refuses to mix parameter sets under one `--tag`; `run` writes `"tuned"` and `"params"` into `PREFIX.json`. `vrp_experiments tuned --methods all|@file` prints value and default (TSV); `tuning/check_tuned.sh` compares the compiled table with `best_config.txt` (identical, 68 parameters).
* `vrp_experiments bench --pilot R`: implementation of the time-budget check described in `time-budget-fix.md` (one complete pilot run per (instance, method), seed 7654321, no early stop; budget multiplied by planned / measured until 0.95-1.05, at most R pilot runs; final budget stored in `pilot_<tag>.csv` and used for every seed, also after a restart). This is a separate implementation from the coding chat's `--pilot`; the coding chat's tree also has `--params-file` and `--label`, and `tuned_params.tsv` of the package has the same `method parameter value` layout.
* Tests: new unit test (names known, integers, feasible run per method, 68 parameters); whole C++ suite 15 passed, 0 failed, 1 skipped.

## Final values that changed since `tuned-params-handoff.md`
| method | final parameters |
|---|---|
| de-f | np 10, cr 0.8071, fmin 0.0252, fspan 0.1152 (irace range np 4-400 log, fmin 0-0.8) |
| grasppr-f | alpha 0.2399, elite 64, pevo 0.4866 (irace range elite 4-1000 log, pevo 0-1) |
| ils-f | pmin 2, prange 47, failfactor 12.67, alpha 0.0011 (ranges pmin 1-20, prange 1-60, failfactor 0.2-2000 log, alpha 0.001-0.6 log) |
| tabu-f | beta0 0.596, betadiv 7.0622, tmin 12, tspan 40, h 12, kmax 21, divfactor 3.148 |

The other 14 methods equal the table in `tuned-params-handoff.md`.

## HPC package `vrp_hpc_tuned.tar.gz` (sha256 93967abea3d420823b16dab03067be65bb377652e6370c6fc6ebd73dc067cb4a; built 2026-11-25 on Ubuntu 24.04, static)
Contents: `bin/` (static `vrp`, `vrp_experiments`), `data/` (167 instance files, md5 guard `tuning/data.md5`, `data/bks/reference.csv`, `catalogue.tsv`), `methods.txt` (20 methods), `tuned_params.tsv`, `instances.txt` (167, largest first), `scripts/`, `src/`, `README.md` (Turkish).
Flow: `scripts/smoke.sh` (about 1 min) -> `scripts/submit.sh` = `qsub -t 1-167 -tc 32 scripts/task.sge ...`; one task = one instance on one slot = the 20 methods in sequence, each: calibration, up to 3 pilot runs, 10 seeds (F = 24 s per 100 customers); results per instance in `results/tuned/`; `scripts/status.sh`, `resubmit_missing.sh`, `timing.sh`, `merge.sh`, `collect.sh`.
Tested locally (no Grid Engine here): clean unpack + smoke test; four parallel array tasks simulated with `SGE_TASK_ID`; kill and restart of a task (no duplicate runs, budgets unchanged); the qsub call itself is untested.
Not included: reference solvers (HGS-CVRP, FILO, PyVRP). Cordeau instance files are GPL-2.0: for the author's cluster only.

## Rules for the tuned run
Same 167 instances, F = 24, 10 seeds, own output directory (default results stay intact); a ranking only with all methods tuned; tuned vs default separately for the 139 test and 28 training instances; report solver / planned time per method (`scripts/timing.sh`) and the pilot results.

## Compute estimate (confirmed to the author before the run)
167 instances = 55,577 customers (134 CVRP 49,758 + 33 MDVRP 5,819). Per method 55,577 x 0.24 s x 10 seeds = 37 core-hours; with up to 3 pilot runs per cell about 44 core-hours; 20 methods about 890 core-hours at most. List scheduling with 32 slots, largest instance first: 28.4 h worst case (X-n1001 alone 16 h on one core); expected about 24-29 h after early stops and the realized/planned ratios (0.5-1.2).
