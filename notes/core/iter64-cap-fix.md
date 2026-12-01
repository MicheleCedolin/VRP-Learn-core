# 64-bit iteration budget (fix of the 1.9e9 cap), 30 Nov 2026, sandbox only

**DECISION 1 Dec 2026 (author, 14:04 Kuwait): the main study uses the v2b line, i.e. the re-derived patch `iter64_cap_fix.patch` with sha256 `df8796e8d2b8395d8b9d6002ba8d0fec564f63f6688594338be75d007ecdeb20` (698 lines, +111/-78, 7 files).** The original of the coding chat (`iter64_cap_fix.tar.gz` sha256 `4abd5d288e822...`, patch `369bf5ee...`, 717 lines) is not used and is not compared byte for byte. Reason: the v2b line is the one validated on the cluster (450 runs, realized / planned time 0.995, `v2b-results.md`). All later packages (x1 test, main study) take this patch after `speed_engineering.patch` and `ga_f_v2_step1.patch`. The tracking board (artifact "VRP-Learn takip panosu") was updated the same day.

**Update 1 Dec 2026 (v2b finished):** the v2b run with the re-derived patch is complete and checked (`v2b-results.md`: 450 runs, realized / planned time 0.995, cap gone). The file `iter64_cap_fix.patch` that the author uploaded to the v2b chat is byte-identical to the re-derived patch (sha256 `df8796e8...`, header timestamps 2026-11-30 19:40:06 +0300), i.e. the copy in `vrp_hpc_v2b/patches/` on the cluster, not the original. The original was never sent to the cluster (board: "kümeye gönderilmedi"); it exists only in the coding chat "VRP kodlama: iter64 düzeltmesi, V3" (https://claude.ai/chat/92a2681a-b1b3-47af-9ba7-0691ab310969), file `iter64_cap_fix.tar.gz`. To see which line a file is: `sha256sum` (369bf5ee = original, df8796e8 = v2b).

**Update 30 Nov evening (another chat):** package `vrp_hpc_v2b` was built (`v2b-package.md`). The original patch below was not available there, so the patch was written again (sha256 `df8796e8d2b8395d8b9d6002ba8d0fec564f63f6688594338be75d007ecdeb20`, 698 lines, +111/-78, same 7 files) and checked against the cluster's v2a binary (40 of 40 identical runs below 2^31, ta / rtr / sa-f budgets above 2^31 fully done at 200 s).

## Original patch (coding chat; description kept for reference)
Patch `iter64_cap_fix.patch` (717 lines, sha256 `369bf5eeca30e9e49560dc45ae31201cefafa5d25dc0d627ffa79c206e3a432a`), applied with `patch -p1` after `speed_engineering.patch` and `ga_f_v2_step1.patch` (order matters). Source tree rebuilt from the delivered `v2a_patches.tar.gz` (patch shas dfb30f08... and 17f3c013... as expected): base = `src/` of vrp_hpc_tuned v2 (v1 and v2 differ only in the durable-write code of experiments.cpp; both accept the patches), then the two v2a patches, then this one. A fresh tree from base + three patches is identical to the working tree (`diff -r`).

## What was wrong
`calibrateIters` and the pilot loop in `apps/experiments.cpp` clamped the iteration budget to `min(1.9e9, ...)` and stored it in an `int`; all loop counters and `MethodOptions::iters` were `int`. At F = 268 sa-f, ta and rtr need more than 1.9e9 iterations for the planned time, so they ran only about 50-60 % of it (435 of 450 runs of the v2a transfer test, see `v2a-transfer-results.md`).

## What the patch changes (both lines: 7 files; original +121 / -78, v2b line +111 / -78)
* New `using iter_t = long long` (metaheuristics.hpp); `MethodOptions::iters`, `SisrOptions::iters`, `IlsOptions::iters`, `Result::iters`, `HistoryEntry::iter` are `iter_t`.
* All loop counters `it` of the compact and full methods, of sisr and ils, the Tracker (`it`, `nextCheck`, `lastIt`, `finish`), the cooling-rate divisors (`std::max<iter_t>(1, o.iters)`), the block length of the compact sa and the compact tabu map are 64-bit.
* `experiments.cpp`: `calibrated`, `calibrateIters`, `runAny`, the pilot loop, budget and pilot maps (`stoll`), the printed `iters` columns, `iters_to_best`, the trace `iter` column and the JSON are 64-bit (`%lld`); the new cap `kIterCap` is 4e18; `--iters` of `run` takes 64-bit values (the table commands clip it to 2e9).
* tabu-f keeps int iteration numbers in its tabu memory (dense table up to 3e7 entries): a request above 2e9 iterations throws instead of wrapping (never reached: one iteration is a whole neighbourhood scan).

## Checks (sandbox, g++ 13.3, -O3 Release)
* 22 unit tests pass (21 before + `iteration_counts_are_64_bit`: every method of `methodIds()` and `fullMethodIds()` accepts a 5e9 budget with a time limit, counters do not wrap, history iterations are non-decreasing, tabu-f refuses it; sisr and ils likewise).
* Old against new program, the 20 study methods x 2 seeds, X-n101-k25, 400 iterations: solution file, history (iteration, cost) and `iters` identical in all 40 runs (`old_vs_new_check.sh`). So results below 2^31 iterations are unchanged bit for bit.
* `run --method ta --time 200` on X-n101-k25: the calibrated budget was 2,274,923,029 iterations (above 2^31 and above the old 1.9e9), all of them done, 204.07 s for 200 planned (ratio 1.02, the ratio of the other methods in the transfer test). A unit-test build ran for a few seconds during this run on a 2-core machine.
* Small bench with pilots (ta, sa-f, rtr, sisr, 4 s per 100 customers, 2 seeds, `--tuned`): pilot and result files written and read back correctly.
* The old program was not run with 200 s for comparison; the earlier cluster data show the clamp.
* Cluster validation of the v2b line: `v2b-results.md`.

## Not done / open
* ~~The ta, rtr and sa-f transfer rerun~~ done 1 Dec (`v2b-results.md`).
* ~~Which patch line for the main study~~ decided 1 Dec: the v2b line (`df8796e8...`). The 20-method main study (x1 test first) is built with it.
* V3 (ga-f HGS-style local search, switch `x_ls`) not started; its design needs the author's confirmation before coding.
