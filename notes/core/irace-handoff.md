# Parameter tuning with irace: hand-over from the coding chat ("Kodlama")

Written 2026-11-19 for the chat that will set up irace. Code state: private tree commit `a1a118b` (bundles in this Project; rebuild as
described in `claude/vrp-learn-core/README.md`). Do not change the C++ in the tuning chat; ask for changes in the coding chat.

## State of the main study

* Running on the author's cluster since 2026-11-19 07:36 (cluster time): Grid Engine jobs 154555-154562 (stages x1, c1, m1, m2, x2,
  g1, x3, x4; 167 instances x 20 methods x 10 seeds; default parameters; F = 24 s per 100 customers), directory `~/vrp_hpc_v2`
  (package v2, commit 8fa3078). Expected to take about two days. These are the **untuned** results.
* Methods: `scripts/hpc/methods_main.txt` (sisr, ils-f, sa-f, ta, rtr, tabu-f, vns-f, grasp, msls, alns-f, lns, ig-f, ga-f, aco,
  grasppr-f, scatter-f, brkga-f, pso, de-f, rkrs). Literature names and sources: `claude/vrp-learn-core/upgrade-comparison.md`.

## Cluster

Grid Engine (`qsub`, `qstat`, queue `all.q`, nodes compute-0-3..7), CentOS 7 (bash 4.2), CMake 2.8, no GCC module, no Node. Programs are
therefore shipped statically linked (package `vrp_hpc_v3.tar.gz`, given to the author; unpacks into `vrp_hpc_v3`). Whether **R** and the
`irace` package are available on the cluster is not known: check `Rscript --version` and `Rscript -e 'library(irace)'` first. The author
has used irace in another project (LLRP) and says the link is on GitHub: ask for that set-up and reuse it. If R is not on the
cluster, irace can run on another machine only if the target runner can reach the programs, so the realistic options are: install R
in the home directory (conda / source), or use irace's batch-cluster mode (`batchmode = "sge"`) from a node that has R.

## What the code provides

* `cpp/build/vrp_experiments params --methods all --out tuning/params`: prints the parameter tables and writes, per method,
  `<method>.txt` (irace parameter file: `name "--name " type (lo, hi)`, `r,log` / `i,log` for log scales) and `<method>_default.txt`
  (default configuration as a table: header line with the names, one line of values).
* `scripts/irace/target-runner <configuration> <instance id> <seed> <instance> --name value ...`: prints the cost of one run.
  Environment: `METHOD` (required), `TIME_PER_100` (default 6), `VRP_ROOT`. Infeasible result: cost + 1e9. Exit status 1 with a message
  if the run failed.
* `vrp_experiments run|bench ... --param name=value` (repeatable) for the final runs with tuned values.
* Parameters per method (count): sisr 6, ils-f 4, sa-f 2, ta 1, rtr 1, tabu-f 7, vns-f 2, grasp 1, msls 0, alns-f 10, lns 2, ig-f 2,
  ga-f 7, aco 4, grasppr-f 3, scatter-f 2, brkga-f 4, pso 6, de-f 4, rkrs 0. Ranges are first proposals around the published values.
* Instances: `data/external/cvrp/*.vrp` (X, CMT, Golden) and `data/external/mdvrp/*` (Cordeau); a catalogue name such as `p01` also works.

## Decisions to take with the author before running (they change what the paper may claim)

1. Training instances different from the test instances (or a stated split); one tuning per method for CVRP and MDVRP together, or
   separately.
2. The same `maxExperiments` for every method; its value (2000-5000 is usual) and the resulting cost:
   runs x mean time; at TIME_PER_100 = 6 and n around 200, one run is about 12 s + 2 s calibration.
3. `TIME_PER_100` during tuning (6 vs the 24 of the study).
4. Whether the six methods that kept the compact variant (ta, rtr, grasp, lns, aco, pso) are re-checked by tuning both variants (the
   other variants have no parameter tables yet: request them in the coding chat).
5. After tuning: rerun the main study with the tuned values; keep the default-parameter runs as the untuned baseline.

Notes for the scenario: 18 separate irace runs (msls and rkrs have nothing to tune); `parallel` = number of slots or batch mode;
deterministic = FALSE; give `<method>_default.txt` as `configurationsFile`; no forbidden combinations are needed (the code clamps
inconsistent values, e.g. bdiv < b, qlo < qhi).
