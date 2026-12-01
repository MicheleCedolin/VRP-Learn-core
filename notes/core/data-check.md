# Check of the instance files and reference values (coding chat, 2026-11-22)

Asked by the author before the tuned study is started. Result: no error found; one point is still open (literature values for the Cordeau instances). The author confirmed on 2026-11-22
that the study keeps the 167 instances.

## What the study uses (167 files, identical in the cluster packages v2-v4 and in `MicheleCedolin/VRP-Learn-core`, `tuning/data.md5`)

| Set | Files | Source of the files | Reader convention |
|---|---|---|---|
| X (Uchoa et al. 2017) | 100, n = 100 to 1000 | github.com/vidalt/HGS-CVRP, commit 1a92795 | EUC_2D, distances rounded to integers, fleet not fixed |
| CMT (Christofides, Mingozzi, Toth 1979) | 14 | same repository | real distances; CMT6-10, 13, 14 with route-duration limit and service time |
| Golden et al. (1998) | 20 | same repository | real distances; Golden_1-8 with route-length limit |
| Cordeau, Gendreau, Laporte (1997) MDVRP | p01-p23, pr01-pr10 | github.com/STOM-Group/MDVRP-Instances, commit 4a7738c | real distances, per-depot fleet, duration limit where given |

## Checks made

* Checksums: the 167 files of the working tree, of the packages and of `tuning/data.md5` are identical.
* Headers: all 134 single-depot files are EUC_2D; for every X file the number in the name equals DIMENSION; duration limits and
  service times of CMT and Golden are present in the files and are read (`vrp info`).
* Reference values (`data/bks/reference.csv`, taken from CVRPLib on 2026-11-18): 100 X values with 61 proven optima, which is the
  number CVRPLib reports; the last change of an X value (X-n957-k87 = 85,464, CVRPLib update of 2026-11-02) is in the file.
* Consistency with 33,400 runs of the first study: no run below a reference value (tolerance 0.006 for values published with two
  decimals); the best run equals the reference on 20 X instances (all 20 are proven optima), on 11 of 14 CMT instances (including
  those with duration limit and service time) and on Golden_5 (duration limit). A wrong rounding or a wrong duration convention
  would show as costs below the reference or as a constant offset; neither occurs.
* Cordeau instances: the best costs of the first study agree to two decimals with the best-known values of the literature as the
  coding chat recalls them from Vidal et al. (2012) on 23 of 33 instances (p01 576.87, p02 473.53, p03 641.19, p04 1001.04,
  p05 750.03, p06 876.50, p07 881.97, p12 and p13 1318.95, p14 1360.12, p15 2505.42, p16 2572.23, p17 2709.09, p18 3702.85,
  p19 3827.06, p20 4058.07, p22 5702.16, p23 6078.75, pr01 861.32, pr02 1307.34, pr03 1803.80, pr07 1089.56, pr08 1664.85) and are
  0.1 to 0.3 % above on the others. Best costs found: `results/hpc_untuned_20261122/summary_MDVRP_per_instance.csv`.

## OPEN

1. DONE (2026-11-22): the author supplied `C-mdvrp.zip` from the primary archive (NEO group, University of Malaga,
   `https://neo.lcc.uma.es/vrp/wp-content/data/instances/cordeau/C-mdvrp.zip`). All 33 files (p01-p23, pr01-pr10) are byte-identical
   to the files of the study.
2. DONE (2026-12-01): the 23 literature values above were checked against Table EC.3 of the e-companion of Vidal et al. (2012)
   (all 23 equal); see `claude/cordeau-bks-vidal2012-20261201.md` and the update at the end of this file.

## Update 2026-11-26: reading pack for the reference values (chat of the HPC run)

The author asked for the papers behind the best-known and optimal values. No PDF exists in the sandbox (sources were read as web pages; the shell cannot reach publishers), so no PDF zip could be made. A reading pack was sent instead (`vrp_bks_okuma_paketi.zip`: `OKUMA_PLANI.md`, `references_bks.bib`, `reference.csv` md5 d9e42a2a7e0d04fb64673aafd3927a80, `reference_audit.csv`, `check_bks.py`, `mdvrp_recalled_UNVERIFIED.csv`).

* Bibliographic data checked on publisher, repository or dblp pages: Uchoa et al. 2017 (EJOR 257(3):845-858), Pecin et al. 2017 (Math. Prog. Comp. 9(1):61-100), Pessoa et al. 2020 (Math. Programming 183:483-523), Vidal et al. 2012 (Oper. Res. 60(3):611-624), Cordeau et al. 1997 (Networks 30(2):105-119), Vidal 2022 (COR 140:105643), Accorsi and Vigo 2021 (Transp. Sci. 55(4):832-856), Queiroga et al. 2026 (arXiv:2601.11467). Not confirmed: DOI of Contardo and Martinelli 2014 (Discrete Optim. 12:129-146) and of Baldacci and Mingozzi 2009; pages and editors of the CMT 1979 and Golden 1998 chapters.
* Counts in `reference.csv` re-counted: X 100 (61 proven), CMT 14 (14 proven), Golden 20 (6 proven: Golden_13, 14, 17, 18, 19, 20).
* **Date conflict to resolve:** the CVRPLIB BKS-challenge page and the XL paper (January 2026) say the last new BKS of an X instance was found in June 2021; the file holds X-n957-k87 = 85,464 as a CVRPLib update of 2026-11-02. Check against the official .sol file.
* Official sources for the check (links read from the CVRPLIB table page, not tested from the shell): "Set Solutions File" per set, `.../cvrplib/en/download/instance-set-bks/{id}` with X = 17, CMT = 13, Golden = 15. NEO best-known MDVRP solutions: `.../cordeau/C-mdvrp-sol.zip` (33 files); the NEO page is dated 2013 and gives no source or date for them.
* Not done: the comparison with the official .sol files (needs the downloads on the author's side), the MDVRP table from the published Vidal et al. 2012 paper, the "further research" sections of the listed papers (not read).
* Still true: the 23 Cordeau values above are unverified, and agreement with our own runs is not independent evidence. (Superseded on 2026-12-01, see the update below.)

## Scope note for the manuscript

`claude/manuscript-status.md` planned 376 instances (also the sets A, B, E, F, M, P, tai, Li and larger ones). The study as run has
167 (X, CMT, Golden, Cordeau). The newer CVRPLib sets (XML100: 10,000 instances with 100 customers; XL: 1,000 to 10,000 customers,
2026) are not used: XL exceeds the memory layout of this code (full distance matrix) and the scope of teaching-grade methods.
Decision of the author (2026-11-22): 167 instances are enough for now; the manuscript must state 167, not 376.

## Update 2026-12-01: Cordeau reference values read from the e-companion of Vidal et al. (2012)

The author uploaded `opre.1120.1048-sm-ec.pdf` (e-companion, 13 pages). Table EC.3 ("Results on Cordeau et al. (1997) MDVRP instances") lists per-instance results with the previous BKS and the best HGSADC solution over all experiments, for all 33 instances.

* All 23 values listed under "Checks made" equal the "HGSADC (all exp.)" column of EC.3 to two decimals (script comparison, 0 mismatches). The independent-source question of the 2026-11-26 update is therefore closed for these 23; the full 33-row table is in `claude/cordeau-bks-vidal2012-20261201.md`.
* Proven optimal (marked * in EC.3, after Baldacci and Mingozzi 2009 and Baldacci et al. 2011): p01, p02, p06, p07, p12 only.
* These are 2012 values; later literature may hold better ones (not searched). The manuscript should say "best known values reported by Vidal et al. (2012)".
* Not done: exact gaps of the 10 instances where the first study is 0.1-0.3 % above (p08, p09, p10, p11, p21, pr04, pr05, pr06, pr09, pr10); `summary_MDVRP_per_instance.csv` is not in the Project. Also not done: comparison with NEO `C-mdvrp-sol.zip`.
