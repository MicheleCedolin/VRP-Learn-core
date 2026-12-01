# Yan hat durumu (1 Aralık 2026, 16:1x Kuwait): sisr v2, hgsrr-f, V3, matheuristic, yama sırası

Yazar kararı 1 Aralık 15:02: "hepsini etap etap yap". Ana yol (x1 testi ve kapı, sonra 167 örnek) bu işlere bağlı değil; hepsi `x_` anahtarı, kapalıyken eski program.

| Etap | İş | Durum | Not |
|---|---|---|---|
| 1 | sisr v2 (`x_fast`, `x_init`, `x_rorder`) | **kodlandı, sandbox'ta test edildi** | `sisr-v2-implementation.md` |
| 2 | hgsrr-f (`x_rr`, `x_rre`, `x_rrt0/tf/t0e`, `x_rrabs`; ga-f) | **kodlandı, sandbox'ta test edildi** | `hgsrr-f-implementation.md` |
| 3 | V3 (ga-f HGS tarzı LS) kalan işler | **tıkalı**: `v3_ls_engine.patch` (sha 91fa60f7...) bu oturumda yok | V3'ü yazan sohbetin kendi çıktı listesinden yüklenmeli; HPC'de yok. **Not:** `iter64-cap-fix.md` içindeki sohbet bağlantısı / adı doğrulanamadı (1 Aralık 16:02: yazar, ilgili sohbetin V3'ü hiç görmediğini bildirdi); bağlantıya güvenme |
| 4 | matheuristic | **yalnız ön ölçüm** (HiGHS 1.16.0 MIT statik derlendi; havuz üzerinde SP) | `matheuristic-spike-20261201.md`; entegrasyon için yazar kararı bekliyor |

## Yama sırası (hepsi `d21519f` = VRP-Learn-core main üzerine)
1. (varsa) iter64: **orijinal** `iter64_cap_fix.patch` sha `369bf5ee...` (717 satır, yazar 1 Aralık 15:58'de yükledi). Çalışmanın kararı v2b hattıdır (`df8796e8...`, 698 satır, HPC `~/vrp_hpc_v2b/patches/iter64_cap_fix.patch`): **o dosya bu oturumda yok**, aşağıdaki sınamalar orijinalle yapıldı.
2. `sisr_v2_switches.patch` (iter64'süz taban için, sha `58685bafe4a4...`) ya da `sisr_v2_on_iter64.patch` (sha `9cd0f645529d...`).
3. `hgsrr_f_switches.patch` (sha `b7eb93d79f1d...`) ya da `hgsrr_f_on_iter64.patch` (sha `ecb801f0ce7b...`).
**Önemli:** iter64'süz yamalar iter64 ile `git apply` ile **çakışıyor** (iki dosya, bağlam satırları: `metaheuristics.hpp` fastRRSelfCheck bildirimi ve `metaheuristics.cpp` sisrFast); `git apply --3way` temiz uyguluyor. Doğru sıra: iter64, sonra sisr v2, sonra hgsrr-f; `*_on_iter64.patch` dosyaları bu sırayla düz `git apply` ile uygulanır (denendi: temiz `d21519f` + iter64 üzerine sırayla düz `git apply`, temiz).

## Sınama (iter64 orijinal + sisr v2 + hgsrr-f birlikte, sandbox, g++ 13.3, Release)
* Birim: 26 test geçti, 0 kaldı (iter64'ün `iteration_counts_are_64_bit` testi dahil).
* Özdeşlik: yalnız iter64'lü ikiliye karşı, anahtarlar kapalıyken sisr ve ga-f, 3 örnek x 2 tohum x 500 iterasyon: çözüm ve (iterasyon, maliyet) izi 12 / 12 özdeş.
* **v2b hattıyla (`df8796e8`) sınanmadı**: dosya yok; orijinal ile v2b aynı 7 dosyaya dokunuyor, ama bağlam farkı olabilir; v2b dosyası gelince yamalar yeniden uygulanacak ve sınanacak.

## Yazarın bekleyen kararları (özet)
* sisr: `x_rorder` (kağıda sadakat, +%40-75 süre) açılsın mı; ablasyon (5 varyant, 133 çekirdek-saat) onayı.
* hgsrr-f: sıcaklık mutlak mı göreli mi; uygun olmayan bireylere R&R; ablasyon (4 varyant, 106 çekirdek-saat) onayı; M3 çıkarma ayrı iş.
* matheuristic: bu çalışmada mı, ikinci makalede mi; ön ölçümün genişletilmesi mi doğrudan entegrasyon mu.

## V3 üst üste uygulanabilirlik denetimi için gerekenler
`d21519f` ağacı (bu depoda var) + `v3_ls_engine.patch` (91fa60f7...) + iter64 v2b hattı `df8796e8...`. Üçü bir arada olan yerde yapılır: V3 sohbeti ya da buraya üçünün de yüklenmesi (bende yalnız ağaç ve orijinal iter64 `369bf5ee...` var). Sıra önerisi: iter64, V3, sisr v2, hgsrr-f (V3 ve hgsrr-f ikisi de `methods_full.inc` ga-f bölümüne dokunuyor: çakışma olasılığı yüksek, 3-way ile çözülür).
