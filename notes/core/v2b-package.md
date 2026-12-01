# Cluster package vrp_hpc_v2b (built 30 Nov 2026 evening, approved by the author 19:27 Kuwait: "onayim var")

`vrp_hpc_v2b.tar.gz` (3,330,048 bytes, sha256 159846edcc84adc9a8e80e6c2c44b3d10c9310d4a1ce8cd707fa392943bfbe4f). Repeat of the transfer check (default `def` against irace values `tun`) for **ta, rtr and sa-f** with the 64-bit iteration budget, because in v2a these three hit the 1.9e9 cap and used only 50-60 % of the planned time (`v2a-transfer-results.md`, `iter64-cap-fix.md`).

## Status: FINISHED 1 Dec 2026; results in `v2b-results.md`
Submitted 1 Dec 09:28 Kuwait (cluster clock 01:28:44), job 155532 (32 slots, 90 tasks, `~/vrp_hpc_v2b/results/v2b_F268`); last task ended 12:54 Kuwait; 90 of 90 tasks `exit status 0`; archive `v2b_F268_20261201.tar.gz` (sha256 b51659cd...) collected with `v2b_collect.sh` and analysed. 450 runs, all solutions re-checked, realized / planned time 0.995. Outcome: tuned values for all three; rtr changes from default to tuned (`v2b-results.md`). Actual cost 109.3 core-h (79.1 runs + 30.2 pilots), 3 h 26 min.
On the way: the tarball sat in `~`, not in `~/vrp_hpc_ref` (`tar` failed first because it was run in the wrong directory); `smoke_v2b.sh` failed with a relative path under `qrsh` (qrsh starts in the home directory): use `qrsh -q all.q ~/vrp_hpc_v2b/scripts/smoke_v2b.sh` or `qrsh -cwd ...` (the package README line is wrong); smoke test passed 9 of 9.

## Content
* 90 tasks = 15 X training instances (`tuning/split/train.txt`, n 105-512, sum 3,553) x {sa-f, ta, rtr} x {def, tun}; a task = one (instance, method, config), 5 seeds (seed0 0..4, as in v2a) one after another on one slot; F = 268 s per 100 customers, pilot 3, early stop OFF, traces on, speed probe before every seed. Largest instance first (X-n513-k21, 6 tasks, about 3 h each).
* Scripts are those of v2a renamed (`v2b_submit.sh`, `v2b_task.sge`, `v2b_run_task.sh`, `v2b_status.sh`, `v2b_collect.sh`, `smoke_v2b.sh`, `probe.sh`, `make_tasks.sh`); `v2b_status.sh` also prints the pilot budgets (cells with budget >= 1.9e9 and >= 2^31) and the mean last pilot ratio. `configs.tsv`: `def 5 -`, `tun 5 --tuned`. `analysis/analyze_v2b.py` (realized / planned time, iteration budgets, def against tun; its "better / worse" labels count the instances where DEF is lower / higher, the reverse of the tun-better table of v2a; use `analyze_transfer_v2b.py` of `v2b-results.md` for the v2a-style table).
* Data: all 167 instance files (data guard `tuning/data.md5`), `data/bks/reference.csv`, `tuned_params.tsv` (68 values, equals the compiled table). Static binaries `bin/vrp`, `bin/vrp_experiments` (checksums in `bin.sha256`). Patches in `patches/`.
* Source: base `src/` of vrp_hpc_tuned v2 (taken from the cleanup archive `vrp_arsiv_20261130_0841.tar.gz`), + speed_engineering + ga_f_v2_step1 + **iter64_cap_fix (re-derived, see below)**.

## The iter64 patch of this package is NOT the one of `iter64-cap-fix.md`
The coding chat's `iter64_cap_fix.tar.gz` (patch sha 369bf5ea..., 717 lines, +121/-78) was not available in the chat that built v2b; the patch was written again from the description in `iter64-cap-fix.md`: sha256 `df8796e8d2b8395d8b9d6002ba8d0fec564f63f6688594338be75d007ecdeb20`, 698 lines, same 7 files, +111/-78, delivered as `iter64_cap_fix.patch` and inside the package. It changes the same things (iter_t = long long; all counters, Tracker, calibrate/pilot/budget plumbing, printed and trace columns, kIterCap 4e18, `run --iters` 64 bit, compact tabu map 64 bit, tabu-f throws above 2e9). A byte comparison with the original has not been made. Use one of the two lines consistently for the 20-method main study; the binaries differ, the behaviour should not.

## Checks (sandbox)
* Rebuilt v2a program (without iter64) equals the cluster's v2a binary: solution and (iteration, cost) trace identical in 22 of 22 runs.
* Old (v2a binary) against the 64-bit program, 20 study methods x 2 seeds, X-n101-k25, 400 iterations: solution, trace and `iters` identical in 40 of 40 runs.
* 22 of 22 unit tests (needs `VRPLEARN_DATA`), including `iteration_counts_are_64_bit`.
* `run --time 200` on X-n101-k25: ta 3,521,259,471 iterations (all done, 208.7 s), rtr 2,871,694,423 (174.3 s), sa-f 2,537,916,427 (161.8 s); the old cap would have allowed 54 % / 66 % for ta / rtr. Ratios are one-shot calibrations on a loaded 2-core machine; the cluster pilots correct them.
* `smoke_v2b.sh` passes in the sandbox (9 checks, 23 s), from a clean extraction, and on the cluster.

## Cost
Estimate was about 79 core-h without pilots, about 125 with, 4-5 h on 32 slots; measured 79.1 + 30.2 = 109.3 core-h and 3 h 26 min. The choice rule is as in v2a (lower mean gap over the 15 instances, Wilcoxon p reported). Caveats as in v2a: the 15 instances are part of the irace training set (in-sample), 5 seeds, one program, one budget.
