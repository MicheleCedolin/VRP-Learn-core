# Longer budget and literature comparison (2026-11-28; papers read the same morning)

Decision of the author (2026-11-28, 09:11 Kuwait): the main study stays at F = 24 s per 100 customers (0.24 n s; the tuning was done at this budget). The budget is extended in a separate experiment, and the points that are compared with the literature get time stamps: the best-so-far cost is logged over time (at every improvement, plus a fixed grid) so that machines of different speed can be compared. The author uploaded the papers (nine different PDFs, each uploaded twice) at 09:42; they are read below. The large-X repeat at F = 24 (all 20 methods, 32 instances with n >= 501, shuffled method order, fresh pilots in a new directory, results side by side with the first run; about 447 core-hours with pilots, 14 h on 32 slots) is on hold until the author decides whether it is still wanted before the longer runs.

## Evidence for the discussion "is 0.24 n s enough?" (from `bench_tuned_all.csv`, CVRP runs without early stop; script `convergence.py`)
* Methods without a schedule over the iteration count (14): the last quarter of the run removes only 0.04-0.11 % of the cost on average (ga-f gap 0.714 -> 0.646 between 75 % and 100 %). For sisr, sa-f, ta, rtr, alns-f the schedule ends with the budget, so c75 is not the result of a shorter run.
* Leaders still improve at the end: share of runs whose best solution comes in the last 10 % of the time: grasppr-f 59 %, vns-f 53 %, ga-f 50 %, sisr 46 %, scatter-f 43 %, lns 41 %. The order of ga-f and sisr (difference 0.08 points, not significant) can depend on the budget: state results as "at 0.24 n s".
* Changing F means a new tuning (437 core-hours at F = 24) and a new main study: F = 48 about 2,650 core-hours, F = 240 about 26,000 core-hours. Hence a budget-sensitivity experiment on a subset.

## Papers read (files of the 2026-11-28 upload; versions matter for citations)
Versions: HGS-CVRP = published COR version (Elsevier open access); Uchoa 2017 = technical report (not the final EJOR text); SISR = technical report of 7.05.2018 (not the Transportation Science text; numbers must be re-checked against the published paper before citing); FILO = accepted manuscript of Transportation Science 55(4), 832-856; AILS-II = arXiv / submitted manuscript of IJOC 36(4); PyVRP = submitted R1 manuscript of IJOC; AILS-PR = EJOR 294(3) preprint layout.

| Paper | CPU and time rule | Runs, BKS, outputs | Code / data |
|---|---|---|---|
| Vidal 2022, HGS-CVRP | Gold 6148 2.4 GHz, one thread; Tmax = n x 240 / 100 s (4 min for n = 100, 40 min for n = 1000) | 10 runs; best-so-far logged at 1, 2, 5, 10, 15, 20, 30, 50, 75, 100 % of Tmax (the fractions of our c01-c100 columns); gaps vs CVRPLIB BKS of 1 Nov 2020; average gap at Tmax: HGS-CVRP 0.11, SISR 0.19, FILO 0.20, HGS-2012 0.21, KGLS 0.53, HILS 0.66, LKH-3 1.00, OR-Tools 4.01 | github.com/vidalt/HGS-CVRP (MIT per the PyVRP paper); BKS table for the 100 X instances |
| Uchoa et al. 2017 | NO time limit: UHGS stops after 50,000 consecutive iterations without improvement, ILS-SP with its original parameters; Xeon 3.07 GHz | 50 runs; average gap vs BKS ILS-SP 0.52, UHGS 0.19 | CVRPLIB (data, BKS, automatic verification of solutions) |
| Christiaens and Vanden Berghe (SISR) | iterations it(n) linear from 3e7 (n = 100) to 3e8 (n = 1000); Xeon E5-2650 v2 2.6 GHz | 50 runs; all X: average gap 0.10 vs the 2017 BKS, mean time 60.0 min per run (median 22.4; S 5.2, M 27.0, L 152.0 min) | no code in the report |
| Accorsi and Vigo 2021, FILO | E3-1245 v5 3.5 GHz; other CPUs scaled by PassMark single-thread t_hat = t x P_A / P_B (own CPU 2285; ILS-SP / HGSADC Xeons 1389-1491; KGLS Ryzen 1300X 2052; SISR E5-2650 v2 1662) | 50 runs; FILO standard about 1.7 min per run at every size, FILO (long, 10x iterations) about 18 min; KGLS stops at 3 min per 100 customers | acco93.github.io/filo (code and reusable library) |
| Maximo and Nascimento 2021, AILS-PR | Xeon E5-2680v2 2.8 GHz | 50 runs; average time to best 47.1 min (SISR 60.0, ILS-SP 71.7, UHGS 98.8); parameters tuned with irace on the SAME 100 X instances used for testing, stop 50,000 iterations without improvement (confirms the claim marked in the draft) | no link in the text read |
| Maximo, Cordeau, Nascimento 2024, AILS-II | same cluster; stopping criterion 3 n seconds | 50 runs; compared with HGS and FILO on the 100 X instances; average gap at 10 %, 20 %, ..., 100 % of the time (Fig. 3); tuning instances not stated (parameters set over "more than a thousand" combinations; some BKS were found while setting the parameters) | github.com/INFORMSJoC/2023.0106 (Java, about 6,000 lines) |
| Wouda, Lan, Kool 2024, PyVRP | AMD EPYC 7H12 (PassMark single-thread 2014); Vidal's Tmax x 2183 / 2014 (their PassMark value of the Gold 6148 is 2183) | 10 seeds; BKS of CVRPLIB 28 Feb 2023; mean gap 0.22 (HGS-2012 0.21, HGS-CVRP 0.11); also "gap of the mean" 0.27 / 0.28 / 0.16 | github.com/PyVRP/PyVRP, IJOC repository github.com/INFORMSJoC/2023.0055 |
| Berthold 2013 | not an algorithm paper | primal gap gamma in [0, 1] of an incumbent against the optimal or best known value; primal integral P(T) = integral of the primal gap function over [0, T]; P(T)/T = average quality during the run | |
| Lopez-Ibanez, Vermetten, Dreo, Doerr (arXiv 2404.02031) | | the area under the EAF-based ECDF equals the mean area over the convergence curves (AOCC) of the single runs, so recording the mean AOCC is enough to measure anytime performance | R package eaf (mlopez-ibanez.github.io/eaf), IOHanalyzer |

Further research named in the papers (for Section 9): HGS-CVRP: study the complexity of neighbourhood evaluations (recent gains come from more efficient and focused local search, not new metaheuristic concepts), and the value of simplification; FILO: parallel solution of a single large instance, memory-light distances (on-demand costs raise the time by 52 %); AILS-PR: apply to MDVRP, HVRP, DVRP, VRPTW (MDVRP is in our study); AILS-II: better diversity control, simpler robust search strategies, machine learning to tune metaheuristics; SISR: larger instances; Uchoa 2017: hybrids of methods that are good on different instance classes. For DIMACS (CVRP track): the problem statement says the controller kills the solver at the time limit and scores it by the primal integral of Berthold; registered machines have PassMark marks that must be used in the scripts (pages of dimacs.rutgers.edu, seen in search results only, not read in full).

## Cross-check of the reference values (script `hgs_bks.py`)
BKS column of the HGS-CVRP paper (CVRPLIB of 1 Nov 2020, all 100 X) against `reference.csv`: 83 equal, 17 lower in ours (improved since, largest X-n979-k58 -64, relative at most 0.085 %), none higher, so no reference value is worse than the 2020 state. Proven-optimal rows: all equal except X-n384-k52 (65940 in 2020, 65928 now, proven). Gaps against the 2020 values differ from ours by at most 0.005 points on average (sisr X 0.455 vs 0.459).

## Our results next to the literature (X instances, groups of FILO Table 2; average gap of the per-instance mean over seeds; script `lit_compare.py`, table `x_gap_SML_vs_literature.csv`)
| | S 101-247 | M 251-491 | L 502-1001 | time per run |
|---|---|---|---|---|
| sisr (tuned, ours) | 0.28 | 0.50 | 0.59 | 39 / 81 / 181 s on the E5-2698 v3, shared |
| ga-f (ours) | 0.25 | 0.59 | 1.10 | 37 / 85 / 221 s |
| vns-f (ours) | 0.79 | 0.76 | 1.19 | 39 / 84 / 172 s |
| FILO standard | 0.18 | 0.40 | 0.50 | 1.69 / 1.66 / 1.72 min on a PassMark 2285 CPU, about 2.0 min (120 s) on ours |
| FILO long | 0.09 | 0.25 | 0.30 | 18.06 / 17.51 / 17.56 min |
| HGSADC (FILO Table 2) | 0.07 | 0.30 | 0.50 | 3.79 / 19.09 / 169.28 min normalised |
| SISR original (FILO Table 2) | 0.11 | 0.25 | 0.21 | 3.78 / 19.64 / 110.54 min normalised |
| KGLS (FILO Table 2) | 0.28 | 0.64 | 0.69 | 4.66 / 9.40 / 19.47 min normalised |
| ILS-SP (FILO Table 2) | 0.31 | 0.59 | 0.98 | 1.52 / 14.57 / 123.32 min normalised |

HGS-CVRP at 10 % of Tmax (0.24 n s nominal): about 0.33 % on all X, read from Fig. 4 of the paper (log axis, uncertainty about 10 %); at the same point FILO about 0.67, KGLS 0.75, HILS 1.07, LKH-3 1.7, SISR 3.7, OR-Tools 5.7. AILS-II paper at 10 % of 3 n s (0.3 n s), all X, read from its Fig. 3: HGS about 0.42, FILO about 0.65, AILS-II about 0.65. Our tuned sisr 0.46 and ga-f 0.64 (X, 0.24 n s) are of the same order; the reference solvers are better at equal nominal budget by a factor of roughly 1.4 (HGS) and the weak methods (grasp, msls, pso, rkrs 2.7-5.9 on CVRP) are far behind. Caveat: different CPUs, BKS versions, 10 vs 50 runs.

## Observations for the paper
1. The "2.4 n seconds" rule is from Vidal (2022); Uchoa et al. (2017) set no time limit. The draft (Section 5.4, "one tenth of the 2.4 n of the X convention") must say "one tenth of the time limit of Vidal (2022)". AILS-II uses 3 n s, KGLS 1.8 n s, SISR a fixed iteration count with a mean of 60 min per run, FILO about 100 s at every size.
2. Our tuned sisr performs a median of 2.6e6 iterations per run at 0.24 n s (range 7.7e5-5.5e6) against it(n) = 3e7 to 3e8 in the original study: median 2.6 % of it(n) (range 0.4-7.4 %; by size 4.4 % / 2.7 % / 1.3 % for n <= 247 / 251-491 >= 502). The rate is 34,000 iterations per second (median; 3,600-279,000 depending on n and the instance), so the difference is the budget; no statement about the speed of our code against the original is possible from these data.
3. Schedule-driven methods cannot be read at a fraction of a longer run: in the HGS-CVRP paper SISR is at about 3.7 % gap at 10 % of its long run, ours reaches 0.46 with its full schedule in 0.24 n s. The extension experiment therefore needs separate full runs per budget for sisr, sa-f, ta, rtr, alns-f; anytime readings from one long run are valid only for methods without a budget-dependent schedule.
4. Machine conversion: single-thread PassMark ratings of the E5-2698 v3 (about 1,920-1,933 on cpubenchmark.net) and of the Gold 6148 (about 2,152-2,156 now; PyVRP used 2183 in 2023); ratio about 0.894, so 0.24 n s on our node correspond to about 0.215 n s on the HGS machine (8.9 % of Tmax) and Vidal's Tmax corresponds to about 2.69 n s on ours (F about 269). The tuned run showed 10-30 % wall-clock drift on shared nodes with hyper-threading, so a speed probe per task is needed besides the rating.
5. Anytime measures: report cost at the converted literature times, plus the primal integral (Berthold; with the BKS as reference, as in DIMACS) and the mean area over the convergence curve; both are computable from the existing `trace_*.csv` (every improvement) of the cluster results.

## Plan options for the longer budget (costs with pilots x 1.45; one task per (instance, method) because a single-instance task would run 37-54 h at F = 268; early stop switched off so that full anytime curves exist)
Subset: 20 test X instances spread over n = 101-1001 (X-n101-k25, X-n129-k18, X-n167-k10, X-n195-k51, X-n223-k34, X-n247-k50, X-n275-k28, X-n298-k31, X-n322-k28, X-n359-k29, X-n401-k29, X-n449-k29, X-n491-k59, X-n548-k50, X-n613-k62, X-n670-k130, X-n749-k98, X-n819-k171, X-n916-k207, X-n1001-k43; sum of n 8,953) or 30 instances (13,373).
* F = 96 (4x), 5 methods (sisr, ga-f, vns-f, scatter-f, grasppr-f), 10 seeds, 20 instances: 119 core-h, with pilots about 173; 5.4 h on 32 slots.
* F = 268 (about Vidal's Tmax on our CPU), 5 methods, 5 seeds, 20 instances: 167 core-h, with pilots about 242; 7.6 h on 32 slots. With 10 seeds 483 core-h (15 h).
* The 30-instance versions cost 1.5 times as much. Not run; the author decides F values, instances, methods and seeds.

## Open items
1. Decision on the experiment above and on the F = 24 repeat for the large X instances.
2. Replace the SISR, AILS-II, PyVRP and Uchoa numbers by those of the published versions before they appear in the paper.
3. Fix the 2.4 n wording in the draft; AILS-II tuning instances not stated (the AILS-PR claim is confirmed).
4. DIMACS CVRP track: read the time rule and the final papers (Simensen et al., Hybrid Genetic Search With Ruin-and-Recreate) if the primal-integral comparison is wanted.
5. Per-run speed probe and fixed time grid in the trace code (not implemented).
