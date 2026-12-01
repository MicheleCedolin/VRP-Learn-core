# Repository commit packages (1 Dec 2026): tuned/pilot, speed_engineering, ga_f_v2_step1

Purpose: the "two patches in the repository under the author's name" item of the board.

## DONE (1 Dec 2026, about 14:00 Kuwait): the three commits are on GitHub
* `MicheleCedolin/VRP-Learn-core` main = `d21519f` (was `164e707`): `ca0fb13` tuned parameter sets / pilot / verified result writes, `477840b` faster local search and random-walk moves (opt-in FastRR), `d21519f` ga-f v2 design switches. Author and committer MicheleCedolin <81178904+MicheleCedolin@users.noreply.github.com>, no Claude trailer or mention (checked on the remote after the push).
* Content check: tree of `origin/main` = `cd66fd4375c6acc4d39b1eda59593cfeabef5aa1`, equal to the tree that was built and tested in the sandbox (unit suite passes).
* How it was done: the author had no local clone of VRP-Learn-core (GitHub Desktop lists only VRP-Learn, forecast-studio, the two location-routing repositories); fresh clone to `C:\Users\michele.cedolin\code\VRP-Learn-core` (an earlier clone on drive `M:` fails with "not in a git directory", dubious ownership), `git am --3way vrp_3_commits_tuned_speed_gaf.mbox`, then `git push origin main` from the author's own machine (browser sign-in by the author). GitHub Desktop on that machine shows "Unable to locate Git" (its bundled Git is missing; the Git for Windows installed by the author works); not needed for this work.
* Consequence for later patches: the repository now contains the tuned/pilot, speed and ga-f v2 code; a new patch (V3, x_ls) can be written against `d21519f`. `iter64_cap_fix.patch` is still NOT in the repository (v2b carries a re-derived one, sha256 `df8796e8...`, not the coding chat's `369bf5ea...`; the choice is open, see `v2b-package.md`).
* The earlier note in `README.md` that the C++ code must stay private is outdated for this repository (the author chose a public repo for the C++ core on 19 Nov and pushed these commits on 1 Dec).

## Verified base
* GitHub main was `164e707` (author MicheleCedolin, 25 Nov 2026).
* The tuned/pilot change (`vrp-learn-core-tuned-params.patch`, 475 lines, in the cleanup archive `vrp_arsiv_20261130_0841.tar.gz` under `vrp_tuned_run/vrp_hpc_tuned/src/`) applied cleanly on `164e707`; the result equals `vrp_hpc_tuned/src` of the archive file for file (it holds `tunedParams`, `--tuned`, `--pilot`, fsync-verified result writes, `tuning/check_tuned.sh`).
* `speed_engineering.patch` (1,274 lines, sha256 `dfb30f0850b0591c54e533a846cfbf61306b15be768636f460af6c1c8fb914a1`) and `ga_f_v2_step1.patch` (244 lines, sha256 `17f3c013eeb840bbaaa6b8562cae8012bd6023ef2d0c47007b5c914ac59de200`) are byte-identical in `vrp_hpc_v2a.tar.gz` (b89700af...) and `vrp_hpc_v2b.tar.gz` (159846ed...); both apply cleanly in the order tuned, speed, ga-f.

## Checks (sandbox, gcc 13, Release)
* Final tree builds, the `unit` ctest suite passes (87 s). Compiler warnings from the patched code: `metaheuristics.cpp:466` 't1' may be used uninitialized; `tests/test_methods.cpp:531-532` range-loop-construct and dangling-reference. Not changed.
* Each intermediate commit builds.
* The sandbox default git identity is "Claude" with SSH signing; it was overridden explicitly for the sandbox commits. The commits on GitHub were created by the author's `git am` with the author's local identity.

## Packages (git format-patch --no-signature, base 164e707), now only for reference
* `vrp_3_commits_tuned_speed_gaf.mbox`, sha256 `d3bc05ba68ad102da08c49f34ac0e245a0b96dbdc9a34473d43ec907a440a10c` (used).
* `vrp_2_commits_speed_gaf.mbox`, sha256 `45a00ebdd1075c312a0306ccfc8e8365ed53f25bd320e33c471c63878b19054d` (not needed).
