#include "vrplearn/metaheuristics.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>

#include "vrplearn/construct.hpp"

namespace vrp {

namespace {
constexpr double EPS = 1e-9;

double now() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}
}  // namespace

// ---------------------------------------------------------------------------------------------
RRState::RRState(const LSContext& ctx, const Solution& sol) : ctx_(&ctx), n_(ctx.inst.n), t_(ctx.inst.t) {
    for (size_t r = 0; r < sol.routes.size(); r++)
        if (!sol.routes[r].empty()) { routes.push_back(sol.routes[r]); depots.push_back(sol.depots[r]); }
    load.assign(routes.size(), 0.0);
    costR.assign(routes.size(), 0.0);
    dur.assign(routes.size(), 0.0);
    rid.assign(n_, -1);
    for (size_t r = 0; r < routes.size(); r++) recompute(r);
    cost = pysum(costR);
    cnt.assign(t_, 0);
    for (size_t r = 0; r < routes.size(); r++)
        if (!routes[r].empty()) cnt[depots[r]]++;
}

void RRState::recompute(size_t r) {
    const Instance& I = ctx_->inst;
    const std::vector<int>& nodes = routes[r];
    const int dn = n_ + depots[r];
    if (!nodes.empty()) {
        double c = I.d(dn, nodes.front()) + I.d(nodes.back(), dn);
        for (size_t k = 0; k + 1 < nodes.size(); k++) c += I.d(nodes[k], nodes[k + 1]);
        costR[r] = c;
        std::vector<double> q, s;
        for (int v : nodes) { q.push_back(I.demand[v]); s.push_back(I.service[v]); }
        load[r] = pysum(q);
        dur[r] = c + pysum(s);
    } else {
        costR[r] = load[r] = dur[r] = 0.0;
    }
    for (int v : nodes) rid[v] = (int)r;
}

int RRState::fleetExcess() const {
    int e = 0;
    for (int d = 0; d < t_; d++) e += std::max(0, cnt[d] - ctx_->inst.fleet[d]);
    return e;
}

Solution RRState::toSolution() const {
    Solution s;
    for (size_t r = 0; r < routes.size(); r++)
        if (!routes[r].empty()) { s.routes.push_back(routes[r]); s.depots.push_back(depots[r]); }
    return s;
}

std::vector<int> RRState::ruin(PyRandom& rng, double cbar, int lmax, double alpha) {
    const LSContext& ctx = *ctx_;
    long liveRoutes = 0, totalLen = 0;
    for (const auto& r : routes) if (!r.empty()) { liveRoutes++; totalLen += (long)r.size(); }
    double avgCard = (double)totalLen / std::max(1L, liveRoutes);
    double lsMax = std::min((double)lmax, avgCard);
    double ksMax = 4.0 * cbar / (1.0 + lsMax) - 1.0;
    int ks = static_cast<int>(rng.uniform(1.0, ksMax + 1.0));
    int seed = rng.randrange(n_);
    std::vector<int> removed;
    std::vector<char> gone(n_, 0);
    std::vector<int> ruinedList;
    std::vector<char> ruined(routes.size(), 0);
    size_t nRuined = 0;
    for (int c : ctx.adj[seed]) {
        if ((int)nRuined >= ks) break;
        if (gone[c]) continue;
        int r = rid[c];
        if (r < 0 || ruined[r]) continue;
        const std::vector<int> route = routes[r];                   // copy: routes[r] is replaced below
        const int L = (int)route.size();
        double ltMax = std::min((double)L, lsMax);
        int lt = std::max(1, static_cast<int>(rng.uniform(1.0, ltMax + 1.0)));
        int pos = (int)(std::find(route.begin(), route.end(), c) - route.begin());
        std::vector<int> take;
        if (lt == L || rng.random() < 0.5) {                        // plain string
            int lo = std::max(0, pos - lt + 1), hi = std::min(pos, L - lt);
            int s = rng.randint(lo, hi);
            take.assign(route.begin() + s, route.begin() + s + lt);
            std::vector<int> nr(route.begin(), route.begin() + s);
            nr.insert(nr.end(), route.begin() + s + lt, route.end());
            routes[r] = nr;
        } else {                                                    // split string
            int m = 1;
            while (m < L - lt && rng.random() > alpha) m++;
            int w = lt + m;
            int lo = std::max(0, pos - w + 1), hi = std::min(pos, L - w);
            int s = rng.randint(lo, hi);
            std::vector<int> window(route.begin() + s, route.begin() + s + w);
            int off = rng.randint(0, lt);
            take.assign(window.begin(), window.begin() + off);
            take.insert(take.end(), window.begin() + off + m, window.end());
            std::vector<int> nr(route.begin(), route.begin() + s);
            nr.insert(nr.end(), window.begin() + off, window.begin() + off + m);
            nr.insert(nr.end(), route.begin() + s + w, route.end());
            routes[r] = nr;
        }
        ruined[r] = 1;
        ruinedList.push_back(r);
        nRuined++;
        for (int v : take) { removed.push_back(v); gone[v] = 1; }
    }
    for (int r : ruinedList) recompute(r);
    bool anyEmpty = false;
    for (const auto& rt : routes) if (rt.empty()) anyEmpty = true;
    if (anyEmpty) {                                                  // compact: emptied routes must not accumulate
        std::vector<size_t> keep;
        for (size_t r = 0; r < routes.size(); r++) if (!routes[r].empty()) keep.push_back(r);
        std::vector<std::vector<int>> nroutes;
        std::vector<int> ndepots;
        std::vector<double> nload, ncost, ndur;
        for (size_t r : keep) {
            nroutes.push_back(routes[r]); ndepots.push_back(depots[r]);
            nload.push_back(load[r]); ncost.push_back(costR[r]); ndur.push_back(dur[r]);
        }
        routes.swap(nroutes); depots.swap(ndepots); load.swap(nload); costR.swap(ncost); dur.swap(ndur);
        for (size_t r = 0; r < routes.size(); r++) for (int v : routes[r]) rid[v] = (int)r;
    }
    cost = pysum(costR);
    cnt.assign(t_, 0);
    for (int d : depots) cnt[d]++;
    return removed;
}

void RRState::recreate(std::vector<int>& removed, PyRandom& rng, double blink) {
    const Instance& I = ctx_->inst;
    const int n = n_;
    int mode = rng.choice({4, 4, 2, 1});                             // random, demand, far, close
    auto nd = [&](int c) {
        double m = INF;
        for (int d = 0; d < t_; d++) m = std::min(m, I.d(c, n + d));
        return m;
    };
    if (mode == 0) rng.shuffle(removed);
    else if (mode == 1) std::stable_sort(removed.begin(), removed.end(), [&](int a, int b) { return -I.demand[a] < -I.demand[b]; });
    else if (mode == 2) std::stable_sort(removed.begin(), removed.end(), [&](int a, int b) { return -nd(a) < -nd(b); });
    else std::stable_sort(removed.begin(), removed.end(), [&](int a, int b) { return nd(a) < nd(b); });

    for (int c : removed) {
        int bestR = -1, bestP = -1;
        double bd = INF;
        for (size_t r = 0; r < routes.size(); r++) {
            const std::vector<int>& nodes = routes[r];
            if (nodes.empty()) continue;
            int d = depots[r];
            if (load[r] + I.demand[c] > I.capacity[d] + EPS) continue;
            const int dn = n + d;
            int prev = dn;
            const int L = (int)nodes.size();
            for (int p = 0; p <= L; p++) {
                int nxt = p < L ? nodes[p] : dn;
                if (rng.random() >= blink) {
                    double delta = I.d(prev, c) + I.d(c, nxt) - I.d(prev, nxt);
                    if (delta < bd && dur[r] + delta + I.service[c] <= I.maxDuration[d] + EPS) { bestR = (int)r; bestP = p; bd = delta; }
                }
                prev = nxt;
            }
        }
        if (bestR >= 0) {
            routes[bestR].insert(routes[bestR].begin() + bestP, c);
            costR[bestR] += bd;
            load[bestR] += I.demand[c];
            dur[bestR] += bd + I.service[c];
            rid[c] = bestR;
            cost += bd;
        } else {                                                     // open a new route
            std::vector<int> cand(t_);
            for (int d = 0; d < t_; d++) cand[d] = d;
            std::stable_sort(cand.begin(), cand.end(), [&](int a, int b) { return 2 * I.d(c, n + a) < 2 * I.d(c, n + b); });
            int d = cand[0];
            for (int x : cand) if (cnt[x] < I.fleet[x]) { d = x; break; }
            routes.push_back({c});
            depots.push_back(d);
            double oc = 2 * I.d(c, n + d);
            costR.push_back(oc);
            load.push_back(I.demand[c]);
            dur.push_back(oc + I.service[c]);
            rid[c] = (int)routes.size() - 1;
            cnt[d]++;
            cost += oc;
        }
    }
}

namespace {
// FastRR / sisrFast: the same ruin-and-recreate scheme as RRState / sisr (Christiaens and Vanden Berghe 2020) with a cheaper insertion scan.
//   * the cost of every route edge is cached (ec[r][p] = d(node p-1, node p), depots at both ends), so the scan reads the matrix row of the
//     customer only (d(prev, c) = row(c)[prev]: the matrix is exactly symmetric, see Instance::buildDistances) instead of three scattered entries;
//   * the blink (skip a position with probability `blink`) is drawn as a geometric count of positions to the next blink instead of one
//     random number per position; same distribution, about 1 / blink fewer random numbers;
//   * the ruin step is the same code as RRState::ruin and uses the same random numbers in the same order; the recreate step draws different random
//     numbers, so single runs differ from sisr, the distribution of results does not.
// Selected with the environment variable VRP_SISR_FAST=1 while it is being measured.
// ---------------------------------------------------------------------------------------------
class FastRR {
public:
    FastRR(const LSContext& ctx, const Solution& sol) : ctx_(&ctx), n_(ctx.inst.n), t_(ctx.inst.t) {
        for (size_t r = 0; r < sol.routes.size(); r++)
            if (!sol.routes[r].empty()) { routes.push_back(sol.routes[r]); depots.push_back(sol.depots[r]); }
        load.assign(routes.size(), 0.0);
        costR.assign(routes.size(), 0.0);
        dur.assign(routes.size(), 0.0);
        ec.assign(routes.size(), std::vector<double>());
        rid.assign(n_, -1);
        for (size_t r = 0; r < routes.size(); r++) recompute(r);
        cost = pysum(costR);
        cnt.assign(t_, 0);
        for (size_t r = 0; r < routes.size(); r++) if (!routes[r].empty()) cnt[depots[r]]++;
    }
    int fleetExcess() const {
        int e = 0;
        for (int d = 0; d < t_; d++) e += std::max(0, cnt[d] - ctx_->inst.fleet[d]);
        return e;
    }
    Solution toSolution() const {
        Solution s;
        for (size_t r = 0; r < routes.size(); r++)
            if (!routes[r].empty()) { s.routes.push_back(routes[r]); s.depots.push_back(depots[r]); }
        return s;
    }
    std::vector<int> ruin(PyRandom& rng, double cbar, int lmax, double alpha);
    void recreate(std::vector<int>& removed, PyRandom& rng, double blink);

    std::vector<std::vector<int>> routes;
    std::vector<std::vector<double>> ec;
    std::vector<int> depots;
    std::vector<double> load, costR, dur;
    std::vector<int> rid;
    std::vector<int> cnt;
    double cost = 0;

private:
    const LSContext* ctx_;
    int n_, t_;
    std::vector<char> goneBuf_, ruinedBuf_;                          // scratch of ruin (no allocation per call)
    std::vector<int> ruinedList_;
    void recompute(size_t r) {
        const Instance& I = ctx_->inst;
        const std::vector<int>& nodes = routes[r];
        const int dn = n_ + depots[r];
        if (!nodes.empty()) {
            std::vector<double>& e = ec[r];
            e.resize(nodes.size() + 1);
            e[0] = I.d(dn, nodes.front());
            for (size_t k = 0; k + 1 < nodes.size(); k++) e[k + 1] = I.d(nodes[k], nodes[k + 1]);
            e[nodes.size()] = I.d(nodes.back(), dn);
            double c = I.d(dn, nodes.front()) + I.d(nodes.back(), dn);
            for (size_t k = 0; k + 1 < nodes.size(); k++) c += I.d(nodes[k], nodes[k + 1]);
            costR[r] = c;
            double q = 0, sv = 0;                                        // Neumaier summation as pysum does (demands and service times are added in route order)
            double qc = 0, sc = 0;
            for (int v : nodes) {
                double t = q + I.demand[v]; qc += (std::fabs(q) >= std::fabs(I.demand[v])) ? (q - t) + I.demand[v] : (I.demand[v] - t) + q; q = t;
                double u = sv + I.service[v]; sc += (std::fabs(sv) >= std::fabs(I.service[v])) ? (sv - u) + I.service[v] : (I.service[v] - u) + sv; sv = u;
            }
            load[r] = q + qc;
            dur[r] = c + (sv + sc);
        } else {
            ec[r].clear();
            costR[r] = load[r] = dur[r] = 0.0;
        }
        for (int v : nodes) rid[v] = (int)r;
    }
};

std::vector<int> FastRR::ruin(PyRandom& rng, double cbar, int lmax, double alpha) {
    const LSContext& ctx = *ctx_;
    long liveRoutes = 0, totalLen = 0;
    for (const auto& r : routes) if (!r.empty()) { liveRoutes++; totalLen += (long)r.size(); }
    double avgCard = (double)totalLen / std::max(1L, liveRoutes);
    double lsMax = std::min((double)lmax, avgCard);
    double ksMax = 4.0 * cbar / (1.0 + lsMax) - 1.0;
    int ks = static_cast<int>(rng.uniform(1.0, ksMax + 1.0));
    int seed = rng.randrange(n_);
    std::vector<int> removed;
    removed.reserve(64);
    if ((int)goneBuf_.size() != n_) goneBuf_.assign(n_, 0);          // all zero between calls (reset below for the customers removed)
    ruinedList_.clear();
    ruinedBuf_.assign(routes.size(), 0);
    size_t nRuined = 0;
    for (int c : ctx.adj[seed]) {
        if ((int)nRuined >= ks) break;
        if (goneBuf_[c]) continue;
        int r = rid[c];
        if (r < 0 || ruinedBuf_[r]) continue;
        std::vector<int>& route = routes[r];
        const int L = (int)route.size();
        double ltMax = std::min((double)L, lsMax);
        int lt = std::max(1, static_cast<int>(rng.uniform(1.0, ltMax + 1.0)));
        int pos = (int)(std::find(route.begin(), route.end(), c) - route.begin());
        const size_t before = removed.size();
        if (lt == L || rng.random() < 0.5) {                        // plain string
            int lo = std::max(0, pos - lt + 1), hi = std::min(pos, L - lt);
            int s = rng.randint(lo, hi);
            removed.insert(removed.end(), route.begin() + s, route.begin() + s + lt);
            route.erase(route.begin() + s, route.begin() + s + lt);
        } else {                                                    // split string
            int m = 1;
            while (m < L - lt && rng.random() > alpha) m++;
            int w = lt + m;
            int lo = std::max(0, pos - w + 1), hi = std::min(pos, L - w);
            int s = rng.randint(lo, hi);
            int off = rng.randint(0, lt);
            removed.insert(removed.end(), route.begin() + s, route.begin() + s + off);
            removed.insert(removed.end(), route.begin() + s + off + m, route.begin() + s + w);
            std::copy(route.begin() + s + off, route.begin() + s + off + m, route.begin() + s);   // the preserved block moves to the front of the window
            route.erase(route.begin() + s + m, route.begin() + s + w);
        }
        ruinedBuf_[r] = 1;
        ruinedList_.push_back(r);
        nRuined++;
        for (size_t k = before; k < removed.size(); k++) goneBuf_[removed[k]] = 1;
    }
    for (int v : removed) goneBuf_[v] = 0;
    for (int r : ruinedList_) recompute(r);
    bool anyEmpty = false;
    for (int r : ruinedList_) if (routes[r].empty()) anyEmpty = true;
    if (anyEmpty) {
        std::vector<size_t> keep;
        for (size_t r = 0; r < routes.size(); r++) if (!routes[r].empty()) keep.push_back(r);
        std::vector<std::vector<int>> nroutes;
        std::vector<std::vector<double>> nec;
        std::vector<int> ndepots;
        std::vector<double> nload, ncost, ndur;
        for (size_t r : keep) {
            nroutes.push_back(std::move(routes[r])); nec.push_back(std::move(ec[r])); ndepots.push_back(depots[r]);
            nload.push_back(load[r]); ncost.push_back(costR[r]); ndur.push_back(dur[r]);
        }
        routes.swap(nroutes); ec.swap(nec); depots.swap(ndepots); load.swap(nload); costR.swap(ncost); dur.swap(ndur);
        for (size_t r = 0; r < routes.size(); r++) for (int v : routes[r]) rid[v] = (int)r;
    }
    cost = pysum(costR);
    cnt.assign(t_, 0);
    for (int d : depots) cnt[d]++;
    return removed;
}

void FastRR::recreate(std::vector<int>& removed, PyRandom& rng, double blink) {
    const Instance& I = ctx_->inst;
    const int n = n_;
    int mode = rng.choice({4, 4, 2, 1});
    auto nd = [&](int c) {
        double m = INF;
        for (int d = 0; d < t_; d++) m = std::min(m, I.d(c, n + d));
        return m;
    };
    if (mode == 0) rng.shuffle(removed);
    else if (mode == 1) std::stable_sort(removed.begin(), removed.end(), [&](int a, int b) { return -I.demand[a] < -I.demand[b]; });
    else if (mode == 2) std::stable_sort(removed.begin(), removed.end(), [&](int a, int b) { return -nd(a) < -nd(b); });
    else std::stable_sort(removed.begin(), removed.end(), [&](int a, int b) { return nd(a) < nd(b); });

    const bool doBlink = blink > 0.0;
    const double lg = doBlink ? std::log1p(-blink) : 0.0;
    auto drawGap = [&]() -> long {                                   // number of positions evaluated before the next blinked one
        double u = 1.0 - rng.random();                               // (0, 1]
        double g = std::floor(std::log(u) / lg);
        return g > 4e18 ? (long)4e18 : (long)g;
    };
    long gap = doBlink ? drawGap() : (long)4e18;

    for (int c : removed) {
        const double* dc = I.row(c);
        const double dem = I.demand[c], svc = I.service[c];
        int bestR = -1, bestP = -1;
        double bd = INF;
        for (size_t r = 0; r < routes.size(); r++) {
            const std::vector<int>& nodes = routes[r];
            if (nodes.empty()) continue;
            const int d = depots[r];
            if (load[r] + dem > I.capacity[d] + EPS) continue;
            const int dn = n + d;
            const int* nd_ = nodes.data();
            const double* e = ec[r].data();
            const int L = (int)nodes.size();
            const double durR = dur[r], maxD = I.maxDuration[d] + EPS;
            int prev = dn;
            for (int p = 0; p <= L; p++) {
                const int nxt = p < L ? nd_[p] : dn;
                if (gap == 0) {
                    gap = drawGap();                                 // this position is blinked
                } else {
                    --gap;
                    const double delta = dc[prev] + dc[nxt] - e[p];
                    if (delta < bd && durR + delta + svc <= maxD) { bestR = (int)r; bestP = p; bd = delta; }
                }
                prev = nxt;
            }
        }
        if (bestR >= 0) {
            std::vector<int>& nodes = routes[bestR];
            const int L = (int)nodes.size();
            const int dn = n + depots[bestR];
            const int pv = bestP > 0 ? nodes[bestP - 1] : dn, nx = bestP < L ? nodes[bestP] : dn;
            nodes.insert(nodes.begin() + bestP, c);
            ec[bestR][bestP] = dc[pv];
            ec[bestR].insert(ec[bestR].begin() + bestP + 1, dc[nx]);
            costR[bestR] += bd;
            load[bestR] += dem;
            dur[bestR] += bd + svc;
            rid[c] = bestR;
            cost += bd;
        } else {
            std::vector<int> cand(t_);
            for (int d = 0; d < t_; d++) cand[d] = d;
            std::stable_sort(cand.begin(), cand.end(), [&](int a, int b) { return 2 * I.d(c, n + a) < 2 * I.d(c, n + b); });
            int d = cand[0];
            for (int x : cand) if (cnt[x] < I.fleet[x]) { d = x; break; }
            routes.push_back({c});
            ec.push_back({I.d(n + d, c), I.d(c, n + d)});
            depots.push_back(d);
            double oc = 2 * I.d(c, n + d);
            costR.push_back(oc);
            load.push_back(dem);
            dur.push_back(oc + svc);
            rid[c] = (int)routes.size() - 1;
            cnt[d]++;
            cost += oc;
        }
    }
}

Result sisrFast(const Instance& inst, const SisrOptions& o) {
    std::unique_ptr<LSContext> own;
    LSContext* ctx = o.ctx;
    if (!ctx) { own = std::make_unique<LSContext>(inst, 20); ctx = own.get(); }
    ctx->ensureAdjacency();
    PyRandom rng(o.seed);
    Solution initSol = o.init ? *o.init : savingsMd(inst);
    FastRR cur(*ctx, initSol);
    FastRR best = cur;
    FastRR cand = cur;
    const double avg = initSol.cost(inst) / std::max(1, inst.n + initSol.nRoutes());
    const double T0 = o.t0Factor * avg, Tf = o.tfFactor * avg;
    const double cool = std::pow(Tf / T0, 1.0 / std::max<iter_t>(1, o.iters));
    double T = T0;
    const double tStart = now();
    Result res;
    res.history.push_back({0, 0.0, best.cost});
    auto pen = [&](const FastRR& s) { return o.lamFleet * s.fleetExcess(); };
    double curObj = cur.cost + pen(cur), bestObj = best.cost + pen(best);
    if (o.target > 0 && pen(best) == 0 && best.cost <= o.target * (1 + 1e-9)) res.reachedTarget = true;
    iter_t it = 0;
    static const bool prof = std::getenv("VRP_SISR_PROF") != nullptr;
    double tCopy = 0, tRuin = 0, tRec = 0, t1, t2;
    for (it = 1; it <= o.iters && !res.reachedTarget; it++) {
        if (prof) t1 = now();
        cand = cur;
        if (prof) { t2 = now(); tCopy += t2 - t1; t1 = t2; }
        std::vector<int> removed = cand.ruin(rng, o.cbar, o.lmax, o.alpha);
        if (prof) { t2 = now(); tRuin += t2 - t1; t1 = t2; }
        cand.recreate(removed, rng, o.blink);
        if (prof) { t2 = now(); tRec += t2 - t1; }
        double obj = cand.cost + pen(cand);
        if (obj < curObj - T * std::log(1.0 - rng.random())) {
            std::swap(cur, cand);
            curObj = obj;
            if (obj < bestObj - EPS) {
                best = cur;
                bestObj = obj;
                res.history.push_back({it, now() - tStart, best.cost});
                if (o.target > 0 && pen(best) == 0 && best.cost <= o.target * (1 + 1e-9)) { res.reachedTarget = true; break; }
            }
        }
        T *= cool;
        if (o.timeLimit > 0 && (it & 63) == 0 && now() - tStart > o.timeLimit) break;
    }
    if (it > o.iters) it = o.iters;
    if (prof) std::fprintf(stderr, "sisrFast profile: copy %.3f s, ruin %.3f s, recreate %.3f s, total %.3f s, %lld iterations\n", tCopy, tRuin, tRec, now() - tStart, (long long)it);
    res.best = best.toSolution();
    res.cost = res.best.cost(inst);
    res.iters = it;
    res.seconds = now() - tStart;
    return res;
}

}  // namespace

// ---------------------------------------------------------------------------------------------
namespace {
double avgEdge(const Instance& inst, const Solution& sol) {
    return sol.cost(inst) / std::max(1, inst.n + sol.nRoutes());
}
}  // namespace

Result sisr(const Instance& inst, const SisrOptions& o) {
    { static const bool fast = std::getenv("VRP_SISR_FAST") != nullptr; if (fast) return sisrFast(inst, o); }
    std::unique_ptr<LSContext> own;
    LSContext* ctx = o.ctx;
    if (!ctx) { own = std::make_unique<LSContext>(inst, 20); ctx = own.get(); }
    ctx->ensureAdjacency();
    PyRandom rng(o.seed);
    Solution initSol = o.init ? *o.init : savingsMd(inst);
    RRState cur(*ctx, initSol);
    RRState best = cur;
    const double avg = avgEdge(inst, initSol);
    const double T0 = o.t0Factor * avg, Tf = o.tfFactor * avg;
    const double cool = std::pow(Tf / T0, 1.0 / std::max<iter_t>(1, o.iters));
    double T = T0;
    const double tStart = now();
    Result res;
    res.history.push_back({0, 0.0, best.cost});
    auto pen = [&](const RRState& s) { return o.lamFleet * s.fleetExcess(); };
    double curObj = cur.cost + pen(cur), bestObj = best.cost + pen(best);
    if (o.target > 0 && pen(best) == 0 && best.cost <= o.target * (1 + 1e-9)) res.reachedTarget = true;   // the start is already there
    iter_t it = 0;
    for (it = 1; it <= o.iters && !res.reachedTarget; it++) {
        RRState cand = cur;
        std::vector<int> removed = cand.ruin(rng, o.cbar, o.lmax, o.alpha);
        cand.recreate(removed, rng, o.blink);
        double obj = cand.cost + pen(cand);
        if (obj < curObj - T * std::log(1.0 - rng.random())) {
            cur = std::move(cand);
            curObj = obj;
            if (obj < bestObj - EPS) {
                best = cur;
                bestObj = obj;
                res.history.push_back({it, now() - tStart, best.cost});
                if (o.target > 0 && pen(best) == 0 && best.cost <= o.target * (1 + 1e-9)) { res.reachedTarget = true; break; }
            }
        }
        T *= cool;
        if (o.timeLimit > 0 && (it & 63) == 0 && now() - tStart > o.timeLimit) break;
    }
    if (it > o.iters) it = o.iters;
    res.best = best.toSolution();
    res.cost = res.best.cost(inst);
    res.iters = it;
    res.seconds = now() - tStart;
    return res;
}

int fastRRSelfCheck(const Instance& inst, int steps, unsigned long long seed, std::string* msg) {
    LSContext ctx(inst, 20);
    ctx.ensureAdjacency();
    Solution init = savingsMd(inst);
    RRState a(ctx, init);
    FastRR b(ctx, init);
    int bad = 0;
    for (int k = 0; k < steps; k++) {
        PyRandom ra(seed + k), rb(seed + k);                          // same stream for the ruin; blink = 0 makes the recreate independent of the stream
        const double cbar = 3.0 + (k % 5) * 4.0;
        const int lmax = 3 + (k % 7);
        std::vector<int> xa = a.ruin(ra, cbar, lmax, 0.01), xb = b.ruin(rb, cbar, lmax, 0.01);
        std::string why;
        if (xa != xb) why = "removed customers differ";
        else if (a.routes != b.routes || a.depots != b.depots) why = "routes after the ruin differ";
        a.recreate(xa, ra, 0.0);
        b.recreate(xb, rb, 0.0);
        if (why.empty() && (a.routes != b.routes || a.depots != b.depots)) why = "routes after the recreate differ";
        if (why.empty() && std::fabs(a.cost - b.cost) > 1e-6 * std::max(1.0, std::fabs(a.cost))) why = "cost differs";
        if (why.empty()) {                                           // the edge cache must equal the matrix
            for (size_t r = 0; r < b.routes.size() && why.empty(); r++) {
                const auto& nodes = b.routes[r];
                const int dn = inst.n + b.depots[r];
                for (size_t p = 0; p <= nodes.size(); p++) {
                    const int u = p ? nodes[p - 1] : dn, v = p < nodes.size() ? nodes[p] : dn;
                    if (b.ec[r][p] != inst.d(u, v)) { why = "edge cache differs from the matrix"; break; }
                }
            }
        }
        if (!why.empty()) { bad++; if (msg && msg->empty()) *msg = "step " + std::to_string(k) + ": " + why; }
        if (!why.empty()) { a = RRState(ctx, b.toSolution()); }       // resynchronise
    }
    return bad;
}

Result ils(const Instance& inst, const IlsOptions& o) {
    std::unique_ptr<LSContext> own;
    LSContext* ctx = o.ctx;
    if (!ctx) { own = std::make_unique<LSContext>(inst, o.k); ctx = own.get(); }
    ctx->ensureAdjacency();
    Preset ps = preset(o.preset);
    if (o.ops) ps.ops = opsFromNames(*o.ops);
    PyRandom rng(o.seed);
    Solution initSol = o.init ? *o.init : savingsMd(inst);

    RunOptions ro;
    ro.ops = ps.ops;
    ro.relocLen = ps.relocLen;
    ro.swapLen = ps.swapLen;

    LSState st0(*ctx, initSol, o.lamFleet);
    st0.run(ro, rng);
    Solution cur = st0.toSolution();
    double curObj = st0.objective();
    Solution best = cur;
    double bestObj = curObj;
    Result res;
    res.opStats = st0.stats;
    res.opGain = st0.gain;
    const double avg = avgEdge(inst, cur);
    const double T0 = o.t0Factor * avg, Tf = o.tfFactor * avg;
    const double cool = std::pow(Tf / T0, 1.0 / std::max<iter_t>(1, o.iters));
    double T = T0;
    const double tStart = now();
    res.history.push_back({0, 0.0, best.cost(inst)});
    if (o.target > 0 && bestObj - best.cost(inst) < 1e-6 && best.cost(inst) <= o.target * (1 + 1e-9)) res.reachedTarget = true;
    iter_t it = 0;
    for (it = 1; it <= o.iters && !res.reachedTarget; it++) {
        RRState rr(*ctx, cur);
        std::vector<int> removed = rr.ruin(rng, o.cbar, o.lmax);
        rr.recreate(removed, rng, o.blink);
        Solution cand = rr.toSolution();
        std::vector<int> dirty = removed;
        PySetInt routeIds;                                           // iteration order of Python's set of route ids
        for (int c : removed) routeIds.add(rr.rid[c]);
        for (long long r : routeIds.items()) dirty.insert(dirty.end(), rr.routes[r].begin(), rr.routes[r].end());
        PySetInt uniq;
        for (int c : dirty) uniq.add(c);
        std::vector<int> dirtyList;
        for (long long c : uniq.items()) dirtyList.push_back((int)c);
        LSState st(*ctx, cand, o.lamFleet);
        ro.dirty = &dirtyList;
        st.run(ro, rng);
        for (int k = 0; k < OP_COUNT; k++) { res.opStats[k] += st.stats[k]; res.opGain[k] += st.gain[k]; }
        double obj = st.objective();
        if (obj < curObj - T * std::log(1.0 - rng.random())) {
            cur = st.toSolution();
            curObj = obj;
            if (obj < bestObj - EPS) {
                best = cur;
                bestObj = obj;
                const double bc = best.cost(inst);
                res.history.push_back({it, now() - tStart, bc});
                if (o.target > 0 && bestObj - bc < 1e-6 && bc <= o.target * (1 + 1e-9)) { res.reachedTarget = true; break; }
            }
        }
        T *= cool;
        if (o.timeLimit > 0 && now() - tStart > o.timeLimit) break;
    }
    if (it > o.iters) it = o.iters;
    res.best = best;
    res.cost = best.cost(inst);
    res.iters = it;
    res.seconds = now() - tStart;
    return res;
}

}  // namespace vrp
