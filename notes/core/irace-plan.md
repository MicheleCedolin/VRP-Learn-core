# irace tuning: decisions and state (tuning chat, 2026-11-20)

Companion of `irace-handoff.md` (code state, cluster, tools) and `irace-results.md` (results per method, run log). Code is not changed in the tuning chat; requests for C++ changes go to the coding chat ("Kodlama").

## Decisions taken with the author (2026-11-19)

| # | Decision |
|---|---|
| 1 | Hold-out split of the 167 study instances. One tuning per method for CVRP and MDVRP together (18 irace runs, one configuration per method). In the paper, tuned results are reported on the test instances; the training instances are reported separately. |
| 2 | Same budget for every method: `maxExperiments` = 2000. |
| 3 | `TIME_PER_100` = 24 during tuning (same as the study). |
| 4 | Only the 18 methods of `scripts/hpc/methods_main.txt` with a parameter table are tuned (68 parameters in total; msls and rkrs have none). The -f twins of ta, rtr, grasp, lns, aco, pso are not tuned for now. |
| 5 | After tuning, the main study is rerun with the tuned values; the default-parameter runs stay as the untuned baseline. |
| 6 | A pilot comes first: ga-f, `TIME_PER_100` = 6, `maxExperiments` = 500. The full run needs a separate approval after the pilot. (Done; see irace-pilot-ga-f.md.) |
| 7 | The pipeline is tested on GitHub Actions (public repository: 4 vCPU, 16 GB, 6 h per job) in a NEW public repository `MicheleCedolin/VRP-Learn-core` (C++ source becomes public; Cordeau data, GPL-2.0, is downloaded at run time, not redistributed). |
| 8 | (2026-11-19, 23:00 Kuwait) The full tuning runs on GitHub Actions too, at F=24 and E=2000, **method by method** (one method at a time, no automatic queue), in stages of at most 6 h. The paper says openly that irace was run on GitHub-hosted runners. Results are committed to the repository (`tuning/results/METHOD/`) because logs and artifacts are deleted after 90 days at the latest. The cluster is not used for tuning (supersedes the cluster plan of #7). |

## Staged runs on GitHub (built and tested 2026-11-19, first real run 2026-11-20)

* Workflow `irace-tune` (inputs: method, optional `next` list, experiments, f, list train|smoke, window minutes, seed) calls `irace-stage` up to four times (s1..s4). A stage stops itself at the end of an iteration of irace once no further iteration fits into `window` (default 320 min; status 75), uploads its state as an artifact, and the next stage resumes it (`run_irace.sh --recover`; irace saves its state often but resumes only at an iteration boundary, so an unfinished iteration is lost). The last job (`finish`) prints elites, status counts, wall time, alarms, CPU per stage and a complete bundle (tar.gz, base64) to its log.
* `tuning/harvest.sh RUN_ID METHOD` rebuilds `tuning/results/METHOD/` (final_elites.tsv, best_config.txt, scenario.txt, env.txt, irace.log, irace.Rdata, trlog.txt, alarms.txt, params/) from that log and checks the sha256. Then commit as MicheleCedolin only (no Claude co-author line).
* Procedure per method: start with `gh workflow run irace-tune.yml -R MicheleCedolin/VRP-Learn-core --ref main -f method=<m> -f experiments=2000 -f f=24 -f list=train -f window=320 -f seed=1`; the job log of a running job cannot be read through the API (HTTP 404) until the job ends, so progress is visible only at stage ends; after the finish job: harvest, commit, push, add the method to `irace-results.md`.
* First real run (ils-f): 2 stages, 6 h 54 min wall, behaviour as designed (stage 1 stopped itself after iteration 2, stage 2 resumed and finished); see `irace-results.md`. Expect 6-9.5 h per method.
* Tests before that: two chain runs with ga-f on the 3 smoke instances (F=1, E=1500, window 4 and 5 min): 3 stages each, recovery worked, finish job and harvest worked (sha256 ok). A first version stopped mid-iteration; fixed to stop at iteration ends.
* Retention (verified in the GitHub docs): artifacts and logs are kept 90 days by default, the maximum for public repositories is 90 days; from 2026-10-01 checks and workflow runs follow the same setting.
* Caveats to state in the paper: (a) hosted runners are heterogeneous: stages ran on Intel Xeon 6975P-C, AMD EPYC 7763, AMD EPYC 9V45 and 9V74 (`env.txt` keeps the CPU of every stage); (b) a 4 vCPU runner is 2 physical cores x 2 threads, so four parallel solver runs share two cores and one run gets less than a dedicated core; (c) the target runner calibrates the iteration budget per run from the time budget, so the budget is equal in wall time, not in iterations; tuned values may be tuned for a smaller effective compute budget than the main study on the cluster (compare mean iterations per run in `trlog.txt` with a short cluster calibration; ils-f: mean 66,976 iterations per run); (d) trlog.txt would also contain runs of iterations lost at a stage end (none in ils-f).

## Training / test split

Rule: systematic sampling, no random numbers. Instances of each stage list (x1 x2 x3 x4 c1 g1 m1 m2) are sorted by customers (ties by name); every STEP-th one from position OFFSET goes to training: x1 3/2, x2 5/3, x3 13/7, x4 none, c1 4/2, g1 10/5, m1 5/3, m2 5/3. Script `select_training.sh` (kit sent to the author as `irace_kit.tar.gz`), run on the X/CMT/Golden files of vidalt/HGS-CVRP and the Cordeau files of STOM-Group/MDVRP-Instances. Counts per stage agree with the stage lists (22, 28, 27, 23, 14, 20, 23, 10). Lists with file paths: `tuning/split/{train,test}.txt` in the repository.

Training set (28 instances, mean 212.8 customers): X-n106-k14, X-n120-k6, X-n134-k13, X-n148-k46, X-n162-k11, X-n176-k26, X-n190-k8 (x1); X-n214-k11, X-n237-k14, X-n261-k13, X-n284-k15, X-n308-k13, X-n331-k15 (x2); X-n384-k52, X-n513-k21 (x3); CMT6, CMT14, CMT13, CMT5; Golden_9, Golden_3; p03, p05, p09, p17, p23; pr02, pr05. The other 139 instances are the test set (all of x4, i.e. 601-1000 customers, is test only).

## Cost (training mean n = 212.8; 24 s per 100 customers + calibration per run = 53 s per run)

Calibration per run costs 4 x clamp(budget/8, 0.1, 0.5) s (two short runs of p and 3p seconds), i.e. 2 s when the budget is 4 s or more and about 0.3-0.4 s at a 1 s budget (smoke test: 1.28 s wall per run at a 1 s budget).

* Full tuning: 18 methods x 2000 runs x 53 s = about 531 core-hours estimated (320 with the pilot's instance mix); measured for ils-f: 26.8 core-hours (48.2 s wall per run). On GitHub, 4 runs in parallel: 5.3-8.7 h of irace time per method, so 2 stages, 6-9.5 h wall per method including set-up; 18 methods one after the other take roughly 5-7 days. Free for public repositories (the Actions terms mention development and testing use; heavy research compute is a residual terms-of-use risk the author was told about).
* Pilot: 500 runs x (0.06 x 212.8 + 2) s = about 2 core-hours; measured 1.29 core-hours, 23 min wall.
* Other options that were offered: F=6/E=2000 about 140 core-hours; F=12/E=3000 about 390; F=24/E=2000 about 500 (numbers for n = 200).

## Repository and pipeline

Repository `MicheleCedolin/VRP-Learn-core` (public, MIT): C++ library and the programs `vrp`, `vrp_experiments`, unit tests, `data/bks/reference.csv`, `data/catalogue.tsv`, `scripts/hpc/methods_main.txt`, and `tuning/`:

* `target-runner`: guarded runner (hard `timeout -s KILL` at 3 x budget + 30 s, +1e9 penalty for infeasible / killed / crashed runs, a cost below a proven optimum is a bug (penalty + alarm), below an unproven best-known value only an alarm; one line per run in `trlog.txt` (space separated: time, method, conf, instid, seed, instance, status, cost, solver secs, iterations, wall, limit).
* `run_irace.sh METHOD [-E -F -P -T -S -O --check --recover --window]`, `irace_run.R` (R API: `readScenario`, `checkIraceScenario`, `irace`), `run_irace.sge` (Grid Engine, one job per method; not used for tuning now), `fetch_data.sh` (instances at pinned commits), `check_data.sh` + `data.md5` (167 files), `homogeneity.sh`, `harvest.sh`, `split/`.
* Workflows: `irace-smoke` (smoke, pilot, homog), `irace-tune` + `irace-stage` (real tuning, staged).

Tests done: unit tests 15/15 (locally and on the runner); data guard on the runner; target runner locally (normal, timeout, bad parameter, BKS alarm, missing instance); GitHub smoke runs, ga-f pilot, size-homogeneity check, two staged chain tests, first real method (irace 4.5.1, R 4.6.2).

Caveats to state: the repository is a reduced extract (no frozen reference tables, no JS tests); `cpp/apps/experiments.cpp` and `vrp.cpp` were retyped from the bundle text (core-2), not unpacked, and checked on 13 distinctive constants plus the unit tests; the md5 list comes from the files fetched in the tuning workspace (the pinned commits reproduce it exactly).

## Observations on the parameter tables (nothing changed; for the coding chat / the paper's parameter table)

1. `sisr.alpha` (default 0.01, tuned in [0.001, 0.5]) is, in `RRState::ruin`, the probability that stops the growth of the preserved substring in the split-string procedure, i.e. the split depth of Christiaens & Vanden Berghe (2020), not their split rate. The split rate (0.5, the probability of using the plain string) is written into the code and cannot be tuned. Name it accordingly in the paper, or expose the split rate.
2. `alns-f` has three score parameters (s1, s2, s3, ranges 1-50 each) tuned independently; the order s1 > s2 > s3 of the paper is not enforced. Expressing them as ratios (s2/s1, s3/s2) would enforce the order and shrink the search space.
3. `pso`: w0 in [0.5, 1.2] and w1 in [0.1, 0.8] allow w1 > w0 (rising inertia); whether the code clamps this was not checked.
4. The training set has no instance above 512 customers; whether configurations transfer to 601-1000 customers is untested and is a limitation to state.
5. Raw tour cost is the irace objective (Friedman test is rank-based); elite frequencies are descriptive only.
6. ga-f pilot (F=6): best values at the edges of the ranges; ils-f (F=24): prange at the upper bound, failfactor and alpha near their bounds. Wider ranges may be worth a request to the coding chat, ideally before further methods are tuned (a changed table invalidates a finished run of that method only).

## Open items

* Full tuning in progress: ils-f done, 17 methods left (see `irace-results.md` for the run table and the proposed order). One method at a time; the author decides when to start the next (or to queue several with the `next` input).
* Decision pending with the author: whether to widen ranges that the elites push against (Kodlama) before the next methods.
* After tuning: rerun of the main study with `--param`, training and test reported separately; optional check of the iteration budget per run on the cluster versus the GitHub runners.
