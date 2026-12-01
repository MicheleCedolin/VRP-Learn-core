# vrp_hpc_long v1 (2026-11-28): package of the longer-budget experiment

Delivered to the author on 2026-11-28 (vrp_hpc_long.tar.gz, 3.2 MB, sha256 7314d1c8fbb66c6f591e2eedba708233e68655bb49e5c0be9afab37e48d66595). Context and literature facts: `budget-extension-plan.md`.

## SUBMITTED by the author on 2026-11-28, about 10:20 Kuwait time (cluster clock 02:20)
Smoke test on the cluster passed (all 9 checks), then `scripts/long_submit.sh 268` -> job 155211 (100 tasks, results in `~/vrp_hpc_long/results/long_F268`) and `scripts/long_submit.sh 96` -> job 155212 (100 tasks, `results/long_F96`); both 10 seeds, pilot 3, -tc 32 (32 slots in total). Directory on the cluster: `~/vrp_hpc_long`. Expected 20-27 h in total (about 656 core-h with the 1.45 factor): done on Sunday 29 Nov morning to afternoon. First long tasks (n = 1001, F = 268): about 45 min per run, up to 3 pilots, then 10 seeds, so about 10-12 h for the longest. Expect `long_status` to show "started but not finished" for hours.
The stray command `long_collect.sh` on the empty directory made a 2 KB archive `long_F268_20261128.tar.gz` (no results, to be ignored).

## Design
* Same binary, data guard (167 files) and tuned parameters as vrp_hpc_tuned v2. The parameters were tuned at F = 24 and are NOT re-tuned for the longer budgets (limitation for the paper).
* 20 test X instances (n = 100-1000, sum n = 8,953; list in `long_instances.txt`) x 5 methods (sisr, ga-f, vns-f, scatter-f, grasppr-f) = 100 tasks per F; a task is one (instance, method) on one slot, largest instance first.
* F = 96 (4x) and F = 268 (about Vidal's 2.4 n s on our CPU: 2.4 x PassMark 2154 / 1925 = 2.69 n s), separate output directories (`results/long_F96`, `results/long_F268`), 10 seeds, pilot 3, early stop OFF, `--no-ops`.
* Seed-by-seed loop with `--resume`: a speed probe (SISR, X-n101-k25, 100,000 iterations, min of 3) is written to `probe.csv` before every seed and at the end. Pilot budget is fixed once per cell and reused.
* Time stamps: `trace_<instance>__<method>.csv` has every improvement (wall seconds from the start of the run); `bench` has c01..c100 (1, 2, 5, 10, 15, 20, 30, 50, 75, 100 % of the run), the fractions of Vidal 2022.
* `analysis/anytime.py`: gap at the HGS-CVRP time points converted to our machine (t_ours = t_lit x P_lit / P_ours), primal integral (Berthold 2013), speed summary. Checked locally: trace minimum equals the bench cost and trace values at 10, 50, 75 % equal c10, c50, c75 (12 of 12). Needs pandas; run it here, not on the cluster.

## Estimates given to the author (with pilots and the 1.45 factor of the main study)
F = 96, 10 seeds: about 173 core-h (5.4 h on 32 slots, 7.2 h on 24); F = 268, 10 seeds: about 483 core-h (15 h / 20 h; longest task about 10-12 h); both about 656 core-h (20.5 h / 27 h). F = 268 with 5 seeds: about 242 core-h.

## Tested
Here: `scripts/smoke_long.sh` passes; resume after a stop keeps the pilot budget and adds only missing seeds. On the cluster: smoke test passed and both array jobs were accepted by qsub; no result rows yet at the time of writing.

## Open
* Results come back with `scripts/long_collect.sh results/long_F268` and `results/long_F96` (separate archives); then run `anytime.py` here.
* The F = 24 large-X repeat is not part of this package (decision pending; recommendation: drop it, the speed probe replaces it).
* Probe reference: the value of the probe on an idle core of the E5-2698 v3 is not known yet; the first lines of `probe.csv` from the cluster give it.
* manuscript-status.md Section 5.4 ("2.4n of the X convention") still to be corrected (the rule is Vidal 2022, not Uchoa 2017).
