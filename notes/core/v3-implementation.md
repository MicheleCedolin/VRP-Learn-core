# V3 (ga-f, HGS-tarzı yerel arama): uygulama notu (1 Aralık 2026)

**Karar (yazar, 1 Aralık 2026, 14:55): V3 ana yoldan ayrıldı ve yan hatta bekliyor; sisr v2 de ayrı bir yan hat.** Ana yol: x1 testi ve kapı, sonra 167 örnekli çalışma; ga-f ve sisr bu yolda şimdiki hallerinde (varsayılan anahtarlar kapalı) yer alır. V3 ablasyonu, V4–V6, sisr v2 ve melez yöntemler (hgsrr-f) x1 kapı sonucuna bakılarak yeniden değerlendirilir; ana yolun hiçbir adımı bunlara bağlı değil. Neden: kazanılabilecek pay küçük (ga-f v2a'da zaten %0,08–0,11, HGS-CVRP F = 268'de %0,002), V3'ün yararı ölçülmedi (bölüm 4), 106 çekirdek-saat tek yönteme gidiyor.

Durum: **kod yazıldı ve sandbox'ta test edildi; kümeye hiçbir şey gönderilmedi, ablasyon koşusu yapılmadı.** Tasarım ve yazarın 4 kararı: `v3-design-consult.md`.

**Yama (güncel, 1 Aralık 2026 16:20):** `v3_ls_engine.patch` (`d21519f` üzerine, **620 satır**, 5 dosya, **+446 / -11**, sha256 `1234edb410e0c1a175a738ba4c1dc8834a923cd16c59da9faf2849bfa1237b24`), `git apply --check` temiz bir `d21519f` ağacında geçti. İlk sürüm (617 satır, +443 / -11, sha256 `91fa60f701588ca323a51b13b5ec197abc78fef9a59d7f0de43f9fd19bb05381`) geçersiz sayılır: tek farkı aşağıdaki `adj` kopyası (bölüm 1, son paragraf). Yazarın yüklediği ya da başka sohbete götürdüğü kopya `91fa60f7...` ile başlıyorsa yeni sürümle değiştirilmeli.

**Yığın doğrulaması (iter64 + sisr v2 + hgsrr-f + V3):** yazar yolu B'yi bana bıraktı; seçilen yol B (bu sohbette doğrulama). Bekleyen girdiler: `df8796e8...` (v2b iter64), `sisr_v2_switches.patch`, `hgsrr_f_switches.patch` dosyalarının bu sohbete yüklenmesi (sandbox'ta yoklar; cihaz köprüsünde bağlı klasör yok). Sıra: `d21519f`, iter64, sisr v2, hgsrr-f, V3 (`--3way`). Beklenen tek metin çakışması: `designOptionKnown` içindeki ga-f satırı (V3: `x_gran`...`x_lsdrv`; hgsrr-f: `x_rr`...`x_rrabs`). Doğrulama ölçütü: derleme, birim testleri, anahtarlar kapalıyken özdeşlik, `x_rr` ile V3 anahtarlarının birlikte çalışması.

## 1. Ne eklendi (hepsi yalnız ga-f, `--param x_...`, `methodParams` dışında, irace tablosu değişmez; hepsi kapalıyken bayt bayt eski program)
| Anahtar | Etki |
|---|---|
| `x_gran G` (0 = varsayılan 12) | ga-f kendi `LSContext`'ini kurar: G en yakın komşu |
| `x_gsym 1` | simetrik kapanış (j, i'nin listesindeyse i de j'ninkinde); liste (uzaklık, indeks) sıralı, k'dan uzun olabilir |
| `x_sstar 1` | SWAP* yalnızca daire dilimleri (HGS-CVRP `CircleSector`, açı = 32768 atan2 / pi, mod 65536) örtüşen rota çiftlerinde; **yalnız t = 1**, çok depoluda mevcut komşu-rota kuralı kalır; dilim rota başına `stamp`'a bağlı önbellekte |
| `x_lsdrv 1` | HGS tarzı sürücü `LSState::runHgs`: karışık düğüm sırası; komşu listeleri indekse göre sıralı kopya, çağrı başına olasılık 1/k ile karıştırılır ve kalıcıdır (liste ga-f'nin kendi bağlamında); (u, v) yalnız ilk geçişte ya da `max(stamp_A, stamp_B) > lastTested[u]` ise; hamle aileleri sabit sırada, **ilk iyileştiren aile uygulanır** (aşama içinde en iyisi): [relocate 1], [relocate 2..L], [swap 1x1], [swap diğer], [2-opt* / 2-opt / Or-opt]; boş rota (yeni rota) hamleleri 2. geçişten; en az 2 geçiş; her geçişin sonunda SWAP* (dilim süzgeçli ya da eski çift kuralı) ve çok depoluda `routeDepotPass` |

Altyapı: `bestPairFast`a `relocFrom`/`swapFrom` (varsayılan 1 = eski davranış, aşama başına segment uzunluğu), `LSContext::symmetrize/ensurePolar/hgsLists`, `RouteData` dilim alanları, `RunOptions::driver/sectorSwapStar`. `LSState::verify` test kancası **yumuşak modda** artık ceza dahil hedefle karşılaştırıyor (çözümü etkilemez; önceden yalnız mesafe karşılaştırıyordu).

**`adj` kopyası (yeni sürümde):** bir `x_` anahtarı açıkken ga-f kendi `LSContext`'ini kurar. Ortak bağlamda `adj` (tüm müşteriler uzaklığa göre sıralı; hgsrr-f'nin `rrSearch`i ister, boşsa hata fırlatır) doluysa, kendi bağlamına kopyalanır (`ownCtx->adj = ctx0.adj`); boşsa boş kalır, V3 tek başınayken ek bellek yok. `adj` komşuluk büyüklüğünden bağımsız olduğu için kopya doğrudur. Bu yol yalnız hgsrr-f yamasıyla birlikte sınanabilir (yığın doğrulaması).

## 2. HGS-CVRP'den bilinçli farklar (makalede yazılmalı)
* Or-opt (segment <= 3) korunur (kaldırılması V6 ablasyonu). Aşamaların birleşimi mevcut operatör kümesinin tamamıdır.
* HGS'de her v için tek hamle sırası ve ilk iyileştirme; burada **aşama içinde** en iyi hamle (`bestPairFast` bir aşamanın tüm varyantlarını tarar), aşamalar arasında ilk iyileştirme. Relocate "v'den önce / sonra" konumları aynı aşamada; HGS bunları M1-M3 ve depo-sonrası varyantlarla verir.
* Liste karıştırma olasılığı 1/k (k = G ya da 12); HGS'de 1/nbGranular (20).
* Rota sırası: rota başına tembel rastgele anahtar (HGS araç sırasını bir kez karıştırır; burada rota sayısı dinamik).
* Yeni rota hamlesi: `newRouteMove` (en yakın 2 depo; segment <= relocLen), yalnız 2. geçişten.
* Sürücü `opt.dirty`'yi yok sayar (ga-f kullanmıyor). Yumuşak modda SWAP* sert kısıtlı kalır (mevcut davranış).

## 3. Testler (sandbox, g++ 13.3, Release, 2 vCPU)
* Birim: 25 test (21 + 4 yeni). **24'ü koşar ve geçer, 1'i atlanır:** `methods_never_below_published_best_known` benchmark dosyalarını (`scripts/fetch_instances.sh`, ağ gerekir) ister, bu sandbox'ta yok; V3'ten bağımsız ve V3 anahtarları kapalı yolu kapsıyor. İlk sürümde yazılan "hepsi geçti" bu ayrımı belirtmiyordu. Süre ~106 s. Yeni: `ga_f_v3_switches` (ayarlanamaz, açık sıfırlar = varsayılan, x_gran 0 ve 12 aynı, 16 birleşim x CVRP ve 3 depolu süre sınırlı MDVRP uygun + deterministik, ga-f dışı yöntemde reddedilir), `symmetric_neighbour_lists`, `circle_sector_filter_matches_an_independent_reference` (bağımsız yeniden yazım, durum değişirken önbellek), `hgs_driver_reaches_a_local_optimum_and_keeps_deltas_exact` (verify yumuşak ve sert, CVRP / MDVRP / süre sınırlı, sstar 0/1; çıkışta tüm (u, v) için iyileştirici hamle yok; belirleyici).
* **Mutasyon kontrolü:** damga kuralı bozulunca (`loopID > 0` iken hep atla) yerel-optimum testi düştü (`improving move left for u=41 v=43`), geri alınca geçti: test işe yarıyor.
* **Özdeşlik (ilk sürüm):** 5 örnek (X-n101-k25, X-n148-k46, CMT6, rastgele CVRP n=120, rastgele 4 depolu MDVRP n=90) x 2 tohum x 500 iterasyon: eski program, yeni program (varsayılan) ve yeni program (açık `x_gran=12 x_gsym=0 x_sstar=0 x_lsdrv=0`): çözüm dosyası ve (iterasyon, maliyet) izi **20 / 20 özdeş**.
* **Yeni sürümde (adj kopyası):** derleme temiz; birim testleri 24 geçti / 0 kaldı / 1 atlandı; anahtarlar kapalıyken özdeşlik yeniden: rastgele CVRP n=120 ve 4 depolu MDVRP n=90, `ga-f`, 60 iterasyon, tohum 3, eski taban derlemesine karşı `.sol` dosyaları bayt bayt aynı (yalnızca bu iki örnek; 20 koşuluk tam set yeniden koşulmadı, değişiklik yalnız anahtar açıkken çalışan bir dalın içinde).

## 4. Duman testi (ablasyon DEĞİL: 1500 iterasyon, 3 tohum, iterasyon-eşleşik, zaman-eşleşik değil)
| Varyant | X-n101-k25 maliyet / süre | X-n148-k46 maliyet / süre |
|---|---|---|
| v2 | 27681.7 / 1.26 s | 43681.3 / 1.94 s |
| x_gsym | 27702.3 / 1.40 | 43657.0 / 2.15 |
| x_gran=20 | 27626.3 / 1.83 | 43559.7 / 2.83 |
| x_sstar | 27858.3 / 1.12 | 43622.0 / 1.99 |
| x_lsdrv | 27796.7 / 1.72 | 43655.3 / 3.05 |
| hepsi (gran 20) | 27713.7 / 3.27 | 43577.3 / 4.67 |
(BKS 27591 ve 43448.) Fark yok sayılacak kadar küçük ve gürültü içinde; asıl bilgi **iterasyon başına süre**: sürücü ~1.4-1.6x, hepsi açık ~2.4-2.6x pahalı. Sabit zaman bütçesinde (F = 268) bu daha az iterasyon demektir; V3'ün işe yarayıp yaramadığını yalnızca zaman-adil ablasyon söyler. Önceki tahmin ("hız kazancı") bu ölçümde **doğrulanmadı**, sürücü bu uygulamada yavaş.

## 5. Yan hat: yeniden açılırsa yapılacaklar
1. Ablasyon onayı: tam merdiven (V2, +V3a, +V3b, +V3c) 106,2 çekirdek-saat (32 yuvada >= 3 sa 19 dk, pilot +%40'a kadar) ya da yalnız uçlar 53,1 (>= 1 sa 40 dk). Paket onaydan sonra hazırlanır.
2. Yığın doğrulaması (yukarıdaki "Yığın doğrulaması" paragrafı): `df8796e8...`, sisr v2 ve hgsrr-f yamaları yüklenince `d21519f` üstünde sırayla uygula, derle, birim testleri, özdeşlik, `x_rr` + V3 birlikte.
3. Küme paketinde `x_` anahtarları `--param` ile geçirilir (yalnız ga-f; `vrp` komutu `--param` almaz, `vrp_experiments` ile). Küme yolu: yazar komutları terminale yapıştırır (scp önerilmez).
4. Hız: sürücünün aşama başına `bestPairFast` çağrısı önek paylaşımını kaybediyor; profil çıkarılabilir (optimizasyon, sonuçları değiştirmez).
5. Karar ölçütü önerisi: x1 kapısında ga-f eşiğin içindeyse V3 isteğe bağlı kalır; dışındaysa önce yalnız uç noktalar (53 çekirdek-saat).
