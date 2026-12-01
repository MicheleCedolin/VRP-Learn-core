# Restart plan: design first, then tuning and main study (decision 2026-11-29 10:37 Kuwait; plan v2.1 of 12:28 Kuwait below)

Decision of the author (10:37): nothing of the earlier study is binding. If the heuristics are redesigned, the whole chain (irace tuning and the main study) is redone; time is available. What matters is that the heuristics are well designed from the start. The speed-engineering patch (`beat-literature-diagnosis.md`, section 9) is the first part of that; the choice (a) / (b) / (c) of section 9.4 is therefore settled in favour of a full re-run after the redesign. Not started: any cluster run for the new design. The ga-f run with HGS-CVRP parameters (job 155229, package `vrp_hpc_gapar`) continues as a diagnostic input for the design.

## Plan v2.1 (29 Nov 12:28 Kuwait): per-data-set irace NOT adopted for now; supersedes plan v2 of 11:19

Rule given by the author (12:28, Turkish): if the decision for one irace per data set is debatable, do not do it; first look at how other papers applied irace. The literature check (below) shows the decision is debatable, so the default returns to ONE irace per method on a mixed training set (as in the finished cluster campaign), with a cheap data-driven test of whether size classes need separate tuning. The per-data-set design stays documented as an alternative (section "Alternative, not adopted").

### What the author wants (unchanged from plan v2)
* Budget: no short experiments, at least literature length, not longer: F = 268 s per 100 customers (2.68 n s = Vidal's T_max 2.4 n s x CPU conversion 1.119, `long-budget-results.md`; package `vrp_hpc_long`). F = 24 (about 9 % of T_max) is not used for results.
* For every heuristic the time-stamped best-cost trajectory. `vrp_experiments bench` already writes every improvement with its wall-clock second (`trace_<tag>.csv`: instance, method, seed, iter, seconds, cost; default on; clock `steady_clock`). Outputs: final cost at 2.68 n s, median and quartile best-so-far against t / (n s), primal integral at the checkpoints of Simensen et al. 2022 (1, 2, 5, 10, 15, 20, 30, 50, 75, 100 %). Optional addition needing approval: a CPU-time column.
* Caveat measured earlier: a long run read at a fraction of its time is a valid anytime curve only for methods without a schedule tied to the total budget; for schedule-driven methods (documented: sisr, sa-f, ta, rtr; to be checked in code: alns-f, ig-f, vns-f) add separate runs at F = 24 and 96 (extra 0.45 of an F = 268 run). Example: sisr read at 0.24 n s gave 4.37 against 0.476 for the separate run.
* Staged observation: the main study is evaluated group by group, starting with x1 (X, n 100-199, 22 instances; stage lists: x2 203-330 (28), x3 335-598 (27), x4 612-1000 (23), c1 CMT (14), g1 Golden (20), m1 Cordeau p (23), m2 Cordeau pr (10)); the next group is run only if the x1 result is good enough (gate below). The gate concerns the evaluation, not separate tuning.

### Evidence on how tuning is done (literature check 29 Nov; details in the reply of that date)
| Study | Tuning practice | Per-class tuning? Hold-out? |
|---|---|---|
| HGS-CVRP, Vidal 2022 (arXiv 2012.10384, Section 4) | parameters inherited from Vidal et al. 2012, nElite lowered to 4; no irace, no named calibration instances | no / not described |
| HGSADC, Vidal et al. 2013 (CIRRELT-2011-61, 5.1) | existing values kept; only the new gamma_TW, gamma_WT calibrated: 10 VRPTW instances x 36 combinations x 20 runs, then 50 new seeds and a Wilcoxon test | no / same instances, new seeds |
| HGSRR, Simensen et al. 2022 (J Heuristics 28:653, Section 3.1) | six sequential experiments, first four on 15 X instances chosen to cover the characteristics; benchmark on all 100 X | no / design instances are inside the test set |
| SISRs, Christiaens and Vanden Berghe 2018 TR (Section 7, Table 3) | parameters fixed, then varied one at a time; the same setting kept for VRPTW although set-specific values might help | no / no |
| FILO, Accorsi and Vigo 2021 (Transp. Sci. 55(4), Sections 3.2, 4.3; read through a fetch summary) | by hand, one parameter at a time, mainly on the X instances with more than 500 vertices; random search over 100 combinations for the shaking factors; no irace | no / none described |
| AILS-II, Maximo, Cordeau, Nascimento (INFORMS J. Comput. 36(4):974, Section 4.3) | one parameter at a time on all 100 X instances, 10 runs each | no / no |
| AILS-PR, Maximo and Nascimento 2021 (EJOR 294(3); from `irace-literature-findings.md`, not re-read) | irace on the 100 X instances | no / no |
| Friedrich and Elbert 2021; Qin et al. 2026; Festa et al. 2024 (preprints, from `irace-literature-findings.md`, not re-verified now) | irace with 20,000 runs (Friedrich); per-instance two-stage irace (Qin); instance classes grouped by scale (Festa) | partly |

Configuration literature: the irace user guide (CRAN vignette, Sections 5.4, 7, 9.1, 10.4; read through a fetch summary) advises splitting widely differing instances into more similar subsets and tuning each separately (a portfolio of configurations), and random sampling when one configuration is wanted; its text output reports rho and Kendall's W as homogeneity indicators. Eggensperger, Lindauer and Hutter 2019 (JAIR 64:861-893, Section 5.3): use configurators mainly on homogeneous sets; about 50 instances may suffice for a homogeneous set, at least 300 (better more than 1,000) for a fairly heterogeneous one. Schneider and Hoos 2012 (LION, pp. 190-204): quantify homogeneity from configuration performance; clustering gives more homogeneous subsets and better configurator performance on them. Hutter et al. 2009 (ParamILS, JAIR 36): the more homogeneous the set, the better the configurator can be expected to do.

Reading: (1) none of the solvers we compare against used irace per class, and most tuned on the benchmark itself, so our hold-out irace is already stricter than usual; (2) the configuration literature supports tuning on homogeneous subsets IF each subset is large enough; (3) per-group irace here would have 7 (x1), 6 (x2), 4 (c1), 5 (m1) or 0-2 (x3, x4, g1, m2) training instances against about 50 recommended, and costs about 5,900 core-h for 19 methods (8 groups, F_tune = 24) against about 430 for one global campaign; (4) our own size-homogeneity pilot (`irace-pilot-ga-f.md`: ga-f, F = 6, 20 configurations, 5 small and 5 large X instances, one seed) found mean pairwise Spearman correlation of configuration ranks 0.646 between small and large against 0.634 within small and 0.706 within large, which does not point to size-specific tuning for ga-f (screening result, not proof; before the redesign).

### Plan for the redesigned methods (core-hours, single-core runs; wall = lower bound at 32 slots)
| Phase | Content | Core-h | Wall |
|---|---|---|---|
| 0 | Design ladder V0-V6 (`design-brief.md`, section 4), 15 X training instances (sum n 3,568), 10 seeds, at F = 268 (instead of F = 24 + 96, 83 core-h) | 186 | 5.8 h |
| 1 | Reference solvers on the 15 x1 test instances, 10 seeds: HGS-CVRP (2.4 n s) 15, AILS-II (3 n s, no `-best`) 19, FILO about 4 | 38 | about 1.2 h |
| 2 (optional) | Homogeneity check for ga-f v2 and sisr v2 as in the pilot: 20 configurations, 5 x1 and 5 x4 instances, one seed: 6.4 core-h per method at F = 24 (12.9 for two), 25.4 per method at F = 96 (51 for two) | 13 or 51 | under 1 h |
| 3 | One global irace (28 mixed training instances, E = 2000, F_tune = 24) first only for the three redesigned methods (ga-f v2, sisr v2, hybrid): measured campaign average 24 core-h per method (15-30) | about 70-90 | 2 rounds of about 2 h |
| 4 | x1 test (15 instances) for the three methods, 10 seeds, F = 268: 1.68 core-h per method and seed; plus sisr at F = 24 and 96 (7.5) | about 58 | about 2 h |
| 5 | Gate (no cluster time) | 0 | |
| 6 | Only after the gate: irace for the other 16 methods (about 380-430), then the main study of all methods on all groups at F = 268, 10 seeds (about 7,400 over the 139 test instances) | about 7,800-7,900 | about 10 days at 32 slots |
Stage up to the gate: about 370-400 core-h, 1-2 days. Whole chain about 8,300 core-h (against about 13,300 for per-group irace).

Decision rule for phase 2 (proposal, to be fixed before the results are seen): if the mean between-group Spearman correlation of configuration ranks is at least 0.2 below the mean within-group value for ga-f v2 or sisr v2, tune two size classes separately (about <= 300 and > 300 customers); otherwise one global tuning.

### Gate after x1 (proposal, thresholds to be set by the author before the results are looked at)
1. Integrity: all runs feasible, no run below a reference value, realized / planned time reported.
2. Tuning effect: tuned against default at F = 268 on x1 test, paired over instances, for ga-f v2, sisr v2 and the hybrid.
3. Quality: mean gap of the best of our methods on x1 test against HGS-CVRP run on the same instances and hardware (paired Wilcoxon, one-sided, alpha 2.5 % as in Simensen et al. 2022); proposed threshold: not significantly worse, and mean gap at most 0.05 percentage points above it. Anchors: Simensen et al. report 0.0231 % for plain HGS on n <= 330; our F = 268 results on the small instances were sisr 0.139 %, ga-f 0.198 % against HGS-CVRP 0.001 % (`long-budget-results.md`, S group, 20 X instances). If the gate fails: diagnose (ablation) before any further group.

### Alternative, not adopted: one irace per data set (plan v2 of 11:19)
Eight groups (x1-x4, c1, g1, m1, m2), irace per group with the group's own training instances, starting with x1. Estimated irace cost for 19 methods at F_tune = 24: x1 368, x2 641, x3 1,079, x4 1,863, c1 284, g1 829, m1 434, m2 422 core-h (sum 5,920), main study 7,388, total about 13,300 core-h (about 17 days at 32 slots). x1 alone: irace 360-395 at F_tune = 24 (705-766 at 48, 1,390-1,510 at 96), 7 training instances (n 106-190, mean 147). Existing splits of the other groups have too few training instances (x3 2, x4 0, g1 2, m2 2), so new splits would be needed. Reasons against: see the evidence above. It becomes attractive only if phase 2 shows size dependence.

### Risks and open points
* The training set of the global irace has 28 mixed instances (n 106-513, CVRP and MDVRP together) and none above 513 customers: against the 50 (homogeneous) or 300 (heterogeneous) of Eggensperger et al. this is a limitation to state; adding two or three x3 / x4 instances raises the tuning cost and needs a decision.
* F_tune = 24 is much shorter than the study budget; whether tuned values transfer to F = 268 is untested (`long-budget-results.md`). Cheap test: tune ga-f v2 and sisr v2 also at F_tune = 96 (about 116 core-h per method) and compare at F = 268 on x1 test.
* All "expected effect" statements about the redesign (D1-D9) are hypotheses from code reading, not measurements.
* The cluster, not the sandbox, is the place for HGS-CVRP, FILO and AILS-II (the sandbox could not build them).
* Reproducibility: iteration budgets with pilot conversion are kept (`time-budget-fix.md`); realized / planned time is reported per method and set; for x1 (n < 200) the overshoot seen on the largest X instances is not expected, to be measured.
* Not read in this check: the "further research" parts of the papers above; published versions of Friedrich and Elbert, Festa et al. and Qin et al. (their grouping and budget statements stay unverified).
* Open code or data found: HGS-CVRP (github.com/vidalt/HGS-CVRP), FILO (github.com/acco93/filo), AILS-II (github.com/INFORMSJoC/2023.0106), GenericWrapper4AC proposed by Eggensperger et al., Qin et al. code (KingQino/Instance-aware-algorithm-configuration, per `irace-literature-findings.md`). No code or data statement found for Simensen et al. or the SISRs report.

### Decisions pending with the author (nothing is run before they are answered)
1. Confirm: one global irace per method (plan v2.1) with the optional homogeneity check, instead of per-data-set irace.
2. F_tune for the global irace (24 recommended) and whether to add the F_tune = 96 transfer test.
3. Phase 0 at F = 268 only (186 core-h) instead of F = 24 + 96 (83 core-h), and V1-V2 first or the full ladder.
4. Gate thresholds, and approval of the reference-solver package for x1 (38 core-h).

## Status (updated 29 Nov, after the papers arrived)
* Step 1 (design study) is done: `design-brief.md` (four papers read, four open-source solvers read, gap table D1-D9, proposed ga-f v2 / sisr v2 / hybrid, ablation ladder V0-V6 with cost estimates). Nothing implemented, nothing run.
* Waiting for the author: the decisions above; the results archive of job 155229.

## Order of work
1. Design study from the open sources (cloned in the sandbox, 29 Nov): HGS-CVRP (github.com/vidalt/HGS-CVRP, C++), FILO (github.com/acco93/filo, C++, needs the COBRA library), AILS-II (github.com/INFORMSJoC/2023.0106, Java), PyVRP (github.com/PyVRP/PyVRP, C++ core). Output: a design brief for ga-f and sisr (and the hybrid HGS + ruin-and-recreate), written before any code. **Done: `design-brief.md`.**
2. Implement in the scratch copy, with equality or distribution tests, deliver as patches (the author commits).
3. Cost estimate shown and approved, then (plan v2.1) design ladder, reference solvers, optional homogeneity check, global irace for the three redesigned methods, x1 test, gate; only then the other methods and groups.

## Reference solvers on the cluster (same-hardware baseline; not started, needs approval)
Earlier plan: the 20 X instances of the long-budget study, sum n = 8,953. HGS-CVRP at Tmax = 2.4 n s: 5.97 core-h per seed (5 seeds about 30 core-h, 10 seeds about 60). FILO standard (about 100 s per instance): about 0.6 core-h per seed. AILS-II at 3 n s: about 7.5 core-h per seed (do not pass `-best`: the Java code stops when the best value reaches it; the authors' script does not pass it). HGS-CVRP command: `./hgs instance.vrp out.sol -t <sec> -seed <k>` (build with cmake / make bin). Under plan v2.1 the first package covers only the 15 x1 test instances (about 38 core-h for 10 seeds). The sandbox cannot build or run them (a permission check blocked the build earlier; not retried), so the cluster is the place.

## Papers
Received 29 Nov: Simensen, Hasle, Stalhane 2022 (published); Vidal et al. 2013 (CIRRELT-2011-61 technical report, not the COR version); Arnold, Gendreau, Soerensen 2019 (published); SISRs (7.05.2018 technical report, identical to the file of 28 Nov, not the Transportation Science 2020 version). Still missing: Christiaens and Vanden Berghe 2020 published version (Transportation Science 54(2):417-433), Vidal et al. 2012 (Operations Research 60(3):611-624). Readable by Claude without upload: XL instances (arXiv 2601.11467), Kool et al. 2022 HGS-VRPTW (wouterkool.github.io/pdf/paper-kool-hgs-vrptw.pdf), AILS-AHD (arXiv 2602.23092), Eggensperger et al. 2019 (arXiv 1705.06058), irace user guide (CRAN vignette).
