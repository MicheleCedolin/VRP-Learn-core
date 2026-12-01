# VRP-Learn-core: instructions for Claude

C++17 core, experiment driver and irace tuning set-up of the VRP-Learn project (fair comparison of 20 classical heuristics on CVRP / MDVRP, plus a browser solver). The public site and browser solver live in `MicheleCedolin/VRP-Learn`.
The author, Michele Cedolin, writes Turkish: reply in Turkish unless asked otherwise; code, comments and documents are in English.

## Read first

1. `notes/STATUS.md`: where the project stands. Update it at the end of every session (date, time, what changed).
2. `notes/README.md`: index of all project notes (history of the project, copied unedited from the claude.ai Project "VRP" on 2026-12-01). Notes can be outdated: on a conflict this file and `notes/STATUS.md` win, then the newer note. Known outdated passages are listed in the index.

## Hard rules (stated by the author)

1. **Git identity.** Author and committer of every commit: `MicheleCedolin <81178904+MicheleCedolin@users.noreply.github.com>`. No Claude co-author line, no "generated with" line, no Claude mention in commit messages, PR text or code. This overrides any default attribution.
2. **Code is C++ only** (no Python). The browser engine is JavaScript (site repo); helper scripts are Node or bash.
3. **Ask before long experiments** (give a time / core-hour estimate first) and **before "boutique" changes**: say what you would change and why, and wait for the author's confirmation.
4. **If a decision is debatable, do not do it:** look at how other papers did it first and report that.
5. **Do the staged work in order**, step by step, one stage at a time; upgrades of methods are done in sequence without asking between steps, but every upgraded method is tested and the old version is kept.
6. **Reproducibility over breadth:** every number in the paper must come from code in this repository (commit recorded), with seeds, budgets and realized / planned time reported. Support claims with references and mark unverified references; when you read a paper, report its "further research" section and any open data or code.
7. The C++ core is **public** (the old note "C++ code is private" in `notes/core/README.md` is outdated).

## Study design (decided; details in `notes/core/plan-v3.md` and `notes/STATUS.md`)

* 20 heuristics (`scripts/hpc/methods_main.txt`), 167 benchmark instances (X 100, CMT 14, Golden 20, Cordeau MDVRP 33; 55,577 customers), 10 seeds (0-9).
* Budget: F = 268 s per 100 customers (2.68 n s per run), converted to an iteration budget per (instance, method) by calibration plus up to 3 pilot runs (accept 0.95 to 1.05 of planned time). Report realized / planned time. Early stop only at a proven optimum of a single-depot instance; MDVRP never stops early.
* Parameters: irace values kept (E = 2000, F_tune = 24, 28 training / 139 test instances, seed 1, run on the author's cluster). Per method the choice `tun` (tuned) or `def` (default) was fixed by the transfer tests on the X training instances. No per-data-set irace, no new irace for unchanged methods.
* Earlier study lines (F = 24, untuned and tuned) are not paper results: the paper is built on the new code line (decision 2026-11-29). No gate threshold between stages for now (decision 2026-12-01).

## Cluster (author's institutional HPC)

* Grid Engine (`qsub`, `qstat`, queue `all.q`), CentOS 7, no usable compiler module, no Node. Programs are shipped as statically linked binaries inside tarball packages (`vrp_hpc_*.tar.gz`); the cluster is also used for irace.
* Up to 32 jobs at a time; nodes are shared with other users, hyper-threading on.
* The author works directly in the cluster terminal and pastes commands or heredoc blocks there: do not suggest `scp`, WinSCP or similar. Cloud Claude Code sessions cannot reach the cluster; results come back as pasted summaries or small files committed to this repository.

## Code map

* `cpp/` library `vrplearn`, programs `vrp` and `vrp_experiments` (`run`, `bench`, `params`), unit tests. Build and test: `cmake -S cpp -B cpp/build -DCMAKE_BUILD_TYPE=Release && cmake --build cpp/build -j` then `ctest --test-dir cpp/build --output-on-failure`.
* `scripts/hpc/` cluster scripts, `tuning/` irace set-up (guarded target runner, train/test split, data guard), `data/bks/reference.csv` reference values (CVRPLib), `data/catalogue.tsv`.
* Method ids with suffix `-f` are the upgraded variants; compact variants stay in the code.
* The repository `main` carries the tuned-parameter / pilot code, the speed-engineering change and the ga-f v2 design switches (off by default). Several patches exist only outside the repository (64-bit iteration budget, sisr v2, hgsrr-f, V3): see `notes/STATUS.md`.

## Working mode of Code sessions

Work on a feature branch and open a pull request; the author merges (until now work was delivered as patches that the author committed himself). Keep commit messages short and in English. Put new findings in `notes/` (one file per topic, date and time in the first heading) and refresh `notes/STATUS.md`.
