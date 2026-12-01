# Literature findings for the irace tuning (manuscript chat to tuning chat, 2026-11-19)

Purpose: what published VRP tuning studies did, and what it could mean for our irace settings. Nothing here changes a decision in `irace-plan.md`. Items in section 2 are PROPOSALS; anything that adds runs needs the author's approval, with the estimate shown. Cost estimates use the plan's own figure: 53 s per run (mean training n = 212.8, 24 s per 100 customers plus calibration), so 1,000 runs = about 14.7 core-hours.

The draft manuscript has the same material in Section 2.8 (surveys) and 2.9 (parameter configuration, three tables). Section 5.3 (irace protocol) stays as it is until the decisions below are taken.

## 1. What the sources show (read in the papers or their abstract pages on 2026-11-19; items marked † are not fully verified)

| Study | What they did | Relevance to our settings |
|---|---|---|
| Friedrich and Elbert (2021, arXiv 2107.06086†) | ALNS for city-logistics VRPs; irace 3.3; budget 20,000 runs with 5,000 to 40,000 iterations per run; F-test at 0.95 because the training instances were heterogeneous | Our budget is 2,000 runs per method, ten times smaller (their parameter count is not known here). Their test choice matches ours (rank-based) |
| Qin et al. (2026, arXiv 2605.00572†) | Electric CVRP, bilevel late acceptance hill climbing; two-stage irace per instance: a coarse stage with a budget of 3,500 configurations over wide ranges, then a refined search space built from the best coarse configurations; results used as labels for parameter prediction; code and data on GitHub (KingQino/Instance-aware-algorithm-configuration) | Relevant if elites sit at range edges (section 2, item C) |
| Maximo and Nascimento (2021, AILS-PR) | irace on the 100 X instances, stop criterion 50,000 iterations without improvement | Tuned on the benchmark they report on; our hold-out split avoids this |
| Festa et al. (2024, arXiv 2405.00268†) | irace for BRKGA-VM (VRP with occasional drivers and time windows); instance classes grouped into two sets by scale for tuning, to avoid overfitting; an earlier study tuned only the two mutant parameters | Closest to our BRKGA; supports checking size groups |
| Massen et al. (2013, HM 2013, pp. 92-106) | irace, then a sensitivity analysis of the tuned configuration | Usual companion analysis (item D) |
| Corstjens et al. (2019, 2020) | functional ANOVA and multilevel regression on an LNS for the VRPTW: which parameters and components matter, and how instances change this | Same, more formal |
| Rasku et al. (2014, 2019) | seven configurators, eight metaheuristics, two VRP variants; tuned values clearly beat defaults; no configurator always best | Do not claim irace is the best configurator; claim equal effort |
| Eggensperger et al. (2019); Schneider and Hoos (2012) | separate training and test instances; homogeneous sets (about 50 may suffice) against at least 300 for heterogeneous sets | Our training set: 28 mixed instances, 106 to 513 customers, CVRP and MDVRP together |
| Anchors | HGS-CVRP inherits earlier HGS values; PyVRP "slightly adapted" from Vidal (2022); SISR and KGLS set by informal pre-tests (KGLS on X instances that overlap its benchmark); FILO not confirmed | The three anchors keep their authors' defaults (already in 5.3) |

## 2. Proposals (none applied)

A. Keep as planned (the literature supports it): hold-out split, rank-based (Friedman) ranking, raw cost as objective, default configuration as an initial candidate, the same `maxExperiments` for every method.

B. Budget per parameter. Equal 2,000 runs is equal effort in runs, not per parameter: alns-f has 10 parameters, ga-f and tabu-f 7, sisr and pso 6. Recommended: keep E = 2,000 and say so in the paper. Optional check after the pilot: alns-f at E = 6,000, about 88 core-hours (6,000 x 53 s), to see whether 2,000 was enough.

C. Range-edge elites (the ga-f pilot already showed several). Option from Qin et al.: a second irace stage with ranges widened or narrowed around the stage-1 elites, only for methods with edge hits. Estimate: 1,000 runs, about 15 core-hours per affected method. It changes the paper wording from "one irace run per method" to "up to two stages", so the author must approve it.

D. Post-tuning analysis. Free of extra target runs: descriptive tables from the irace logs (all evaluated configurations and their results; elite frequencies are already planned). Ablation along the path from default to tuned values needs extra runs: ask first; whether the ablation function exists in the installed irace 4.5.1 is not verified.

E. Robustness. Rasku et al. ask how stable configurators are. Option: a second irace seed for two methods to show that the tuned configuration is stable; about 59 core-hours (2 x 29.5, the average of 531 / 18).

F. Naming check (links to observation 1 in `irace-plan.md`). The SISR text we could read is the KU Leuven report version; it gives c-bar 10, Lmax 10, blink rate 0.01, split-string parameter 0.01, T0 100, final T 1, with symbols that may differ from the published Transportation Science paper. Compare with the published version before naming `sisr.alpha` in the paper's parameter table.

## 3. Not verified

Tuning procedure of FILO; POPMUSIC and LKH-3 (page blocked or not found); the "further research" sections of the papers above; published versions of Friedrich and Elbert, Festa et al. and Qin et al. (preprints); the exact meaning of "3,500 configurations" in Qin et al. (configurations or target runs).

## 4. References (full entries in the draft's reference list)

Friedrich and Elbert 2021 (arXiv 2107.06086); Qin et al. 2026 (arXiv 2605.00572); Maximo and Nascimento 2021 (arXiv 2012.11021); Festa et al. 2024 (arXiv 2405.00268); Massen et al. 2013 (doi 10.1007/978-3-642-38516-2_8); Corstjens et al. 2019 (doi 10.1007/s10732-018-9388-7) and 2020 (doi 10.1111/itor.12631); Rasku et al. 2019 (doi 10.1007/s41604-019-00010-9); Eggensperger et al. 2019 (doi 10.1613/jair.1.11420); Schneider and Hoos 2012 (doi 10.1007/978-3-642-34413-8_14); Wouda et al. 2024 (PyVRP, doi 10.1287/ijoc.2023.0055); Arnold et al. 2019 (KGLS, doi 10.1016/j.cor.2019.03.006); Christiaens and Vanden Berghe 2020 (SISR, doi 10.1287/trsc.2019.0914).
