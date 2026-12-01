# Methods and tunable parameters of the VRP-Learn comparison (manuscript-ready)

Status: 2026-11-22 (ranges updated 07:20 Kuwait). Source: `methodParams(id)` in `cpp/src/methods.cpp` (printed by `vrp_experiments params --methods all`), `tuning/ranges.tsv` (ranges that replace 14 of them in the irace runs), scheme comments in `cpp/src/methods_full.inc`, `cpp/src/methods.cpp` and `cpp/include/vrplearn/metaheuristics.hpp`. The "Range" column is the range given to irace; a star (*) marks a range that was widened after a first tuning pass in which elites sat at a range edge (see `irace-range-request.md`). Results of tuning: `irace-results.md`.

## 1. Conventions used in the tables

- **Study set.** 20 methods; 18 of them have tunable parameters (68 parameters in total). `msls` and `rkrs` are control baselines without parameters.
- **Variant.** `-f` = upgraded variant that follows the published routing version more closely. Without suffix = compact variant (twin of the browser solver). The variant in the study is the one that was better at equal budget with default parameters (five instances); `ta`, `rtr`, `grasp`, `lns`, `aco`, `pso` kept the compact variant. `sisr` has its own implementation (SISR-style).
- **n** = number of customers. **Mean arc** = cost of the start solution divided by (n + number of routes); temperatures and thresholds are expressed relative to it so that they do not depend on the instance scale.
- **Type** r = real, i = integer. **Log** = the range is sampled on a log scale by irace.
- **One iteration** differs by method (one move, one destroy-and-repair step, one offspring, one ant, one decoded key vector). The time budget (24 s per 100 customers) is converted to an iteration budget per instance and method by two short timing runs, so the cooling and adaptation schedules always end with the run.
- Authors and years are taken from the code comments; complete bibliographic entries have to be checked before submission (†).

## 2. The 20 methods

| Method | Family | Variant | Idea in one sentence | Source |
|---|---|---|---|---|
| sisr | Trajectory / ruin and recreate | own | Removes strings of adjacent customers, re-inserts them with a "blink" (random skipping of positions), accepts by simulated annealing | Christiaens and Vanden Berghe (2020) |
| ils-f | Trajectory | upgraded | Multi-start iterated local search: random perturbation moves followed by a randomised variable neighbourhood descent, accepting only improvements; new start after a run of failures | Subramanian et al. (2010); Penna, Subramanian and Ochi (2013) |
| sa-f | Trajectory | upgraded | Simulated annealing with Osman's cooling (start and end temperatures from sampled moves) and temperature reset after many rejections | Kirkpatrick et al. (1983); Osman (1993) |
| ta | Trajectory | compact | Threshold accepting: a random move is accepted if its cost increase is below a threshold that shrinks linearly to zero | Dueck and Scheuer (1990) |
| rtr | Trajectory | compact | Record-to-record travel: a move is accepted if the new cost is within a band around the best cost that shrinks linearly to zero | Dueck (1993) |
| tabu-f | Trajectory | upgraded | Granular tabu search: best admissible move in a sparsified neighbourhood each iteration, arc-based tabu list, infeasible solutions allowed with self-adjusting penalties | Toth and Vigo (2003); Gendreau, Hertz and Laporte (1994) |
| vns-f | Trajectory | upgraded | Variable neighbourhood search with CROSS-exchange shaking of growing size and annealing-type acceptance | Mladenovic and Hansen (1997); Hemmelmayr, Doerner and Hartl (2009) |
| grasp | Multi-start | compact | Randomised greedy construction followed by local search, repeated | Feo and Resende (1995) |
| msls | Multi-start | control | Random decodes plus local search; no parameters | – |
| alns-f | Destroy and repair | upgraded | Adaptive large neighbourhood search: several removal and insertion operators chosen by roulette with scores, noise, simulated-annealing acceptance | Ropke and Pisinger (2006); Pisinger and Ropke (2007) |
| lns | Destroy and repair | compact | Removes a related set of customers, repairs greedily or by regret insertion, accepts non-worsening solutions | Shaw (1998) |
| ig-f | Destroy and repair | upgraded | Iterated greedy: remove a fraction of customers, re-insert cheapest, local search, accept at constant temperature | Ruiz and Stuetzle (2007) |
| ga-f | Population | upgraded | Hybrid genetic search: giant-tour crossover with optimal split and local search, feasible and infeasible sub-populations, diversity-biased fitness, adaptive penalties | Prins (2004); Vidal et al. (2012); Vidal (2022) |
| aco | Population | compact | MAX-MIN ant system with arc pheromone | Stuetzle and Hoos (2000); Bullnheimer, Hartl and Strauss (1999) |
| grasppr-f | Population | upgraded | GRASP with evolutionary path relinking between a local optimum and elite solutions | Resende and Ribeiro (2005); Resende and Werneck (2004) |
| scatter-f | Population | upgraded | Scatter search: combines reference-set solutions by keeping common arcs and re-inserting the rest; regenerates the worst members | Marti, Laguna and Glover (2006); Russell and Chiang (2006) |
| brkga-f | Random keys | upgraded | Biased random-key genetic algorithm (multi-parent) with a local-search decoder | Goncalves and Resende (2011); Andrade et al. (2021) |
| pso | Random keys | compact | Particle swarm optimisation on random keys | Kennedy and Eberhart (1995) |
| de-f | Random keys | upgraded | Differential evolution (rand/1/bin) with a local-search decoder | Storn and Price (1997); Teoh, Ponnambalam and Kanagaraj (2015) |
| rkrs | Random keys | control | Fresh random key vector every iteration; no evolution, no descent; no parameters | – (control of the family) |

## 3. The 68 tunable parameters

### Trajectory methods

| Method | Parameter | Type | Default | Range (irace) | Log | Meaning |
|---|---|---|---|---|---|---|
| sisr | cbar | r | 10 | 5–20 | | Average number of removed customers |
| sisr | lmax | i | 10 | 5–20 | | Maximum length of a removed string |
| sisr | alpha | r | 0.01 | 0.001–0.5 | yes | Split-string preservation probability |
| sisr | blink | r | 0.01 | 0–0.1 | | Blink rate of the insertion (probability to skip a position) |
| sisr | t0 | r | 0.45 | 0.05–2 | yes | Start temperature / mean arc |
| sisr | tf | r | 0.0045 | 0.0005–0.05 | yes | Final temperature / mean arc |
| ils-f | pmin | i | 2 | 1–10* | | Minimum number of perturbation moves |
| ils-f | prange | i | 3 | 1–12* | | Number of perturbation moves = pmin + U{0..prange−1} |
| ils-f | failfactor | r | 5 | 1–60* | yes* | New start after n + failfactor × (number of routes) failed iterations |
| ils-f | alpha | r | 0.3 | 0.01–0.6* | | Restricted candidate list of the restart construction |
| sa-f | resetfactor | r | 20 | 2–100 | yes | Temperature reset after resetfactor × n consecutive rejections |
| sa-f | tfloor | r | 0.002 | 0.0002–0.2* | yes | Lower bound of the final temperature / mean arc |
| ta | th0 | r | 0.05 | 0.005–3* | yes | Start threshold / mean arc (shrinks linearly to zero over the run) |
| rtr | dev0 | r | 0.02 | 0.002–0.1 | yes | Start band relative to the record (shrinks linearly to zero over the run) |
| tabu-f | beta0 | r | 1.5 | 0.5–2.5* | | Sparsification factor of the granular neighbourhood |
| tabu-f | betadiv | r | 3 | 2–5 | | Sparsification factor during diversification |
| tabu-f | tmin | i | 5 | 2–50* | | Minimum tabu tenure (iterations) |
| tabu-f | tspan | i | 5 | 0–50* | | Tenure = tmin + U{0..tspan} |
| tabu-f | h | i | 10 | 1–30* | | Period of the penalty update (and of the cache refresh) |
| tabu-f | kmax | i | 40 | 10–60 | | Maximum neighbours per customer |
| tabu-f | divfactor | r | 2 | 0.5–10 | yes | Diversification after divfactor × n iterations without improvement |
| vns-f | kmax | i | 6 | 2–10 | | Largest shaking neighbourhood (segment length of the CROSS exchange) |
| vns-f | t0 | r | 0.5 | 0–2 | | Start temperature / mean arc |

### Multi-start and destroy-and-repair methods

| Method | Parameter | Type | Default | Range (irace) | Log | Meaning |
|---|---|---|---|---|---|---|
| grasp | alpha | r | 0.2 | 0.05–0.6 | | Restricted candidate list (fraction) |
| alns-f | w | r | 0.05 | 0.005–0.3 | yes | Start temperature control (a solution this much worse is accepted with probability 0.5) |
| alns-f | cool | r | 0.00193 | 0.0001–0.05 | yes | Final / start temperature |
| alns-f | react | r | 0.1 | 0.01–0.5 | | Reaction factor of the operator weights |
| alns-f | eta | r | 0.025 | 0–0.1 | | Noise amplitude of the insertion cost |
| alns-f | xi | r | 0.4 | 0.05–0.5 | | Largest removed fraction of customers |
| alns-f | qmax | i | 100 | 20–150 | | Largest number of removed customers |
| alns-f | s1 | r | 33 | 1–50 | | Score: new best solution |
| alns-f | s2 | r | 9 | 1–50 | | Score: better than the current solution |
| alns-f | s3 | r | 13 | 1–50 | | Score: accepted worse solution |
| alns-f | seg | i | 100 | 50–300 | | Segment length (iterations between weight updates) |
| lns | qlo | r | 0.05 | 0.01–0.2 | | Smallest removed fraction of customers |
| lns | qhi | r | 0.2 | 0.05–0.5 | | Largest removed fraction of customers |
| ig-f | frac | r | 0.1 | 0.02–0.3 | | Removed fraction of customers |
| ig-f | temp | r | 0.05 | 0.001–0.5 | yes | Constant acceptance temperature / mean arc |

### Population-based and random-key methods

| Method | Parameter | Type | Default | Range (irace) | Log | Meaning |
|---|---|---|---|---|---|---|
| ga-f | mu | i | 25 | 4–60* | | Minimum sub-population size |
| ga-f | lambda | i | 40 | 4–100* | | Generation size (offspring before survivor selection) |
| ga-f | nelite | i | 4 | 1–10 | | Elite individuals in the biased fitness |
| ga-f | nclose | i | 5 | 2–20* | | Closest individuals in the diversity measure |
| ga-f | target | r | 0.2 | 0.05–0.5 | | Target share of feasible offspring (penalty adaptation) |
| ga-f | repair | r | 0.5 | 0–1 | | Repair probability of an infeasible offspring |
| ga-f | divafter | i | 4000 | 100–20000* | yes | Diversification after this many offspring without a new best |
| aco | alpha | r | 1 | 0.5–5 | | Pheromone exponent |
| aco | beta | r | 3 | 1–8 | | Visibility exponent |
| aco | rho | r | 0.1 | 0.01–0.5 | yes | Evaporation rate |
| aco | ants | i | 10 | 5–30 | | Ants per cycle |
| grasppr-f | alpha | r | 0.2 | 0.05–0.5 | | Skip probability of the randomised savings construction |
| grasppr-f | elite | i | 10 | 4–20 | | Elite pool size |
| grasppr-f | pevo | r | 0.1 | 0–0.5 | | Probability of an elite-to-elite relinking instead of a new construction |
| scatter-f | b | i | 10 | 6–20 | | Reference set size |
| scatter-f | bdiv | i | 4 | 2–8 | | Members replaced at regeneration |
| brkga-f | pop | i | 30 | 15–80 | | Population size |
| brkga-f | pe | r | 0.2 | 0.1–0.4 | | Elite fraction |
| brkga-f | pm | r | 0.15 | 0.05–0.3 | | Mutant fraction |
| brkga-f | restart | i | 30 | 10–100 | | Restart after this many generations without improvement |
| pso | w0 | r | 0.9 | 0.5–1.2 | | Start inertia |
| pso | w1 | r | 0.4 | 0.1–0.8 | | Final inertia |
| pso | c1 | r | 1.5 | 0.5–2.5 | | Cognitive coefficient (pull to the particle's own best) |
| pso | c2 | r | 1.5 | 0.5–2.5 | | Social coefficient (pull to the swarm's best) |
| pso | vmax | r | 0.5 | 0.1–1 | | Velocity clamp |
| pso | swarm | i | 20 | 10–50 | | Swarm size |
| de-f | np | i | 20 | 10–50 | | Population size |
| de-f | cr | r | 0.9 | 0.5–1 | | Crossover rate |
| de-f | fmin | r | 0.4 | 0.1–0.8 | | Smallest scale factor |
| de-f | fspan | r | 0.5 | 0–0.8 | | Scale factor F = fmin + U(0, fspan) per trial vector |

Parameters per method: sisr 6, ils-f 4, sa-f 2, ta 1, rtr 1, tabu-f 7, vns-f 2, grasp 1, alns-f 10, lns 2, ig-f 2, ga-f 7, aco 4, grasppr-f 3, scatter-f 2, brkga-f 4, pso 6, de-f 4 = 68. Fourteen ranges (starred) were widened: ils-f 4, sa-f 1, ta 1, tabu-f 4, ga-f 4.

## 4. Draft text for the manuscript (Section 5.3, "Parameters")

Each of the 18 methods with parameters exposes them by name through one common interface; a missing name keeps the default, an unknown name is an error. The 68 parameters are of three kinds: acceptance and cooling parameters (temperatures and thresholds, relative to the mean arc cost of the start solution so that they do not depend on the instance scale), sizes and rates of the search operators (removed fraction, perturbation strength, tabu tenure, population and elite sizes, crossover and mutation rates), and restart or diversification triggers (iterations without improvement, scaled with n where this is natural). Defaults are values in the range of the cited papers. The ranges are first proposals around these values; scale parameters are sampled on a log scale. A first tuning pass showed final elites at or near a range edge for five of six methods (ga-f in a short pilot, ils-f, sa-f, ta, tabu-f); the ranges of those parameters were widened (starred in Table X) and the four affected methods were tuned again from scratch with the same budget; for ils-f a second widening of the minimum number of perturbation moves was needed because all elites of the first wide run sat at its upper bound. The earlier results are kept as a record. `msls` and `rkrs` are control baselines of their families and have no parameters. Table X lists all parameters with default, range and meaning.

## 5. Open points

- Ranges: after the wide-range pass, check again whether elites sit at an edge of the (new) ranges; the result goes to `irace-results.md` and, if a parameter is still at an edge, to the limits paragraph of Section 5.3. Seen so far in the wide pass: ta and sa-f inside their ranges; ils-f pmin at the upper bound (rerun with 1-10 running).
- The C++ table `methodParams` still has the first-pass ranges for the 14 starred parameters; the study used `tuning/ranges.tsv`. Sync requested from the coding chat (`irace-range-request.md`).
- sisr: `alpha` is the split-string preservation probability, a different quantity from the `alpha` of grasp, grasppr-f, ils-f (candidate-list or skip probability) and aco (pheromone exponent); use qualified names (sisr.alpha, aco.alpha, ...) in the manuscript.
- Full bibliographic entries (†) to be checked.
