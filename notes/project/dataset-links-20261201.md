# Veri seti bağlantıları (1 Aralık 2026)

Etiketler: **✓** = bu oturumda web aramasında sayfa görüldü; **N** = projedeki nottan alındı, erişim denenmedi; **?** = doğrulanmadı. Lisanslar kontrol edilmedi (her depodaki LICENSE dosyasına bakılmalı).

## 1. Çalışmadaki 167 örneğin kaynakları
* **CVRPLIB (ana portal, tüm CVRP kümeleri + .sol BKS dosyaları):** https://galgos.inf.puc-rio.br/cvrplib/ ✓ (BKS dosyaları: `.../cvrplib/en/download/instance-set-bks/{id}`, X = 17, CMT = 13, Golden = 15, N).
* **X (100), CMT (14), Golden (20):** dosyalar https://github.com/vidalt/HGS-CVRP/tree/main/Instances/CVRP (N; ham dosya kalıbı `https://raw.githubusercontent.com/vidalt/HGS-CVRP/main/Instances/CVRP/X-n101-k25.vrp`). X makalesi (Uchoa vd.) ön baskı: https://optimization-online.org/wp-content/uploads/2014/10/4597.pdf ✓
* **Cordeau MDVRP (33):** NEO (Málaga) https://neo.lcc.uma.es/vrp/?p=277 ✓ (33 örnek + 33 en iyi çözüm dosyası; sayfa 2013 tarihli); dosya biçimi https://neo.lcc.uma.es/vrp/?p=268 ✓; arşiv `https://neo.lcc.uma.es/vrp/wp-content/data/instances/cordeau/C-mdvrp.zip` ve `.../C-mdvrp-sol.zip` (N); GitHub yansısı https://github.com/STOM-Group/MDVRP-Instances (N, GPL-2.0).

## 2. Çalışma dışında kalan aileler (242 örnek)
* **A, B, P, E, F, M, tai, Li:** CVRPLIB portalı ✓. NEO'nun klasik CVRP sayfası: https://neo.lcc.uma.es/vrp/vrp-instances/capacitated-vrp-instances/ ✓
* **DIMACS (12 = 6 Loggi + 6 ORTEC, gerçek veri):** https://dimacs.rutgers.edu/programs/implementation-challenges/vehicle-routing/implementation-challenge-vehicle-routing/capacitated-vrp ✓ (sayfa, seçili örneklerin GitHub'da da olduğunu söylüyor; bağlantısını görmedim).
* **AGS / Belçika (10, 3.000-30.000 müşteri):** Arnold, Gendreau, Sörensen raporu https://www.cirrelt.ca/documentstravail/cirrelt-2017-75.pdf ✓; örnekler CVRPLIB'de ✓; `antor.uantwerpen.be/routingsolver` (N, erişim denenmedi).
* **XL (100, 1.000-10.000 müşteri):** https://arxiv.org/abs/2601.11467 ✓; BKS yarışması https://galgos.inf.puc-rio.br/cvrplib/en/bks_challenge/overview ✓; makale, Python örnek üreticisinin CVRPLIB'de olduğunu söylüyor ✓.
* **XML100 (10.000 örnek, 100 müşteri, ML eğitimi için):** https://galgos.inf.puc-rio.br/cvrplib/en/xml100 ✓ ; makale bağlantısı https://openreview.net/forum?id=yHiMXKN6nTl ✓; `vrplib` paketiyle indirilemez ✓.
* **XXL (1 milyon müşteriye kadar):** Accorsi ve Vigo, "Routing One Million Customers in a Handful of Minutes", https://cris.unibo.it/bitstream/11585/982008/1/Routing_One_Million_Customers_in_a_Handful_of_Minutes.pdf ✓

## 3. Yakın varyantlar (kapsam genişlerse)
* NEO VRP merkezi (CVRP, VRPTW, MDVRP, MDVRPTW, periyodik vb.): https://neo.lcc.uma.es/vrp/?p=252 ✓; MDVRPTW (20 örnek): https://neo.lcc.uma.es/vrp/?p=279 ✓
* SINTEF TOP, Solomon: https://sintef.no/projectweb/top/vrptw/solomon-benchmark ✓; Gehring ve Homberger (200-1000 müşteri, hiyerarşik amaç: önce araç sayısı): https://sintef.no/projectweb/top/vrptw/homberger-benchmark ✓
* Letchford ve Salazar-González, 240 örnek (asimetrik/simetrik, birim/genel talep): https://data.mendeley.com/datasets/kcc52cw4zs ✓ (lisans bakılmadı). Projede asimetrik mesafe şimdilik desteklenmiyor (23 Kasım kararı).
* SVRPBench (stokastik, çok depolu, 500+ örnek, 1000 müşteriye kadar; NeurIPS 2025 D&B): https://github.com/yehias21/vrp-benchmarks ✓

## 4. Veri okuma araçları
* `vrplib` (Python; `pip install vrplib`; `download_instance`, `download_solution`, `list_names`; Solomon biçimini de okur): https://github.com/PyVRP/VRPLIB ✓. Paket, bazı örneklerde literatürün dosyada yazandan farklı yuvarlama kuralı kullandığını uyarıyor ✓ (bizdeki okuyucu kuralıyla karşılaştır).
* CVRPLIB.jl (Julia): https://github.com/chkwon/CVRPLIB.jl ✓
* Kendi betiğimiz: VRP-Learn-core `scripts/fetch_instances.sh` + `data/catalogue.tsv` (N).

## 5. Açık kod (referans çözücüler; N, `literature-further-research-20261201.md`)
* HGS-CVRP https://github.com/vidalt/HGS-CVRP (arXiv 2012.10384) · PyVRP https://github.com/PyVRP/PyVRP (arXiv 2403.13795; arşiv https://github.com/INFORMSJoC/2023.0055) · FILO https://acco93.github.io/filo · AILS-II https://github.com/INFORMSJoC/2023.0106

## 6. Dikkat
* Cordeau en iyi bilinen değerleri doğrulanmadı (Vidal vd. 2012 tablosundan kopyalanmalı).
* X-n957-k87 = 85.464 için tarih çakışması var (CVRPLIB BKS sayfası ve XL makalesi: son X iyileştirmesi Haziran 2021). Resmî .sol ile karşılaştırılmadı.
* Zhou vd. 2025 yazarlarının GitHub depoları (Benchmark-Generator, Repository-Collection) bu oturumdaki aramada da bulunamadı; bağlantı verilmedi.
