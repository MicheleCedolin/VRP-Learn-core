# VRP-Learn-core: main project file (private C++ code and cluster experiment driver)

Status: 2026-11-19 (updated after the protocol of `claude/manuscript-status.md` was implemented), private tree commit `a1a118b`. Written by the chat that built the code, so that every chat in this
Project can rebuild and extend it. The public website repository is https://github.com/MicheleCedolin/VRP-Learn
(commit `4a35b7b`, site only: no C++). **Code work for this project is done in the chat the author calls "Kodlama"; other chats should read these docs and not edit the same files in parallel.** **The C++ code is private: do not push it to the public repository.**

## What is stored here

| Project doc | Content |
|---|---|
| `claude/vrp-learn-core/core-1-library.txt` | `cpp/include`, `cpp/src`, `cpp/CMakeLists.txt` (19 files) |
| `claude/vrp-learn-core/core-2-apps-tests.txt` | `cpp/apps` (CLI `vrp`, `vrp_experiments`), `cpp/tests` (21 files) |
| `claude/vrp-learn-core/core-3-scripts-data.txt` | `scripts/` (incl. `scripts/hpc/`), `data/bks/reference.csv`, `data/catalogue.tsv`, `Makefile`, `README.md`, `references.bib` (43 files) |

The three bundles are plain text; each file starts with a line `=====8<===== FILE: <path>`. They do **not** contain the
website (`docs/`): take it from the public repository. The JavaScript tests in `cpp/tests/*.cjs` and the examples under
`docs/data/` need it.

## Rebuild (verified round trip: all files identical, builds without warnings)

1. `project_read` the three bundles to local files, save the script below as `unpack.cjs`, then:

```bash
node unpack.cjs core-1-library.txt core-2-apps-tests.txt core-3-scripts-data.txt --into VRP-Learn-core
cd VRP-Learn-core
git clone --depth 1 https://github.com/MicheleCedolin/VRP-Learn.git /tmp/site && cp -r /tmp/site/docs docs
mkdir -p data/external && cp -r docs/data/cvrp docs/data/mdvrp data/external/
cmake -S cpp -B cpp/build -DCMAKE_BUILD_TYPE=Release && cmake --build cpp/build -j
(cd cpp/build && ctest)          # 7 suites; 43 C++ unit tests also pass under ASan/UBSan (make sanitize)
scripts/hpc/fetch_x.sh           # X, CMT, Golden instance files + HGS-CVRP and FILO (needs internet)
```

```js
// unpack.cjs
const fs = require('fs'), path = require('path');
const args = process.argv.slice(2), k = args.indexOf('--into'), into = k >= 0 ? args.splice(k, 2)[1] : 'VRP-Learn-core';
const MARK = '=====8<===== FILE: ', NONL = '=====8<===== NO-NEWLINE-AT-END\n';
let n = 0;
for (const b of args) {
  const parts = fs.readFileSync(b, 'utf8').split(MARK).slice(1);
  for (const p of parts) {
    const nl = p.indexOf('\n'), file = p.slice(0, nl).trim();
    let body = p.slice(nl + 1);
    if (body.endsWith(NONL)) body = body.slice(0, -NONL.length - 1);
    const dest = path.join(into, file);
    fs.mkdirSync(path.dirname(dest), { recursive: true });
    fs.writeFileSync(dest, body);
    if (/\.(sh|slurm|cjs|mjs)$/.test(file) && /^#!/.test(body)) fs.chmodSync(dest, 0o755);
    n++;
  }
}
console.log(n + ' files written to ' + into);
```

## What the code does

* **C++17 library** (`cpp/`): instance readers (CVRPLIB `.vrp`, Cordeau MDVRP), constructions, local search with O(1) move
  evaluation (relocate, swap, 2-opt, 2-opt*, Or-opt, CROSS, SWAP*, depot moves), an exact subset-DP verifier (n <= 14),
  an independent feasibility checker, and **all twenty search methods** of the browser Solver:
  `sisr ils` (metaheuristics.cpp) and `sa ta rtr tabu vns grasp msls alns lns ig ga aco grasppr scatter brkga pso de rkrs`
  (methods.cpp). Same schemes and default parameters as `docs/assets/methods.js`. Teaching-grade re-implementations, not
  the published codes; `rkrs` and `msls` are control baselines.
* **CLI**: `cpp/build/vrp <instance> --method <id> [--time S | --iters N] [--seed K]`; `vrp check <instance> <solution>`
  (accepts our format and the CVRPLIB / HGS-CVRP `Route #k: ids` format).
* **Reader**: CVRPLIB files with `DISTANCE` (route-duration limit) and `SERVICE_TIME`; EUC_2D distances are rounded except for
  the sets used with real distances (names starting with CMT, Golden, Li_, tai); `readVrplib(path, rounded)` overrides.
  Checked: CMT1 524.61, CMT6 555.43, CMT14 866.37 reached; HGS-CVRP solutions of X-n101-k25 and CMT6 accepted by our checker.
* **Single run for an external manager** (the "solver contract" asked for in `manuscript-status.md`):
  `cpp/build/vrp_experiments run --method ID --instance FILE --seed K --time SEC [--iters N] [--round auto|yes|no]
  [--stop-at VALUE [--tol EPS]] --out PREFIX` writes `PREFIX.sol` (CVRPLIB style for one depot), `PREFIX.trace.csv`
  (`iter,seconds,cost`) and `PREFIX.json`; exit status 0 feasible, 1 infeasible. It was written from the one-line
  description of the contract in `manuscript-status.md` (the contract file `hpc/README.md` of the other chat is not in the
  Project): flag names match; file formats may need aligning.
* **Batch driver**: `cpp/build/vrp_experiments bench --instances NAMES|PATHS|@FILE [--methods all|a,b]
  [--time S | --time-per-100 F] [--seeds 10] [--seed0 K] [--budgets FILE | --calibrate-only] [--bks FILE] [--tag T] [--out DIR]
  [--no-early-stop] [--no-feasible-start] [--no-traces]`.
  * Time budget -> iteration budget per (instance, method) by two timing runs (schedules of SA, TA, RTR, ALNS, SISR, PSO
    depend on the iteration count). Calibrate once (`--calibrate-only`), reuse with `--budgets`. Accuracy about 20-30 %.
  * **Early stop** only when a feasible solution reaches a PROVEN optimum of a single-depot instance (flag in the reference
    file; +0.005 tolerance for real-valued sets); never at an unproven value; multi-depot runs never stop early.
  * **Common start**: savings; if it exceeds a depot's fleet (pr05, pr10) it is repaired once by a short penalised
    ruin-and-recreate run and all methods start from it (column `start_repaired`).
  * Output `bench_<tag>.csv`: instance, n, depots, method, seed, budget_s, iters, cost, best_known, gap_pct, routes, seconds,
    seconds_to_best, iters_to_best, feasible, c01..c100, proven_optimal, reached_proven_optimum, start_repaired.
  * Output `trace_<tag>.csv`: every improvement of every run with iteration, seconds and cost.
  * Output `routes_<tag>.csv`: the routes of every final solution (one row per route). Output `ops_<tag>.csv`: moves and gain per
    local-search operator and run. `--without OP[,OP]` switches operators off in every descent (ablation); the column `without` records it.
  * Reference file: any CSV/TSV with header columns `instance|name`, `bks|ub|upper_bound|best_known|value`, optional
    `proven_optimal|optimal|proven|opt`; so `data/reference_values.tsv` of the manuscript chat can be passed with `--bks` if its
    header uses these names.
* **Cluster scripts** (`scripts/hpc/`, SLURM assumed): `README.md` (protocol and steps), `fetch_x.sh` (X, CMT, Golden files; builds
  HGS-CVRP and FILO + COBRA), `run_bench.slurm` (one array task per instance), `run_anchor.sh hgs|filo|pyvrp` (reference solvers
  in the same CSV format, single depot; all three tested on X-n101-k25; on real-valued sets only HGS-CVRP with `-round 0`),
  `merge.sh`, `summarize.cjs` (average ranks, RPD, gaps, Friedman / Iman-Davenport, post-hoc z-tests with Holm against the
  best-ranked method and against rkrs, one-sided Wilcoxon + Bonferroni of every method against rkrs and of each reference
  solver against every method, family table, best-run gap, optimum hits, convergence profile),
  `stages/x1..x4` (X by size), `c1` (CMT), `g1` (Golden), `m1`, `m2` (Cordeau).
* **Cluster package (2026-11-19)**: `scripts/hpc/run_task.sh` (one instance on one core: calibrates once, runs the methods with
  `bench --resume`, then the reference solvers; safe to start again), `run_bench.slurm` (array wrapper), `submit_stage.sh STAGE` (array with
  at most 32 tasks at a time), `run_local.sh` (no scheduler), `status.sh`, `submit_ablation.sh` + `ablation.cjs` (operator ablation),
  `run_all.sh [CORES]` (the whole study stage by stage in the background, resumable; `nohup` or one SLURM job), `submit_all.sh` (chained arrays),
  `methods_main.txt` (the twenty methods of the study: sisr, ils-f, sa-f, ta, rtr, tabu-f, vns-f, grasp, msls, alns-f, lns, ig-f, ga-f, aco,
  grasppr-f, scatter-f, brkga-f, pso, de-f, rkrs), `methods_ablation.txt` (ga-f, scatter-f, vns-f, ils-f). The author received it as
  `vrp_hpc.tar.gz` (sources, scripts, reference values and all 167 instance files; built and run from a clean unpack). The SLURM submission
  itself could not be tested here (no scheduler in the build environment); the scheduler of the cluster is still to be confirmed.
* **Tuning interface (2026-11-19)**: parameters by name for the twenty study methods (`methodParams(id)`, `--param name=value` in `run` and
  `bench`), `vrp_experiments params --methods all --out DIR` (irace parameter files and default configurations), `scripts/irace/target-runner`.
  See `claude/vrp-learn-core/irace-handoff.md`.
* **Cluster facts (found 2026-11-19)**: Grid Engine (not SLURM), CentOS 7, no usable compiler module, no Node: the package ships statically
  linked programs; submission by `scripts/hpc/submit_all_sge.sh` (array per stage, one slot per instance, at most 32 at a time).
* **Reference values**: `data/bks/reference.csv`: X 100 (61 proven), CMT 14 (all proven), Golden 20 (6 proven), from the CVRPLib
  web page; counts agree with `manuscript-status.md`; CMT and Golden values were cross-checked against the file comments.

## Verification done

* ctest: unit, reference_results, js_crosscheck, js_unit, js_methods, learn_refs, site_data all pass; ASan/UBSan clean.
* Every C++ method: feasible, never worse than its start, deterministic per seed, respects time limits, never below the exact
  optimum on tiny instances or below published best-known values.
* C++ vs JavaScript at equal time (2 s, 3 seeds, X-n101-k25, p01, p04): random-move methods within about 1 % in mean cost;
  methods with a descent per iteration up to 4.7 % better in C++ (8-35 x more iterations per second, stronger local search).
* HGS-CVRP (cloned, built): 27591 on X-n101-k25 in 3 s; solution accepted by our checker.

## Upgraded method variants (decision of the author, 2026-11-19)

The twenty compact methods stay unchanged (git tag `v1-compact` = commit `9979cae`; twins of the browser engine). Each method
is being upgraded, one at a time, to a variant closer to its published routing version, under its own id with the suffix `-f`
(`cpp/src/methods_full.inc`, `fullMethodIds()`); not ported to the browser. Both variants will be tuned with the same budget.
`bench --methods all` = compact twenty, `full` = upgraded, `everything` = both.

| id | State | Added | Source |
|---|---|---|---|
| `tabu-f` | done, tested | steepest move over the granular neighbourhood (arcs within beta x z/(n+K)), arc tabu list with aspiration, capacity / duration violations with self-adjusting penalties, diversification by beta, move cache | Toth & Vigo (2003); Gendreau, Hertz & Laporte (1994) |
| `alns-f` | done, tested | removal: random, worst, Shaw, cluster, historical node-pair; insertion: greedy, regret-2/3/m with or without noise; q in [4, min(100, 0.4 n)]; schedule and scores of the paper | Ropke & Pisinger (2006); Pisinger & Ropke (2007) |
| `ga-f` | done, tested | feasible / infeasible sub-populations, penalised education and repair, adaptive penalties, biased fitness with diversity contribution, survivor selection 25 + 40, diversification | Vidal et al. (2012); Vidal (2022) |
| `ils-f sa-f ta-f rtr-f vns-f grasp-f lns-f ig-f aco-f grasppr-f scatter-f brkga-f pso-f de-f` | done, tested | see `claude/vrp-learn-core/upgrade-comparison.md` (results at equal budget, decision per method, all parameters) | |
| `sisr`, `msls`, `rkrs` | not upgraded | `sisr` already follows Christiaens & Vanden Berghe (2020); the other two are control baselines | |

Equal-budget check of all 17 pairs (5 instances, 3 seeds, 5 s): clearly better with the upgrade: sa, tabu, vns, alns, ig, ga, grasppr, scatter, brkga,
de, ils; no clear difference: ta, grasp, pso; worse: rtr, aco, lns (the compact variant is kept for these). `ils-f` now uses RVND and `lns-f`
limited discrepancy search as in the papers; both scored better with the components of this library (see the comparison doc). To be confirmed after tuning.

In the manuscript the upgraded variants carry their literature names (granular tabu search, ALNS, hybrid genetic search); the suffix `-f` is only the id in the code.

First check at equal time (5 s, 3 seeds; compact -> upgraded, mean gap or cost): X-n101-k25 3.28 % -> 1.88 %, X-n200-k36 3.82 % -> 1.77 %,
CMT6 2.87 % -> 0.00 %, p04 1050.65 -> 1022.32, pr02 1336.48 -> 1345.74 (worse). Same check for the others (compact -> upgraded): ALNS X-n101 0.10 % -> 0.20 %, X-n200 2.00 % -> 2.08 %, CMT6 2.34 % -> 0.00 %, p04 1011.37 -> 1009.02,
pr02 1357.07 -> 1318.63; GA X-n101 1.25 % -> 0.17 %, X-n200 2.05 % -> 1.09 %, CMT6 0.00 % -> 0.00 %, p04 1013.23 -> 1002.55, pr02 1307.34 -> 1307.34.
Indicative only: five instances, untuned.

## Status against the protocol of `claude/manuscript-status.md`

| Item of that protocol | State in this code |
|---|---|
| T = 0.24 x n seconds | `--time-per-100 24` (default of the scripts) |
| 10 seeds, same settings for every set | yes (`--seeds 10`, seeds 0..9) |
| Time-stamped best-so-far trace | yes (`trace_*.csv`, `PREFIX.trace.csv`) |
| Early stop only at a proven optimum; never for MDVRP; anchors use the whole budget | yes |
| Anchors HGS-CVRP, FILO, PyVRP | runners written and tested (single depot; real-valued sets: HGS-CVRP only) |
| Friedman + Holm; Wilcoxon + Bonferroni against rkrs and HGS-CVRP; per family | yes (`summarize.cjs`) |
| Reference values for 376 instances | only X, CMT, Golden here (134); the 376-row file of the manuscript chat is not in the Project |
| Stages S1..S7 by size, packages of 4 cores x 6 h, manifest (`expt.cpp`) | not here: this code has stage lists by set and one SLURM array task per instance; the manifest tool of the manuscript chat can call `vrp_experiments run` |
| PassMark scaling of the time limit | not implemented (budgets are calibrated on the node type; real seconds recorded) |
| Instance sets A, B, E, F, M, P, tai, Li, DIMACS, AGS, XL | files and stage lists not included |
| JavaScript vs C++ parity check | `scripts/cross_engine.cjs` (all 20 methods; instances to be chosen) |

To unblock the manuscript chat's HPC package: it should write its `hpc/README.md` (solver contract), `expt.cpp` and
`data/reference_values.tsv` to the Project, so that the two pieces can be joined in the "Kodlama" chat.

## Known limitations

* No automatic parameter tuning stage; methods run with default parameters.
* No verified best-known list for the Cordeau instances (compared by deviation from the best cost found by any method).
* The reference values were read from the CVRPLib web page by an automated extraction (checked: counts per set and proven
  counts, names match the instance files, CMT and Golden agree with the file comments, no negative gap in test runs); replace
  with the official archive before submission.
* On the two repaired-start instances (pr05, pr10) the common start is already a good solution; methods that cannot improve
  it report its cost.
* The browser Solver's `.vrp` reader has not been checked for `DISTANCE` / `SERVICE_TIME` and real-valued sets.
* Calibrated budgets are approximate (20-30 %); the real seconds of every run are recorded.

## Method sources added on 2026-11-19 (in `references.bib` and the Learn page)

TA: Tarantilis, Kiranoudis, Vassiliadis (2002). RTR: Li, Golden, Wasil (2005). PSO: Ai, Kachitvichyanukul (2009, CVRP).
DE: Teoh, Ponnambalam, Kanagaraj (2015, DOI not confirmed). Path relinking: Sörensen, Schittekat (2013). Scatter search:
Russell, Chiang (2006, VRPTW). ACO: Bullnheimer, Hartl, Strauss (1999), DOI 10.1023/A:1018940026670. Iterated greedy is
presented as an LNS variant (Shaw 1998; Ruiz and Stützle 2007).

## Rules of the author for this project

* Code is C++ only (no Python); the browser engine is JavaScript; helper scripts are Node or bash.
* Git commits are authored only by the author (`MicheleCedolin`, `81178904+MicheleCedolin@users.noreply.github.com`); no
  Claude co-author lines.
* The website shows no experiment results; the site is English only.
* Ask before long experiments (with a time estimate) and before boutique changes.
