# Project notes (VRP-Learn)

On 2026-12-01 the working notes of the claude.ai Project "VRP" were copied into this repository so that Claude Code sessions and the author share one memory that lives next to the code. 55 notes are here (`core/`, `project/`) and 5 notes on the browser solver are in the site repository (`MicheleCedolin/VRP-Learn`, folder `notes/`). The files are **unedited copies** (checked byte for byte against the originals). They mix Turkish and English, and every note carries the date and time of the chat that wrote it in its first heading.

Start with `STATUS.md` (current state, kept up to date) and `/CLAUDE.md` (rules). Notes are history: on a conflict, `STATUS.md` and `/CLAUDE.md` win, then the newer note.

Not migrated: the three code bundles `core-1-library.txt`, `core-2-apps-tests.txt`, `core-3-scripts-data.txt` (plain-text snapshots of the code of 2026-11-19, 434 KB); they are superseded by this repository.

## Known outdated passages

* `core/README.md` (state 2026-11-19): says the C++ code must stay private (it is public since 2026-11-19) and explains how to rebuild the code from the three text bundles (use this repository instead). Its list of cluster scripts and the 2.4 n s protocol describe the first study line.
* `project/manuscript-status.md`: the protocol list (23 methods, tiers, 2.4 n s, XL and Belgium) is the 2026-11-19 plan; the study that runs is plan v3 (20 methods, 167 instances, F = 268). Its tuning route "GitHub-hosted runners" was replaced by the author's cluster on 2026-11-22 (`core/irace-cluster-plan.md`). See `project/manuscript-alignment-20261201.md` for what the draft still says.
* `core/restart-plan.md` is superseded by `core/plan-v3.md` where they differ; `core/irace-plan.md`, `core/irace-results.md` and `core/irace-handoff.md` describe the GitHub-runner route and the first batches (final values: `core/irace-cluster-results.md`, `core/tuned-params-handoff.md`).
* `core/untuned-results.md` and `core/tuned-results.md` belong to the earlier study lines (F = 24); they are not paper results (decision 2026-11-29).
* `core/iter64-cap-fix.md` names a chat that could not be verified (see `core/side-branches-status-20261201.md`): do not rely on that reference.
* `core/next-stages-package.md` and `core/x2-package.md` record packages that were built or submitted on 1 Dec; later states are in `STATUS.md`.

## Index

### Plans and decisions (newest plan first)

| File | Title (first heading) |
|---|---|
| [plan-v3.md](core/plan-v3.md) | Plan v3 (decision of the author, 29 Nov 2026 12:45 Kuwait; supersedes plan v2.1 of `restart-plan.md` where they differ) |
| [restart-plan.md](core/restart-plan.md) | Restart plan: design first, then tuning and main study (decision 2026-11-29 10:37 Kuwait; plan v2.1 of 12:28 Kuwait below) |
| [design-brief.md](core/design-brief.md) | Tasarım özeti: ga-f, sisr ve HGS + ruin-and-recreate melezi (29 Kasım 2026, kod yazılmadan önce) |
| [beat-literature-diagnosis.md](core/beat-literature-diagnosis.md) | Why ga-f and sisr stay behind HGS-CVRP / SISR, and what could close the gap (diagnosis, 2026-11-29; speed engineering added the same day) |
| [budget-extension-plan.md](core/budget-extension-plan.md) | Longer budget and literature comparison (2026-11-28; papers read the same morning) |

### Cluster packages, runs and results (newest first)

| File | Title (first heading) |
|---|---|
| [next-stages-package.md](core/next-stages-package.md) | Next stages: f1 (other families), x3 and x4, optional v2c (built 1 Dec 2026; version 2 of about 16:10 Kuwait; NOT yet submitted as far as the chat kno |
| [x2-package.md](core/x2-package.md) | Cluster package vrp_hpc_x2: stage x2 of the main study (built 1 Dec 2026, about 15:55 Kuwait; SUBMITTED as job 155653, waiting behind the x1 job 15565 |
| [x1-package.md](core/x1-package.md) | Cluster package vrp_hpc_x1, all 20 methods (built 1 Dec 2026; version 2 of 15:02 Kuwait replaces the 18-method version of 14:40; SUBMITTED as job 1556 |
| [reference-solvers-results.md](core/reference-solvers-results.md) | Reference solvers (HGS-CVRP, AILS-II, FILO) at F = 268: results, analysis of 1 Dec 2026 |
| [reference-solvers-package.md](core/reference-solvers-package.md) | Referans çözücü paketi (HGS-CVRP, AILS-II, FILO) — 30 Kasım 2026 |
| [v2b-results.md](core/v2b-results.md) | v2b results: transfer check of ta, rtr and sa-f with the 64-bit iteration budget (analysis of 1 Dec 2026) |
| [v2b-package.md](core/v2b-package.md) | Cluster package vrp_hpc_v2b (built 30 Nov 2026 evening, approved by the author 19:27 Kuwait: "onayim var") |
| [v2a-transfer-results.md](core/v2a-transfer-results.md) | v2a part (2): transfer check, default against irace values at F = 268 (analysis of 30 Nov 2026) |
| [v2a-ablation-results.md](core/v2a-ablation-results.md) | v2a part (1): ga-f v2 ablation, results (analysis of 30 Nov 2026) |
| [v2a-package.md](core/v2a-package.md) | Cluster package vrp_hpc_v2a (built 29 Nov 2026, approved by the author 14:26 Kuwait: "do all of them in order") |
| [iter64-cap-fix.md](core/iter64-cap-fix.md) | 64-bit iteration budget (fix of the 1.9e9 cap), 30 Nov 2026, sandbox only |
| [long-budget-results.md](core/long-budget-results.md) | Longer-budget results (F = 96 and F = 268), analysed 2026-11-29 |
| [long-budget-package.md](core/long-budget-package.md) | vrp_hpc_long v1 (2026-11-28): package of the longer-budget experiment |
| [gapar-results.md](core/gapar-results.md) | ga-f with HGS-CVRP parameters at F = 268 (job 155229), analysed 29 Nov 2026 |
| [time-budget-fix.md](core/time-budget-fix.md) | Time budget: what went wrong in the first study and how it is fixed (coding chat, 2026-11-22) |
| [hpc-cleanup-script.md](core/hpc-cleanup-script.md) | HPC home cleanup (`vrp_toparla.sh`) and paste limits of the cluster terminal (2026-11-29) |
| [hpc-disk-full-incident.md](core/hpc-disk-full-incident.md) | Tuned study on the cluster: disk-full incident and package v2 (2026-11-25 / 26) |
| [hpc-tuned-run.md](core/hpc-tuned-run.md) | Tuned study on the cluster: launch record (2026-11-25) |

### Side lines (dropped for now)

| File | Title (first heading) |
|---|---|
| [side-branches-status-20261201.md](core/side-branches-status-20261201.md) | Yan hat durumu (1 Aralık 2026, 16:1x Kuwait): sisr v2, hgsrr-f, V3, matheuristic, yama sırası |
| [sisr-v2-implementation.md](core/sisr-v2-implementation.md) | sisr v2 (yan hat, etap 1): anahtarlar kodlandı ve sandbox'ta test edildi (1 Aralık 2026, 15:2x Kuwait) |
| [hgsrr-f-implementation.md](core/hgsrr-f-implementation.md) | hgsrr-f (yan hat, etap 2): ga-f eğitimine ruin-and-recreate, anahtarlar kodlandı ve sandbox'ta test edildi (1 Aralık 2026) |
| [v3-design-consult.md](core/v3-design-consult.md) | V3 (ga-f, HGS-tarzı yerel arama): tasarım ve danışma notu (1 Aralık 2026) |
| [v3-implementation.md](core/v3-implementation.md) | V3 (ga-f, HGS-tarzı yerel arama): uygulama notu (1 Aralık 2026) |
| [matheuristic-spike-20261201.md](core/matheuristic-spike-20261201.md) | Matheuristic (etap 4, yan hat): HiGHS ön ölçümü ve küçük set-partitioning denemeleri (1 Aralık 2026) |

### irace tuning, parameters and earlier study lines

| File | Title (first heading) |
|---|---|
| [tuned-params-handoff.md](core/tuned-params-handoff.md) | Tuned parameters: hand-over from the tuning chat to the coding / main-study chat |
| [tuned-params-in-code.md](core/tuned-params-in-code.md) | Tuned irace parameters in the C++ code and the HPC package for the tuned study (2026-11-25) |
| [tuned-results.md](core/tuned-results.md) | Tuned study: results and run history (analysis of 2026-11-28) |
| [untuned-results.md](core/untuned-results.md) | Main study with default parameters (untuned): results of 2026-11-19 to 2026-11-22 |
| [irace-cluster-plan.md](core/irace-cluster-plan.md) | Cluster plan: all 18 methods on one platform (decision 2026-11-22, 13:57 Kuwait); state 2026-11-25 08:30 Kuwait: all 18 runs are final, nothing is run |
| [irace-cluster-results.md](core/irace-cluster-results.md) | irace on the institutional cluster: final results of all 18 methods, edge check, reruns (final archive 2026-11-25 07:50 Kuwait) |
| [irace-second-batch-check.md](core/irace-second-batch-check.md) | Second cluster batch (commit 88990b5, 2026-11-23 19:39 Kuwait): independent check of 6 results |
| [irace-range-request.md](core/irace-range-request.md) | Wider irace ranges: what was changed and what the coding chat (Kodlama) should sync (2026-11-22) |
| [irace-results.md](core/irace-results.md) | irace tuning results (F=24, E=2000, 28 training instances, seed 1; GitHub-hosted runners and the author's institutional cluster) |
| [irace-plan.md](core/irace-plan.md) | irace tuning: decisions and state (tuning chat, 2026-11-20) |
| [irace-handoff.md](core/irace-handoff.md) | Parameter tuning with irace: hand-over from the coding chat ("Kodlama") |
| [irace-literature-findings.md](core/irace-literature-findings.md) | Literature findings for the irace tuning (manuscript chat to tuning chat, 2026-11-19) |
| [irace-pilot-ga-f.md](core/irace-pilot-ga-f.md) | irace pilot, ga-f (GitHub Actions, 2026-11-19) |
| [method-parameters.md](core/method-parameters.md) | Methods and tunable parameters of the VRP-Learn comparison (manuscript-ready) |
| [upgrade-comparison.md](core/upgrade-comparison.md) | Compact vs upgraded variants: equal-budget check and parameters |

### Code and data

| File | Title (first heading) |
|---|---|
| [README.md](core/README.md) | VRP-Learn-core: main project file (private C++ code and cluster experiment driver) |
| [repo-commit-packages.md](core/repo-commit-packages.md) | Repository commit packages (1 Dec 2026): tuned/pilot, speed_engineering, ga_f_v2_step1 |
| [data-check.md](core/data-check.md) | Check of the instance files and reference values (coding chat, 2026-11-22) |

### Paper, literature and data sets

| File | Title (first heading) |
|---|---|
| [manuscript-status.md](project/manuscript-status.md) | VRP heuristic comparison manuscript: status (2026-11-25, 13:15 Kuwait; the tuned main study started on the cluster at 11:47 and the new Section 5.4 de |
| [manuscript-alignment-20261201.md](project/manuscript-alignment-20261201.md) | Manuscript draft: alignment with plan v3 (1 Dec 2026, 14:44 Kuwait; draft rev 156 -> 176) |
| [target-journals-jcr-2025.md](project/target-journals-jcr-2025.md) | Target journal shortlist: JCR 2025 quartiles and review times (2026-11-23) |
| [literature-further-research-20261201.md](project/literature-further-research-20261201.md) | Literatür okuması: further research, açık kod/veri, tasarım kontrolü (1 Aralık 2026) |
| [literature-zhou2025-takeaways.md](project/literature-zhou2025-takeaways.md) | Zhou et al. (2025), "Learning for routing": what the VRP project uses |
| [matheuristic-groundwork-20261201.md](project/matheuristic-groundwork-20261201.md) | Matheuristic (set partitioning over a route pool): groundwork note, 1 Dec 2026 |
| [cordeau-bks-vidal2012-20261201.md](project/cordeau-bks-vidal2012-20261201.md) | Cordeau MDVRP referans değerleri: Vidal vd. (2012) e-companion ile doğrulama (1 Aralık 2026) |
| [dataset-links-20261201.md](project/dataset-links-20261201.md) | Veri seti bağlantıları (1 Aralık 2026) |
