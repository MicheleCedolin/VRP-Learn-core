# Literatür okuması: further research, açık kod/veri, tasarım kontrolü (1 Aralık 2026)

Kapsam: panoda "okunacak" olan Vidal 2022 (HGS-CVRP), PyVRP, FILO, AILS-II; ayrıca XL örnekleri ve AILS-AHD. **Okuma düzeyi:** metinler web okuma aracının özetinden geçti (tam PDF sayfa sayfa okunmadı); sayılar ve ifadeler makaleye atıf yapılmadan önce PDF'den doğrulanmalı. SISRs'in yayımlanmış sürümü (Transportation Science 54(2)) açık erişimli bulunamadı, okunmadı; Vidal vd. 2012 (OR) hâlâ eksik.

## 1. Makale bazında

### Vidal 2022, "Hybrid genetic search for the CVRP: open-source implementation and SWAP* neighborhood" (arXiv 2012.10384 v2, Ekim 2021 metni; dergi sürümü 2022)
* **Further research (yazarın kendi cümleleriyle değil, özet):** komşuluk keşfinin karmaşıklığı üzerine çalışma; HGS'e set-partitioning bileşeni, ek ayrıştırma aşamaları veya ruin-and-recreate tarzı mutasyon eklenebilir, yazar yalın kalması için bilerek eklememiş. **Bizim için:** hibrit `hgsrr-f` (R&R) ve matheuristic (set partitioning) fikirleri doğrudan yazarın açık bıraktığı uzantılar; makalede gerekçe olarak gösterilebilir.
* **Kod/veri:** C++ kodu github.com/vidalt/HGS-CVRP (lisans metinde belirtilmiyor, depodaki LICENSE dosyasına bakılmalı); X örnekleri (Uchoa 2017), BKS CVRPLIB'de; Eylül 2020'de 17 yeni BKS eklendiği yazıyor.
* **Parametreler:** µ 25, λ 40, nElite 4 (2012'deki değerden düşürülmüş, SWAP*'ın yakınsama etkisini dengelemek için), nClosest 5, Γ (granüler) 20, hedef uygun oranı 0,2; ceza izleme ve onarım (ceza ×10, olasılık %50); yeniden başlatma 20.000 ardışık iyileşmeyen iterasyonda; başlangıç 4µ rastgele birey.
* **Bütçe:** T_max = 2,4·n saniye; **özete göre CPU dönüşümü yok** (Intel Gold 6148 tek iş parçacığı). `long-budget-results.md`'deki 1,119 çarpanı bizim kendi PassMark dönüşümümüz olmalı; makalede dönüşüm geçmiyorsa bunu o şekilde yazmak gerekir (PDF'den doğrula).
* **SWAP*:** yalnız kutupsal dilimleri (depoya göre) kesişen rota çiftleri için değerlendirilir; hesaplamanın en çok %32'sini, iyileştirmelerin yaklaşık %15'ini oluşturuyor; HGS-2012 %0,21 → HGS-CVRP %0,11 ortalama sapmanın yarıya inmesi SWAP*'a bağlanıyor. **V3b (daire dilimi örtüşmesi) için dayanak.**
* **Sonuçlar (100 X, 10 koşu, T_max):** HGS-CVRP %0,11, SISR %0,19, FILO %0,20, HGS-2012 %0,21, KGLS %0,53, HILS %0,66, LKH-3 %1,00, OR-Tools %4,01; ilk 50 (küçük/orta) örnekte HGS-CVRP %0,02. X-n1001-k43'te SISR (%0,24) ve FILO (%0,22) HGS'in (%0,54) önünde: **SISR ve FILO büyük örneklerde daha iyi.**
* **Ayarlama:** yeni bir ayarlama çalışması yok; değerler Vidal 2012'den, yalnız nElite değişmiş. (Rakip çözücülerin hiçbiri irace kullanmıyor: restart-plan.md tablosuyla tutarlı.)

### PyVRP, Wouda, Lan, Kool (INFORMS J. Comput., doi 10.1287/ijoc.2023.0055; arXiv 2403.13795)
* **Further research:** ayrı bir bölüm yok; topluluk katkılarıyla yeni VRP türleri eklenmesi teşvik ediliyor, filo küçültme için "araç çıkar, uygun çözüm kalmayana dek tekrarla" önerisi.
* **Kod/veri:** github.com/PyVRP/PyVRP, MIT, pyvrp.org; makalede kıyaslanan sürüm 0.5.0, arşiv github.com/INFORMSJoC/2023.0055; BKS 28 Şubat 2023'te CVRPLIB'den.
* **Bileşenler/parametreler (CVRP):** SREX çaprazlama (HGS-CVRP'de OX), µ 25, λ 40, elit 4, yakın 5, çeşitlilik sınırı 0,1–0,5; başlangıç kapasite cezası 20, onarım güçlendirici 12, her 100 kayıtta ceza güncelleme, **hedef uygun oranı 0,43** (HGS-CVRP 0,2); yeniden başlatma 20.000; onarım olasılığı %50; granüler 20, simetrik; SWAP* HGS-CVRP'den uyarlanmış; relocate (1,0),(2,0),(3,0) ve ters (2,0); swap (1,1),(2,1),(2,2),(3,2),(3,3); 2-opt, RELOCATE*, SWAP*. Tamsayı mesafe varsayılan.
* **Parametre kaynağı:** CVRP için Vidal 2022'den "biraz uyarlanmış", yeni ayarlama yok.
* **CVRP sonucu (100 X, 10 tohum, 2,4·n s PassMark ölçekli):** PyVRP %0,22, HGS-CVRP %0,11, HGS-2012 %0,21; yazarlar PyVRP'nin CVRP için özelleşmediğini söylüyor.
* **Tasarım kontrolü (D1–D9 dışında kalanlar):** (i) çaprazlama operatörü OX / SREX farkı, (ii) hedef uygun oranı 0,2 / 0,43 ve ceza güncelleme aralığı, (iii) (3,0) ve (3,3) varyantlarının operatör kümesinde bulunması. Üçü de ga-f parametre/anahtar adayı; bu turda eklenmedi.

### FILO, Accorsi ve Vigo (Transportation Science 55(4):832–856, 2021; yazar kabul metni açık erişimli: cris.unibo.it, handle 11585/846180)
* **Further research:** ayrı gelecek çalışma bölümü yok. Dağınık öneriler: çok büyük örneklerde tek örnek için paralel işleme; iterasyonu sınırlı durumda başka stratejiler (FILO0 sonuçları); VND'de statik hamle tanımlayıcılarının kullanılması hesaplamayı azaltır; depo bağlantılı yayların hamle üreticilerine alınması çok büyük örnekler için uygun olmayabilir (Bölüm 4.4).
* **Kod/veri:** kaynak kod ve bileşen kütüphanesi acco93.github.io/filo (lisans metinde yok); X, B, K, Z kümeleri, BKS CVRPLIB (2020).
* **Ayarlama (önemli):** elle, ardışık, bir parametre bir seferde; ağırlıklı olarak 500'den büyük X örneklerinde; sarsma faktörleri için kısıtlı rastgele arama; **irace yok**. Yani FILO, değerlendirdiği kümenin içinde ayarlanmış.
* **Parametreler:** granüler komşu 25, γ_base 0,25 (δ 0,5, λ 2), çekirdek iterasyon 10⁵ (uzun: 10⁶), SA T0 = 0,1 × ortalama yay maliyeti, Tf = 0,01·T0, önbellek 50, ω_base ≈ ln|V|, I_LB 0,375, I_UB 0,85. (Tablo ile metin arasında savings komşu sayısında tutarsızlık: 100 / 50.)
* **Bütçe/sonuç:** 50 koşu; Xeon E3-1245 v5 (PassMark 2285), rakip süreleri PassMark oranıyla ölçeklenmiş; X ortalaması FILO %0,36 (1,69 dk), FILO uzun %0,21 (17,7 dk), SISR %0,19 (43,7 dk), HGSADC %0,29, KGLS %0,54. SISR kalitede önde, FILO çok daha hızlı.
* **Ablasyon:** rota küçültme %0,75 → %0,65; her yerel arama operatörü katkı veriyor; önbellek kapatılınca sapma aynı (%0,50 / %0,49) ama süre yaklaşık on kat.

### AILS-II, Máximo, Cordeau, Nascimento (INFORMS J. Comput. 36(4):974–986, 2024; arXiv 2205.12082 v2)
* **Further research:** daha verimli çeşitlilik denetim mekanizmaları; daha sağlam ve yalın arama stratejileri; metasezgisel performansı için makine öğrenmesi.
* **Kod/veri:** metinde kod bağlantısı yok; INFORMS deposu github.com/INFORMSJoC/2023.0106 (projede klonlanmıştı); örnekler X ve Arnold vd. 2019.
* **Ayarlama:** bir parametre bir seferde, 100 X örneğinin tamamında (10 koşu, ortalama sapma); son değerler d_β 25, σ 60, γ 30, φ 40; kabul ölçütü C4 (yakınsayan, η 1'den ε = 0,01'e). **Yani AILS-II değerlendirdiği aynı X kümesinde ayarlanmış** (manuscript-status.md'deki "AILS-PR ve AILS-II aynı X kümesinde ayarlıyor" iddiası AILS-II için bu okumayla doğrulandı; AILS-PR için doğrulanmadı).
* **Bütçe (dikkat):** özete göre durdurma ölçütü **10·n saniye**; projedeki notlarda (design-brief.md) örnek betikteki 3·n s yazıyor. İkisi çelişiyor; PDF'den ve INFORMS deposundaki betikten doğrulanmalı. Referans çalışmamız (2,68·n s) üçü için eşit bütçe olduğundan iç tutarlılık bozulmuyor, ama "AILS-II literatür uzunluğunda" denemez.
* **Sonuç:** 100 X'te AILS-II %0,0456, HGS %0,0881, AILS-PR %0,0977 (10n s); örneklerin %71'inde ortalama, %88'inde en iyi çözüm AILS-II. **Küçük örneklerde (yaklaşık 100–214 müşteri) AILS-II diğerlerinden daha zayıf**, boyut büyüdükçe belirgin biçimde daha iyi; Arnold vd. 10 örnek: AILS-II %0,3868, AILS-PR %2,12, HGS %2,9992. Donanım dönüşümü yok; FILO, SISR ve KGLS ile karşılaştırma yok.
* **Ablasyon yok:** iki aşamalı tasarımın katkısı yalnız genel karşılaştırmayla destekleniyor.
* **Bizim için sonuç:** x1 (n < 200) AILS-II'nin en zayıf, HGS-CVRP'nin ve Simensen vd.'ne göre yalın HGS'in en güçlü olduğu grup. x1 kapısı bu yüzden en sıkı kapıdır; daha büyük gruplarda HGS ile fark yöntemlerimiz lehine daralabilir.

### The XL Instances and the CVRPLib Best Known Solution Challenge (arXiv 2601.11467)
* 1.000–10.000 müşterili XL kümesi; 30 günlük topluluk yarışmasında 1.932 BKS iyileştirmesi gönderilmiş; further research: LLM destekli algoritma keşfi, kümenin ileride deneysel kıyaslama için kullanılması. Örnek ve BKS bağlantısı CVRPLIB (yalnız özet okundu; çözücü ve süre ayrıntıları okunmadı).
* **Bizim için:** n ≤ 1000 hedefimizin dışında; ana çalışma kapsamı dışı, yalnız "future work" cümlesi için.

### AILS-AHD, Xie vd. (arXiv 2602.23092 v2)
* AILS içinde LLM ile ruin sezgiseli üretimi; AILS-II ve HGS ile karşılaştırma; CVRPLIB büyük örneklerden 10'unda 8'inde yeni BKS (yazarların iddiası). **Yalnız özet okundu; kod/veri bağlantısı yok; sınırlılık ve gelecek çalışma bilgisi okunmadı.** Makalede yalnız ilgili çalışma olarak anılabilir, "yeni BKS" iddiası yazarlara atfedilerek.

## 2. Tasarım kontrolü (D1–D9'a göre)
* D1–D9'da olmayan ama okumalardan çıkan adaylar: SREX çaprazlama (PyVRP), hedef uygun oranı 0,43 (PyVRP) ve güncelleme aralığı, (3,0)/(3,3) operatör varyantları, "static move descriptors" (FILO; hız), HGS'e R&R veya set-partitioning ekleme (Vidal 2022'nin kendi önerisi). Hiçbiri ölçülmedi; ablasyon merdivenine eklenmesi karar gerektirir.
* D3 (k = 20, simetrik) ve D4 (daire dilimi) Vidal 2022 ve PyVRP (granüler 20, simetrik) ile tutarlı.
* Ayarlama pratiği: HGS-CVRP ve PyVRP devralınmış değerler; FILO elle ve değerlendirdiği kümede; AILS-II elle ve değerlendirdiği kümede; HGSRR ve SISRs benzer. Bizim hold-out irace (28 eğitim / 139 test) literatürdeki pratikten sıkı: makalede bu karşılaştırma yapılabilir.

## 3. Doğrulanması gerekenler (atıftan önce)
1. AILS-II süre sınırı: 10·n mi 3·n mi (PDF + INFORMS deposu betiği).
2. HGS-CVRP makalesinde CPU dönüşümü gerçekten yok mu; bizdeki 1,119 çarpanının kaynağı.
3. HGS-CVRP, FILO ve AILS-II depo lisansları (LICENSE dosyaları).
4. SISRs yayımlanmış sürüm (TS 54(2):417–433) ve Vidal vd. 2012 (OR 60(3)) hâlâ okunmadı.
