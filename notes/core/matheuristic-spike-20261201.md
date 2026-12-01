# Matheuristic (etap 4, yan hat): HiGHS ön ölçümü ve küçük set-partitioning denemeleri (1 Aralık 2026)

Durum: **depoya hiçbir kod eklenmedi**; yalnız depo dışında bir ön ölçüm (spike) yapıldı. Amaç, kararı yazara bırakmadan önce iki bilinmeyeni ölçmek: (1) HiGHS bu projeye statik bağlanabiliyor mu, (2) bir rota havuzu üzerindeki set-partitioning gerçekten bir şey kazandırıyor mu. Üst belgeler: `matheuristic-groundwork-20261201.md` (literatür, seçenekler A/B/C), `plan-v3.md` madde 3.

## 1. HiGHS (1 Aralık 2026 deposundan)
* ERGO-Code/HiGHS `main`, commit `68b9b1726f95...` (26 Kasım 2026), sürüm 1.16.0, **MIT lisansı** (LICENSE.txt'te elle okundu). `cmake -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTING=OFF` ile `libhighs.a` (16 MB) 2 vCPU'da yaklaşık 4 dakikada derlendi; ek bağımlılık gerekmedi (zlib yalnız MPS okuyucusu içindi, `-lz`; `-DZLIB=OFF` ile atılabilir).
* Spike ikilisi `g++ -static ... -lvrplearn -lhighs -lz -lpthread` ile **tam statik** bağlandı (9,3 MB, `file`: statically linked). Tek uyarı: `HighsDynamicLibrary` `dlopen` kullanıyor, statik glibc'de uyarı veriyor (kullanılmıyor). **Kümenin CentOS 7 düğümlerinde çalışıp çalışmadığı denenmedi** (düğüme erişim yok); mevcut statik ikililer gibi sandbox'ta derlenip bir düğümde 1 dakikalık denemeyle doğrulanmalı.
* Dikkat edilen tuzak: `HighsLp::a_matrix_.start_` varsayılan olarak `{0}` ile başlıyor; ben bir `0` daha ekleyince sütunlar bir kaydı ve çözüm geçersiz çıktı (müşteri 2 hiç, müşteri 3 iki kez). `start_.clear()` ile düzeldi; entegrasyonda bir birim testi bunu yakalamalı (çözümün `violations` boş olması).

## 2. Ön ölçüm (ablasyon değil; 2 vCPU, tek çekirdek; HiGHS tek iş parçacığı, zaman sınırı 20-120 s; hepsi X-örnekleri, SISR `x_fast`, 2.000.000 iterasyon)
| Havuz | Örnek | Havuz (rota) | En iyi koşu | SP sonucu | SP süresi |
|---|---|---|---|---|---|
| 20 bağımsız koşunun SON çözümlerinin rotaları | X-n153-k22 | 149 | 21225 | 21225 (kazanç yok) | 0,01 s |
| aynı | X-n261-k13 | 215 | 26644 | 26644 (kazanç yok) | 0,04 s |
| TEK koşunun gezdiği çözümlerin rotaları (her 2000 iterasyonda cari çözüm + her yeni en iyi) | X-n153-k22 | 3166 | 21245 | **21228 (-17, %0,08)** | 14,1 s |
| aynı | X-n261-k13 | 2523 | 26799 | **26785 (-14, %0,05)** | 18,5 s |
| aynı | X-n101-k25 | 833 | 27591 (= BKS) | 27591 | 0,31 s |
Tek koşunun kendisi 6-7 s sürdü; yani bu bütçede **HiGHS çözümü koşunun kendisinden uzun sürdü** (14-18 s). Çözümler `Solution::violations` ile uygun doğrulandı, maliyet = hedef.
Okuma: yalnız son çözümlerin rotalarından oluşan havuz kazandırmıyor (koşular aynı rotalara yakınsıyor); koşu sırasında gezilen çözümlerden oluşan havuz küçük bir kazanç veriyor (%0,05-0,08), 3 örnek, tek koşu, kısa bütçe (ana çalışma 2,68 n s yani X-n153 için yaklaşık 400 s; sonuç o bütçede nasıl değişir bilinmiyor). **Kanıt değil.** Süre: set-partitioning çözümü havuz büyüklüğüyle hızla artıyor; adil bütçede MIP süresi koşu süresinden düşüleceği için asıl soru net kazancın zaman kaybını ödeyip ödemediği.

## 3. Entegrasyon için tasarım (kodlanmadı)
* `RoutePool` (yeni başlık + kaynak): anahtar (depo, sıralı müşteri kümesi) -> en ucuz sıra; kopya yok; sınır (örn. 20-50 bin rota; dolunca maliyet/müşteri bakımından en kötü atılır).
* Toplayıcı kancalar (anahtarla açılır): ga-f eğitiminden çıkan uygun bireyler; sisr'de her K iterasyonda cari çözüm ve yeni en iyiler. Anahtarlar `x_sp*` (ga-f ve sisr), `methodParams` dışında, kapalıyken eski program; HiGHS bağımlılığı CMake'te isteğe bağlı (`VRP_WITH_HIGHS`, varsayılan KAPALI) ki ana derleme etkilenmesin.
* Çözüm: min Σ c_r x_r, her müşteri = 1 (MDVRP için depo başına araç sınırı), x ikili; en iyi bilinen çözümle sıcak başlangıç; HiGHS tek iş parçacığı. Dönen çözüm ga-f'de popülasyona birey olarak, sisr'de cari çözüm olarak geri verilir.
* **Adillik ve yeniden üretilebilirlik:** MIP süresi aynı 2,68 n s bütçenin içinde; ayrıca zaman sınırı belirleyici değil (aynı tohum farklı sonuç verebilir). Belirleyici bir sınır (düğüm sayısı / simpleks iterasyonu) ya da ikisinin birleşimi gerekir; çözüm süresi yöntemin bütçe kalibrasyonuna (pilot) girecek.
* Tarayıcı Solver'a taşınmaz (yerel MIP yok).
* Maliyet (kod emeği, tahmin, çalışma süresi değil): havuz + CMake + ga-f kancası + sisr kancası + testler yaklaşık bir çalışma oturumu (3-5 saat). Küme maliyeti plan-v3'e göre: ayar yaklaşık 24 çekirdek-saat, x1 aşaması yöntem başına yaklaşık 17, 167 örnekli çalışma yöntem başına 414 çekirdek-saat.

## 4. Açık kararlar (yazarın)
1. Bu çalışmada mı, ikinci makalede mi (`matheuristic-groundwork`: A / B / C; öneri C DEĞİL).
2. Kurumun ticari MIP lisansı var mı (HiGHS ile ticari çözücü karşılaştırması B seçeneği için).
3. Spike'ın genişletilmesi (daha çok örnek, gerçek bütçe, havuz seçimi) mi yoksa doğrudan entegrasyon mu.

## Ek: spike kaynağı (depo dışı; `mh_spike.cpp` = `metaheuristics.cpp`'nin kopyası, `sisrFast` içinde kabul edilen çözümlerde `g_hook` çağrısı eklenmiş)
```cpp
// Spike (not part of the repository): route pool from independent SISR runs + set partitioning with HiGHS.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <map>
#include <vector>
#include <functional>
#include "Highs.h"
#include "vrplearn/benchmarks.hpp"
#include "vrplearn/metaheuristics.hpp"
using namespace vrp;
namespace vrp { extern std::function<void(const Solution&)> g_hook; }
static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
int main(int argc, char** argv) {
    const std::string name = argv[1];
    const int runs = std::atoi(argv[2]);
    const int iters = std::atoi(argv[3]);
    const double tl = argc > 4 ? std::atof(argv[4]) : 20.0;
    Instance inst = loadBenchmark(name);
    struct Rt { double cost; std::vector<int> order; int depot; };
    std::map<std::vector<int>, Rt> pool;                            // key: depot, then the sorted customers
    double best = 1e300; Solution bestSol; double sumCost = 0;
    const double t0 = now();
    auto addSol = [&](const Solution& sol) {
        for (size_t k = 0; k < sol.routes.size(); k++) {
            if (sol.routes[k].empty()) continue;
            std::vector<int> key = sol.routes[k];
            std::sort(key.begin(), key.end());
            key.insert(key.begin(), sol.depots[k]);
            const double c = sol.routeCost(inst, k);
            auto it = pool.find(key);
            if (it == pool.end() || c < it->second.cost) pool[key] = Rt{c, sol.routes[k], sol.depots[k]};
        }
    };
    if (std::getenv("INRUN")) vrp::g_hook = addSol;
    for (int s = 0; s < runs; s++) {
        SisrOptions o; o.iters = iters; o.seed = 1000 + s; o.fast = true;
        Result r = sisr(inst, o);
        sumCost += r.cost;
        if (r.cost < best) { best = r.cost; bestSol = r.best; }
        for (size_t k = 0; k < r.best.routes.size(); k++) {
            if (r.best.routes[k].empty()) continue;
            std::vector<int> key = r.best.routes[k];
            std::sort(key.begin(), key.end());
            key.insert(key.begin(), r.best.depots[k]);
            const double c = r.best.routeCost(inst, k);
            auto it = pool.find(key);
            if (it == pool.end() || c < it->second.cost) pool[key] = Rt{c, r.best.routes[k], r.best.depots[k]};
        }
    }
    const double tPool = now() - t0;
    const int n = inst.n, m = (int)pool.size();
    HighsLp lp;
    lp.num_col_ = m; lp.num_row_ = n;
    lp.col_cost_.resize(m); lp.col_lower_.assign(m, 0.0); lp.col_upper_.assign(m, 1.0);
    lp.row_lower_.assign(n, 1.0); lp.row_upper_.assign(n, 1.0);
    lp.a_matrix_.format_ = MatrixFormat::kColwise;
    lp.a_matrix_.start_.clear(); lp.a_matrix_.start_.push_back(0);
    std::vector<const Rt*> cols; int j = 0;
    for (auto& kv : pool) {
        lp.col_cost_[j] = kv.second.cost;
        { std::vector<int> srt = kv.second.order; std::sort(srt.begin(), srt.end()); for (int c : srt) { lp.a_matrix_.index_.push_back(c); lp.a_matrix_.value_.push_back(1.0); } }
        lp.a_matrix_.start_.push_back((int)lp.a_matrix_.index_.size());
        cols.push_back(&kv.second); j++;
    }
    lp.integrality_.assign(m, HighsVarType::kInteger);
    Highs h;
    h.setOptionValue("output_flag", false);
    h.setOptionValue("threads", 1);
    h.setOptionValue("time_limit", tl);
    h.passModel(lp);
    // warm start with the best run
    HighsSolution ws; ws.col_value.assign(m, 0.0); ws.value_valid = true;
    for (size_t k = 0; k < bestSol.routes.size(); k++) {
        std::vector<int> key = bestSol.routes[k]; std::sort(key.begin(), key.end()); key.insert(key.begin(), bestSol.depots[k]);
        int idx = 0; for (auto& kv : pool) { if (kv.first == key) { ws.col_value[idx] = 1.0; break; } idx++; }
    }
    h.setSolution(ws);
    const double t1 = now();
    h.run();
    const double tSolve = now() - t1;
    const HighsSolution& sol = h.getSolution();
    Solution out; double obj = 0;
    for (int jj = 0; jj < m; jj++) if (sol.col_value.size() == (size_t)m && sol.col_value[jj] > 0.5) { out.routes.push_back(cols[jj]->order); out.depots.push_back(cols[jj]->depot); obj += cols[jj]->cost; }
    const auto viol = out.violations(inst);
    for (size_t q = 0; q < viol.size() && q < 4; q++) std::printf("  violation: %s\n", viol[q].c_str());
    { std::vector<int> cover(n, 0); for (auto& r : out.routes) for (int c : r) cover[c]++; int bad = 0; for (int c = 0; c < n; c++) bad += cover[c] != 1; std::printf("  customers not covered exactly once: %d of %d; HiGHS rows %d cols %d\n", bad, n, (int)h.getLp().num_row_, (int)h.getLp().num_col_); }
    std::printf("%s runs=%d iters=%d: pool %d routes (%d distinct sets), best run %.1f, mean run %.1f, SP %.1f (cost check %.1f, routes %d, violations %zu), pool %.1f s, SP solve %.2f s, status %s\n",
                name.c_str(), runs, iters, m, m, best, sumCost / runs, obj, out.cost(inst), out.nRoutes(), viol.size(), tPool, tSolve, h.modelStatusToString(h.getModelStatus()).c_str());
    return 0;
}
```
