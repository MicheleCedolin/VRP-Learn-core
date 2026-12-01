# Cluster package vrp_hpc_x2: stage x2 of the main study (built 1 Dec 2026, about 15:55 Kuwait; SUBMITTED as job 155653, waiting behind the x1 job 155652)

`vrp_hpc_x2.tar.gz` (8,911 bytes, sha256 6eabef4c21630764888a4bf0745de309313ca3bd392df63b5daeec6102598c12). Asked by the author on 1 Dec 2026 15:47: queue further work behind x1 so that the cluster is not idle while he is away ("the same methods on other instances"). Later stages (v2c, x3, x4) are in `next-stages-package.md`.

## Run record (cluster, 1 Dec 2026)
* Setup on the cluster: 167 of 167 data files equal `tuning/data.md5`, 440 tasks, 3,014.5 GB free.
* Smoke test run directly on the login node: all 11 checks `ok`, "smoke test passed".
* `scripts/x2_submit.sh 155652`: job **155653**, 440 tasks, at most 32 at a time, `-hold_jid 155652`, results in `results/x2_F268`, F = 268, pilot 3. First `qstat` after the submission: x1 job 155652 has tasks 1-32 running and 33-300 queued, x2 job 155653 in state `hqw` (held), submitted 07:55:33 cluster clock.
* Not yet seen: any x2 result; the start after the hold has not happened yet.

## Content
* 20 methods (same list and same config per method as x1: tun for 14, def for lns, vns-f, msls, rkrs, ga-f, sisr) x 22 X TEST instances with 200-330 customers: X-n327-k20, 322-k28, 317-k53, 313-k71, 303-k21, 298-k31, 294-k50, 289-k60, 280-k17, 275-k28, 270-k35, 266-k58, 256-k16, 251-k28, 247-k50, 242-k48, 233-k16, 228-k23, 223-k34, 219-k73, 209-k16, 204-k19 (sum of customers 5,844; list taken from `tuning/split/test.txt`; the six training instances of the range, X-n214, 237, 261, 284, 308, 331, are left out). 440 tasks (308 tun, 132 def), 10 seeds each, F = 268 s per 100 customers, pilot 3.
* Separate directory `~/vrp_hpc_x2` (the running x1 job is not touched). `x1_run_task.sh`, `x1_task.sge`, `x1_status.sh` are byte-identical to x1 (run_task sha256 prefix b71413966f0181f9); new: `x2_make_tasks.sh`, `x2_setup.sh`, `x2_submit.sh HOLD|none`, `x2_smoke.sh`, `x2_status.sh`, `x2_collect.sh`.
* Cost (estimate, not measured): 2.68 x 5,844 x 10 s = 4.35 core-h per method, 870 core-h for 20 methods, plus about 170 core-h of pilots (x1 ratio) = about 1,040 core-h; at least 32 h on 32 slots, about 34-36 h with the tail. Longest task about 3 h. If x1 ends about 21-23 h on the cluster clock of 1 Dec, x2 ends on the morning of 3 Dec (cluster clock).
* Commands: `cd ~ && tar xzf vrp_hpc_x2.tar.gz && ~/vrp_hpc_x2/scripts/x2_setup.sh`; `~/vrp_hpc_x2/scripts/x2_smoke.sh`; `cd ~/vrp_hpc_x2 && scripts/x2_submit.sh 155652`; status `scripts/x2_status.sh`; collect `scripts/x2_collect.sh`.

## Tested
Sandbox: setup from a fake v2b, `x2_submit.sh` against a mock `qsub` / `qstat`, the smoke script (a quoting bug of the instance check was found there and fixed before packing). Cluster: setup, smoke (11 of 11) and submission worked. NOT yet checked: that held tasks start when x1 has left the queue, X-n327-k20 over a full task.

## Not in x2
x3, x4 and the other families: see `next-stages-package.md`. The 28 training instances are in no stage list yet (6 of them lie in the x2 range).
