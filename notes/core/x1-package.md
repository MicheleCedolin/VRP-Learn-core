# Cluster package vrp_hpc_x1, all 20 methods (built 1 Dec 2026; version 2 of 15:02 Kuwait replaces the 18-method version of 14:40; SUBMITTED as job 155652, see "Run record")

`vrp_hpc_x1.tar.gz` (8,255 bytes, sha256 834c6552dd10d13d0f6eb83d4d1d4c2e49de2bba49570969dfa5783acf409a71). The earlier 18-method archive (7,573 bytes, sha256 bc1a770f98a53f67a8e40017e5c3383b929ce312280be2cf29c3639faa4f64e8) is superseded. Reason of the change (author, 1 Dec 2026 15:00): side lines dropped for now, one package with all heuristics, first results together; V3 and sisr v2 stay side lines (`v3-implementation.md`), so ga-f and sisr run in their present state (design switches off, as in v2a / v2b).

**Decision of the author, 1 Dec 2026, 15:07: no gate threshold for now.** x1 is run to collect the results of every method; afterwards the remaining data sets are probably run in sequence (stages), no go / no-go criterion is fixed. The board proposal (not significantly worse than HGS-CVRP, mean gap at most 0.05 pp above it) is NOT adopted. Consequence: the V3 decision rule of `v3-implementation.md` section 5 ("x1 gate") has no trigger; V3, sisr v2 and the hybrids stay side lines until the author reopens them. If a criterion is wanted later, fix it before looking at results of the stage it judges.

Overlay on the finished `~/vrp_hpc_v2b`: `scripts/x1_setup.sh` copies the validated static binaries (64-bit iteration budget, `bin.sha256`), the 167 data files (`tuning/data.md5` guard), `data/bks/reference.csv`, `tuned_params.tsv`, `methods.txt` and `scripts/probe.sh` from there, so the code line equals v2a / v2b. The scripts are new (`x1_run_task.sh`, `x1_task.sge`, `x1_submit.sh`, `x1_status.sh`, `x1_collect.sh`, `smoke_x1.sh`, `x1_make_tasks.sh`), written after the v2a scripts (bodies recovered from the chats; `probe.sh` is not rewritten).

## Run record (cluster, 1 Dec 2026)
* Setup on the cluster: both binaries `OK` against `bin.sha256`, 167 of 167 data files equal `tuning/data.md5`, 300 tasks, 3,014.8 GB free.
* Smoke test (`qrsh -q all.q ~/vrp_hpc_x1/scripts/smoke_x1.sh`): all 11 checks `ok` (binaries, data guard, tuned table of 68 values, task list 300 / 210 tun / 90 def, 64-bit json fields, the five cells ta tun, lns def, msls def, ga-f def, sisr def, recorded args), last line "smoke test passed". (Earlier notes said 10 checks; the script has 11.)
* Submitted with `scripts/x1_submit.sh`: job **155652**, 300 tasks from `tasks_x1.txt`, at most 32 at a time, results in `results/x1_F268`, F = 268 s per 100 customers, pilot 3. Cluster clock: queued 07:45:14, tasks 1-32 running from 07:45:24 on compute-0-0 ... compute-0-8 (all.q). Cluster clock is not the author's local clock.
* Expected duration (estimate, not measured): about 13-15 h from the start; first rows of the largest tasks only after the pilot runs (about 3 x 533 s) plus the first seed.
* Not yet seen: any result, any `x1_status.sh` output.

## Content
* Stage x1 of the main study (plan-v3): the 20 methods of the main comparison (`scripts/hpc/methods_main.txt`) on the 15 X test instances with n < 200. 11 upgraded variants (ga-f, sa-f, ils-f, tabu-f, vns-f, alns-f, ig-f, grasppr-f, scatter-f, brkga-f, de-f) and 9 others (sisr, ta, rtr, grasp, msls, lns, aco, pso, rkrs).
* Data set: the X benchmark of Uchoa et al. (2017, EJOR 257(3):845-858), the 15 instances with n < 200 (customers = number in the name minus 1).
* 300 tasks = 15 instances (`x1_instances.txt`: X-n101-k25, 110-k13, 115-k10, 125-k30, 129-k18, 139-k10, 143-k7, 153-k22, 157-k13, 167-k10, 172-k51, 181-k23, 186-k15, 195-k51, 200-k36; sum of customers 2,258; same instances and nodes as the reference-solver run 155378) x 20 methods; one task = one (instance, method, config), 10 seeds (0-9) one after another on one slot, largest instance first. F = 268 s per 100 customers, pilot 3 (accepted 0.95-1.05), speed probe before every seed, early stop OFF, traces on, `--no-ops`, routes stored.
* Config (`configs.tsv`: `def 10 -`, `tun 10 --tuned`): tun for aco, alns-f, brkga-f, de-f, grasp, grasppr-f, ig-f, ils-f, pso, rtr, sa-f, scatter-f, ta, tabu-f (210 tasks); def for lns, vns-f, ga-f, sisr (transfer test v2a + v2b) and msls, rkrs (no parameters) (90 tasks).
* Estimate (not measured): 2.68 x 2,258 x 10 s = 16.8 core-h per method, 336 core-h for 20 methods (as in plan-v3), plus about 65 core-h of pilots (about 2 pilot runs per cell; v2b had 30.2 pilot against 79.1 run core-h at 5 seeds) = about 400 core-h; at least 12.6 h on 32 slots, about 13-15 h with the tail.
* Continuation (not built): the other 152 instances have 55,577 - 2,258 = 53,319 customers: 39.7 core-h per method and seed, 7,938 core-h for 20 methods and 10 seeds without pilots (plan-v3 total 8,275 minus 336), at least 10.3 days on 32 slots. The same scripts work for further stages with a new task list (`x1_make_tasks.sh` and an instance list); stage sizes are to be chosen with the author after x1. Whether all 152 are X instances (the 167 data files may include other families) is not verified.
* `tasks_x1_ga_sisr.txt` = the 30 ga-f and sisr tasks alone, for the case that the 18-method job of the first version was already submitted (not needed: the 20-method job 155652 was submitted directly).

## Commands (cluster)
    qstat | grep -q vrp_x1 && echo "an x1 job is running: do not unpack" || { cd ~ && tar xzf vrp_hpc_x1.tar.gz && ~/vrp_hpc_x1/scripts/x1_setup.sh; }
    qrsh -q all.q ~/vrp_hpc_x1/scripts/smoke_x1.sh      (11 checks; full path, qrsh starts in the home directory)
    cd ~/vrp_hpc_x1 && scripts/x1_submit.sh              (32 slots; scripts/x1_submit.sh 268 16 for 16)
    scripts/x1_status.sh                                 (read-only, any time)
    scripts/x1_collect.sh                                (after the job has finished; tar warnings while running do not abort it)

## Tested
Sandbox (build of `vrp_experiments`, source d21519f; not the cluster binary): setup, smoke cells, array wrapper with `SGE_TASK_ID`, resume (a repeated run adds no rows), `x1_status.sh`, `x1_collect.sh`. Cluster (1 Dec 2026): setup checks and the full smoke test passed (see Run record); `qsub` and the real `probe.sh` worked far enough to start 32 tasks. NOT yet checked: that the tasks write result rows (`x1_status.sh` not run yet), the end of the job, `x1_collect.sh` on real output.

## Reference values of the 15 instances (checked 1 Dec 2026, independent secondary source)
All 15 values of `data/bks/reference.csv` (X-n101-k25 27591, 110-k13 14971, 115-k10 12747, 125-k30 55539, 129-k18 28940, 139-k10 13590, 143-k7 15700, 153-k22 21220, 157-k13 16876, 167-k10 20557, 172-k51 45607, 181-k23 25569, 186-k15 24145, 195-k51 44225, 200-k36 58578) equal the BKS column of the Uchoa-benchmark tables in the appendix of arXiv 2206.13181 (read through a page-fetch summary); eight of them also appear as best values in Toffolo, Vidal and Wauters (arXiv 1803.06062, search snippets). This is NOT the official CVRPLIB `.sol` check (CVRPLIB is not reachable from the sandbox); the "proven optimal" flag of the 15 was read from the CVRPLIB listing on 2026-11-19 and not re-checked.

## Open decisions (author)
1. plan-v3 ("no new irace for unchanged methods") against the board station "freeze the design, last irace (all methods)": the x1 result of the unchanged methods is valid only while plan-v3 holds.
2. ~~Gate threshold~~ decided 1 Dec 15:07: no threshold for now (see top). Which instances come in which stage after x1 is open.
3. plan-v3 speaks of "17 unchanged methods"; the x1 list has all 20.
4. Browser application: 9 of the 20 methods exist in the app as JS twins (sisr, ta, rtr, grasp, msls, lns, aco, pso, rkrs; seven with irace values); the 11 upgraded variants are decided to be ported (4-6 Kodlama sessions, not started as of `vrp-solver-tuned-params-applied.md`, 25 Nov). The x1 results are C++ results of the cluster; the JS twins are slower (8-35 times fewer iterations per second).
