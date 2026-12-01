# V3 (ga-f, HGS-tarzı yerel arama): tasarım ve danışma notu (1 Aralık 2026)

Durum (1 Aralık, öğleden sonra): tasarım yazarla görüşüldü, **4 karar önerilen seçeneklerle onaylandı** (bölüm 8); kod yazıldı ve sandbox'ta test edildi, sonuçlar ve yama için `v3-implementation.md`. Bu belgenin 1-7. bölümleri kodlamadan önceki tasarım metnidir (okunan koda göre), tahminler hipotezdir. Kümeye hiçbir şey gönderilmedi, ablasyon koşusu onay bekliyor. Üst belgeler: `design-brief.md` (D2-D4), `plan-v3.md`, `iter64-cap-fix.md`.

## 1. Ne okundu
* VRP-Learn-core `main` = `d21519f` (klonlandı; ağaç özeti `cd66fd43...`, `repo-commit-packages.md` ile aynı). Okunan: `localsearch.hpp` (tamamı), `localsearch.cpp` (LSContext kurucusu, `bestPairFast`, `newRouteMove`, SWAP*, `routeDepotPass`, `run()` döngüsü), `methods_full.inc` satır 455-686 (ga-f), `methods.cpp` (LSContext oluşturma, `k = 12` varsayılanı).
* HGS-CVRP `1a92795` (klonlandı, `LocalSearch::run`, `CircleSector.h` okundu; `design-brief.md` D2-D4 ile uyumlu).
* iter64 yaması bu oturumda yok (sandbox'lar paylaşılmıyor); ağaç = depo ucu, yani iter64'süz. Hat: pano (14:05) yazarın kararını v2b hattı (df8796e8, 698 satır) olarak kaydetti; orijinal 369bf5ee kullanılmayacak.

## 2. Tasarım öncesi ga-f yerel araması (d21519f)
* `educate()` -> `LSState::run`; operatörler \"hgs\" ön ayarı: relocate, swap, 2-opt, 2-opt*, Or-opt (segment <= 3, HGS-CVRP'de yok), SWAP*; `relocLen = swapLen = 2`; yumuşak ceza `penQ, penD` (onarımda x10).
* Komşuluk: `LSContext(inst, o.k)`, **k = 12**, simetrik kapanış yok.
* Sürücü: bir kez karıştırılmış müşterilerden oluşan **LIFO kirli kuyruk**; her u için tüm 12 komşu v ve tüm operatör varyantları taranır, **en iyi hamle** uygulanır; dokunulan rotaların müşterileri kuyruğa geri girer. Kuyruk boşalınca SWAP*: rota çiftleri her müşterinin `take = max(5, k/2) = 6` en yakın komşusunun rotalarından türetilir, rota damgaları değişmediyse çift atlanır; sonra `routeDepotPass` (yalnız çok depolu). Hiçbir şey olmayana dek yinele.
* Değerlendirici: rota başına önek toplamları, hamle başına O(1) parça birleşimi (`bestPairFast`; bit-bit özdeş referans `bestPairRef`, test kancası `verify`).

## 3. HGS-CVRP yerel araması (1a92795)
* Her çağrıda düğüm ve rota sırası karıştırılır; her düğümün komşu listesi 1/nbGranular olasılıkla karıştırılır. nbGranular = 20, listeler simetrik kapanışlı (brief D3).
* Her u, her v için, **yalnız ilk geçişte ya da u'nun son testinden beri rotalarından biri değiştiyse**, hamleler **sabit sırada ve ilk iyileştirme** ile denenir: M1 relocate (U), M2 relocate (U,X), M3 relocate (U,X) ters, M4 swap (U,V), M5 swap (U,X)-V, M6 swap (U,X)-(V,Y), M7 intra 2-opt, M8 ve M9 2-opt*; v'nin öncülü depo ise depodan sonra ekleme varyantları.
* Boş rota hamleleri ikinci geçişten başlar. SWAP*: rota çiftleri `CircleSector` örtüşmesine ve değişiklik damgasına göre. En az iki geçiş. Koordinat yoksa SWAP* kapalı.

## 4. Seçilen V3: üç bağımsız anahtar (hepsi `ga-f` için, `--param x_...`, `methodParams` dışında, irace ve 68 parametrelik tablo değişmez)
| Anahtar | İçerik | Kaynak fark | Büyüklük |
|---|---|---|---|
| V3a `x_gran` (varsayılan 12), `x_gsym` (0/1) | ga-f kendi LSContext'ini kurar: k komşu + simetrik kapanış | D3 | küçük |
| V3b `x_sstar` (0/1) | SWAP* rota çifti seçimi: daire dilimi örtüşmesi; **yalnız tek depolu**, aksi halde bugünkü kural | D4 | orta |
| V3c `x_lsdrv` (0/1) | HGS tarzı sürücü: karışık sıra, düğüm başına damga, aşama başına ilk iyileştirme, boş rota hamleleri ikinci geçişten, en az iki geçiş; değerlendirici ve `routeDepotPass` aynen | D2 | büyük |

Or-opt **çıkarılmadı** (operatör kümesi değişimi V6 ablasyonuyla). Dokunulmayanlar: diğer 19 yöntemin yerel araması, tabu-f, `bestPairRef`, iter64 satırı. Anahtarların hepsi kapalıyken ga-f bayt bayt eski program (uygulamada 20 / 20 koşuyla doğrulandı, `v3-implementation.md`).

## 5. Testler (planlanan; uygulama ve sonuçlar `v3-implementation.md`)
Hepsi kapalıyken eski programla özdeşlik; `verify` kancası sürücü modunda (sert ve yumuşak); yerel optimum özelliği; komşuluk simetrisi; 8 anahtar birleşimi x CVRP ve MDVRP uygun ve deterministik; ga-f dışında reddedilir; irace tablosunda yok.

## 6. Beklenen etkiler (kodlama öncesi hipotez; ölçüm sonucu `v3-implementation.md` §4)
* V3a: daha çok aday çift, iterasyon başına daha pahalı, daha iyi yerel optimum olasılığı.
* V3b: uzun rotalı örneklerde çift sayısı artar, kısa rotalarda azalır.
* V3c: damga ve ilk iyileştirme hızı artırabilir diye beklenmişti. **Ölçüm bunu doğrulamadı:** sürücü iterasyon başına ~1.4-1.6x yavaş (2 örnek, 3 tohum, duman testi).
* v2a ablasyonunda son boşluklar zaten 0,08-0,11 %; V3 farkı son maliyette değil hızda ve erken kısımda görünebilir; 15 örnekle gücü sınırlı. Eğitim kümesi n <= 512.

## 7. Ablasyon maliyeti (koşu yok, onay gerekir)
15 X eğitim örneği (toplam n = 3.568), 10 tohum, F = 268: 2,68 x 3.568 s = 2,66 çekirdek-saat tohum başına, **26,6 çekirdek-saat varyant başına**.
| Seçenek | Varyantlar | Çekirdek-saat | 32 yuvada (alt sınır) |
|---|---|---|---|
| Tam merdiven | V2 (A2), +V3a, +V3b, +V3c | 106,2 | 3 sa 19 dk |
| Yalnız uç noktalar | V2, tam V3 | 53,1 | 1 sa 40 dk |
Pilotlar ek: v2b'de ta/rtr/sa-f için pilotlar koşuların %38'i kadardı; ga-f için ölçülmedi, +%40'a kadar düşünülmeli. V2 taban çizgisi aynı işte yeniden koşulur. Değerlendirme: eşleşik Wilcoxon (örnek ortalamaları), Holm, zaman-adil ve anytime kontrolleri, iterasyon/sn; v2a ile aynı betikler.

## 8. Yazarın kararları (1 Aralık 2026, hepsi önerilen seçenek)
1. **Mimari:** mevcut motoru genişlet (değerlendirici, yumuşak ceza ve MDVRP geçişleri korunur; yalnız sürücü, komşuluk, SWAP* seçimi eklenir). HGS-CVRP'nin bağlı Node/Route yapısını C++'a taşıma (B) seçilmedi.
2. **Anahtar merdiveni:** ilk ablasyon **tam merdiven** (106 çekirdek-saat). Koşu için kod hazır olunca ayrıca onay istenir (bekliyor).
3. **Çok depolu örnekler:** V3a ve V3c hepsinde, V3b yalnız tek depolu.
4. **Yama tabanı:** V3, `d21519f` üzerine bağımsız yama olarak yazıldı; iter64 dosyası (kümede `~/vrp_hpc_v2b/patches/iter64_cap_fix.patch` ya da diğer sohbete yüklenen kopya) buraya yüklenince üst üste uygulanabilirlik ve testler yeniden doğrulanır.

## 9. Sınırlar
Etki sütunları hipotez; HGS-CVRP'nin kendi LS'si burada derlenip koşturulmadı; duman testi iterasyon-eşleşik ve küçük (2 örnek, 3 tohum), kalite sonucu sayılmaz.
