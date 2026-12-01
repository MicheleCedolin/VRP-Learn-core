# Tasarım özeti: ga-f, sisr ve HGS + ruin-and-recreate melezi (29 Kasım 2026, kod yazılmadan önce)

Durum: yalnızca okuma ve karşılaştırma yapıldı. Kod değiştirilmedi, hiçbir çalıştırma başlatılmadı. Karar 29 Kasım 10:37: sıfırdan yeniden başlanır; önce sezgisellerin tasarımı, sonra irace ve ana çalışma baştan (`restart-plan.md`). Bu belge o planın 1. adımının çıktısıdır.

## 0. Ne okundu, ne okunmadı

| Kaynak | Sürüm | Okuma düzeyi |
|---|---|---|
| Simensen, Hasle, Stålhane 2022, J Heuristics 28:653-697 | yayımlanmış (açık erişim) | tamamı (ek B ve C'deki tablolar yalnızca göz gezdirildi) |
| Vidal, Crainic, Gendreau, Prins 2013 (HGSADC) | CIRRELT-2011-61 teknik raporu, COR 40(1) sürümü değil | Bölüm 4, 5.1, 5.3 ve 6; Bölüm 1-3 ve 5.2 karşılaştırma tabloları okunmadı |
| Arnold, Gendreau, Sörensen 2019, COR 107:32-42 | yayımlanmış | Bölüm 1, 2, 4 ve 6; Bölüm 3 (büyük VRP'lerin özellikleri) ve 5 (yeni örnekler) okunmadı |
| Christiaens, Vanden Berghe SISRs | 7.05.2018 teknik raporu (yüklenen dosya 28 Kasım'daki dosyayla bayt bayt aynı; Transportation Science 54(2) sürümü değil) | Bölüm 1-7, sonuç; ek tabloları okunmadı |
| HGS-CVRP (vidalt, commit 1a92795, 26.03.2025) | kaynak kod | Genetic, Population, LocalSearch (sürücü + move1), Params, Split (yük sınırı), AlgorithmParameters |
| FILO (acco93, commit 0fe9474c0, 29.08.2026) | kaynak kod | `main.cpp` çekirdek döngü ve parametre bayrakları; operatörler okunmadı |
| AILS-II (INFORMSJoC/2023.0106, Java) | kod anlık görüntüsü | `AILSII.java`, `AcceptanceCriterion`, `OmegaAdjustment`, `DistAdjustment`, `Config`, çalıştırma betiği |
| PyVRP (commit fc97fe0, 24.11.2026, sürüm 1.0.0a0) | kaynak kod | `solve.py`, `IteratedLocalSearch.py`, `PenaltyManager.py`, arayüz (`_search.pyi`) |

Yüklenmemiş / okunmamış: Vidal 2012 (Operations Research), Christiaens-Vanden Berghe 2020 yayımlanmış sürümü, FILO ve AILS-II makalelerinin metni (yalnızca kodları ve README'leri okundu), HGSRR'nin kod deposu (makalede kod ya da veri bildirimi bulunmadı).

## 1. Makalelerden çıkan, tasarımı belirleyen bulgular

### 1.1 Simensen vd. 2022 (HGSRR)
* Yapı: HGS eğitiminde yerel aramadan sonra SISR ruin-and-recreate (R&R) araması (bileşen 5). Başlangıç popülasyonunda tek bir birey "elit eğitim"den geçer (çok daha uzun R&R).
* R&R parametreleri (Tablo 9): c = 10, L_max = 10, α = 0,01, β = 0,01, T_f = 1, **T_0 = 10**, **γ = 1** (bir eğitimde N_R = γ·n R&R adımı), elit eğitimde **T_0E = 50**, **γ_E = 10.000 veya 100.000** (16 saatlik koşuda 1.000.000). Soğutma üstel, T_0'dan T_f'ye N_R adımda. Sıcaklıklar X örneklerinin ölçeği içindir (koordinatlar 0-1000); bizde ortalama kenar uzunluğuna göre ölçeklenmeli.
* R&R deneyi (Tablo 1; 15 örnek, 10 tohum): HGS (γ = 0) g_F 0,1879 %, g_AVG 0,3061 %; T_0 = 10, γ = 1 için 0,1714 / 0,2810. γ ∈ {1, 10} ve T_0 ∈ {1, 10} arasında anlamlı fark yok; yüksek T_0 ile büyük γ kötüleştiriyor. Zaman payı: yalnız HGS'te yerel arama > %85; en iyi ayarda yerel arama ≈ %55, R&R ≈ %35.
* Komşuluk seçimi (Tablo 2): M3 (iki müşterinin yer değiştirmesi) çıkarılınca en iyi (g_F 0,1652 / g_AVG 0,2735); SWAP* (M10) çıkarılınca en kötü (0,2546 / 0,3896); R&R çıkarılınca 0,1879 / 0,3061. Yazarlar farkların küçük ve istatistiksel olarak ayırt edilemez olduğunu söylüyor. Altı komşuluğun çıkarıldığı "Altküme 3" bile yalın HGS'ten iyi (0,1852 / 0,2946).
* Elit eğitim (Tablo 3-4): g_AVG için en iyi T_0E = 50, γ_E = 10.000 (toplam sürenin ≈ %5'i; 0,1953); g_F için en iyi T_0E = 50, γ_E = 100.000 (süre payı > %40; 0,1199 ama g_AVG 0,2864). Yani nihai kalite ile yakınsama hızı arasında bir değiş tokuş var. N_E = 4 en iyi; elit birey ek çeşitlilik denetimi gerektirmiyor.
* Karşılaştırma (Tablo 5, 100 X örneği, 10 koşu, T_max = 2,4 n s × 1,23 işlemci düzeltmesi): tümü için HGS 0,1084 / 0,1754; HGSRR1 0,1034 / 0,1480; HGSRR2 0,0962 / 0,2221 (g_F / g_AVG, %). **Küçük örneklerde (n ≤ 330) yalın HGS en iyi** (0,0231 / 0,0497); kazanç büyük örneklerde: LARGE için HGS 0,1937 / 0,3011 → HGSRR2 0,1527 (g_F), HGSRR1 0,2354 (g_AVG).
* Yöntem bilgisi: g_F ve g_AVG (primal integral, on kontrol noktası: sürenin %1, 2, 5, 10, 15, 20, 30, 50, 75, 100'ü), tek yönlü Wilcoxon işaretli sıra testi (α = %2,5). Rust ile yeniden yazılan HGS, C++ özgün koddan tutarlı biçimde daha kötü (Ek C); yazarlar HGSRR'nin gerçek üstünlüğünün bundan büyük olabileceğini belirtiyor.
* Tasarım örnekleri (15 X) ile test (100 X) ayrık değil (ilk dört deney 15 örnekte, kıyaslama 100'de).
* **Ek çalışma önerisi (further research)**: makalede ayrı bir liste yok; giriş (Bölüm 1) Bölüm 4'te gelecek araştırma önerileri sunulacağını söylüyor, ama Bölüm 4 yalnızca sonuçların bu yönde çalışmayı teşvik etmesi gerektiğini belirtiyor. Bulgulardan çıkan açık sorular: (i) R&R ile komşuluk kümesinin yeniden kurulması, (ii) elit eğitim bütçesi γ_E'nin süreye göre ayarlanması, (iii) küçük örneklerde HGS'in üstünlüğü.
* Açık kod / veri: bildirim yok. Ek B'de örnek bazlı tablolar var (10 koşunun ortalaması ve en iyisi, altı yöntem için).

### 1.2 SISRs teknik raporu 2018
* Parametreler (Tablo 3): c̄ = 10, L_max = 10, α = 0,01 (split string), β = 0,01 (blink), T_0 = 100, T_f = 1, yineleme sayısı n'e doğrusal: it(100) = 3·10⁷, it(1000) = 3·10⁸; filo azaltma aşaması yinelemelerin %10'u (CVRP maliyet amacı için gerekmez).
* Ruin: tohum müşteri, komşuluk listesi, her rotadan en çok bir dize; k_s ve l_t denklemleri (5)-(9). Recreate: sıralama kuralları rastgele : talep : uzak : yakın = 4 : 4 : 2 : 1, rotalar rastgele sırada, her konum 1 − β olasılıkla değerlendirilir.
* Başlangıç çözümü: her müşteri tek başına bir rota. SA kabulü: dist(s*) < dist(s) − T ln U(0,1).
* Açık kod / veri: raporda kod bildirimi yok. Ek çalışma: daha büyük örnekler; "hızlı yakınsama" yeni uygulamalara kapı açıyor.

### 1.3 Vidal vd. 2013 (HGSADC, teknik rapor)
* HGSADC (VRPTW türleri) parametreleri: nbElit = 8, nclose = 3, µ = 25, λ = 40, ξ_REF = 0,2, P_rep = 0,5, |Γ| = 40, ItNI = 5000; **çeşitlendirme 0,4·ItNI başarısız yinelemeden sonra, her alt popülasyonun en iyi µ/3 bireyi saklanıp 4µ yeni birey eklenerek**. Cezalar her 100 yinelemede hedef uygun oranına (±%5) göre ayarlanır; onarım ceza ×10, olmazsa ×100.
* Duyarlılık (Tablo 9): çeşitlilik hedefi çıkarılınca sapma VRPTW n = 200'de +0,18 % → +0,55 %, n = 400'de +0,15 % → +0,53 %; PVRPTW'de +0,17 % → +1,23 %. Yani çeşitlilik yönetimi, eğitimden ayrı, tek başına baskın bileşen.
* Eğitimde "en iyi iyileştirici hamle, komşuluğun %5'i gezildikten sonra uygulanır" kuralı (VRPTW için); CVRP'deki HGS-CVRP bunun yerine ilk-iyileştirme kullanıyor (Bölüm 2).
* Ek çalışma: karma yapısal-uzamsal ayrıştırma; daha "zengin" VRP'ler. Açık kod: yok (yalnızca örnekler "istek üzerine").
* Önemli: bizim ga-f çeşitlendirme kuralı (en iyi üçte birini sakla + 4µ yeni) bu 2013 sürümünden; HGS-CVRP (2022 kodu) ise tam yeniden başlatma yapıyor (Bölüm 2.1).

### 1.4 Arnold, Gendreau, Sörensen 2019 (KGLS-XXL)
* Çok büyük örneklerde etkili yerel arama için üç ilke: karmaşık operatörler (LK, CROSS-exchange, relocation chain) + sıkı budama (C = 20 kısa rotalarda, C = 50 uzun rotalarda; n ≤ 1000'de C = 30) + sınırlı bellek (her müşteri için yalnız en yakın 100 uzaklık saklanır, kalanı istendikçe hesaplanır; makalede "S = 100*" seçeneği hiç saklamamaktan daha iyi çıkıyor).
* Başlangıç: CW100 (savings listesi 100 en yakın komşuyla sınırlı), çok uzun rotalarda tam CW. Hamle istatistikleri (Tablo 4-5): komşuluk büyüdükçe değerlendirilen hamle sayısı sabit, uygulanan hamle sayısı düşüyor.
* Açık kod / veri: KGLS ve 10 yeni Belçika paket dağıtımı örneği (30.000 müşteriye kadar) `antor.uantwerpen.be/routingsolver` adresinde bildiriliyor (adres makaleden alındı, erişimi denenmedi). Ek çalışma: açık bir bölüm yok.
* Bizim için dolaylı: n ≤ 1000 hedefimiz için bu makale öncelikli değil; yalnızca "granülerlik ve bellek" gerekçesi.

## 2. Kodlardan çıkan bulgular

### 2.1 HGS-CVRP ile ga-f farkları (kod okuması; etki ölçülmedi)
| # | Öğe | HGS-CVRP (`Genetic.cpp`, `Population.cpp`, `LocalSearch.cpp`) | ga-f (`methods_full.inc`, `localsearch.cpp`) | Beklenen etki |
|---|---|---|---|---|
| D1 | Yeniden başlatma sayacı | `nbIterNonProd`, **o yeniden başlatmadaki** en iyi çözüme göre sıfırlanır; 20.000'de (zaman sınırı verilmişse) popülasyon tamamen silinir ve 4µ rastgele bireyle yeniden kurulur; genel en iyi ayrıca saklanır | sayaç yalnız **genel** en iyi iyileşince sıfırlanır; `divafter` dolunca en iyi µ/3 saklanır, 4µ yeni eklenir, sayaç sıfırlanır | İlk çeşitlendirmeden sonra yeni popülasyon genel en iyiyi geçemezse her `divafter` yinelemede yeniden çeşitlendirilir (ayarlı değer 1.900, kümede koşan HGS-parametreli iş 20.000). Elit bireyler popülasyonda kalır. Etki ölçülmeli |
| D2 | Yerel arama sürücüsü | düğüm sırası, rota sırası ve komşu listelerinin bir kısmı her çağrıda karıştırılır; her (u, v) çifti için M1-M9 **sabit sırayla, ilk iyileştirme uygulanır**; `whenLastModified` / `whenLastTestedRI` damgalarıyla yalnız değişmiş rotaları içeren çiftler yeniden bakılır; boş rotalı hamleler ikinci turdan başlar; v'nin önünde depo varsa depodan sonra ekleme varyantları | kuyruk (LIFO) tabanlı; her u için tüm komşu v ve tüm operatörlerde **en iyi hamle** seçilip uygulanır; dokunulan rotaların tüm müşterileri kuyruğa geri girer | Çift başına maliyet ve hamle dinamiği farklı. Hız farkının büyük bölümü buradan olabilir (gprof: `eval` + `bestPair` + `delta1/2` %71) |
| D3 | Granülerlik | 20 en yakın komşu, **simetrik kapanışla** (j, i'nin listesindeyse i de j'nin listesine eklenir) | k = 12 | Daha küçük komşuluk; SWAP* seçiminde de etkili |
| D4 | SWAP* | rota çiftleri **daire dilimi örtüşmesine** göre seçilir; `whenLastTestedSWAPStar` ile yalnız değişen çiftler | çiftler komşu müşterilerin rotalarından türetilir (`take = max(5, k/2)` komşu), değişiklik damgası var, dilim süzgeci yok | Çift sayısı ve hız |
| D5 | Split | yük aşımına ceza ile izin veren split (yük ≤ 1,5·Q), filo sınırı için ikinci sürüm | katı uygunluk (yük > Q olunca kırılır) | Çocuklar yalnız uygun rotalarla başlar; ceza tabanlı arama yine de aşıma girer |
| D6 | Ceza başlangıcı ve sınırlar | `max(0,1; min(1000; maxDist/maxDemand))`; sınırlar [0,1; 100.000] | `ortalama kenar / ortalama talep`; sınırlar [pen₀·10⁻², pen₀·10⁴] | Küçük; hedef uygun oranı için ayarlanır |
| D7 | OX | başlangıç ve bitiş rastgele, **dairesel** kesit, başlangıç ≠ bitiş | `i > j` ise yer değiştirilir; dairesel değil; i = j mümkün | Küçük |
| D8 | Popülasyon yönetimi | bias fitness, klon önceliği, tek ikili turnuva (iki alt popülasyonun birleşiminden) | aynı yapı | Fark yok (yapı eşdeğer) |
| D9 | Onarım | eşik 0,5, ceza ×10 | aynı | Fark yok |

Not: kümede çalışan iş 155229 `divafter=20000` ile ga-f'i HGS-CVRP parametreleriyle koşturuyor, ama D1-D5 farklarını **kapatmıyor**; yani bu iş "parametre" hipotezini sınar, HGS-CVRP'nin yeniden başlatma kuralını ve yerel aramasını değil. Sonuç yorumlanırken bu hatırlanmalı.

### 2.2 Sisr uygulamamızın farkları
* Sıcaklık ortalama kenara göre (varsayılan 0,45 → 0,0045, ayarlı 1,265 → 0,0103; oran 100'e karşı ≈ 123); SISRs'te 100 → 1 mutlak. Yineleme sayısı pilotla süre bütçesine uyarlanıyor (SISRs: n'e doğrusal). Başlangıç Clarke-Wright (SISRs: tek müşterili rotalar). Filo azaltma yok (CVRP maliyet amacı için gerekmez).
* Ayarlı c̄ = 17, L_max = 17, α = 0,0024, β = 0,0249 yayımlanan 10 / 10 / 0,01 / 0,01 değerlerinden uzak; n ≤ 1000 için bütçe 11 kat artınca (F = 24 → 268) uygun olup olmadığı bilinmiyor.

### 2.3 FILO, AILS-II, PyVRP'den tasarım ilkeleri (şimdiki ilk sürümde yok, sonraya bırakıldı)
* FILO: SA sıcaklığı ortalama yay maliyetinin 1/10'undan 1/1000'ine; müşteri başına uyarlanır sarsma şiddeti ω (başlangıç ⌈ln n⌉, ±1 kuralı), müşteri başına seyreltme çarpanı γ (iyileşme yoksa ikiye katlanır), seçici köşe önbelleği. Yarar: büyük n'de ölçeklenme.
* AILS-II: pertürbasyon derecesi ω, yerel arama sonrası çözümün referanstan uzaklığı hedef uzaklığa (d_max = 30 → d_min = 15) yaklaşacak şekilde 30 yinelemede bir ayarlanır; kabul eşiği = son pencerelerdeki en iyi + η·(son ortalama − bu en iyi), η süre içinde üstel azalır. Örnek betiğinde `-best` verilmiyor (BKS'de erken durma yok); süre 3·n s, 50 koşu. **Kendi referans koşularımızda `-best` verilmemeli.**
* PyVRP ana dalı (1.0.0a0): `solve()` artık yinelemeli yerel arama (geç kabul tepe tırmanma, geçmiş uzunluğu 300, iyileşmesiz 150.000 yinelemede yeniden başlatma, yeni en iyide "exhaustive" arama), ceza yöneticisi 500 çözümde bir, ×1,5 / ×0,9, hedef uygun oranı 0,65. Daha önce denediğimiz pip sürümü 0.14.1 ile aynı çerçeve olmayabilir (bu klonun sürüm geçmişi incelenmedi); karşılaştırmalarda sürüm ve commit yazılmalı.

## 3. Önerilen tasarım

Hepsi bir anahtar arkasında uygulanır (her bileşen bağımsız açılıp kapatılabilir), yoksa ablasyon yapılamaz. Eski ikili özdeşlik koşulu kalktı (karar 10:37).

### ga-f v2
1. **Yeniden başlatma (D1)**: HGS-CVRP kuralı: sayaç "bu popülasyonun en iyisi"ne göre, 20.000'de tam yeniden başlatma, genel en iyi ayrı saklanır. Seçenek olarak mevcut (µ/3 sakla) kural kalır → A/B.
2. **Split ve OX (D5, D7)**: cezalı split (yük ≤ 1,5 Q), dairesel OX.
3. **Yerel arama (D2-D4)**: HGS-CVRP yapısı: karıştırılmış düğüm / rota sırası, ilk iyileştirme M1-M9 sabit sırada, `whenLastModified` damgaları, k = 20 simetrik, daire dilimli SWAP*. Hamle deltaları için mevcut hızlı değerlendirici yeniden kullanılabilir; her hamle için eski genel değerlendiriciyle delta eşitliği birim testi.
4. **Ceza başlangıcı (D6)** HGS-CVRP değerleri.
5. Parametreler başlangıçta HGS-CVRP (µ 25, λ 40, nelite 4, nclose 5, hedef 0,2, onarım 0,5); irace bunları sonra ayarlar.

### sisr v2
1. Başlangıç parametre alanı olarak yayımlanan değerler (c̄ 10, L_max 10, α 0,01, β 0,01); sıcaklık oranı 100; bütçe n'e göre.
2. `FastRR` (blink'in geometrik atlama örneklemesi, dağılım eşdeğeri) varsayılan olur; eşdeğerlik testi (20 tohum) yapıldı, formal TOST yok.
3. İsteğe bağlı: başlangıç tek müşterili rotalar (SISRs) ↔ Clarke-Wright; küçük bir ablasyon.

### Melez (HGS + R&R) "hgsrr-f"
* HGSRR'nin tarifi: eğitimde LS'den sonra N_R = γ n R&R adımı (γ = 1, T_0 = 10 ve T_f = 1; bizde bu iki sıcaklık ortalama kenar uzunluğuyla orantılı ölçeklenir), başlangıçta bir birey için elit eğitim (T_0E = 50, γ_E = 10.000; ikinci yapılandırma 100.000), M3 çıkarılmış komşuluk kümesi, N_E = 4.
* Kütüphanede iki parça da var (`RRState` / `FastRR` ve ga-f eğitimi); yeni kod bunları bağlar.
* Beklenti (makaleye göre): n ≤ 330'da yalın HGS en iyi bulundu (Tablo 5), kazanç büyük örneklerde. Bu, ana çalışmadaki 20 örneğin dağılımıyla uyumlu (13'ü n ≤ 491).

### Değerlendirme ilkeleri
* g_F ve g_AVG (primal integral) iki ölçüt; kontrol noktaları sürenin %1, 2, 5, 10, 15, 20, 30, 50, 75, 100'ü. Bizim `history` kaydı bunları yeniden koşu gerektirmeden verir. Tek yönlü Wilcoxon işaretli sıra testi (α = %2,5) ya da çiftli eşleme; çoklu karşılaştırma düzeltmesini ayrıca belirtmek gerekir.
* **Tasarım ve test ayrık olmalı.** Mevcut ayrım zaten uygun: `tuning/split/train.txt` içinde 15 X örneği (X-n106-k14 … X-n513-k21, toplam n = 3.568) var ve 20 ana çalışma örneğinin hiçbiri bunlarda değil. Tasarım ablasyonları yalnız bu 15 örnekte yapılır, test örnekleri yalnız son karşılaştırmada kullanılır (Simensen vd.'nin tasarım ve test örnekleri ayrık değildi; biz farklı yapmış oluruz).
* Karşılaştırma: aynı donanımda HGS-CVRP, FILO, AILS-II (onayınla ayrı paket).

## 4. Ablasyon merdiveni ve maliyet tahminleri (henüz çalıştırılmadı)
Her basamak bir öncekine tek bileşen ekler (15 eğitim örneği, 10 tohum, tek çekirdek):

| basamak | içerik |
|---|---|
| V0 | mevcut ga-f, HGS-CVRP parametreleri |
| V1 | V0 + D1 (HGS yeniden başlatma) |
| V2 | V1 + D5, D7 (cezalı split, dairesel OX), D6 |
| V3 | V2 + D2-D4 (yeni yerel arama) |
| V4 | V3 + R&R eğitimi (γ = 1) |
| V5 | V4 + elit eğitim (γ_E = 10.000) |
| V6 | V5 + M3 çıkarılmış |

| bütçe F (s / 100 müşteri) | 1 varyant, 1 tohum | 7 varyant × 10 tohum | alt sınır süre (32 yuva) |
|---|---|---|---|
| 24 | 0,24 çekirdek-saat | 16,7 çekirdek-saat | ≈ 31 dk |
| 96 | 0,95 | 66,6 | ≈ 2 sa 5 dk |
| 268 | 2,66 | 186 | ≈ 5 sa 50 dk |

(Toplam n = 3.568; en uzun hücre n = 513: F = 96'da 8,2 dk, F = 268'de 22,9 dk. Sandbox 2 vCPU olduğundan bu koşular küme işidir.) Önerim: eleme için F = 24 ve F = 96 ikisi birden (≈ 83 çekirdek-saat); F = 268 yalnızca seçilen son tasarım için.

Uygulama emeği (tahmin, çalışma süresi değil): V1-V2 küçük (birkaç saat), V3 en büyük parça (yerel arama yeniden yazımı, deltalar için birim testi), V4-V6 orta.

## 5. Karar bekleyenler
1. Ablasyon bütçesi (F = 24 ve 96, 10 tohum, toplam ≈ 83 çekirdek-saat) uygun mu? Onay verilmeden hiçbir koşu hazırlanmayacak.
2. Önce V1-V2 mi (küçük, hızlı; iş 155229 sonuçlarıyla birlikte okunur), yoksa doğrudan tüm merdiven mi?
3. Referans çözücü paketi (HGS-CVRP ≈ 30, FILO ≈ 3, AILS-II ≈ 37 çekirdek-saat, 5 tohum) hâlâ onayını bekliyor.
4. Christiaens-Vanden Berghe 2020 yayımlanmış sürümü ve Vidal 2012 (OR) yüklenirse sayısal ayrıntılar yayımlanmış sürümle karşılaştırılır.

## 6. Doğrulanamayanlar ve sınırlar
* Tüm "beklenen etki" sütunu kod okumasına dayanır; hiçbiri ölçülmedi. D1'in etkisi küçük de çıkabilir.
* HGS-CVRP kodu burada derlenip koşturulmadı (derleme izni daha önce reddedilmişti, yeniden denenmedi); karşılaştırma yalnızca kaynak okumasıdır.
* FILO ve AILS-II için yalnızca kod okundu; makale sayıları bu belgeye alınmadı.
