# Time budget: what went wrong in the first study and how it is fixed (coding chat, 2026-11-22)

Private tree commit `e3e3dfc`; cluster package `vrp_hpc_v4.tar.gz`.

## Finding

The study gives every method the same time, converted into an iteration budget per (instance, method) by two short timing runs, and
a run ends when its iterations are used up. In the first default-parameter study (33,400 runs, 2026-11-19 to 22) this conversion
was inaccurate: only 915 of the 3,340 (instance, method) cells had a mean run time within 10 % of the planned time. Per method
(median of measured / planned time, runs that stopped at a proven optimum excluded): ga-f 0.42; alns-f 0.83; brkga-f 0.80; pso and
de-f 0.82; aco 0.88; ig-f 0.89; the others 0.93 to 1.07; scatter-f 0.19, ils-f 1.41 and vns-f 1.17 on instances with more than 500
customers. Run-to-run variation inside a cell is small (coefficient of variation 4 % in the median), so the error is in the
conversion, not in the runs.

Decision of the author (2026-11-22): the default-parameter study is repeated with the time budget really met, so that tuned and
default results are both measured at equal time. Cells of the first study are not reused (only 27 % qualify; mixing two protocols
is not worth the saving). The first study stays as a record (`untuned-results.md`); do not use its ranking in the paper.

## Fix (iteration budgets are kept, because they make every run reproducible)

* `vrp_experiments bench --pilot R` (and `run --pilot R`): after the budget is known, one complete pilot run (seed outside the study,
  no early stop) is timed; if it does not take 0.95 to 1.05 of the planned time, the budget is multiplied by planned / measured and
  checked again, at most R times. The budget finally used is stored in `pilot_<instance>.csv` (so a resumed job keeps it) and in the
  column `iters` of every run. Cluster scripts use R = 3.
* Start budgets for the repeat come from the measured times of the first study (`scripts/hpc/budgets0/`), so most cells need one pilot.
* Test (2 instances, 5 methods): ga-f went from 0.45 to 0.90-1.05 of the planned time; a simulated array task gave 1.00-1.02.
* Cost: one to three extra runs per (instance, method), i.e. 10 to 30 % on top of the 10 seeds.

Also new: `--params-file FILE` (lines `method parameter value`, header and `#` lines skipped; the table in `tuned-params-handoff.md`
can be used as it is) applies tuned values per method in one `bench` call; `--label TEXT` fills the new last column `config`
(`default` / `tuned`). Tuned study on the cluster: `scripts/hpc/submit_all_sge.sh 24 10 32 results/hpc_tuned tuned tuned.tsv`.

## For the tuning chat (irace)

* The irace target runner calls `vrp_experiments run`, which uses the same two timing runs for every configuration. The runs of a
  tuning therefore did not all take the planned time either; `tuning/trlog.txt` has the seconds and the limit of every run, so the
  size of the effect can be checked per method (expect ga-f far below 1, the population and random-key methods around 0.8).
* Consequence: a method was tuned for the time it actually ran. For methods near 1.0 (ta, rtr, sa-f, sisr, ils-f, vns-f, grasp,
  lns, grasppr-f, tabu-f) this is harmless. For ga-f (not tuned yet), alns-f, brkga-f, pso, de-f, ig-f, aco and scatter-f it is a
  bias towards shorter runs; for ga-f it is large.
* Remedy for methods not tuned yet: add `--pilot 1` (or 2) to the `run` call of the target runner. It costs one or two extra runs per
  experiment (2 to 3 times the tuning time of that method). The author decides whether this is done for ga-f and the methods still
  queued; the C++ for it is in the coding chat's tree and has NOT been pushed to `MicheleCedolin/VRP-Learn-core` (irace chains are
  running there; pushing C++ during a chain would change the program between stages). Ask the coding chat to push when the
  chains have ended.
* In the paper: state that tuning and study use a time budget converted to iterations, with the measured run times.
