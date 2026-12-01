# Cluster package vrp_hpc_v2a (built 29 Nov 2026, approved by the author 14:26 Kuwait: "do all of them in order")

**Decision of the author (29 Nov 14:32 Kuwait): the earlier results (default study, tuned study F = 24, long-budget F = 96 / 268, gapar) will NOT be used in the paper; the paper is built on this code line (speed patch + ga-f v2 and the following redesigns) only.** The earlier runs remain internal diagnostics (e.g. `gapar-results.md` motivated the transfer check). Consequence: the comparability caveat below matters only for internal reading, not for the paper.

`vrp_hpc_v2a.tar.gz`, sha256 b89700afb2d445b69594243dd7d16e085510f23dc70ed2a3324717b0bde9764c (3.3 MB; re-checked on the file the author uploaded on 30 Nov). Program: the program of `vrp_hpc_long` (VRP-Learn-core 164e707 + tuned + pilot) + `speed_engineering.patch` + `ga_f_v2_step1.patch`, static build (gcc 13.3.0, CMake Release, -ffp-contract=off). Both patches inside `patches/` (sha256 dfb30f08...fb914a1, 1,274 lines; 17f3c013...de59f... 244 lines; both checked on 30 Nov, both use `-p1` paths `cpp/...`).

**The package has NO source tree** (no `src/`, no .cpp): only `patches/`, static `bin/vrp` and `bin/vrp_experiments`, `scripts/`, `analysis/`, `data/`, `tuning/`, configs. The source the patches were built on (164e707 + tuned/pilot patch) is the `src/` folder of `vrp_hpc_tuned.tar.gz` (sha256 93967abea3d420823b16dab03067be65bb377652e6370c6fc6ebd73dc067cb4a, built 25 Nov; `src/` = the repository's `cpp/` contents, check for CMakeLists) or the author's local working tree. The sandbox scratch tree (`/tmp/eng`) of 29 Nov no longer exists; the project bundles `core-1..3` are commit a1a118b (19 Nov) and do not contain the tuned/pilot, speed or ga-f v2 changes. Any new patch (V3) needs `vrp_hpc_tuned.tar.gz` (or the local tree) uploaded first.

## Content
* Instances: the 15 X training instances (`tuning/split/train.txt`, n 105-512 customers, sum 3,553). No test instance.
* (1) ga-f ablation, 10 seeds: A0 HGS-CVRP parameters (mu 25, lambda 40, nelite 4, nclose 5, target 0.2, repair 0.5, divafter 20000) with legacy ga-f; A1 = A0 + `x_divmode=2`; A2s, A2o, A2p = A1 + `x_split=1` / `x_ox=1` / `x_peninit=1`; A2 = A1 + all three.
* (2) Transfer check of the irace values (`gapar-results.md`, option b), 5 seeds, the 18 tuned methods: def (code defaults) against tun (`--tuned`).
* 630 tasks (90 ablation first, then 540), largest instance first; F = 268, pilot 3, no early stop, traces on, speed probe per seed.
* Scripts: `smoke_v2a.sh` (passed in the sandbox, 27 s), `v2a_submit.sh`, `v2a_status.sh`, `v2a_collect.sh`, `analysis/analyze_v2a.py` (ablation against A0 and A1, def against tun, paired Wilcoxon on instance means, anytime gap from c01..c100, writes `transfer_choice.tsv`).

## Cost
Ablation 158.7 core-h, transfer 476.1, total 635 without pilots, about 740-960 with pilots; about 23-30 h at 32 slots. Longest task X-n513-k21 with 10 seeds, about 3.8 h plus pilots.

## Caveats
* The speed patch makes the program faster, so results at equal time are not comparable with the earlier F = 268 runs; all comparisons inside this package use one program.
* Choice rule for (2) stated before the results: the configuration with the lower mean gap over the 15 instances is used in the main study; the Wilcoxon p is reported. Both choices stay tuned at F_tune = 24 or code defaults; this is not a new tuning.
* ga-f appears in both parts: def (divafter 4000) and tun in (2), A0 (divafter 20000) in (1).
* For the paper (all on this code line): reference solvers (HGS-CVRP, AILS-II, FILO) must be run on the same nodes; the 20-method main study must be rerun with the final program.
