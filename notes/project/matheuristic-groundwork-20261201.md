# Matheuristic (set partitioning over a route pool): groundwork note, 1 Dec 2026

Purpose: prepare the open question of `plan-v3.md` item 3 ("this study or a second paper") so that the author can decide; nothing is coded. The decision is the author's.

## What the literature does (checked this session against the publisher / index pages; abstracts and metadata only, the full texts were not read except as noted)
| work | idea | scale and cost | note for us |
|---|---|---|---|
| Subramanian, Uchoa, Ochi 2013, Computers & Operations Research 40(10):2519-2531 (ILS-RVND-SP) | iterated local search fills a pool of routes from local optima; a set-partitioning model over the pool is solved by a MIP solver and its solution is fed back; for n >= 150 the model is solved at every restart, for smaller instances once at the end (from the follow-up HILS-RVRP paper, arXiv 1803.01930) | classical VRP sizes of 2013 | closest to plan-v3 item 3 |
| Cavaliere, Bendotti, Fischetti 2022, Mathematical Programming Computation 14(4):749-779, doi 10.1007/s12532-022-00224-2 | LKH-3 local search entangled with a restricted set-partitioning problem, solved by a commercial ILP solver | aimed at large-scale CVRP | uses a commercial solver; an open-source one (HiGHS) is likely weaker (not tested) |
| Queiroga, Sadykov, Uchoa 2021, Computers & Operations Research 136:105475, doi 10.1016/j.cor.2021.105475 (POPMUSIC) | local search over very large neighbourhoods: sub-problems of 25-200 customers solved by a branch-cut-and-price code used as a heuristic | experiments on 302-1000 customers; long runs up to 32 h; new best solutions from CVRPLIB best-known starts | needs an exact VRP solver; a long-run tool, not an equal-budget method |
| Toffolo, Vidal, Wauters 2019 (arXiv 1803.06062; journal data not verified) | decision-set decomposition of the CVRP into assignment and sequencing | n/a | background for "set optimisation" |
| Vidal 2022 (HGS-CVRP paper) | lists set partitioning, decomposition and ruin-and-recreate as possible extensions of HGS (from a fetch summary, to be checked in the PDF) | n/a | supports "HGS + SP" as a natural next step |
Correction of an earlier note: the MPC 2022 paper is by Cavaliere, Bendotti and Fischetti (not "Fischetti and Cavaliere").

## What it would take here (our estimate, not measured)
* New code: a route-pool collector (today `routes_*.csv` holds only the best solution), a MIP interface to HiGHS (MIT licence; CMake >= 3.15, C++11, no external dependencies, static build possible: from an earlier fetch summary, to be checked before relying on it), the feedback of the SP solution into the engine, tests. The cluster has no usable compiler, so HiGHS must be linked statically in the sandbox build like the current binaries; whether the static build runs on the CentOS 7 nodes has to be tested on one node.
* Fairness: the MIP time counts inside the 2.68 n s budget; HiGHS single-threaded; the SP time limit and the pool cap become parameters (tuned with the same irace protocol: about 24 core-h per method according to plan-v3); the results are reported as a separate family next to the 20 single methods.
* Cost of runs: x1 for one more method about 17 core-h plus pilots; the 167-instance study 414 core-h per method (plan-v3).
* Browser tool: the in-browser JavaScript solver cannot call a native MIP solver; parity with the browser would be lost unless a WebAssembly MIP is used (not checked).

## Options for the decision
| option | content | for | against |
|---|---|---|---|
| A. not in this paper; Section 9 future work | the paper stays "20 classical heuristics plus improved ga-f / sisr plus reference solvers" | keeps the shared engine and the equal-budget claim simple; the gate against HGS-CVRP does not need an SP; no new dependency | the "possibly a matheuristic" wish of 29 Nov waits |
| B. second paper after the main one | build on ga-f v2 (and hgsrr-f) once V3 is stable; MIP solver comparison (HiGHS against a commercial one if the institution has a licence) | clean scope; possible new best-known values via long runs | needs a second study budget |
| C. inside this study | pool + SP in V3 now | one paper | scope and risk: new dependency, tuning for one more method, the main study waits for it; our recommendation is NOT C |
Recommendation (Claude): A for this paper, B afterwards; decide after the x1 gate result. If the gate shows that ga-f v2 is within the threshold of HGS-CVRP, an SP layer is a natural extension; if it is not, the effort belongs in V3 first.

## Not verified / open
Full texts of the four works; Vidal 2022 extension list in the PDF; HiGHS facts; journal data of Toffolo et al.; whether the institution has a commercial MIP licence (question to the author).
