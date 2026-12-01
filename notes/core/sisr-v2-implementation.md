# sisr v2 (yan hat, etap 1): anahtarlar kodlandı ve sandbox'ta test edildi (1 Aralık 2026, 15:2x Kuwait)

Durum: **kod yazıldı, sandbox'ta test edildi; kümeye hiçbir şey gönderilmedi, ablasyon koşusu yapılmadı** (onay bekliyor). Ana yol (x1 testi ve kapı, sonra 167 örnekli çalışma) bu yamaya bağlı değil; kapalıyken program eski sisr ile bayt bayt aynı. Karar: yazar 1 Aralık 15:02, "hepsini etap etap yap" (sırayla: sisr v2, hgsrr-f, V3 kalan işler, matheuristic).

Yama: `sisr_v2_switches.patch` (`d21519f` üzerine, 259 satır, 4 dosya, +84 / -18, sha256 `58685bafe4a498c01b647890f8e26bdb4f6d20a2ee545619e0e689e8d5ee8a3d`; metni bu belgenin sonunda). `git apply --check` temiz bir `d21519f` ağacında geçti. **iter64 ile ÇAKIŞIR** (`git apply`: `metaheuristics.hpp` ve `metaheuristics.cpp` bağlam satırları; önceki 'çakışma beklenmiyor' tahminim yanlıştı). Orijinal iter64 (`369bf5ee...`) üzerine taşınmış sürüm `sisr_v2_on_iter64.patch`; sıra, sınama ve sha'lar `side-branches-status-20261201.md` içinde. v2b hattı (`df8796e8...`) ile henüz sınanmadı.

## Ne eklendi (yalnız sisr, `--param x_...`, `methodParams` dışında, irace tablosu değişmez)
| Anahtar | Etki | Kaynak |
|---|---|---|
| `x_fast` 0/1 | FastRR (önbellekli kenar maliyeti, geometrik blink atlaması) yerine RRState; dağılım eşdeğeri, rastgele sayılar farklı. Daha önce yalnız ortam değişkeni `VRP_SISR_FAST=1` ile seçiliyordu (o hâlâ çalışır) | design-brief sisr v2 madde 2 |
| `x_init` 0/1 | 1: her müşteri kendi en yakın deposunda tek rota ile başla (SISRs). Sıcaklık ölçeği yine verilen / savings çözümünün ortalama kenarından alınır, yoksa sıcaklıklar tek müşterili çözümün (çok büyük) ortalama kenarına göre ölçeklenirdi. Ortak başlangıç çözümü bu anahtarla yok sayılır | design-brief madde 3 (isteğe bağlı) |
| `x_rorder` 0/1 | 1: recreate'te her müşteri için rotalar taze rastgele sırada taranır (eşitlik rastgele bozulur); SISRs raporu bunu söylüyor, bizim kod rota indeks sırasıyla tarıyordu. **Tasarım listesinde olmayan, kağıda sadakat için eklenen anahtar; yazarın onayı gerekir (kapalı kalır)** | design-brief 1.2 |
Hiçbiri kapalıyken rastgele sayı çekilmez, davranış değişmez. Değerler 0 / 1 dışındaysa hata.

## Testler (sandbox, g++ 13.3, Release, 2 vCPU)
* Birim: 23 test geçti, 0 kaldı (21 eski + 2 yeni): `sisr_v2_design_switches` (açık sıfırlar = varsayılan; 8 birleşim x CVRP ve 3 depolu süre sınırlı MDVRP: uygun, belirleyici, raporlanan maliyet = çözümün maliyeti; tek müşterili başlangıç maliyeti = en yakın depoya gidiş-dönüş toplamı) ve `fast_ruin_and_recreate_equals_the_reference_with_random_route_order` (RRState ve FastRR aynı rota permütasyonuyla 4 örnekte 300 adım: 0 fark).
* **Özdeşlik:** 4 örnek (X-n101-k25, X-n153-k22, p01, p07) x 2 tohum x 500 iterasyon: eski ikili, yeni ikili (varsayılan) ve yeni ikili (`x_fast=0 x_init=0 x_rorder=0` açık): çözüm dosyası ve (iterasyon, maliyet) izi 16 / 16 özdeş.

## Ön ölçüm (ablasyon DEĞİL: iterasyon-eşleşik, 400.000 iterasyon, 5 tohum, X-n153-k22 ve X-n261-k13, varsayılan ve `--tuned` parametreler)
* **Hız (asıl bilgi):** `x_fast` iterasyon başına süreyi 1,7-2,1 kat düşürüyor (X-n153 varsayılan 2,68 -> 1,58 s; X-n261 2,56 -> 1,23 s; ayarlı parametrelerle 4,61 -> 2,62 s ve 3,66 -> 2,03 s). Sabit zaman bütçesinde bu yaklaşık aynı oranda daha çok iterasyon demek.
* `x_rorder` pahalı: +%40-75 süre (2,68 -> 3,95 s; hızlı yolla 1,58 -> 2,77 s). Rastgele permütasyonun RNG maliyeti ekleme taramasıyla aynı mertebede. `x_init` süreyi yaklaşık %5 artırıyor.
* **Kalite:** 8 birleşim arasındaki ortalama boşluk farkları (X-n153: %0,23-0,66; X-n261: %0,81-1,61) 5 tohumla gürültü düzeyinde; hiçbir etki iddia edilmez. Eşit zaman ve 10 tohumlu ablasyon gerekir.

## Sonraki adım için maliyet (koşu yok, onay gerekir)
15 X eğitim örneği (toplam n = 3.568), 10 tohum, F = 268: 26,6 çekirdek-saat varyant başına (plan-v3 / v3-design-consult ile aynı hesap), pilotlar +%40'a kadar. Önerilen varyantlar: V0 (şimdiki ayarlı sisr), +x_fast, +x_fast +x_init, +x_fast +x_rorder, yayımlanan parametreler (c̄ 10, L_max 10, α 0,01, β 0,01, T0/Tf = 100) +x_fast: **5 varyant = 133 çekirdek-saat** (32 yuvada >= 4 sa 10 dk). x_fast sabit zamanda iterasyon sayısını değiştirdiği için ayarlı değerlerin geçerliliği belirsiz: gerekirse plan-v3'e göre ayrıca irace (E = 2000, F_tune = 24, aynı eğitim kümesi; yaklaşık 24 çekirdek-saat).

## Açık
* iter64'ün v2b hattı (`df8796e8...`) ile üst üste uygulama: dosya yüklenince.
* `x_rorder` ve irace kararı: yazarın görüşü.
* Tarayıcı Solver'a taşıma: yok (C++ only bu anahtarlar).

## Yama metni (`git apply` ile uygulanır)
```diff
diff --git a/cpp/apps/experiments.cpp b/cpp/apps/experiments.cpp
index 56f9fff..4e6385f 100644
--- a/cpp/apps/experiments.cpp
+++ b/cpp/apps/experiments.cpp
@@ -368,6 +368,10 @@ Result runAny(const std::string& id, const Instance& inst, int iters, unsigned l
         for (const auto& kv : paramsFor(id)) {
             if (kv.first == "cbar") o.cbar = kv.second; else if (kv.first == "lmax") o.lmax = (int)std::lround(kv.second); else if (kv.first == "alpha") o.alpha = kv.second;
             else if (kv.first == "blink") o.blink = kv.second; else if (kv.first == "t0") o.t0Factor = kv.second; else if (kv.first == "tf") o.tfFactor = kv.second;
+            else if (kv.first == "x_fast" || kv.first == "x_init" || kv.first == "x_rorder") {      // sisr v2 design switches (ablation), not tuned
+                if (kv.second != 0 && kv.second != 1) throw std::runtime_error("sisr parameter " + kv.first + " must be 0 or 1");
+                (kv.first == "x_fast" ? o.fast : kv.first == "x_init" ? o.singletonStart : o.randomRouteOrder) = kv.second == 1;
+            }
             else throw std::runtime_error("method sisr has no parameter " + kv.first);
         }
         return sisr(inst, o);
diff --git a/cpp/include/vrplearn/metaheuristics.hpp b/cpp/include/vrplearn/metaheuristics.hpp
index 90200a4..0c4ed5c 100644
--- a/cpp/include/vrplearn/metaheuristics.hpp
+++ b/cpp/include/vrplearn/metaheuristics.hpp
@@ -22,8 +22,8 @@ public:
     Solution toSolution() const;
     // Remove adjacent strings (Christiaens & Vanden Berghe); returns the removed customers.
     std::vector<int> ruin(PyRandom& rng, double cbar = 10.0, int lmax = 10, double alpha = 0.01);
-    // Greedy insertion with random blinks; `removed` is reordered in place.
-    void recreate(std::vector<int>& removed, PyRandom& rng, double blink = 0.01);
+    // Greedy insertion with random blinks; `removed` is reordered in place.  randomRouteOrder: scan the routes in a random order for every customer.
+    void recreate(std::vector<int>& removed, PyRandom& rng, double blink = 0.01, bool randomRouteOrder = false);
 
     std::vector<std::vector<int>> routes;
     std::vector<int> depots;
@@ -68,11 +68,15 @@ struct SisrOptions {
     double lamFleet = 1e6;
     const Solution* init = nullptr;             // default: savings
     LSContext* ctx = nullptr;                   // default: built internally (k = 20)
+    // sisr v2 design switches (--param x_fast / x_init / x_rorder in the experiment driver); all off = the program of the earlier studies.
+    bool fast = false;                          // x_fast = 1: FastRR (cached edge costs, geometric blink skipping); same distribution of results, other random numbers
+    bool singletonStart = false;                // x_init = 1: start from one route per customer as in Christiaens and Vanden Berghe (temperatures still follow the `init` / savings solution)
+    bool randomRouteOrder = false;              // x_rorder = 1: the routes are scanned in a fresh random order for every inserted customer (ties are broken at random)
 };
 Result sisr(const Instance& inst, const SisrOptions& opt = SisrOptions());
 // Test hook: runs `steps` ruin-and-recreate steps (blink = 0) on RRState and on the faster FastRR with the same random numbers for the ruin and
 // returns the number of steps in which the removed customers, the routes or the cost differ (0 = identical).  `msg` receives the first difference.
-int fastRRSelfCheck(const Instance& inst, int steps, unsigned long long seed, std::string* msg = nullptr);
+int fastRRSelfCheck(const Instance& inst, int steps, unsigned long long seed, std::string* msg = nullptr, bool randomRouteOrder = false);
 
 struct IlsOptions {
     int iters = 500;
diff --git a/cpp/src/metaheuristics.cpp b/cpp/src/metaheuristics.cpp
index c4227a6..20dfce9 100644
--- a/cpp/src/metaheuristics.cpp
+++ b/cpp/src/metaheuristics.cpp
@@ -6,6 +6,7 @@
 #include <cstdio>
 #include <cstdlib>
 #include <memory>
+#include <numeric>
 
 #include "vrplearn/construct.hpp"
 
@@ -18,6 +19,19 @@ double now() {
     using namespace std::chrono;
     return duration<double>(steady_clock::now().time_since_epoch()).count();
 }
+
+// One route per customer, each at its nearest depot (the SISRs start; x_init = 1).  It may use more vehicles than a depot owns: the
+// fleet penalty of sisr (lamFleet per excess vehicle) removes the excess, as in the fleet-minimisation phase of the original method.
+Solution singletonSolution(const Instance& inst) {
+    Solution s;
+    for (int c = 0; c < inst.n; c++) {
+        int d = 0;
+        for (int x = 1; x < inst.t; x++) if (inst.d(c, inst.n + x) < inst.d(c, inst.n + d)) d = x;
+        s.routes.push_back({c});
+        s.depots.push_back(d);
+    }
+    return s;
+}
 }  // namespace
 
 // ---------------------------------------------------------------------------------------------
@@ -140,7 +154,7 @@ std::vector<int> RRState::ruin(PyRandom& rng, double cbar, int lmax, double alph
     return removed;
 }
 
-void RRState::recreate(std::vector<int>& removed, PyRandom& rng, double blink) {
+void RRState::recreate(std::vector<int>& removed, PyRandom& rng, double blink, bool randomRouteOrder) {
     const Instance& I = ctx_->inst;
     const int n = n_;
     int mode = rng.choice({4, 4, 2, 1});                             // random, demand, far, close
@@ -154,10 +168,13 @@ void RRState::recreate(std::vector<int>& removed, PyRandom& rng, double blink) {
     else if (mode == 2) std::stable_sort(removed.begin(), removed.end(), [&](int a, int b) { return -nd(a) < -nd(b); });
     else std::stable_sort(removed.begin(), removed.end(), [&](int a, int b) { return nd(a) < nd(b); });
 
+    std::vector<int> order;                                          // randomRouteOrder only
     for (int c : removed) {
         int bestR = -1, bestP = -1;
         double bd = INF;
-        for (size_t r = 0; r < routes.size(); r++) {
+        if (randomRouteOrder) { order.resize(routes.size()); std::iota(order.begin(), order.end(), 0); rng.shuffle(order); }
+        for (size_t rk = 0; rk < routes.size(); rk++) {
+            const size_t r = randomRouteOrder ? (size_t)order[rk] : rk;
             const std::vector<int>& nodes = routes[r];
             if (nodes.empty()) continue;
             int d = depots[r];
@@ -237,7 +254,7 @@ public:
         return s;
     }
     std::vector<int> ruin(PyRandom& rng, double cbar, int lmax, double alpha);
-    void recreate(std::vector<int>& removed, PyRandom& rng, double blink);
+    void recreate(std::vector<int>& removed, PyRandom& rng, double blink, bool randomRouteOrder = false);
 
     std::vector<std::vector<int>> routes;
     std::vector<std::vector<double>> ec;
@@ -353,7 +370,7 @@ std::vector<int> FastRR::ruin(PyRandom& rng, double cbar, int lmax, double alpha
     return removed;
 }
 
-void FastRR::recreate(std::vector<int>& removed, PyRandom& rng, double blink) {
+void FastRR::recreate(std::vector<int>& removed, PyRandom& rng, double blink, bool randomRouteOrder) {
     const Instance& I = ctx_->inst;
     const int n = n_;
     int mode = rng.choice({4, 4, 2, 1});
@@ -376,12 +393,15 @@ void FastRR::recreate(std::vector<int>& removed, PyRandom& rng, double blink) {
     };
     long gap = doBlink ? drawGap() : (long)4e18;
 
+    std::vector<int> order;                                          // randomRouteOrder only
     for (int c : removed) {
         const double* dc = I.row(c);
         const double dem = I.demand[c], svc = I.service[c];
         int bestR = -1, bestP = -1;
         double bd = INF;
-        for (size_t r = 0; r < routes.size(); r++) {
+        if (randomRouteOrder) { order.resize(routes.size()); std::iota(order.begin(), order.end(), 0); rng.shuffle(order); }
+        for (size_t rk = 0; rk < routes.size(); rk++) {
+            const size_t r = randomRouteOrder ? (size_t)order[rk] : rk;
             const std::vector<int>& nodes = routes[r];
             if (nodes.empty()) continue;
             const int d = depots[r];
@@ -443,11 +463,12 @@ Result sisrFast(const Instance& inst, const SisrOptions& o) {
     if (!ctx) { own = std::make_unique<LSContext>(inst, 20); ctx = own.get(); }
     ctx->ensureAdjacency();
     PyRandom rng(o.seed);
-    Solution initSol = o.init ? *o.init : savingsMd(inst);
+    Solution refSol = o.init ? *o.init : savingsMd(inst);                 // temperature scale (and the start unless x_init = 1)
+    Solution initSol = o.singletonStart ? singletonSolution(inst) : refSol;
     FastRR cur(*ctx, initSol);
     FastRR best = cur;
     FastRR cand = cur;
-    const double avg = initSol.cost(inst) / std::max(1, inst.n + initSol.nRoutes());
+    const double avg = refSol.cost(inst) / std::max(1, inst.n + refSol.nRoutes());
     const double T0 = o.t0Factor * avg, Tf = o.tfFactor * avg;
     const double cool = std::pow(Tf / T0, 1.0 / std::max(1, o.iters));
     double T = T0;
@@ -466,7 +487,7 @@ Result sisrFast(const Instance& inst, const SisrOptions& o) {
         if (prof) { t2 = now(); tCopy += t2 - t1; t1 = t2; }
         std::vector<int> removed = cand.ruin(rng, o.cbar, o.lmax, o.alpha);
         if (prof) { t2 = now(); tRuin += t2 - t1; t1 = t2; }
-        cand.recreate(removed, rng, o.blink);
+        cand.recreate(removed, rng, o.blink, o.randomRouteOrder);
         if (prof) { t2 = now(); tRec += t2 - t1; }
         double obj = cand.cost + pen(cand);
         if (obj < curObj - T * std::log(1.0 - rng.random())) {
@@ -501,16 +522,17 @@ double avgEdge(const Instance& inst, const Solution& sol) {
 }  // namespace
 
 Result sisr(const Instance& inst, const SisrOptions& o) {
-    { static const bool fast = std::getenv("VRP_SISR_FAST") != nullptr; if (fast) return sisrFast(inst, o); }
+    { static const bool fast = std::getenv("VRP_SISR_FAST") != nullptr; if (fast || o.fast) return sisrFast(inst, o); }
     std::unique_ptr<LSContext> own;
     LSContext* ctx = o.ctx;
     if (!ctx) { own = std::make_unique<LSContext>(inst, 20); ctx = own.get(); }
     ctx->ensureAdjacency();
     PyRandom rng(o.seed);
-    Solution initSol = o.init ? *o.init : savingsMd(inst);
+    Solution refSol = o.init ? *o.init : savingsMd(inst);                 // temperature scale (and the start unless x_init = 1)
+    Solution initSol = o.singletonStart ? singletonSolution(inst) : refSol;
     RRState cur(*ctx, initSol);
     RRState best = cur;
-    const double avg = avgEdge(inst, initSol);
+    const double avg = avgEdge(inst, refSol);
     const double T0 = o.t0Factor * avg, Tf = o.tfFactor * avg;
     const double cool = std::pow(Tf / T0, 1.0 / std::max(1, o.iters));
     double T = T0;
@@ -524,7 +546,7 @@ Result sisr(const Instance& inst, const SisrOptions& o) {
     for (it = 1; it <= o.iters && !res.reachedTarget; it++) {
         RRState cand = cur;
         std::vector<int> removed = cand.ruin(rng, o.cbar, o.lmax, o.alpha);
-        cand.recreate(removed, rng, o.blink);
+        cand.recreate(removed, rng, o.blink, o.randomRouteOrder);
         double obj = cand.cost + pen(cand);
         if (obj < curObj - T * std::log(1.0 - rng.random())) {
             cur = std::move(cand);
@@ -547,7 +569,7 @@ Result sisr(const Instance& inst, const SisrOptions& o) {
     return res;
 }
 
-int fastRRSelfCheck(const Instance& inst, int steps, unsigned long long seed, std::string* msg) {
+int fastRRSelfCheck(const Instance& inst, int steps, unsigned long long seed, std::string* msg, bool randomRouteOrder) {
     LSContext ctx(inst, 20);
     ctx.ensureAdjacency();
     Solution init = savingsMd(inst);
@@ -562,8 +584,8 @@ int fastRRSelfCheck(const Instance& inst, int steps, unsigned long long seed, st
         std::string why;
         if (xa != xb) why = "removed customers differ";
         else if (a.routes != b.routes || a.depots != b.depots) why = "routes after the ruin differ";
-        a.recreate(xa, ra, 0.0);
-        b.recreate(xb, rb, 0.0);
+        a.recreate(xa, ra, 0.0, randomRouteOrder);
+        b.recreate(xb, rb, 0.0, randomRouteOrder);
         if (why.empty() && (a.routes != b.routes || a.depots != b.depots)) why = "routes after the recreate differ";
         if (why.empty() && std::fabs(a.cost - b.cost) > 1e-6 * std::max(1.0, std::fabs(a.cost))) why = "cost differs";
         if (why.empty()) {                                           // the edge cache must equal the matrix
diff --git a/cpp/tests/test_methods.cpp b/cpp/tests/test_methods.cpp
index 8c5ea85..dd7df22 100644
--- a/cpp/tests/test_methods.cpp
+++ b/cpp/tests/test_methods.cpp
@@ -409,6 +409,42 @@ TEST(fast_ruin_and_recreate_equals_the_reference_without_blink) {
     }
 }
 
+TEST(fast_ruin_and_recreate_equals_the_reference_with_random_route_order) {
+    // x_rorder: both implementations draw the same permutation per customer and break ties the same way
+    struct Case { int n, t; unsigned long long seed; double avgRoute, maxDur; };
+    for (const Case& c : {Case{60, 1, 3, 6, INF}, Case{120, 1, 5, 8, INF}, Case{90, 3, 7, 5, INF}, Case{70, 2, 9, 4, 400.0}}) {
+        Instance inst = generate(gen(c.n, c.t, c.seed, c.avgRoute, c.maxDur));
+        std::string msg;
+        const int bad = fastRRSelfCheck(inst, 300, 23, &msg, true);
+        CHECK_MSG(bad == 0, "n=" << c.n << " t=" << c.t << ": " << bad << " differing steps; first: " << msg);
+    }
+}
+
+TEST(sisr_v2_design_switches) {
+    const Instance a = generate(gen(70, 1, 21)), b = generate(gen(60, 3, 22, 6, 1500));
+    for (const Instance* inst : {&a, &b}) {
+        SisrOptions base; base.iters = 3000; base.seed = 5;
+        const Result r0 = sisr(*inst, base);
+        SisrOptions z = base; z.fast = false; z.singletonStart = false; z.randomRouteOrder = false;
+        CHECK_MSG(sisr(*inst, z).cost == r0.cost, "explicit zeros change sisr");
+        for (int f = 0; f <= 1; f++)
+            for (int i = 0; i <= 1; i++)
+                for (int o = 0; o <= 1; o++) {
+                    SisrOptions e = base; e.fast = f; e.singletonStart = i; e.randomRouteOrder = o;
+                    const Result r = sisr(*inst, e);
+                    CHECK_MSG(r.best.violations(*inst).empty(), "x_fast=" << f << " x_init=" << i << " x_rorder=" << o);
+                    CHECK_MSG(std::fabs(r.cost - r.best.cost(*inst)) < 1e-6, "reported cost differs from the solution");
+                    CHECK(r.cost == sisr(*inst, e).cost);               // deterministic
+                }
+        // the singleton start is one route per customer at the nearest depot
+        SisrOptions s = base; s.iters = 1; s.singletonStart = true;
+        const Result rs = sisr(*inst, s);
+        double expect = 0;
+        for (int c = 0; c < inst->n; c++) { double m = INF; for (int d = 0; d < inst->t; d++) m = std::min(m, inst->d(c, inst->n + d)); expect += 2 * m; }
+        CHECK_MSG(std::fabs(rs.history.front().cost - expect) < 1e-6, "start cost " << rs.history.front().cost << " != " << expect);
+    }
+}
+
 TEST(fast_pair_evaluation_is_bit_identical_to_the_reference) {
     // bestPairFast shares prefixes between candidates but must perform the same floating-point operations as bestPair: every candidate
     // pair (u, v) of random, infeasible and local-search states gives the same best move bit for bit, in hard and in soft mode.
```
