# Referans çözücü paketi (HGS-CVRP, AILS-II, FILO) — 30 Kasım 2026

Durum: ana koşu GÖNDERİLDİ — iş 155378 (`vrp_ref`, 45 görev, `-tc 32`, 10 tohum, F=268), 30 Kasım 09:54 küme saati (= 17:54 Kuveyt). Sonuçlar `~/vrp_hpc_ref/results/ref_F268`. Tahmini bitiş ≈ 2 saat sonra (≈ 11:55 küme / 19:55 Kuveyt), yuvalar boşsa. Bitince: `scripts/ref_collect.sh` → arşivi sohbete yükle → `analysis/ref_analyze.py`.
Duman testi GEÇTİ (iş 155377, compute-0-1, Xeon E5-2698 v3 2,30 GHz: 11 ok + "smoke test passed").
Dosya: `vrp_hpc_ref.tar.gz` (3.570.136 bayt), sha256 `45087b16bd859d19afcb7cd3d26a05cf5db138ff8de02fc0aa68d80710cab2b6` (kümede doğrulandı; ilk doğrulama yükleme bitmeden çalıştığı için FAILED verdi, ikincisi OK).

## Neden sandbox'ta derlendi
Küme: gcc 4.8.5, cmake 3.10.2, Java 1.8.0_151 (yalnız giriş düğümünde), git 1.8.3.1, `module avail` boş. HGS-CVRP C++17 ve cmake >= 3.15, COBRA/FILO C++17 ve cmake >= 3.16 istiyor (CMakeLists'ten okundu). Kümede derlenemez. Sandbox: Ubuntu 24.04, gcc 13.3.0; ikililer statik; AILS-II `javac --release 8` (class sürümü 52).

## Kaynaklar (30 Kasım'da shallow clone)
HGS-CVRP 1a92795 (2025-03-26) · COBRA 58513f3 (2025-07-31) · FILO 0fe9474c0 (2026-08-29) · AILS-II (INFORMSJoC/2023.0106) 4ff3611 (2024-06-12).

## Yapılan tek değişiklikler
- COBRA ve FILO CMakeLists: `-march=native` yerine `-march=x86-64-v2 -mtune=generic` (native, derleme makinesinin işlemcisine göre derler; kümede çalışmayabilir). Kümede HGS ve FILO açıldı ve koştu.
- FILO: `-DTIMEBASED_TERMINATION=ON` (süre bazlı bitiş, `--time` saniye).
- AILS-II yaması (89 satır, `patches/ails_seed_and_print.patch`): (1) tüm `new Random()` çağrıları `-Dails.seed=<n>` ile tohumlanır (README'de tohum parametresi yok; özgün kod her çalışmada zamana bağlı tohum kullanıyor); (2) bitişte en iyi çözüm `BEST_SOLUTION_BEGIN/END` arasında basılır ki maliyet bağımsız doğrulanabilsin. Algoritma, parametre ve durdurma kuralı aynı. Aynı tohum + iterasyon sınırı = aynı arama yolu (test edildi).
- AILS-II'ye `-best` VERİLMEZ (verilirse o değere ulaşınca erken durur).

## Kümede sonradan yapılan değişiklik (Java)
Hesaplama düğümünde (compute-0-1) `java` yok; giriş düğümünde var (`/usr/bin/java` → OpenJDK 1.8.0_151, el7_4 b12). `qsub -V` çözmedi (iş 155376). Çözüm: giriş düğümündeki JRE (126 MB) `cp -rL` ile (bağlantılar açılarak) paketin içine `~/vrp_hpc_ref/jre` olarak kopyalandı (ev dizini ortak) ve `scripts/ref_run_task.sh` ile `scripts/smoke_ref.sh` içinde `cd` satırından sonra bir satır eklendi: `[ -x jre/bin/java ] && PATH="$PWD/jre/bin:$PATH"`. `jre_links/` (bağlantılı ilk kopya) silinebilir. Değişiklik kümedeki `BUILD_INFO.txt` sonuna da yazıldı (sonuç arşivinde görünür). Bu iki betik arşivdeki sürümden bir satır farklı; sandbox kopyası ve arşiv sha256'sı güncellenmedi.

## Protokol
15 X örneği (test bölünmesi, n < 200, toplam n = 2258; veri md5'leri v2a ile aynı), her biri 3 çözücü × 10 tohum. Bütçe B = round(268 n / 100) saniye, üçü için eşit (adil değerlendirme kararı). Bir görev = (örnek, çözücü), 10 tohum art arda, 1 yuva; 45 görev, en büyük örnek önce.

## Maliyet (tahmin)
Çözücü başına 16,8 çekirdek-saat, toplam 50,4; sonda ve JVM başlangıcı dahil 51,0. 32 yuvada tahmini bitiş ≈ 2,0 saat (45 görev, ikinci dalga 13 görev); görev süreleri 45–90 dk. Onay 30 Kasım'da verildi (blok yapıştırılarak).

## Doğrulama
Sandbox: `smoke_ref.sh` geçti; `analysis/ref_analyze.py` her çözümü yeniden denetler (kapasite, kapsama, yuvarlanmış Öklid maliyeti); bozuk çözüm ve yanlış bildirilen maliyet testlerinde yakaladı. Küme: duman testi geçti (iş 155377).

## Çalıştırma farkları (makalede belirtilecek)
1. Bizim yöntemler pilotla süreye kalibre edilmiş sabit iterasyon bütçesiyle koşuyor; referanslar saat ile duruyor → yavaş/dolu düğüm referansları dezavantajlı yapar. `probe.csv` (v2a'daki SISR sondası) her tohumdan önce yazılır.
2. HGS CPU zamanı, FILO ve AILS-II duvar zamanı ölçer.
3. FILO tam saniye ister; B üçü için de tam saniyeye yuvarlanır.
4. JVM ek iş parçacığı kullanır (JIT; serial GC seçildi) ve ≈1 s başlangıç süresi AILS-II saatinin dışındadır.
5. Anytime iz: HGS (`sol/*.PG.csv`) ve AILS-II (log) var; FILO yok, yalnız nihai maliyet.
