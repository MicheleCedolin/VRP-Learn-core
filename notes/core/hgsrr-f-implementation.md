# hgsrr-f (yan hat, etap 2): ga-f eğitimine ruin-and-recreate, anahtarlar kodlandı ve sandbox'ta test edildi (1 Aralık 2026)

Durum: **kod yazıldı, sandbox'ta test edildi; kümeye hiçbir şey gönderilmedi, ablasyon yapılmadı** (onay bekliyor). Kapalıyken ga-f eski programla bayt bayt aynı. Karar: yazar 1 Aralık 15:02 "hepsini etap etap yap". Yöntem kimliği ayrı bir `hgsrr-f` değil, ga-f'nin `x_rr*` anahtarları (irace tablosu ve 68 parametre değişmez); ablasyondan sonra istenirse ayrı yöntem olarak terfi ettirilir.

Yama: `hgsrr_f_switches.patch`, **sisr v2 yamasından SONRA** uygulanır (`d21519f` + `sisr_v2_switches.patch` + bu; 262 satır, 5 dosya, +146 / -6, sha256 `b7eb93d79f1dcb9cb91cb8593e74a3693c6c279d25b2ed4db54a9493667d6dfb`). Yığın üzerinde `git apply --check` temiz. iter64 (orijinal `369bf5ee...`) ile üst üste uygulama sınandı: `hgsrr_f_on_iter64.patch` (sıra ve sha'lar `side-branches-status-20261201.md`); v2b hattı (`df8796e8...`) ve V3 ile sınanmadı (dosyalar bu oturumda yok).

## Makaleden öğrenilen (Simensen, Hasle, Stålhane 2022, J Heuristics 28:653-697, açık erişim PDF; okuma web aracının özetiyle yapıldı, tam metin sayfa sayfa okunmadı, sayılar atıftan önce PDF'den doğrulanmalı)
* R&R, yerel aramadan sonra eğitilen yavruya uygulanır; **en iyi bulunan çözüm** döndürülür; sıcaklık T0'dan Tf = 1'e üstel; **T0 örnek ölçeğine göre ayarlanmaz** (mutlak 10); γ = 1, T0 = 10 normal eğitim.
* **Elit eğitim: tek bir birey**, başlangıç popülasyonunda rastgele dev turdan, split sonrası yoğun R&R ile (T0E = 50; γE = 10.000 en iyi ortalama boşluk, 100.000 en iyi son boşluk, 16 saatlik koşuda 1.000.000). **N_E = 4 elit eğitilen birey sayısı değil**, uygunluk fonksiyonundaki elit birey sayısıdır (önceki tasarım notundaki "N_E = 4 en iyi" yorumu düzeltilir).
* Önerilen yapılandırma: M3 çıkarılmış, R&R γ = 1 / T0 = 10, elit eğitim bir birey, HGS varsayılanları (µ 25, µI 100, λ 40, granülerlik 20, ξREF 0,2, NC 5, N_E 4, N_IT 20.000), SISR varsayılanları (c 10, L_MAX 10, α 0,01, β 0,01, Tf 1). Gelecek çalışma: ayrı liste yok; filo azaltma mekanizması bilerek dışarıda. Kod / veri bağlantısı yok (Rust 1.49 uygulaması).
* R&R'nin her bireye mi, yalnız uygun olanlara mı uygulandığı ve onarım adımının ardından gelip gelmediği özette belirtilmiyor.
* M3 = iki müşterilik dizinin yer değiştirmesi (relocate); bizim yerel aramada ayrı bir kapatma anahtarı yok (relocate tek operatör, `relocLen = 2` ile). **M3 çıkarma bu yamada YOK**; ayrı bir operatör bölme işi ve yazarın onayı gerekir.

## Ne eklendi (yalnız ga-f, `--param x_...`, `methodParams` dışında)
| Anahtar | Etki |
|---|---|
| `x_rr` G | yerel aramadan sonra her **uygun** eğitilmiş bireye round(G x n) R&R adımı (SISRs hamleleri, SA kabulü, en iyi tutulur). 0 = kapalı; makale G = 1 |
| `x_rrt0`, `x_rrtf` | R&R sıcaklığı, başlangıç çözümün ortalama kenarının katı (varsayılan 0,045 / 0,0045) |
| `x_rre` GE | elit eğitim: ilk rastgele birey round(GE x n) adım alır, `x_rrt0e` (varsayılan 0,225) sıcaklığından başlar; 0 = kapalı |
| `x_rrabs` 1 | sıcaklıklar mutlak (makale birimleri, varsayılanlar 10 / 1 / 50) |
Seçimler, makalede belirtilmeyenler (yazarın onayı gerekir): uygun olmayan bireye R&R yok (RRState sert kapasiteyi korur), onarım eğitimi uygun birey üretirse ardından R&R uygulanır; elit birey yalnız ilk başlangıç popülasyonunda (yeniden başlatmalarda tekrarlanmaz); R&R `ruin/recreate` parametreleri sabit c 10, L_max 10, α 0,01, β 0,01 (anahtar yok); FastRR kullanılır (sisr v2'deki dağılım-eşdeğer hızlı yol); zaman sınırı R&R içinde de denetlenir.
**Sıcaklık ölçeği uyarısı:** makale mutlak 10 / 1 kullanıyor. Göreli varsayılan (0,045 x ortalama kenar) 222 ortalama kenarlı örnek için 10'a denk; ölçtüğüm iki örnekte ortalama kenar X-n153-k22 için yaklaşık 121, X-n261-k13 için yaklaşık 97, yani göreli ayar bu örneklerde makaleden 1,8-2,3 kat daha soğuk. `x_rrabs=1` makaleye sadık X-örneği ayarını verir; aileler arası karşılaştırma için göreli kalır (sisr'deki mevcut uygulamayla tutarlı). Hangisinin kullanılacağı yazarın kararı.

## Testler (sandbox, g++ 13.3, Release, 2 vCPU)
* Birim: 25 test geçti, 0 kaldı: `rr_search_keeps_feasibility_never_worsens_and_respects_the_time_limit` (CVRP ve 3 depolu süre sınırlı MDVRP: uygun, başlangıçtan kötü değil, belirleyici, sıfır adım = başlangıç, 4e9 adımlık istek 0,3 s sınırında bırakılıyor) ve `ga_f_rr_switches_hgsrr_f` (ayarlanamaz, açık sıfırlar = varsayılan, 4 birleşim uygun ve belirleyici, negatif ve ters sıcaklık reddedilir, elit eğitim zaman sınırına uyar, `x_rrabs`, başka yöntemlerde reddedilir).
* Özdeşlik: 4 örnek x 2 tohum x 600 iterasyon (eski ikili, yeni varsayılan, yeni `x_rr=0 x_rre=0`): çözüm ve (iterasyon, maliyet) izi 16 / 16 özdeş; yamanın son sürümünden sonra 3 örnek ayrıca yeniden doğrulandı.

## Duman testi (ablasyon DEĞİL: 15 s, HGS parametreleri + V2 anahtarları taban, 4 tohum, `bench --pilot 3`, X-n153-k22 ve X-n261-k13)
| varyant | X-n153 ortalama boşluk | X-n261 ortalama boşluk | gerçekleşen / planlanan süre |
|---|---|---|---|
| taban (V2) | %0,324 | %0,606 | 1,00 |
| + `x_rr=1` | %0,051 | %0,556 | 0,97 |
| + `x_rr=1 x_rre=10000` | %0,124 | %1,104 | **0,41-0,60 (pilot yakınsamadı)** |
Yön makaleyle uyumlu (x_rr eşit zamanda iyi görünüyor) ama 4 tohum, tek bütçe ve iki örnekle kanıt değil. Elit satırı yorumlanmaz: 15 s bütçede elit eğitim (n = 152'de yaklaşık 6 s) bütçenin yarısını yiyor ve sabit maliyet olduğu için iterasyon-ölçekleyen pilot 3 koşuda yakınsamadı. Gerçek bütçede (2,68 n s, n = 152 için yaklaşık 400 s) pay yaklaşık %1,5; yine de elit eğitimli varyantlarda pilot sayısı artırılmalı ya da elit maliyeti ayrıca ölçülmeli (`--pilot` 5).

## Sonraki adım için maliyet (koşu yok, onay gerekir)
15 X eğitim örneği, 10 tohum, F = 268: 26,6 çekirdek-saat varyant başına; yeni varyantlar: V2 taban (V3 olmadan), +x_rr, +x_rr +x_rre 10.000, +x_rr +x_rre 100.000 = **4 varyant, 106 çekirdek-saat** (32 yuvada >= 3 sa 19 dk; pilot +%40'a kadar, elitli varyantlarda daha fazla). Gerekirse hgsrr-f için plan-v3'e göre ayrı irace (E = 2000, F_tune = 24, yaklaşık 24 çekirdek-saat).

## Açık
* R&R'nin uygun olmayan bireylere uygulanması, elit eğitimin yeniden başlatmalarda tekrarı, sıcaklık ölçeği (göreli / mutlak): yazarın kararı.
* M3 çıkarma: ayrı iş (yerel aramada operatör bölme).
* V3 (ga-f HGS tarzı LS) ile birleşim: V3 yaması bu oturumda yok.

## Yama metni (`sisr_v2_switches.patch`'ten sonra `git apply` ile uygulanır)
```diff
diff --git a/cpp/include/vrplearn/metaheuristics.hpp b/cpp/include/vrplearn/metaheuristics.hpp
index 0c4ed5c..2833eee 100644
--- a/cpp/include/vrplearn/metaheuristics.hpp
+++ b/cpp/include/vrplearn/metaheuristics.hpp
@@ -78,6 +78,20 @@ Result sisr(const Instance& inst, const SisrOptions& opt = SisrOptions());
 // returns the number of steps in which the removed customers, the routes or the cost differ (0 = identical).  `msg` receives the first difference.
 int fastRRSelfCheck(const Instance& inst, int steps, unsigned long long seed, std::string* msg = nullptr, bool randomRouteOrder = false);
 
+// Ruin-and-recreate search (SISRs moves, simulated-annealing acceptance) from `start`, as used inside the education of HGSRR
+// (Simensen, Hasle and Stalhane 2022): `steps` moves, temperature falling geometrically from t0 to tf (absolute cost units),
+// returns the best solution found (cost + lamFleet x fleet surplus).  Uses FastRR; ctx.ensureAdjacency() must have been called.
+// timeLimit > 0: stop after that many seconds (the best solution so far is returned).  steps <= 0 returns the start.
+struct RRSearchOptions {
+    double cbar = 10.0;
+    int lmax = 10;
+    double alpha = 0.01;
+    double blink = 0.01;
+    double lamFleet = 1e6;
+};
+Solution rrSearch(const LSContext& ctx, const Solution& start, long long steps, double t0, double tf, PyRandom& rng, double timeLimit = 0,
+                  const RRSearchOptions& opt = RRSearchOptions());
+
 struct IlsOptions {
     int iters = 500;
     unsigned long long seed = 0;
diff --git a/cpp/src/metaheuristics.cpp b/cpp/src/metaheuristics.cpp
index 20dfce9..6062abe 100644
--- a/cpp/src/metaheuristics.cpp
+++ b/cpp/src/metaheuristics.cpp
@@ -7,6 +7,7 @@
 #include <cstdlib>
 #include <memory>
 #include <numeric>
+#include <stdexcept>
 
 #include "vrplearn/construct.hpp"
 
@@ -569,6 +570,33 @@ Result sisr(const Instance& inst, const SisrOptions& o) {
     return res;
 }
 
+Solution rrSearch(const LSContext& ctx, const Solution& start, long long steps, double t0, double tf, PyRandom& rng, double timeLimit, const RRSearchOptions& o) {
+    if (ctx.adj.empty()) throw std::runtime_error("rrSearch: LSContext::ensureAdjacency() has not been called");
+    FastRR cur(ctx, start);
+    if (steps <= 0) return cur.toSolution();
+    FastRR best = cur;
+    FastRR cand = cur;
+    const double cool = (t0 > 0 && tf > 0) ? std::pow(tf / t0, 1.0 / (double)steps) : 1.0;
+    double T = t0 > 0 ? t0 : 0.0;
+    auto pen = [&](const FastRR& s) { return o.lamFleet * s.fleetExcess(); };
+    double curObj = cur.cost + pen(cur), bestObj = curObj;
+    const double tStart = now();
+    for (long long k = 1; k <= steps; k++) {
+        cand = cur;
+        std::vector<int> removed = cand.ruin(rng, o.cbar, o.lmax, o.alpha);
+        cand.recreate(removed, rng, o.blink);
+        const double obj = cand.cost + pen(cand);
+        if (obj < curObj - T * std::log(1.0 - rng.random())) {
+            std::swap(cur, cand);
+            curObj = obj;
+            if (obj < bestObj - EPS) { best = cur; bestObj = obj; }
+        }
+        T *= cool;
+        if (timeLimit > 0 && (k & 255) == 0 && now() - tStart > timeLimit) break;
+    }
+    return best.toSolution();
+}
+
 int fastRRSelfCheck(const Instance& inst, int steps, unsigned long long seed, std::string* msg, bool randomRouteOrder) {
     LSContext ctx(inst, 20);
     ctx.ensureAdjacency();
diff --git a/cpp/src/methods.cpp b/cpp/src/methods.cpp
index 411780f..a61fea2 100644
--- a/cpp/src/methods.cpp
+++ b/cpp/src/methods.cpp
@@ -1808,7 +1808,7 @@ static Result runMethodImpl(const std::string& id, const Instance& inst, const M
 // Design switches for ablation: --param x_NAME=VALUE. They are not in methodParams, so irace never tunes them.
 bool designOptionKnown(const std::string& id, const std::string& name) {
     static const std::map<std::string, std::vector<std::string>> opts = {
-        {"ga-f", {"x_divmode", "x_split", "x_splitload", "x_ox", "x_peninit"}},
+        {"ga-f", {"x_divmode", "x_split", "x_splitload", "x_ox", "x_peninit", "x_rr", "x_rrt0", "x_rrtf", "x_rre", "x_rrt0e", "x_rrabs"}},
     };
     auto f = opts.find(id);
     return f != opts.end() && std::find(f->second.begin(), f->second.end(), name) != f->second.end();
@@ -1839,6 +1839,7 @@ static Result runMethodImpl(const std::string& id, const Instance& inst, const M
     LSContext* ctx = o.ctx;
     if (!ctx) { own = std::make_unique<LSContext>(inst, o.k); ctx = own.get(); }
     const Solution init = o.init ? o.init->nonEmpty() : savingsMd(inst);
+    if (id == "ga-f" && (par(o, "x_rr", 0) > 0 || par(o, "x_rre", 0) > 0)) ctx->ensureAdjacency();       // hgsrr-f: string removal needs the adjacency lists
     if (id == "tabu-f") return runTabuFull(inst, o, *ctx, init);
     if (id == "alns-f") return runAlnsFull(inst, o, *ctx, init);
     if (id == "ga-f") return runGaFull(inst, o, *ctx, init);
diff --git a/cpp/src/methods_full.inc b/cpp/src/methods_full.inc
index e3b3d8a..c2dd07c 100644
--- a/cpp/src/methods_full.inc
+++ b/cpp/src/methods_full.inc
@@ -565,6 +565,25 @@ Result runGaFull(const Instance& I, const MethodOptions& o, const LSContext& ctx
     const int divMode = ipar(o, "x_divmode", 0), useSplitPen = ipar(o, "x_split", 0), useOxCirc = ipar(o, "x_ox", 0), penInit = ipar(o, "x_peninit", 0);
     const double splitLoad = par(o, "x_splitload", 1.5);
     const double arc = std::max(init.cost(I), 1e-9) / (I.n + std::max(1, init.nRoutes()));
+    // ---- hgsrr-f: ruin-and-recreate inside the education (Simensen, Hasle and Stalhane 2022; all off by default)
+    //   x_rr G      after the local search every FEASIBLE educated individual gets round(G x n) ruin-and-recreate steps (SISRs moves,
+    //               simulated annealing, the best solution found is kept); G = 0: off (HGSRR: G = 1);
+    //   x_rrt0, x_rrtf   start and final temperature of that search in units of the average edge of the start solution
+    //               (HGSRR: T0 = 10 and Tf = 1 on the X instances, whose average edge is about 220: 0.045 and 0.0045);
+    //   x_rre GE    elite education: ONE individual, the first random one of the initial population, gets round(GE x n) steps from
+    //               x_rrt0e (HGSRR: GE = 10000 or 100000, T0E = 50, i.e. 0.225); 0: off.
+    //   Not stated in the paper and chosen here: infeasible individuals get no R&R (RRState keeps the hard capacity); the repair
+    //   education of an infeasible offspring is followed by R&R when it becomes feasible.
+    //   x_rrabs 1   the temperatures are absolute (paper units, defaults 10 / 1 / 50) instead of relative to the average edge: faithful to the
+    //               paper on the X instances (coordinates 0-1000), but not comparable across instance families (average edges of the X instances
+    //               range from about 100 to 220, so 10 is 0.045-0.1 of an average edge).
+    const bool rrAbs = ipar(o, "x_rrabs", 0) == 1;
+    const double rrScale = rrAbs ? 1.0 : arc;
+    const double rrGamma = par(o, "x_rr", 0), rrT0 = par(o, "x_rrt0", rrAbs ? 10.0 : 0.045), rrTf = par(o, "x_rrtf", rrAbs ? 1.0 : 0.0045), rrGammaE = par(o, "x_rre", 0),
+                 rrT0E = par(o, "x_rrt0e", rrAbs ? 50.0 : 0.225);
+    if (rrGamma < 0 || rrGammaE < 0) throw std::runtime_error("ga-f: x_rr and x_rre must not be negative");
+    if ((rrGamma > 0 && !(rrTf > 0 && rrT0 >= rrTf)) || (rrGammaE > 0 && !(rrTf > 0 && rrT0E >= rrTf))) throw std::runtime_error("ga-f: the R&R temperatures need x_rrt0 (x_rrt0e) >= x_rrtf > 0");
+    bool eliteRan = false;
     double penQ0 = arc / std::max(I.totalDemand() / I.n, 1e-9), penQlo = penQ0 * 1e-2, penQhi = penQ0 * 1e4;
     if (penInit == 1) {
         double maxDist = 0, maxDem = 0;
@@ -583,7 +602,17 @@ Result runGaFull(const Instance& I, const MethodOptions& o, const LSContext& ctx
     HPop F, X;                                                       // feasible / infeasible
     int nonImp = 0, okQ = 0, okD = 0, seen = 0;
     auto pcOf = [&](const HInd& x) { return x.dist + penQ * x.exQ + penD * x.exD + o.lamFleet * x.fleetEx; };
-    auto educate = [&](const Solution& s, double mult) {
+    auto rrApply = [&](HInd& x, bool elite) {                        // R&R search on a feasible educated individual (hgsrr-f)
+        const double gam = elite ? rrGammaE : rrGamma;
+        const double left = o.timeLimit > 0 ? std::max(1e-3, o.timeLimit - (now() - T.t0)) : 0.0;
+        const long long steps = std::max(1LL, std::llround(gam * I.n));
+        Solution r = rrSearch(ctx, x.sol, steps, (elite ? rrT0E : rrT0) * rrScale, rrTf * rrScale, rng, left);
+        x.sol = r;
+        x.dist = r.cost(I);
+        x.fleetEx = excessOf(I, r.routesPerDepot(I));
+        if (elite) eliteRan = true;
+    };
+    auto educate = [&](const Solution& s, double mult, bool elite = false) {
         LSState ls(ctx, s, o.lamFleet);
         ls.setSoft(penQ * mult, penD * mult);
         RunOptions ro;
@@ -598,6 +627,7 @@ Result runGaFull(const Instance& I, const MethodOptions& o, const LSContext& ctx
         x.exQ = ls.excessLoad();
         x.exD = ls.excessDuration();
         x.fleetEx = ls.excess();
+        if ((elite ? rrGammaE : rrGamma) > 0 && x.feasible()) rrApply(x, elite);
         x.tour = giantTour(I, x.sol);
         x.dep = depGenes(I, dord, x.sol);
         return x;
@@ -614,8 +644,8 @@ Result runGaFull(const Instance& I, const MethodOptions& o, const LSContext& ctx
         pop.add(std::move(x));
         if ((int)pop.v.size() >= mu + lambda) pop.survivors(mu, nElite, nClose);
     };
-    auto process = [&](const Solution& raw) {
-        HInd x = educate(raw, 1);
+    auto process = [&](const Solution& raw, bool elite = false) {
+        HInd x = educate(raw, 1, elite);
         okQ += x.exQ < 1e-9;
         okD += x.exD < 1e-9;
         seen++;
@@ -624,7 +654,7 @@ Result runGaFull(const Instance& I, const MethodOptions& o, const LSContext& ctx
         if (!feas) keep = x.sol;
         insert(std::move(x));
         if (!feas && rng.random() < repairProb) {
-            HInd y = educate(keep, repairMult);
+            HInd y = educate(keep, repairMult, elite && !eliteRan);
             if (y.feasible()) insert(std::move(y));
         }
     };
@@ -650,7 +680,7 @@ Result runGaFull(const Instance& I, const MethodOptions& o, const LSContext& ctx
         const bool offspring = !(it == 1 || initLeft > 0 || F.v.size() + X.v.size() < 2);
         if (divMode == 0 || offspring) nonImp++;
         if (it == 1) process(init.nonEmpty());
-        else if (initLeft > 0 || F.v.size() + X.v.size() < 2) { process(randomIndividual()); if (initLeft > 0) initLeft--; }
+        else if (initLeft > 0 || F.v.size() + X.v.size() < 2) { process(randomIndividual(), rrGammaE > 0 && !eliteRan); if (initLeft > 0) initLeft--; }
         else {
             F.rank(nElite, nClose);
             X.rank(nElite, nClose);
diff --git a/cpp/tests/test_methods.cpp b/cpp/tests/test_methods.cpp
index dd7df22..516b55e 100644
--- a/cpp/tests/test_methods.cpp
+++ b/cpp/tests/test_methods.cpp
@@ -1,5 +1,6 @@
 // Tests of the C++ twins of the browser methods (sa, tabu, vns, alns, ga) and of the optimal split.
 #include <algorithm>
+#include <chrono>
 #include <cmath>
 #include <cstring>
 #include <numeric>
@@ -445,6 +446,72 @@ TEST(sisr_v2_design_switches) {
     }
 }
 
+TEST(rr_search_keeps_feasibility_never_worsens_and_respects_the_time_limit) {
+    const Instance a = generate(gen(70, 1, 31)), b = generate(gen(60, 3, 32, 6, 1500));
+    for (const Instance* inst : {&a, &b}) {
+        LSContext ctx(*inst, 20);
+        ctx.ensureAdjacency();
+        const Solution start = savingsMd(*inst);
+        const double avg = start.cost(*inst) / (inst->n + start.nRoutes());
+        PyRandom r0(3);
+        CHECK_MSG(rrSearch(ctx, start, 0, 0.05 * avg, 0.005 * avg, r0).cost(*inst) == start.cost(*inst), "zero steps must return the start");
+        PyRandom r1(3), r2(3);
+        const Solution s1 = rrSearch(ctx, start, 3000, 0.05 * avg, 0.005 * avg, r1), s2 = rrSearch(ctx, start, 3000, 0.05 * avg, 0.005 * avg, r2);
+        CHECK_MSG(s1.violations(*inst).empty(), "R&R result infeasible");
+        CHECK_MSG(s1.cost(*inst) <= start.cost(*inst) + 1e-9, "R&R made the start worse");
+        CHECK_MSG(s1.cost(*inst) == s2.cost(*inst), "R&R must be deterministic");
+        PyRandom r3(3);
+        const auto t0 = std::chrono::steady_clock::now();
+        rrSearch(ctx, start, 4000000000LL, 0.05 * avg, 0.005 * avg, r3, 0.3);
+        const double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
+        CHECK_MSG(sec < 1.5, "time limit ignored: " << sec << " s");
+    }
+}
+
+TEST(ga_f_rr_switches_hgsrr_f) {
+    for (const char* n : {"x_rr", "x_rrt0", "x_rrtf", "x_rre", "x_rrt0e", "x_rrabs"})
+        for (const ParamSpec& p : methodParams("ga-f")) CHECK_MSG(p.name != n, n << " must not be tunable");
+    const Instance a = generate(gen(70, 1, 21)), b = generate(gen(60, 3, 22, 6, 1500));
+    for (const Instance* inst : {&a, &b}) {
+        MethodOptions o;
+        o.iters = 500; o.seed = 4;
+        o.params = {{"mu", 6}, {"lambda", 10}, {"divafter", 120}};
+        const Result base = runMethod("ga-f", *inst, o);
+        MethodOptions z = o;
+        z.params["x_rr"] = 0; z.params["x_rre"] = 0;
+        CHECK_MSG(std::fabs(runMethod("ga-f", *inst, z).cost - base.cost) < 1e-9, "explicit x_rr zeros change ga-f");
+        for (double g : {0.0, 1.0})
+            for (double ge : {0.0, 20.0}) {
+                MethodOptions e = o;
+                e.params["x_rr"] = g; e.params["x_rre"] = ge;
+                const Result r = runMethod("ga-f", *inst, e);
+                CHECK_MSG(r.best.violations(*inst).empty(), "x_rr=" << g << " x_rre=" << ge);
+                CHECK(r.cost == runMethod("ga-f", *inst, e).cost);   // deterministic
+                CHECK_MSG(std::fabs(r.cost - r.best.cost(*inst)) < 1e-6, "reported cost differs from the solution");
+            }
+        MethodOptions ab = o; ab.params["x_rr"] = 1; ab.params["x_rrabs"] = 1; ab.params["x_rre"] = 5;   // paper units
+        const Result ra = runMethod("ga-f", *inst, ab);
+        CHECK_MSG(ra.best.violations(*inst).empty() && ra.cost == runMethod("ga-f", *inst, ab).cost, "x_rrabs");
+        MethodOptions neg = o; neg.params["x_rr"] = -1;
+        bool thrown = false;
+        try { runMethod("ga-f", *inst, neg); } catch (const std::exception&) { thrown = true; }
+        CHECK_MSG(thrown, "negative x_rr must be rejected");
+        MethodOptions badT = o; badT.params["x_rr"] = 1; badT.params["x_rrt0"] = 0.001; badT.params["x_rrtf"] = 0.01;
+        thrown = false;
+        try { runMethod("ga-f", *inst, badT); } catch (const std::exception&) { thrown = true; }
+        CHECK_MSG(thrown, "x_rrt0 < x_rrtf must be rejected");
+        MethodOptions tl = o;                                        // the elite education honours the time limit
+        tl.iters = 100000000; tl.timeLimit = 0.5; tl.params["x_rre"] = 1e7;
+        const Result rt = runMethod("ga-f", *inst, tl);
+        CHECK_MSG(rt.seconds < 2.5 && rt.best.violations(*inst).empty(), "elite education ignored the time limit: " << rt.seconds << " s");
+    }
+    MethodOptions bad;
+    bad.iters = 10; bad.params["x_rr"] = 1;
+    bool thrown = false;
+    try { runMethod("ils-f", a, bad); } catch (const std::exception&) { thrown = true; }
+    CHECK_MSG(thrown, "x_rr must be rejected by other methods");
+}
+
 TEST(fast_pair_evaluation_is_bit_identical_to_the_reference) {
     // bestPairFast shares prefixes between candidates but must perform the same floating-point operations as bestPair: every candidate
     // pair (u, v) of random, infeasible and local-search states gives the same best move bit for bit, in hard and in soft mode.
```
