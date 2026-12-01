# Cordeau MDVRP referans değerleri: Vidal vd. (2012) e-companion ile doğrulama (1 Aralık 2026)

**Kaynak:** Vidal, Crainic, Gendreau, Lahrichi, Rei (2012), Operations Research 60(3):611-624, DOI 10.1287/opre.1120.1048. Değerler e-companion Table EC.3'ten ("Results on Cordeau et al. (1997) MDVRP instances"; dosya `opre.1120.1048-sm-ec.pdf`, yazar 1 Aralık 2026'da yükledi, metin katmanından otomatik okundu). Makalenin ana metnindeki Table 3 yalnızca toplu sapma verir; örnek bazlı değerler EC.3'te.

**Sütunlar:** "prev BKS" = makale öncesi en iyi bilinen değer; "HGSADC (all exp.)" = o makalenin tüm deneylerinde bulunan en iyi değer (2012 itibarıyla en iyi bilinen). `*` = optimum kanıtlı (Baldacci ve Mingozzi 2009; Baldacci vd. 2011 işaretlemesi, EC.4 metni).

## Sonuç
* `data-check.md`'deki 23 değerin tamamı EC.3'ün "HGSADC (all exp.)" sütunuyla ikinci ondalığa kadar aynı (betikle karşılaştırıldı, uyuşmazlık 0). Yani "hafızadan" olan o 23 değer artık makaleden doğrulandı.
* Kalan 10 örnek (p08, p09, p10, p11, p21, pr04, pr05, pr06, pr09, pr10): ilk çalışmada en iyi maliyetler bunlarda notlara göre %0,1-0,3 üstünde. Aşağıdaki değerler onlar için makaleden alınan referans.
* Optimum kanıtlı işaretli yalnızca 5 örnek: p01, p02, p06, p07, p12.
* Bunlar 2012 değerleri. 2012'den sonra iyileşmiş olabilirler; sonraki literatür bu oturumda taranmadı. Makalede "Vidal vd. (2012)'de bildirilen en iyi bilinen değerler" diye yazılmalı, güncel BKS denmemeli.

## 33 örnek (inst, müşteri sayısı, depo sayısı, prev BKS, HGSADC en iyi)
| Inst | n | depot | prev BKS | HGSADC best (all exp.) |
|---|---|---|---|---|
| p01 | 50 | 4 | 576.87* | 576.87* |
| p02 | 50 | 4 | 473.53* | 473.53* |
| p03 | 75 | 2 | 641.19 | 641.19 |
| p04 | 100 | 2 | 1001.04 | 1001.04 |
| p05 | 100 | 2 | 750.03 | 750.03 |
| p06 | 100 | 3 | 876.50* | 876.50* |
| p07 | 100 | 4 | 881.97* | 881.97* |
| p08 | 249 | 2 | 4387.38 | 4372.78 |
| p09 | 249 | 3 | 3873.64 | 3858.66 |
| p10 | 249 | 4 | 3650.04 | 3631.11 |
| p11 | 249 | 5 | 3546.06 | 3546.06 |
| p12 | 80 | 2 | 1318.95* | 1318.95* |
| p13 | 80 | 2 | 1318.95 | 1318.95 |
| p14 | 80 | 2 | 1360.12 | 1360.12 |
| p15 | 160 | 4 | 2505.42 | 2505.42 |
| p16 | 160 | 4 | 2572.23 | 2572.23 |
| p17 | 160 | 4 | 2709.09 | 2709.09 |
| p18 | 240 | 6 | 3702.85 | 3702.85 |
| p19 | 240 | 6 | 3827.06 | 3827.06 |
| p20 | 240 | 6 | 4058.07 | 4058.07 |
| p21 | 360 | 9 | 5474.84 | 5474.84 |
| p22 | 360 | 9 | 5702.16 | 5702.16 |
| p23 | 360 | 9 | 6078.75 | 6078.75 |
| pr01 | 48 | 4 | 861.32 | 861.32 |
| pr02 | 96 | 4 | 1307.34 | 1307.34 |
| pr03 | 144 | 4 | 1806.60 | 1803.80 |
| pr04 | 192 | 4 | 2060.93 | 2058.31 |
| pr05 | 240 | 4 | 2337.84 | 2331.20 |
| pr06 | 288 | 4 | 2685.35 | 2676.30 |
| pr07 | 72 | 6 | 1089.56 | 1089.56 |
| pr08 | 144 | 6 | 1664.85 | 1664.85 |
| pr09 | 216 | 6 | 2136.42 | 2133.20 |
| pr10 | 288 | 6 | 2889.49 | 2868.26 |

Not: pr03, pr04, pr05, pr06, pr09, pr10, p08, p09, p10 için 2012 makalesi önceki BKS'yi iyileştirmiş (HGSADC best < prev BKS).

## Yapılmadı
* İlk çalışmanın örnek bazlı en iyi maliyetleri (`results/hpc_untuned_20261122/summary_MDVRP_per_instance.csv`) Project'te yok; 10 örnekteki kesin sapmalar hesaplanamadı (notlarda yalnızca %0,1-0,3 yazıyor). Dosya yüklenirse hesaplanır; ayrıca 33 örnekte hiçbir koşunun bu değerlerin altına inmediği de kontrol edilmeli.
* NEO `C-mdvrp-sol.zip` içindeki çözüm değerleri bu tabloyla karşılaştırılmadı.
* 2012'den sonraki literatürdeki daha iyi MDVRP değerleri taranmadı.
