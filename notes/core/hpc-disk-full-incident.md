# Tuned study on the cluster: disk-full incident and package v2 (2026-11-25 / 26)

UPDATE 2026-11-28: the study finished (job 155154, 167 of 167 instances, 33,400 runs, 0 infeasible). The procedure at the end of this note was carried out; job 155028 (package v2) was killed in a site-wide event on 26 Nov at 01:41:18 cluster time, and the whole run history, the results and the analysis are in `tuned-results.md`. The expected end time below no longer applies.

Follows `hpc-tuned-run.md` (launch record of job 154963). The expected end time given there (26 Nov, 12:00 to 17:00 Kuwait time) no longer holds.

## What the author's output showed (26 Nov, 08:55 to 09:02 Kuwait time; cluster time is 8 h behind)
* `qstat`: only tasks 138 to 167 of job 154963, state `Eqw`; no task running.
* `qstat -j 154963`: for each of the 30 tasks `can't open output file ".../logs/vrp_tuned.o154963.N": No space left on device`, dated 25 Nov 13:21 to 19:43 cluster time. At the check the file system had 3.1 TB free, 7 % of the inodes used, no quota.
* `scripts/status.sh`: 0 of 167 instances complete, 41 started and unfinished, 126 not started, 3,238 runs counted, 11 "infeasible". Of the 24 instances listed in the last lines, 15 (X-n685 down to X-n502) had 97 to 138 of 200 rows with all 20 method budgets fixed; nine (X-n491, Golden_12, Golden_16, Golden_4, X-n480, X-n469, X-n459, X-n449, Golden_8) had empty files or at most one row.
* `nodes.log`: 8 tasks ended with exit status 0 (X-n502 at 11:47, then X-n536, X-n513, X-n524, X-n548, X-n561, X-n586, X-n573 up to 12:57; they hold only 110 to 138 of 200 rows); 15 tasks ended with exit status 2 between 12:57:02 and 13:00:32 (X-n459, Golden_8, X-n449, X-n429, ... X-n376), 30 s apart.
* 32 rows with a wrong number of fields (one per first-batch file, the last row cut short). The 11 "infeasible" runs are such cut rows (fields missing, e.g. `X-n502-k39 aco 8` without a gap), not infeasible solutions.

## Cause
Inferred, not confirmed: the shared `/home` file system was full from about 10:20 cluster time (18:20 Kuwait, 25 Nov) until at least 19:43. The first-batch files stop at about the same point of the method order (X-n502, X-n513, X-n536, X-n548 at 138 rows, a cut row in the aco runs; larger instances at fewer rows). Why the disk was full is unknown; the author was asked for `du -sh results/tuned logs` and to ask the cluster administrator.

Flaw of the first package (v1): `bench` did not check failed writes. A stream only sets a flag, and on NFS the error shows up at `fsync`, not at `write`, so the tasks kept computing for hours after the disk was full, lost their rows and ended with exit status 0. Meanwhile the scheduler consumed the waiting tasks: instant failures (exit 2, empty files) and 30 tasks in `Eqw`. Reproduced in the sandbox with a 40 KB tmpfs: v1 finished with exit 0, 22 complete rows and one cut row; v2 stops with exit 2 at the first failed write.

## Package v2 (`vrp_hpc_tuned_v2.tar.gz`, 3,307,675 bytes, sha256 6070cafa5b38d773d2e8fb581501025a7c3e8168f744a1ff1eca282f3fad03df)
Not the same as `vrp_hpc_v2.tar.gz` of the first default-parameter study. Same computation as v1: CMT1, sisr, seed 3, 20,000 iterations gives cost 524.611147 in both; tuned table, data guard and smoke test pass.
* `experiments.cpp`: every row is written, flushed and confirmed with `fsync`; a failure stops the job (exit 2). Empty files (0 bytes) get their header; a cut parameter record (a prefix of the expected text) is rewritten, any other parameter set is still refused; the pilot file is trimmed on resume; trimming a cut last line uses `truncate` (no free space needed).
* `run_task.sh`: waits for 512 MB free (`MINFREE_KB`) before starting, and when `bench` stops with exit status 2 or more it waits for free space and resumes (at most 5 attempts, `WAIT_H` = 48 h). Test on a tmpfs: the disk was filled during a run, freed 12 s later, the task finished with 20 of 20 rows, no duplicates, `nodes.log` records the stop and the resume.
* `status.sh`, `merge.sh` count only complete rows (29 fields in `bench`, 6 in `pilot`); `status.sh` reports the cut rows. `scripts/summary.sh` is now part of the package.
* Resume tests: after a disk-full stop (60 of 60 rows, no duplicate, one header); empty `bench`, `pilot`, `trace` files and a cut parameter record (all repaired); re-unpacking over a directory with `results/tuned` leaves the results in place.
* Side effect, unchanged from v1: `trace_`, `routes_`, `ops_` rows are written before the `bench` row, so a run interrupted in between can appear twice there. `bench_*.csv` has one row per (instance, method, seed).

## What is kept and what is lost
Kept by `--resume`: the complete runs (3,238 counted rows minus the cut ones) and the pilot budgets of the first 32 tasks (20 per instance, about 2 h of pilot runs each at n of about 500). Lost: the runs the first-batch tasks computed after the disk filled (until their end, 11:47 to about 19:47 cluster time) and everything of the 126 tasks that never started. The solver time already saved was not yet reported (sum of column 12 of the `bench` rows); rough estimate about 150 to 175 core-hours of the 741 base, so the rest takes about 22 to 26 hours on 32 slots (refine when the author sends the number).

## Procedure given to the author (carried out later, see the update at the top)
`qdel 154963`; `cp -a results/tuned results/tuned_yedek_26kasim`; unpack v2 over `~/vrp_tuned_run/vrp_hpc_tuned`; `scripts/smoke.sh`; `scripts/status.sh | tail -5`; `scripts/resubmit_missing.sh` (all 167 are unfinished, so the whole list is submitted and tasks skip finished runs). Also suggested: tell the cluster administrator about the full `/home` between about 10:20 and 19:45 cluster time on 25 Nov.

## For the paper
Methods: the study ran on shared nodes (hyper-threading, load 30 to 40) and the first run was interrupted by a full file system; the results come from a resumed run with the same protocol, the same seeds and the budgets fixed by the pilot runs (stored in `pilot_*.csv` and reused). Report realized / planned times as before.
