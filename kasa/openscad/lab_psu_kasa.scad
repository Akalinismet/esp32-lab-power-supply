// =====================================================================
//  3 KANALLI LAB GÜÇ KAYNAĞI – 3D BASKI KASA (parametrik OpenSCAD)
//  Tüm ölçüler mm. Değiştirmek istediğin değerleri bu bölümden düzenle,
//  sonra F6 (Render) → File > Export > STL.
//
//  Koordinatlar (montaj):  X = genişlik (-W/2 .. W/2, sol → sağ, önden bakınca)
//                          Y = derinlik (0 = gövde ön yüzü → arkaya doğru artar)
//                          Z = yükseklik (0 = taban altı)
//  Ön panel Y = -PANEL_T..0, arka panel Y = D..D+PANEL_T.
// =====================================================================

/* [Hangi parça?] */
// montaj = tüm kasa + kukla modüller (kontrol için). Diğerleri baskı yönünde tek parça.
PARCA = "montaj"; // [montaj, test_parcasi, tava, plaka_ch1, plaka_ch2, plaka_ch2_m2, plaka_mp1584, plaka_bara, plaka_klemens, kapak, on_panel, arka_panel, sap_kolu, sap_boru_a, sap_boru_b, ayak]
KUKLA_GOSTER = true;     // montajda modül kuklaları
PATLAT = 0;              // montajda parçaları ayır (0 = kapalı, ör. 60)

/* [Ana ölçüler] */
W = 250;           // gövde genişliği
D = 246;           // gövde derinliği (paneller hariç)
H = 130;           // gövde yüksekliği (ayaklar hariç)
DUVAR = 3;         // kapak yan duvarı / üst plaka kalınlığı
TABAN = 3;         // tava taban kalınlığı
TAVA_H = 20;       // tava yan rayı yüksekliği (kapak bunun üstüne oturur)
PANEL_T = 4;       // ön / arka panel kalınlığı
TOL = 0.3;         // genel baskı toleransı

/* [Bağlantı elemanları] */
INSERT_D = 4.0;    // M3×4.5 pirinç insert (Robo90 R001727) deliği; insert yoksa 2.6 (vida doğrudan plastiğe)
INSERT_L = 6;      // derinliği (insert 4.5 mm + 1.5 mm pay)
DISTANS_D = 2.6;   // modül distansları: vida doğrudan plastiğe (insert sayısı 20'de kalsın diye)
M3_GECIS = 3.4;    // M3 vida geçiş deliği
M3_HAVSA = 6.4;    // havşa başı çapı
M6_GECIS = 5.4;    // sap pivot cıvatası: M5 × 25 (isim geriye uyum için M6_ kaldı)
M6_SOMUN = 8.2;    // M5 somun anahtar ağzı (altıgen)
KAP_TIRNAK_PAY = 0.4;   // kapak duvarında tırnak boşluğu
TIRNAK_T = 5;      // tava → kapak bağlantı tırnağı kalınlığı (içe doğru)

/* [Ayaklar] */
AYAK_D = 20; AYAK_H = 8; AYAK_YUVA = 1.5;
AYAK_X = 105; AYAK_Y = 18;     // merkezlerin kenardan konumu

/* [Ön panel delikleri – parça gelince kumpasla doğrula] */
EKRAN_X = -70; EKRAN_Z = 80;      // 08.12: PCB 100.5 genişlik → -72'de sol duvara 0.25 mm giriyordu
//      // Rev F: USB-PD soketine yer açmak için 8 mm yukarı
EKRAN_PENCERE = [76.4, 52];          // 08.12 ölçüm: görünür alan (kart kenarına 14.2 sol / 9.9 sağ / 1.5 üst-alt)
EKRAN_PENCERE_OFS = (14.2 - 9.9)/2;  // görünür alan merkezi kart merkezinin 2.15 mm sağında (konnektör sağda)
//            // Nextion NX4832K035 görünür alan + pay
NEXTION_PCB = [100.5, 55, 1.5]; NEXTION_KONN_H = 5.3;   // 08.12 ölçüm
NEXTION_DELIK = [[-47.3,-24.55],[47.3,-24.55],[-47.3,24.55],[47.3,24.55]]; // Ø3.3, kenardan 1.3 boşluk → merkez 2.95 // modül delikleri (ekran merkezine göre)
NEXTION_DISTANS_H = 3.9;   // cam önü→PCB önü 3.6 + 0.3 pay (rezistif dokunmatik: cama baskı olmasın)
// USB-PD şarj soketi (Voltaj MTR-48476): ön çerçeve 91×43, gövde geçmeli. KESİMİ KUMPASLA ÖLÇ!
USB_X = -72; USB_Z = 33;   // 07.12: çerçeve alt köşedeki panel vidasının başını örtmesin diye 30 → 33
// 07.12: UCC-316 ürün çizimi — çerçeve 89 × 41 × 5, arka gövde 59 × 30.4 × 16, 2 × Ø4.5 kulak 72.9 aralıklı (uzun eksende).
// Panelde yatay: uzun kenar X'te. Vidalı: M3×12 önden + somun içten (geçme tırnağı yok).
USB_CERCEVE = [89, 41];              // ön çerçeve (kukla / yazı)
USB_KESIM = [59.6, 31];              // gövde 59 × 30.4 + pay
USB_KESIM_R = 2;                     // kesim köşe yarıçapı
USB_VIDA_ARALIK = 72.9;
USB_GOVDE_DERIN = 16;
USB_TIRNAK_T = 2.0;                  // geçme tırnakları için içten inceltilmiş panel kalınlığı
USB_CEP_PAY = 3;
KOLON_X = -4;   // 08.12: Nextion konnektörüne +2 mm pay (Drn958 M16x1, kafa Ø33x14, arkada 29.5)
ACIL_D = 16.3; ACIL_Z = 95;          // Drn958: M16x1 diş (9.5), kafa Ø33 x 14 önde, panel arkası 29.5 ±0.5, çentik yok
ACIL_CENTIK = [0, 0];                // Ø16 gövdede çentik yok (Ø22 buton için [3.4, 1.9])
MIC_X = -16; MIC_Z = 30; MIC_D = 2.5; // INMP441 ses deliği (modül arkadan, köpük contalı)
MIC_CERCEVE = [14.5, 3];             // 08.12: yaygın INMP441 kartı Ø14 yuvarlak (iki yanı 12'ye düz) ya da 14x14 kare; ikisi de oturur. Delik kartın ortasında
ENKODER_D = 7.2; ENKODER_Z = 52;     // EC11 boyun Ø6.6 (M7x0.75), dişli boy 6.8
// KY-040 kartı (08.12 ölçüm): 26.7x19x1.3, kart önü→boyun ucu 13, gövde 11.8x11.5x6.2, mil 27 (kart önünden), D mil
ENK_CEP = [12.3, 12.0, 1.5];         // panel arkasında kare gövde cebi: dönme engeli + 2.5 mm et (somuna 4.3 mm diş kalır)
// Topuz (D mil; çap/düz yüz ölçülecek, EC11 standardı 6.0 / 4.5)
TOPUZ_D = 28; TOPUZ_H = 18; TOPUZ_MIL_D = 6.0; TOPUZ_MIL_DUZ = 4.5; TOPUZ_MIL_DERIN = 12.5; TOPUZ_D_BOY = 7; TOPUZ_PAY = 0.15;  // D kısmı uçtan 7 mm, gerisi yuvarlak
TOPUZ_ETEK_IC = 15;                  // somun + pulun içine girdiği etek boşluğu
OUT_D = 15.9; OUT_X = 5; OUT_Z = 18; // DC180 ışıklı yaylı buton: gövde Ø15.4 x 12 diş, ön çerçeve Ø17.5, somun Ø18.1, arkada 23.5
KANAL_X = [34, 69, 104];
BANANA_D = 4.4;  BANANA_ARTI_Z = 80; BANANA_EKSI_Z = 54;   // 08.12: M4 saplama (Ø3.8, 14.4 diş), başlık Ø15 x 15.6, somun 7.5, arkada 20.2, lehimli
TOGGLE_D = 12.2; TOGGLE_Z = 32;      // 08.12: DC153 benzeri, boyun Ø11.5x9, gövde 28.8(dikey)x15.3, arkada 28.2, vidalı uçlar arkaya, kol 16.8 → gövde z 17.6..46.4 (LED somunu ve banana − somunu arasında)
// 07.12: kanal başına "giriş açık" LED'i — IC-224 metal 5 mm LED soketi, toggle'ın solunda. Delik ölçülecek (tipik M8).
LED_D = 7.9; LED_DX = 0; LED_Z = 10;
LED_CEP = [12.5, 1.0];               // 08.12 IC-224: diş Ø7.5 x 6.6, yaka Ø9, somun 11, arkada 14.5 → arkadan Ø12.5 x 1 cep, somuna 3.6 mm diş
//   // 07.12: toggle'ın ALTINDA (somun tavanın tabanına değmesin diye z ≥ 9.5)

/* [Arka panel] */
IEC_X = -90; IEC_Z = 80;
// 05.12: İsmet'in yüklediği datasheet (AERODEV PNF201-GFS, S tipi: vidalı flanş, sigorta + anahtar, EMI filtreli):
// panel kesimi 30 × 49 (R3), 2 × Ø4.5 delik 40 mm aralık, flanş 49 × 58, gövde 29.5 × 48.5 × 44 (+ uçlar → 58).
// Elindeki soket geçmeli (vidasız) tipse IEC_TIP = "gecmeli" yap (eski 27.6 × 47.8 kesim + tırnak cebi).
IEC_TIP = "vidali";                  // [vidali, gecmeli]
IEC_VIDALI_KESIM = [30, 49]; IEC_VIDALI_R = 3; IEC_VIDA_ARALIK = 40; IEC_FLANS = [49, 58]; IEC_GOVDE = [29.5, 48.5, 44];
IEC_KESIM = [27.6, 47.8];            // sigortalı-anahtarlı C14 modül kesimi (genişlik, yükseklik)
IEC_TIRNAK_T = 1.8;                  // geçmeli tırnaklar için incelen panel kalınlığı
IEC_CEP_PAY = 5;                     // inceltme cebinin kesimden taşma payı
FAN_X = 82; FAN_Z = 50; FAN_DELIK_ARALIK = 50; FAN_IZGARA_R = 28;
SIGORTA_X = 20; SIGORTA_Z = 95; SIGORTA_D = 10.6; SIGORTA_DUZ = 10.0; // CH1 20 A devre kesici (ST-1 çizimi, 05.12): D delik Ø10.6, düz kenar 10; M10 boyun, Ø18.5 tırtıllı somun; gövde 28 × 13 × 34
// USB-C programlama portu (Voltaj: Type-C 2.0 panel montaj uzatma, 30 cm). Flanş önde, gövde kesimden geçer. ÖLÇ!
USBC_X = 30; USBC_Z = 60;              // 03.12: CH2 modülünün üstünde kalsın diye 45 → 60
USBC_KESIM = [16, 10];               // kalıplı gövde + pay
USBC_KESIM_R = 2;
USBC_DELIK_ARALIK = 28;              // M3 flanş delikleri (merkezden merkeze) — ölçü yok: delikler 26…31 mm arası uzun yarık
USBC_YARIK = [26, 31];
USBC_DELIK_D = 3.4;

/* [Sap / eğim ayağı] */
PIVOT_Y = 42; PIVOT_Z = 36;          // yan duvardaki pivot merkezi
SAP_R = 110;                         // pivot – boru merkez mesafesi
SAP_KOL_EN = 16; SAP_KOL_T = 6;
SAP_DISK_D = 34; BOSS_D = 38; BOSS_T = 0;   // BOSS_T>0 yaparsan kapak 256 mm tablayı aşar
DIS_SAYISI = 24; DIS_H = 1.2;        // kilitleme yıldızı (15° adım)
BORU_D = 12.3;                       // Ø12 alüminyum boru (SAP_BORU = "aluminyum" ise)
SAP_BORU = "baski";                  // [baski, aluminyum] – baski: 2 parçalı geçmeli + vidalı basılı boru
BORU_GOVDE_D = 20;                   // basılı boru gövde çapı (tutma yeri)
BORU_DUZ = 5;                        // alttaki düz yüzün merkeze uzaklığı (baskı tabanı + dönme önleyici D)
PIM_D = 12;                          // kola giren uç pimi
GECME_D = 14; GECME_L = 25;          // ortadaki geçme (erkek) çap / boy
GECME_BOSLUK = 0.25;                 // dişi yuva boşluğu (sıkıysa artır)
GECME_VIDA = 3.4; GECME_SOMUN = 5.7; // M3 × 16 + somun

/* [Yazılar] */
YAZI = true;
YAZI_DERIN = 0.6;                    // panele oyma derinliği
FONT = "Liberation Sans:style=Bold";

/* [Gizli] */
$fn = 48;
e = 0.01;

// --------------------------------------------------------------------
//  SMPS – Mervesan MT-200-24 (datasheet + kumpas, 03.12.2026)
//  Klemensler ARKAYA bakar (IEC tarafı). Havalandırmalı sağ yanı sol duvara bakar → 15 mm boşluk.
//  Alttan 4 × M3×10, tabanda Ø10 × 2 ped (diş derinliği 5 mm → M3×10 tam sınırda, montajda denendi).
// --------------------------------------------------------------------
SMPS_OLCU = [97.7, 160, 30];           // en (X) × boy (Y) × yükseklik
SMPS_X0 = -107;                        // sol duvar iç yüzü -122 → 15 mm hava boşluğu
SMPS_Y1 = 202;                         // klemens kenarı (arka); önü SMPS_Y1-160 = 42
SMPS_PED_H = 2; SMPS_PED_D = 10; SMPS_DELIK = 3.6;
// delikler: klemens kenarından 23.5 / 101.5, SMPS'in sağ kenarından (= kasada -X tarafı) 32 / 64
SMPS_DELIKLER = [for (dy = [23.5, 101.5], dx = [32, 64]) [SMPS_X0 + dx, SMPS_Y1 - dy]];

// --------------------------------------------------------------------
//  Montaj ızgarası: modüller basılı adaptör plakalarla bu boss'lara vidalanır.
//  Adım 20.32 mm = 8 × 2.54 → delikli plaket delikleri ızgaraya denk gelir.
//  Boss Ø7 × 5 mm, Ø2.6 kılavuz delik (M3×8 doğrudan plastiğe).
// --------------------------------------------------------------------
IZ_ADIM = 20.32; IZ_BOSS_D = 7; IZ_BOSS_H = 5; IZ_KILAVUZ = 2.6;
IZ_X0 = 2; IZ_Y0 = 46;
IZGARA = concat(
  [for (i = [0:5], j = [0:9]) [IZ_X0 + i*IZ_ADIM, IZ_Y0 + j*IZ_ADIM]],      // sağ bölge: x 2..104, y 46..229
  [for (i = [1:3], j = [8:9]) [IZ_X0 - i*IZ_ADIM, IZ_Y0 + j*IZ_ADIM]]       // SMPS klemensleri arkası: 5 V / 12 V buck, bara
);
KAB_H = 3; KAB_T = 2;                  // taban kaburgaları (modül plakaları z = 8'de, kaburga üstü z = 6)

// Yerleşim planı (yalnız kukla / kontrol için): [ad, [x0,y0], [en,boy], yükseklik]
// 08.12: KONTROL KARTI ARA KATI — 100x100 pertinaks, MP1584'ler ve +24 V klemensin üstünde
KK_PERT = [100, 100, 1.6];           // pertinaks (08.12: eldeki plaket 10x10 cm)
KK_X0 = 16; KK_Y0 = 77;              // pertinaks sol-ön köşesi: klemens vidaları (x 12.2) açıkta kalsın diye +3; CH1 (y 178.6) önce biter
KK_Z = 60;                           // pertinaks alt yüzü
KK_T = 3; KK_BOSS_H = 7; KK_KABURGA_H = 4;  /* kaburga üstü ile pertinaks arası 3 mm: alt yüz lehimleri değmez */   // plaka kalınlığı, pertinaks boss'u (lehim/bacak boşluğu), üst kaburga
KK_PLAKA_Z = KK_Z - KK_BOSS_H - KK_T;        // = 50 → metal aralayıcı boyu = 50 - (TABAN+IZ_BOSS_H) = 42
KK_ARALAYICI = [[2,3],[4,3],[2,6],[4,6]];    // ızgara S3/S5 × R4/R7 (S2 klemens plakasına değiyor)
KK_PERT_DELIK = [[4,4],[96,4],[4,96],[96,96],[50,4],[50,96]];   // pertinakste açılacak Ø3.2 delikler (yerel)
KK_SERIT = 8;                        // plaka şerit genişliği
KK_KOSE_INSERT = true;               // 4 köşe boss'unda M3 pirinç insert (istif aralayıcısının erkek ucu buraya); ortadaki 2 boss Ø2.6 kılavuz
KK_KAT2 = true; KK_KAT_ARALIK = 25;  // 2. kat: 100x100 pertinaks, 4 köşede M3 erkek-dişi 25 mm aralayıcı (1. kat üstü z 61.6 → 2. kat altı z 86.6)
MODULLER = [
  ["CH3 400W boost",    [ 38,  42], [77, 48], 25],
  ["Role + Q11 karti",  [  4,  42], [28, 55], 20]
];

// --------------------------------------------------------------------
//  ADAPTÖR PLAKALARI (ölçülen modüller). Montaj koordinatlarında tanımlı.
//  [ad, pcb sol-ön köşe [x,y], pcb [en(X), boy(Y)], modül delikleri (pcb köşesine göre),
//   distans yüksekliği, ızgara vidaları [[x,y] montaj koord.], soğutucu taşması [X, Y], toplam yükseklik (pcb altı→tepe)]
// --------------------------------------------------------------------
// CH1 300 W 20 A (04.12.2026, İsmet): PCB 59 × 44.3, 4 × Ø3.6 delik (kenarlardan 1.3 boşluk → merkez 3.1),
// alt bacak 1.3 mm + soğutucu vida başları, toplam 26.3, soğutucular uzun kenarlardan 3 mm taşar, fan yok.
// Uzun kenar X'te: kanatçık arası kanallar Y yönünde → arka fanın havası doğrudan soğutucudan geçer.
// Çıkış klemensi + CV/CC potları -X kenarında (ön paneldeki CH1 jakına doğru), giriş + anahtar + LED +X (duvar) kenarında.
CH1_PCB0 = [52, 178.6]; CH1_PCB = [59, 44.3];
CH1_PLAKA = ["CH1", CH1_PCB0, CH1_PCB, [for (x = [3.1, 59-3.1], y = [3.1, 44.3-3.1]) [x, y]], 6,
             [for (i = [3,5], j = [7,8]) [IZ_X0 + i*IZ_ADIM, IZ_Y0 + j*IZ_ADIM]], [0, 3], 26.3, "m3", 0];
// CH2 LM2577+LM2596 CC/CV (XW036FR4) (04.12.2026, İsmet + 10 fotoğraf): PCB 48.5 × 36.5, 2 × Ø1.9 delik
// (merkezler: giriş kenarından 7.4 / pot kenarından 6.1 ve giriş kenarından 31.5 / pot karşısı kenardan ≈1.4),
// yükseklik 13, alt bacak 0.7, giriş pedleri bir kısa kenarda, çıkış pedleri + 3 SMD LED diğerinde, 3 pot uzun kenarda (üstten).
// Kasada: uzun kenar Y'de; çıkış ön (-Y, kontrol kartındaki RS2 shunt'a), giriş arka (+Y), potlar +X (CH1 ile arasındaki boşluğa).
// Ø1.9 delik M2 vidaya dar → iki seçenek: "pim" (Ø1.6 pim, ucu havyayla ezilir) ya da "m2" (deliği Ø2.2'ye büyüt, M2×8).
CH2_PCB0 = [0, 180]; CH2_PCB = [36.5, 48.5];
CH2_BAGLANTI = "m2";                   // [pim, m2] — 05.12: pimler kırıldı, M2 sürümü kullanılıyor
CH2_PLAKA = ["CH2", CH2_PCB0, CH2_PCB, [[36.5-6.1, 48.5-7.4], [1.4, 48.5-31.5]], 4,
             [[IZ_X0 + IZ_ADIM, IZ_Y0 + 7*IZ_ADIM], [IZ_X0, IZ_Y0 + 8*IZ_ADIM]], [0, 0], 13, CH2_BAGLANTI, 90];
PLAKALAR = [CH1_PLAKA, CH2_PLAKA];
DISTANS_DIS = 7;                       // basılı distans çapı (Ø2.6 kılavuz, M3×8)
PIM_CAP = 1.6; PIM_BOY = 3.4;          // Ø1.9 PCB deliğine; PCB 1.6 + ezilecek 1.8

// --------------------------------------------------------------------
//  MP1584 (5 V lojik + 12 V fan, 05.12.2026): PCB 22 × 17 × 1, delik yok, pedler kısa kenarlara bitişik,
//  alt yüz boş, yükseklik 4, trimpot üstten. Cep: uzun kenarlarda 1 mm duvar, kısa kenarlar açık (ped lehimi).
//  Kart cebe çift taraflı köpük bantla (ya da kenarından sıcak silikonla) tutturulur.
//  Plaka → ızgara: 2 × M3×6, havşa cebi kartın altında kalır (önce plakayı vidala).
// --------------------------------------------------------------------
MP_PCB = [17, 22, 1]; MP_PLAKA_T = 4.5;
MP_YERLER = [["5V", [IZ_X0 + 5*IZ_ADIM, IZ_Y0 + 3.5*IZ_ADIM]], ["12V", [IZ_X0 + 5*IZ_ADIM, IZ_Y0 + 5.5*IZ_ADIM]]];   // kart merkezleri; Vin +Y (arka), Vout -Y

// --------------------------------------------------------------------
//  GND BARASI – pirinç nötr/toprak barası (05.12.2026): 83.5 × 5.9 × 11.5, 12 vida (5 mm adım),
//  tek Ø4.2 montaj deliği (uçlardan 25.6 / 58.3, merkez). TÜM VİDALAR ELEKTRİKSEL OLARAK ORTAK → yalnız GND yıldız noktası.
//  Kasada X boyunca, SMPS klemenslerinin arkasında. Bara deliği ızgara boss'una denk: M3×20 doğrudan boss'a.
//  Plaka (yalıtım + dönmeyi önleyen 2.5 mm kenar) → ızgara 2 × M3×8 (baranın altında, önce plaka).
// --------------------------------------------------------------------
BARA = [83.5, 5.9, 11.5]; BARA_DELIK_UC = 58.0;   // deliğin -X ucuna mesafesi (merkez); diğer uca 25.5
BARA_DELIK_XY = [IZ_X0 - 2*IZ_ADIM, IZ_Y0 + 9*IZ_ADIM];
BARA_X0 = BARA_DELIK_XY[0] - BARA_DELIK_UC;

// --------------------------------------------------------------------
//  +24 V DAĞITIM – 12'li sultan klemens (06.12.2026): 95 × 16.4 × 13.4, adım 7.7, aralarda 11 × Ø3 delik,
//  kablolar uzun kenarlardan girer; köprü halkaları bir yanda, besleme (kırmızı, halka uçlu) ortadan eklendi.
//  Kasada: SMPS'in sağında, S1 sütununun üstünde Y boyunca. Yer için 10 klemense kısaltılır (≈ 80 mm).
//  Köprü halkaları SMPS'e (−X), çıkışlar kasanın ortasına (+X) bakar.
//  Plaka: ortada boydan boya M3 yarığı + altta kayar somun kanalı (klemens delikleri nerede olursa olsun tutar),
//  ızgaraya S1-R4 ve S1-R7'den 2 × M3×6 (havşa cebi, klemensin kenarının altında).
// --------------------------------------------------------------------
KL_ADET = 10; KL_ADIM = 7.7; KL_EN = 16.4; KL_H = 13.4;
KL_BOY = KL_ADET*KL_ADIM + 2.6;
KL_PLAKA_T = 4.5;
KL_CX = IZ_X0 + IZ_ADIM/2 + 0.0;                       // klemens ekseni: S1 ile S2 arası (x ≈ 12.2)
KL_Y0 = 99.5;                                          // klemensin ön ucu
KL_VIDALAR = [[IZ_X0, IZ_Y0 + 3*IZ_ADIM], [IZ_X0, IZ_Y0 + 6*IZ_ADIM]];   // S1-R4, S1-R7
PLAKA_T = 3;                           // adaptör plakası kalınlığı (z = TABAN+IZ_BOSS_H .. +3)

// Tırnak / bağlantı konumları
TIRNAK_SOL_Y = [30, 130, 225];
TIRNAK_SAG_Y = [20, 140, 235];
ON_ALT_X = [-119, -22, 85];   ON_UST_X = [-40, 60, 110];
ARKA_ALT_X = [-60, 30, 105];  ARKA_UST_X = [-60, 30, 105];
BOSS_EN = 10; BOSS_DERIN = 8; BOSS_H = 12;
ALT_BOSS_Z = TABAN + BOSS_H/2;          // panel vida yüksekliği (alt)
UST_BOSS_Z = H - DUVAR - BOSS_H/2;      // panel vida yüksekliği (üst)

// =====================================================================
//  YARDIMCI
// =====================================================================
module insert_delik(l = INSERT_L) cylinder(d = INSERT_D, h = l);
module havsa_delik(t) { // panel içinden geçen havşalı M3 deliği, -Y yönünde yüz
  rotate([-90,0,0]) { translate([0,0,-e]) cylinder(d = M3_GECIS, h = t + 2*e);
                      translate([0,0,-e]) cylinder(d1 = M3_HAVSA, d2 = M3_GECIS, h = (M3_HAVSA-M3_GECIS)/2); }
}
module yuvarlak_kutu(s, r) { // xy köşeleri yuvarlatılmış kutu
  hull() for (x = [r, s[0]-r], y = [r, s[1]-r]) translate([x,y,0]) cylinder(r = r, h = s[2]);
}
module yildiz_dis(r_ic = 8, r_dis = 17) { // pivotta kilitleme dişleri (yüzeyde, +Z)
  for (i = [0:DIS_SAYISI-1]) rotate([0,0,i*360/DIS_SAYISI])
    translate([r_ic,0,0]) rotate([0,90,0]) linear_extrude(r_dis - r_ic)
      polygon([[0,-1.6],[0,1.6],[-DIS_H,0]]);
}
module dikey_yarik(hz, w = 3.6) hull() for (z = [w/2, hz-w/2]) translate([0, w/2, z]) rotate([0,90,0]) cylinder(d = w, h = DUVAR+2*e);   // X duvarında, Y genişliği w, Z boyu hz
module yarik(l, w, h) hull() { translate([w/2,0,0]) cylinder(d=w,h=h); translate([l-w/2,0,0]) cylinder(d=w,h=h); }

// =====================================================================
//  TAVA (alt gövde)
// =====================================================================
module tava() {
  difference() {
    union() {
      cube_c([W, D, TABAN]);                                   // taban
      for (s = [-1,1]) translate([s>0 ? W/2-DUVAR : -W/2, 0, 0]) cube([DUVAR, D, TAVA_H]); // yan raylar
      // kapak bağlantı tırnakları (rayın üstüne taşar)
      for (y = TIRNAK_SOL_Y) translate([-W/2+DUVAR, y-6, TAVA_H-5]) cube([TIRNAK_T, 12, 17]);
      for (y = TIRNAK_SAG_Y) translate([W/2-DUVAR-TIRNAK_T, y-6, TAVA_H-5]) cube([TIRNAK_T, 12, 17]);
      for (y = TIRNAK_SOL_Y) translate([-W/2+DUVAR, y-6, TABAN]) cube([TIRNAK_T, 12, TAVA_H-5-TABAN]);
      for (y = TIRNAK_SAG_Y) translate([W/2-DUVAR-TIRNAK_T, y-6, TABAN]) cube([TIRNAK_T, 12, TAVA_H-5-TABAN]);
      // ön / arka panel vida bossları
      for (x = ON_ALT_X)   translate([x-BOSS_EN/2, 0, TABAN-e]) cube([BOSS_EN, BOSS_DERIN, BOSS_H]);
      for (x = ARKA_ALT_X) translate([x-BOSS_EN/2, D-BOSS_DERIN, TABAN-e]) cube([BOSS_EN, BOSS_DERIN, BOSS_H]);
      // SMPS pedleri
      for (p = SMPS_DELIKLER) translate([p[0], p[1], TABAN-e]) cylinder(d = SMPS_PED_D, h = SMPS_PED_H+e);
      // montaj ızgarası boss'ları
      for (p = IZGARA) translate([p[0], p[1], TABAN-e]) cylinder(d = IZ_BOSS_D, h = IZ_BOSS_H+e);
      kaburgalar();
    }
    // tırnaklardaki insert delikleri (yatay, dışarıdan vida)
    for (y = TIRNAK_SOL_Y) translate([-W/2-e, y, TAVA_H+6]) rotate([0,90,0]) cylinder(d=INSERT_D, h=DUVAR+TIRNAK_T+2*e);
    for (y = TIRNAK_SAG_Y) translate([W/2+e, y, TAVA_H+6]) rotate([0,-90,0]) cylinder(d=INSERT_D, h=DUVAR+TIRNAK_T+2*e);
    // panel boss insertleri
    for (x = ON_ALT_X)   translate([x, -e, ALT_BOSS_Z]) rotate([-90,0,0]) insert_delik();
    for (x = ARKA_ALT_X) translate([x, D+e, ALT_BOSS_Z]) rotate([90,0,0]) insert_delik();
    // SMPS vida delikleri (alttan M3×8)
    for (p = SMPS_DELIKLER) translate([p[0], p[1], -e]) cylinder(d = SMPS_DELIK, h = TABAN+SMPS_PED_H+2*e);
    // ızgara kılavuz delikleri
    for (p = IZGARA) translate([p[0], p[1], TABAN+IZ_BOSS_H-6]) cylinder(d = IZ_KILAVUZ, h = 6+e);
    // ayak yuvaları (alt yüz)
    for (x = [-AYAK_X, AYAK_X], y = [AYAK_Y, D-AYAK_Y]) translate([x, y, -e]) cylinder(d = AYAK_D + TOL, h = AYAK_YUVA + e);
    // SMPS hava kanalı: sol boşlukta taban yarıkları + sol rayda yatay yarıklar
    for (y = [[50, 120], [140, 196]]) translate([-114, y[0], -e]) rotate([0,0,90]) yarik(y[1]-y[0], 5, TABAN+2*e);
    for (y = [[44, 118], [142, 200]], z = [7.5, 13.5])
      translate([-W/2-e, y[0], z]) rotate([0,90,0]) rotate([0,0,90]) yarik(y[1]-y[0], 3.6, DUVAR+2*e);
    // SMPS konum izi (taban üstüne 0.4 mm oyuk çerçeve)
    translate([SMPS_X0, SMPS_Y1-SMPS_OLCU[1], TABAN-0.4]) difference() {
      cube([SMPS_OLCU[0], SMPS_OLCU[1], 1]);
      translate([0.8, 0.8, -e]) cube([SMPS_OLCU[0]-1.6, SMPS_OLCU[1]-1.6, 1+2*e]);
    }
  }
}
// taban kaburgaları: ızgara bölgesinde ağ, önde / arkada boydan boya, SMPS ile ızgara arasında boyuna
module kaburgalar() {
  xs = [for (i = [0:5]) IZ_X0 + i*IZ_ADIM];  ys = [for (j = [0:9]) IZ_Y0 + j*IZ_ADIM];
  for (x = xs) translate([x-KAB_T/2, ys[0], TABAN-e]) cube([KAB_T, ys[9]-ys[0], KAB_H+e]);
  for (y = ys) translate([xs[0], y-KAB_T/2, TABAN-e]) cube([xs[5]-xs[0], KAB_T, KAB_H+e]);
  for (j = [8,9]) translate([IZ_X0-3*IZ_ADIM, ys[j]-KAB_T/2, TABAN-e]) cube([3*IZ_ADIM, KAB_T, KAB_H+e]);
  for (i = [1:3]) translate([IZ_X0-i*IZ_ADIM-KAB_T/2, ys[8], TABAN-e]) cube([KAB_T, IZ_ADIM, KAB_H+e]);
  for (y = [30, 240]) translate([-W/2+DUVAR-e, y-KAB_T/2, TABAN-e]) cube([W-2*DUVAR+2*e, KAB_T, KAB_H+e]);
  translate([-5-KAB_T/2, 30, TABAN-e]) cube([KAB_T, 210, KAB_H+e]);                 // SMPS sağı
  translate([-W/2+DUVAR-e, 30, TABAN-e]) cube([5, 210, KAB_H+e]);                   // sol ray dibi
  translate([W/2-DUVAR-5+e, 30, TABAN-e]) cube([5, 210, KAB_H+e]);                  // sağ ray dibi
}
module cube_c(s) translate([-s[0]/2, 0, 0]) cube(s);
module yuvarlak_kutu_c(s, r) // XY'de ortalanmış, köşeleri yuvarlatılmış kutu (Z: 0..s[2])
  hull() for (dx = [-1,1], dy = [-1,1]) translate([dx*(s[0]/2-r), dy*(s[1]/2-r), 0]) cylinder(r = r, h = s[2]);
// =====================================================================
//  KAPAK (U)
// =====================================================================
module kapak() {
  difference() {
    union() {
      translate([-W/2, 0, H-DUVAR]) cube([W, D, DUVAR]);                     // üst
      for (s = [-1,1]) translate([s>0 ? W/2-DUVAR : -W/2, 0, TAVA_H]) cube([DUVAR, D, H-TAVA_H]); // yanlar
      // panel bossları (üstten sarkan)
      for (x = ON_UST_X)   translate([x-BOSS_EN/2, 0, H-DUVAR-BOSS_H]) cube([BOSS_EN, BOSS_DERIN, BOSS_H+e]);
      for (x = ARKA_UST_X) translate([x-BOSS_EN/2, D-BOSS_DERIN, H-DUVAR-BOSS_H]) cube([BOSS_EN, BOSS_DERIN, BOSS_H+e]);
      // sap pivot bossları (dışta dişli disk) + içte somun yuvası
      for (s = [-1,1]) {
        translate([s*W/2, PIVOT_Y, PIVOT_Z]) rotate([0, s*90, 0]) {
          if (BOSS_T > 0) cylinder(d = BOSS_D, h = BOSS_T);
          translate([0,0,BOSS_T-e]) yildiz_dis(8, BOSS_D/2 - 1.5);
        }
        translate([s*(W/2-DUVAR), PIVOT_Y, PIVOT_Z]) rotate([0, -s*90, 0]) cylinder(d = 18, h = 5);
      }
      // üst plakada sertleştirme kaburgaları
      for (y = [60, 120]) translate([-W/2+DUVAR, y-1, H-DUVAR-6]) cube([W-2*DUVAR, 2, 6+e]);
    }
    // tırnak boşluğu (05.12): tırnak hacmi + 0.4 mm kapaktan çıkarılır. Duvar iç yüzü sıfır boşluklu değiyordu,
    // sol ön tırnak (Y 30) sap pivotunun iç somun boss'una 2 mm giriyordu.
    for (y = TIRNAK_SOL_Y) translate([-W/2+DUVAR-KAP_TIRNAK_PAY, y-6-KAP_TIRNAK_PAY, TAVA_H-5-e]) cube([TIRNAK_T+2*KAP_TIRNAK_PAY, 12+2*KAP_TIRNAK_PAY, 17+KAP_TIRNAK_PAY+e]);
    for (y = TIRNAK_SAG_Y) translate([W/2-DUVAR-TIRNAK_T-KAP_TIRNAK_PAY, y-6-KAP_TIRNAK_PAY, TAVA_H-5-e]) cube([TIRNAK_T+2*KAP_TIRNAK_PAY, 12+2*KAP_TIRNAK_PAY, 17+KAP_TIRNAK_PAY+e]);
    // tava tırnaklarına vida delikleri (havşalı, dışarıdan)
    for (y = TIRNAK_SOL_Y) translate([-W/2-e, y, TAVA_H+6]) rotate([0,90,0]) { cylinder(d=M3_GECIS, h=DUVAR+2*e); cylinder(d1=M3_HAVSA, d2=M3_GECIS, h=1.5); }
    for (y = TIRNAK_SAG_Y) translate([W/2+e, y, TAVA_H+6]) rotate([0,-90,0]) { cylinder(d=M3_GECIS, h=DUVAR+2*e); cylinder(d1=M3_HAVSA, d2=M3_GECIS, h=1.5); }
    // panel boss insertleri
    for (x = ON_UST_X)   translate([x, -e, UST_BOSS_Z]) rotate([-90,0,0]) insert_delik();
    for (x = ARKA_UST_X) translate([x, D+e, UST_BOSS_Z]) rotate([90,0,0]) insert_delik();
    // pivot: M6 deliği + altıgen somun yuvası
    for (s = [-1,1]) {
      translate([s*(W/2+BOSS_T+DIS_H+1), PIVOT_Y, PIVOT_Z]) rotate([0, -s*90, 0]) cylinder(d = M6_GECIS, h = 40);
      translate([s*(W/2-DUVAR-5-e), PIVOT_Y, PIVOT_Z]) rotate([0, s*90, 0]) cylinder(d = M6_SOMUN/cos(30), h = 5, $fn = 6);
    }
    // havalandırma: üst (CH1 üstü) ve yanlar (arka bölge)
    for (i = [0:8]) translate([15, 165 + i*9, H-DUVAR-e]) yarik(95, 3.6, DUVAR+2*e);
    // yan yarıklar DİKEY (05.12): kapak ters basılıyor; yatay 80 mm yarıklar 80 mm köprü demekti, dikeyde köprü 3.6 mm
    for (s = [-1,1], y = [152:8:226]) translate([s>0 ? W/2-DUVAR-e : -W/2-e, y, 40]) dikey_yarik(55);
    // SMPS: üstte yarıklar (sıcak hava çıkışı), sol yanda alçak yarıklar (SMPS'in havalandırmalı yüzü bu tarafa bakar)
    for (y = [70:9:112], x = [-100]) translate([x, y, H-DUVAR-e]) yarik(80, 3.6, DUVAR+2*e);
    for (y = [130:9:193]) translate([-100, y, H-DUVAR-e]) yarik(80, 3.6, DUVAR+2*e);
    for (y = [for (v = [60:7:116]) v, for (v = [143:7:199]) v]) translate([-W/2-e, y, 24]) dikey_yarik(11);
  }
}

// =====================================================================
//  ÖN PANEL  (montaj yönünde: XZ düzlemi, Y = -PANEL_T..0, yüz -Y'ye bakar)
// =====================================================================
module on_panel() {
  difference() {
    union() {
      translate([-W/2, -PANEL_T, 0]) cube([W, PANEL_T, H]);
      // Nextion distansları (arka yüz)
      for (p = NEXTION_DELIK) translate([EKRAN_X+p[0], -e, EKRAN_Z+p[1]]) rotate([-90,0,0]) cylinder(d = 7, h = NEXTION_DISTANS_H);
      // INMP441 yuvası (arka yüz)
      translate([MIC_X, -e, MIC_Z]) difference() {
        translate([-MIC_CERCEVE[0]/2-1.6, 0, -MIC_CERCEVE[0]/2-1.6]) cube([MIC_CERCEVE[0]+3.2, MIC_CERCEVE[1], MIC_CERCEVE[0]+3.2]);
        translate([-MIC_CERCEVE[0]/2, -e, -MIC_CERCEVE[0]/2]) cube([MIC_CERCEVE[0], MIC_CERCEVE[1]+2*e, MIC_CERCEVE[0]]);
        translate([-4, -e, -MIC_CERCEVE[0]/2-2]) cube([8, MIC_CERCEVE[1]+2*e, 3]);   // pin/kablo çıkışı
      }
    }
    // ekran penceresi (ön yüzde 45° pah)
    translate([EKRAN_X+EKRAN_PENCERE_OFS, 0, EKRAN_Z]) {
      translate([-EKRAN_PENCERE[0]/2, -PANEL_T-e, -EKRAN_PENCERE[1]/2]) cube([EKRAN_PENCERE[0], PANEL_T+2*e, EKRAN_PENCERE[1]]);
      hull() {
        translate([-EKRAN_PENCERE[0]/2, -PANEL_T-e, -EKRAN_PENCERE[1]/2]) cube([EKRAN_PENCERE[0], e, EKRAN_PENCERE[1]]);
        translate([-EKRAN_PENCERE[0]/2+1.5, -PANEL_T+1.5, -EKRAN_PENCERE[1]/2+1.5]) cube([EKRAN_PENCERE[0]-3, e, EKRAN_PENCERE[1]-3]);
      }
    }
    for (p = NEXTION_DELIK) translate([EKRAN_X+p[0], -PANEL_T+1.2, EKRAN_Z+p[1]]) rotate([-90,0,0]) cylinder(d = 2.6, h = PANEL_T-1.2+NEXTION_DISTANS_H+e);   // ön yüzde 1.2 mm et kalır (kör delik)
    // USB-PD soketi: kesim + içten inceltme cebi (geçme tırnakları için)
    translate([USB_X, -PANEL_T-e, USB_Z]) rotate([-90,0,0]) yuvarlak_kutu_c([USB_KESIM[0], USB_KESIM[1], PANEL_T+2*e], USB_KESIM_R);
    for (sx = [-1,1]) translate([USB_X + sx*USB_VIDA_ARALIK/2, -PANEL_T-e, USB_Z]) rotate([-90,0,0]) cylinder(d = M3_GECIS, h = PANEL_T+2*e);
    // acil stop + çentik
    panel_delik(KOLON_X, ACIL_Z, ACIL_D);
    translate([KOLON_X-ACIL_CENTIK[0]/2, -PANEL_T-e, ACIL_Z+ACIL_D/2-0.5]) cube([ACIL_CENTIK[0], PANEL_T+2*e, ACIL_CENTIK[1]+0.5]);
    panel_delik(KOLON_X, ENKODER_Z, ENKODER_D);
    translate([KOLON_X-ENK_CEP[0]/2, -ENK_CEP[2], ENKODER_Z-ENK_CEP[1]/2]) cube([ENK_CEP[0], ENK_CEP[2]+e, ENK_CEP[1]]);   // EC11 kare gövde cebi (arka yüz)
    panel_delik(MIC_X, MIC_Z, MIC_D);
    panel_delik(OUT_X, OUT_Z, OUT_D);
    for (cx = KANAL_X) {
      panel_delik(cx, BANANA_ARTI_Z, BANANA_D);
      panel_delik(cx, BANANA_EKSI_Z, BANANA_D);
      panel_delik(cx, TOGGLE_Z, TOGGLE_D);
      panel_delik(cx + LED_DX, LED_Z, LED_D);
      translate([cx + LED_DX, -LED_CEP[1], LED_Z]) rotate([-90,0,0]) cylinder(d = LED_CEP[0], h = LED_CEP[1]+e, $fn = 48);
    }
    // gövde vida delikleri
    for (x = ON_ALT_X) translate([x, -PANEL_T, ALT_BOSS_Z]) havsa_delik(PANEL_T);
    for (x = ON_UST_X) translate([x, -PANEL_T, UST_BOSS_Z]) havsa_delik(PANEL_T);
    if (YAZI) on_panel_yazilari();
  }
}
module panel_delik(x, z, d) translate([x, -PANEL_T-e, z]) rotate([-90,0,0]) cylinder(d = d, h = PANEL_T+2*e);
module yazi_xz(x, z, t, s, hal = "center") // ön yüze oyma yazı
  translate([x, -PANEL_T-e, z]) rotate([90,0,0]) mirror([0,0,1])
    linear_extrude(YAZI_DERIN + e) text(t, size = s, font = FONT, halign = hal, valign = "center");
module on_panel_yazilari() {
  yazi_xz(-117, 121, "LAB PSU", 6, "left");
  yazi_xz(-117, 112.5, "3 KANAL 200 W", 3.2, "left");
  yazi_xz(KOLON_X, 121, "ACIL STOP", 3.2);
  yazi_xz(KOLON_X, 32, "AYAR", 3.2);
  yazi_xz(MIC_X, MIC_Z - 6.5, "MIC", 2.8);
  yazi_xz(OUT_X, 5.5, "OUT", 3.2);   // çerçeve alt kenarı z 9.25
  for (i = [0:2]) {
    cx = KANAL_X[i];
    translate([cx-15, -PANEL_T-e, 107.5]) cube([30, YAZI_DERIN+e, 9]);   // renk dolgusu için çerçeve
    yazi_xz(cx, 101, ["0-22V 20A","1.25-30V 3A","24-55V 3A"][i], 2.8);
    yazi_xz(cx+12.5, BANANA_ARTI_Z, "+", 6);
    yazi_xz(cx+12.5, BANANA_EKSI_Z, "-", 6);
    yazi_xz(cx+9, TOGGLE_Z+9, "I", 3.4);
    yazi_xz(cx+9, TOGGLE_Z-9, "O", 3.4);
  }
}

// =====================================================================
//  ARKA PANEL (montaj yönünde: Y = D..D+PANEL_T, dış yüz +Y)
// =====================================================================
module arka_panel() {
  difference() {
    translate([-W/2, D, 0]) cube([W, PANEL_T, H]);
    // IEC kesimi
    if (IEC_TIP == "vidali") {
      translate([IEC_X, D-e, IEC_Z]) rotate([-90,0,0]) yuvarlak_kutu_c([IEC_VIDALI_KESIM[0], IEC_VIDALI_KESIM[1], PANEL_T+2*e], IEC_VIDALI_R);
      for (s = [-1,1]) translate([IEC_X + s*IEC_VIDA_ARALIK/2, D-e, IEC_Z]) rotate([-90,0,0]) cylinder(d = M3_GECIS, h = PANEL_T+2*e);   // M3×12 + pul + somun
    } else {   // geçmeli: kesim + içten inceltme cebi
      translate([IEC_X-IEC_KESIM[0]/2, D-e, IEC_Z-IEC_KESIM[1]/2]) cube([IEC_KESIM[0], PANEL_T+2*e, IEC_KESIM[1]]);
      translate([IEC_X-IEC_KESIM[0]/2-IEC_CEP_PAY, D-e, IEC_Z-IEC_KESIM[1]/2-IEC_CEP_PAY])
        cube([IEC_KESIM[0]+2*IEC_CEP_PAY, PANEL_T-IEC_TIRNAK_T+e, IEC_KESIM[1]+2*IEC_CEP_PAY]);
    }
    // fan ızgarası (halka yarıklar + 4 kol)
    translate([FAN_X, D-e, FAN_Z]) rotate([-90,0,0]) difference() {
      union() for (r = [9:5:FAN_IZGARA_R]) difference() { cylinder(r = r, h = PANEL_T+2*e, $fn = 72); translate([0,0,-e]) cylinder(r = r-3, h = PANEL_T+4*e, $fn = 72); }
      for (a = [45, 135]) rotate([0,0,a]) translate([-1.5, -FAN_IZGARA_R-1, -1]) cube([3, 2*FAN_IZGARA_R+2, PANEL_T+3]);
    }
    for (dx = [-1,1], dz = [-1,1]) translate([FAN_X+dx*FAN_DELIK_ARALIK/2, D-e, FAN_Z+dz*FAN_DELIK_ARALIK/2]) rotate([-90,0,0]) cylinder(d = M3_GECIS, h = PANEL_T+2*e);
    // CH1 devre kesici
    translate([SIGORTA_X, D-e, SIGORTA_Z]) rotate([-90,0,0]) intersection() {      // D delik, düz kenar üstte (dönmeyi önler)
      cylinder(d = SIGORTA_D, h = PANEL_T+2*e);
      translate([-SIGORTA_D, -(SIGORTA_DUZ - SIGORTA_D/2), -e]) cube([2*SIGORTA_D, 2*SIGORTA_D, PANEL_T+4*e]);
    }
    // USB-C programlama portu: gövde kesimi + 2 × M3 (somun içte)
    translate([USBC_X, D-e, USBC_Z]) rotate([-90,0,0]) yuvarlak_kutu_c([USBC_KESIM[0], USBC_KESIM[1], PANEL_T+2*e], USBC_KESIM_R);
    for (s = [-1,1]) hull() for (a = USBC_YARIK) translate([USBC_X + s*a/2, D-e, USBC_Z]) rotate([-90,0,0]) cylinder(d = USBC_DELIK_D, h = PANEL_T+2*e);   // yarık: 26…31 mm aralığa uyar
    // havalandırma
    for (i = [0:5]) translate([-50 + i*8, D-e, 78]) rotate([-90,0,0]) rotate([0,0,90]) yarik(40, 3.6, PANEL_T+2*e);
    // vida delikleri (havşa dış yüzde)
    for (x = ARKA_ALT_X) translate([x, D+PANEL_T, ALT_BOSS_Z]) mirror([0,1,0]) havsa_delik(PANEL_T);
    for (x = ARKA_UST_X) translate([x, D+PANEL_T, UST_BOSS_Z]) mirror([0,1,0]) havsa_delik(PANEL_T);
    if (YAZI) {
      ay(IEC_X, IEC_Z-(IEC_TIP == "vidali" ? IEC_FLANS[1] : IEC_KESIM[1])/2-6, "230V AC  T3A", 3.2);
      ay(FAN_X, FAN_Z-FAN_IZGARA_R-6, "FAN", 3.2);
      ay(SIGORTA_X, SIGORTA_Z-12, "CH1 20A", 3.2);
      ay(USBC_X, USBC_Z-11, "USB PROG", 3.2);
    }
  }
}
module ay(x, z, t, s) translate([x, D+PANEL_T+e, z]) mirror([1,0,0]) rotate([90,0,0])
  linear_extrude(YAZI_DERIN + e) text(t, size = s, font = FONT, halign = "center", valign = "center");

// =====================================================================
//  SAP KOLU (×2, ayna simetrik değil – aynı parça iki kez basılır)
//  Baskı yönü: düz yatık, dişler yukarıda.
// =====================================================================
module sap_kolu() {
  difference() {
    union() {
      hull() { cylinder(d = SAP_DISK_D, h = SAP_KOL_T); translate([SAP_R, 0, 0]) cylinder(d = 22, h = SAP_KOL_T); }
      translate([0,0,SAP_KOL_T-e]) yildiz_dis(8, SAP_DISK_D/2 - 1);
    }
    translate([0,0,-e]) cylinder(d = M6_GECIS, h = 20);
    // gövde inceltme (hafiflik)
    hull() { translate([SAP_DISK_D/2+6, 0, -e]) cylinder(d = 7, h = SAP_KOL_T+2*e); translate([SAP_R-18, 0, -e]) cylinder(d = 7, h = SAP_KOL_T+2*e); }
    // boru yuvası + M3 sabitleme
    if (SAP_BORU == "aluminyum") translate([SAP_R, 0, -e]) cylinder(d = BORU_D, h = SAP_KOL_T+2*e);
    else translate([SAP_R, 0, -e]) intersection() {   // D delik: düz yüz pivota bakar
      cylinder(d = PIM_D + 2*TOL, h = SAP_KOL_T+2*e);
      translate([-(BORU_DUZ + TOL), -PIM_D, 0]) cube([2*PIM_D, 2*PIM_D, SAP_KOL_T+2*e]);
    }
    translate([SAP_R, 0, SAP_KOL_T/2]) rotate([0,90,0]) cylinder(d = 2.8, h = 12);
  }
}

// =====================================================================
//  BASILI SAP BORUSU (2 parça: A = erkek geçmeli, B = dişi yuvalı)
//  Eksen X boyunca, alttaki düz yüz Z = -BORU_DUZ (baskıda tablaya oturur).
//  Kola giren uçlar D kesitli: kollar ve boru birlikte döner.
// =====================================================================
SAP_IC_X = W/2 + BOSS_T + DIS_H + 0.5;      // kolun iç yüzü
BORU_YARI = SAP_IC_X - 0.4;                 // gövde yarı boyu
module d_kesit_cyl(d, l) intersection() {   // X ekseni boyunca, altı düz silindir
  rotate([0,90,0]) cylinder(d = d, h = l);
  translate([-e, -d, -BORU_DUZ]) cube([l+2*e, 2*d, 2*d]);
}
module boru_yari(erkek) {
  difference() {
    union() {
      // gövde (0 → BORU_YARI) ve kola giren pim
      d_kesit_cyl(BORU_GOVDE_D, BORU_YARI);
      translate([BORU_YARI-e, 0, 0]) d_kesit_cyl(PIM_D, SAP_KOL_T - 0.3);
      if (erkek) translate([-GECME_L, 0, 0]) d_kesit_cyl(GECME_D, GECME_L + e);
    }
    // dişi yuva
    if (!erkek) translate([-e, 0, 0]) intersection() {
      rotate([0,90,0]) cylinder(d = GECME_D + 2*GECME_BOSLUK, h = GECME_L + 0.5);
      translate([0, -GECME_D, -BORU_DUZ - GECME_BOSLUK]) cube([GECME_L+1, 2*GECME_D, 2*GECME_D]);
    }
    // birleştirme vidası (dikey, geçmenin ortasından)
    vx = erkek ? -GECME_L/2 : GECME_L/2;
    translate([vx, 0, -BORU_DUZ-e]) cylinder(d = GECME_VIDA, h = 2*BORU_GOVDE_D);
    if (!erkek) {
      translate([vx, 0, -BORU_DUZ-e]) cylinder(d = GECME_SOMUN/cos(30), h = 3, $fn = 6);      // somun (altta)
      translate([vx, 0, BORU_GOVDE_D/2 - 3]) cylinder(d = 6, h = 5);                          // vida başı (üstte)
    }
    // kol set vidası için pimde kılavuz deliği
    translate([BORU_YARI + (SAP_KOL_T-0.3)/2, 0, 0]) cylinder(d = 2.5, h = 10);
    // uçta küçük pah
    translate([BORU_YARI + SAP_KOL_T - 0.3 - 0.8, 0, 0]) rotate([0,90,0]) difference() { cylinder(d = PIM_D+2, h = 1); cylinder(d1 = PIM_D, d2 = PIM_D-1.6, h = 0.8+e); }
  }
}
module sap_boru_a() boru_yari(true);                    // erkek: x = -GECME_L .. +uç
module sap_boru_b() mirror([1,0,0]) boru_yari(false);   // dişi: aynası

// =====================================================================
//  AYAK (TPU, ×4)
// =====================================================================
module ayak() {
  cylinder(d = AYAK_D, h = AYAK_H - 1);
  translate([0,0,AYAK_H-1]) cylinder(d1 = AYAK_D, d2 = AYAK_D-2, h = 1);
}

// =====================================================================
//  KUKLA MODÜLLER (sadece montaj görünümü)
// =====================================================================
module kuklalar() {
  // SMPS + klemens bloğu (arka uç)
  color("silver", 0.9) translate([SMPS_X0, SMPS_Y1-SMPS_OLCU[1], TABAN+SMPS_PED_H]) cube(SMPS_OLCU);
  color("#222") translate([SMPS_X0+8, SMPS_Y1-12, TABAN+SMPS_PED_H+14]) cube([82, 12, 14]);
  for (P = PLAKALAR) { color("#7fbf7f") adaptor_plaka(P); modul_kuklasi(P); }
  for (m = MP_YERLER) { color("#7fbf7f") mp_plaka(m[1]); mp_kukla(m[1]); }
  color("#7fbf7f") bara_plaka(); bara_kukla();
  color("#7fbf7f") klemens_plaka(); klemens_kukla();
  // modüller: adaptör plakası (yeşil) + PCB (mavi) + gövde hacmi (yarı saydam)
  for (m = MODULLER) {
    z0 = TABAN + IZ_BOSS_H;
    color("#7fbf7f", 0.9) translate([m[1][0], m[1][1], z0]) cube([m[2][0], m[2][1], PLAKA_T]);
    color("royalblue", 0.85) translate([m[1][0], m[1][1], z0+PLAKA_T+5]) cube([m[2][0], m[2][1], 1.6]);
    color("gainsboro", 0.35) translate([m[1][0]+2, m[1][1]+2, z0+PLAKA_T+6.6]) cube([m[2][0]-4, m[2][1]-4, m[3]]);
  }
  color("#333") translate([USB_X, 0, USB_Z]) rotate([-90,0,0]) yuvarlak_kutu_c([59, 30.4, USB_GOVDE_DERIN], USB_KESIM_R); // USB-PD gövde 59 × 30.4 × 16
  color("gainsboro", 0.9) translate([41+6, 36+4, TABAN+6+1.6]) cube([65, 40, 18]);   // CH3 boost soğutucu
  color("black") translate([52, D-15, FAN_Z-30]) cube([60, 15, 60]);                 // fan
  if (IEC_TIP == "vidali") {
    color("silver") translate([IEC_X-IEC_GOVDE[0]/2, D-IEC_GOVDE[2], IEC_Z-IEC_GOVDE[1]/2]) cube([IEC_GOVDE[0], IEC_GOVDE[2], IEC_GOVDE[1]]);   // IEC gövde (EMI filtre)
    color("silver") translate([IEC_X-6, D-58, IEC_Z-5]) cube([12, 14, 10]);                                                                    // faston uçlar
    color("black") translate([IEC_X, D+PANEL_T, IEC_Z]) rotate([-90,0,0]) yuvarlak_kutu_c([IEC_FLANS[0]-10, IEC_FLANS[1], 2], 4);              // flanş (dışta)
  } else color("black") translate([IEC_X-13.5, D-28, IEC_Z-24]) cube([27, 28, 48]);
  color("#222") translate([SIGORTA_X-14, D-34, SIGORTA_Z-6.5]) cube([28, 34, 13]);   // CH1 devre kesici gövdesi
  color("#222") translate([USBC_X, D+PANEL_T, USBC_Z]) rotate([-90,0,0]) yuvarlak_kutu_c([35, 11, 2.5], 5.5);          // USB-C flanş
  color("#333") translate([USBC_X, D-22, USBC_Z]) rotate([-90,0,0]) yuvarlak_kutu_c([USBC_KESIM[0]-1, USBC_KESIM[1]-1, 22], 1.5); // gövde
}


// =====================================================================
//  ADAPTÖR PLAKASI – montaj koordinatlarında; baskı için PARCA="plaka_ch1" (taban tablada)
// =====================================================================
module adaptor_plaka(P) {
  o = P[1]; sz = P[2]; dh = P[4]; pay = 4;
  pts = concat([for (h = P[3]) [o[0]+h[0], o[1]+h[1]]], P[5]);
  x0 = min([for (q = pts) q[0]]) - pay; x1 = max([for (q = pts) q[0]]) + pay;
  y0 = min([for (q = pts) q[1]]) - pay; y1 = max([for (q = pts) q[1]]) + pay;
  z0 = TABAN + IZ_BOSS_H;
  translate([0, 0, z0]) difference() {
    union() {
      // çerçeve + çapraz kollar (ortası açık: hava ve kablo)
      difference() {
        translate([x0, y0, 0]) yuvarlak_kutu([x1-x0, y1-y0, PLAKA_T], 4);
        translate([x0+10, y0+10, -e]) yuvarlak_kutu([x1-x0-20, y1-y0-20, PLAKA_T+2*e], 3);
      }
      for (q = P[5]) hull() { translate([q[0], q[1], 0]) cylinder(d = 9, h = PLAKA_T); translate([(x0+x1)/2, (y0+y1)/2, 0]) cylinder(d = 6, h = PLAKA_T); }
      // modül distansları
      for (h = P[3]) translate([o[0]+h[0], o[1]+h[1], 0]) {
        cylinder(d = P[8] == "m3" ? DISTANS_DIS : 5, h = PLAKA_T + dh);
        if (P[8] == "pim") translate([0,0,PLAKA_T+dh-e]) { cylinder(d = PIM_CAP, h = PIM_BOY+e, $fn = 24); }
      }
    }
    if (P[8] == "m3") for (h = P[3]) translate([o[0]+h[0], o[1]+h[1], PLAKA_T+dh-8]) cylinder(d = IZ_KILAVUZ, h = 8+e);
    if (P[8] == "m2") for (h = P[3]) translate([o[0]+h[0], o[1]+h[1], -e]) cylinder(d = 1.6, h = PLAKA_T+dh+2*e);   // boydan boya: M2×8 dibe vurmaz
    for (q = P[5]) translate([q[0], q[1], -e]) cylinder(d = M3_GECIS, h = PLAKA_T+2*e);
    // yön işareti: ok -X'i (çıkış klemensi / potlar) gösterir
    translate(P[9] == 0 ? [x0+5, (y0+y1)/2, PLAKA_T-0.6] : [(x0+x1)/2, y0+5, PLAKA_T-0.6]) rotate([0,0,P[9]])
      linear_extrude(1) text("<", size = 6, halign = "center", valign = "center", font = FONT);
  }
}
module modul_kuklasi(P) { // PCB + soğutucu hacmi
  o = P[1]; sz = P[2]; t = P[6]; zp = TABAN + IZ_BOSS_H + PLAKA_T + P[4];
  color("royalblue", 0.9) translate([o[0], o[1], zp]) cube([sz[0], sz[1], 1.6]);
  color("gainsboro", 0.6) translate([o[0]-t[0], o[1]-t[1], zp+1.6]) cube([sz[0]+2*t[0], sz[1]+2*t[1], P[7]-1.6]);
}

// =====================================================================
//  MP1584 PLAKASI (montaj koordinatı: merkez c) ve GND BARASI PLAKASI
// =====================================================================
module mp_plaka(c) {
  z0 = TABAN + IZ_BOSS_H; px = MP_PCB[0] + 0.4; py = MP_PCB[1] + 0.4; w = 1.5;
  L = 2*IZ_ADIM/2 + 8;  // y boyu (vida merkezleri ±10.16)
  translate([c[0], c[1], z0]) difference() {
    union() {
      translate([-(px/2+w), -max(L, py+2)/2, 0]) yuvarlak_kutu([px+2*w, max(L, py+2), MP_PLAKA_T], 2);
      for (sx = [-1,1]) translate([sx > 0 ? px/2 : -px/2-w, -py/2, MP_PLAKA_T-e]) cube([w, py, MP_PCB[2]+0.2+e]);   // uzun kenar duvarları
    }
    for (sy = [-1,1]) translate([0, sy*IZ_ADIM/2, 0]) {
      translate([0,0,-e]) cylinder(d = M3_GECIS, h = MP_PLAKA_T+2*e);
      translate([0,0,MP_PLAKA_T-2.6]) cylinder(d = 6.2, h = 3);                       // baş cebi
    }
    translate([0, -py/2-1, MP_PLAKA_T-0.6]) rotate([0,0,90]) linear_extrude(1) text("<", size = 4, halign = "center", valign = "center", font = FONT);  // ok: Vout (ön)
  }
}
module bara_plaka() {
  z0 = TABAN + IZ_BOSS_H; t = PLAKA_T; g = BARA[1] + 0.5; hw = 2.5; w = 2;
  translate([BARA_X0 - 3, BARA_DELIK_XY[1] - g/2 - w, z0]) difference() {
    union() {
      cube([BARA[0] + 6, g + 2*w, t]);
      for (sy = [0, g + w]) translate([0, sy, t-e]) cube([BARA[0] + 6, w, hw+e]);
    }
    translate([3 + BARA_DELIK_UC, w + g/2, -e]) cylinder(d = M3_GECIS, h = t + 2*e);              // bara vidası → boss
    for (dx = [-IZ_ADIM, IZ_ADIM]) translate([3 + BARA_DELIK_UC + dx, w + g/2, -e]) {             // plaka vidaları (bara altında)
      cylinder(d = M3_GECIS, h = t + 2*e);
      translate([0,0,t-1.8]) cylinder(d = 6.2, h = 2);
    }
  }
}
module mp_kukla(c) { z = TABAN + IZ_BOSS_H + MP_PLAKA_T;
  color("green") translate([c[0]-MP_PCB[0]/2, c[1]-MP_PCB[1]/2, z]) cube(MP_PCB);
  color("#333", 0.8) translate([c[0]-5, c[1]-4, z+1]) cube([10, 8, 3]); }
module bara_kukla() { color("goldenrod") translate([BARA_X0, BARA_DELIK_XY[1]-BARA[1]/2, TABAN+IZ_BOSS_H+PLAKA_T]) cube(BARA); }

module klemens_plaka() {
  z0 = TABAN + IZ_BOSS_H; t = KL_PLAKA_T; L = KL_BOY + 3;
  x0 = IZ_X0 - 4.5; x1 = KL_CX + KL_EN/2 + 1.5;
  translate([0, 0, z0]) difference() {
    translate([x0, KL_Y0 - 1.5, 0]) yuvarlak_kutu([x1 - x0, L, t], 2);
    // orta yarık + alttan kayar somun kanalı (uçtan açık)
    translate([KL_CX, KL_Y0 + 2, -e]) hull() { cylinder(d = M3_GECIS, h = t+2*e); translate([0, KL_BOY - 4, 0]) cylinder(d = M3_GECIS, h = t+2*e); }
    translate([KL_CX - 3.1, KL_Y0 - 2, -e]) cube([6.2, KL_BOY + 4, 2.7]);
    // ızgara vidaları (havşa cebi)
    for (v = KL_VIDALAR) translate([v[0], v[1], -e]) { cylinder(d = M3_GECIS, h = t+2*e); translate([0,0,t-2.6+e]) cylinder(d = 6.2, h = 3); }
    // "+24V" yazısı
    translate([x0 + 2.2, KL_Y0 + KL_BOY/2, t-0.6]) rotate([0,0,90]) linear_extrude(1) text("+24V", size = 3.5, halign = "center", valign = "center", font = FONT);
  }
}
module klemens_kukla() { color("white") translate([KL_CX - KL_EN/2, KL_Y0, TABAN + IZ_BOSS_H + KL_PLAKA_T]) cube([KL_EN, KL_BOY, KL_H]); }

// insert işaretleri (yalnız görsel): kırmızı silindir deliğin ekseninde, yüzeyden dışarı taşar
module ins_isaret(p, yon) translate(p) rotate(yon) translate([0,0,-1]) cylinder(d = 7, h = 12);
module insert_isaret_tava() {
  for (y = TIRNAK_SOL_Y) ins_isaret([-W/2+DUVAR, y, TAVA_H+6], [0,-90,0]);
  for (y = TIRNAK_SAG_Y) ins_isaret([W/2-DUVAR, y, TAVA_H+6], [0,90,0]);
  for (x = ON_ALT_X) ins_isaret([x, 0, ALT_BOSS_Z], [90,0,0]);
  for (x = ARKA_ALT_X) ins_isaret([x, D, ALT_BOSS_Z], [-90,0,0]);
}
module insert_isaret_kapak() {
  for (x = ON_UST_X) ins_isaret([x, 0, UST_BOSS_Z], [90,0,0]);
  for (x = ARKA_UST_X) ins_isaret([x, D, UST_BOSS_Z], [-90,0,0]);
}
// =====================================================================
//  TEST PARÇASI – tavadan önce bas (≈ 15 dk): insert, kılavuz delik, SMPS pedi, ayak yuvası
// =====================================================================
module test_parcasi() {
  difference() {
    union() {
      cube([84, 46, TABAN]);
      for (i = [0,1]) translate([10 + i*IZ_ADIM, 12, TABAN-e]) cylinder(d = IZ_BOSS_D, h = IZ_BOSS_H+e);   // ızgara boss'ları
      translate([10, 12-KAB_T/2, TABAN-e]) cube([IZ_ADIM, KAB_T, KAB_H+e]);                            // kaburga
      translate([60, 12, TABAN-e]) cylinder(d = SMPS_PED_D, h = SMPS_PED_H+e);                        // SMPS pedi
      translate([5, 34, TABAN-e]) cube([BOSS_EN, BOSS_DERIN, BOSS_H]);                               // panel boss'u
      translate([24, 34, TABAN-e]) cube([12, TIRNAK_T, 17]);                                         // kapak tırnağı
    }
    for (i = [0,1]) translate([10 + i*IZ_ADIM, 12, TABAN+IZ_BOSS_H-6]) cylinder(d = IZ_KILAVUZ, h = 6+e);
    translate([60, 12, -e]) cylinder(d = SMPS_DELIK, h = TABAN+SMPS_PED_H+2*e);
    translate([10, 34-e, ALT_BOSS_Z]) rotate([-90,0,0]) insert_delik();
    translate([30, 34-e, TABAN+12]) rotate([-90,0,0]) cylinder(d = INSERT_D, h = TIRNAK_T+2*e);
    translate([66, 32, -e]) cylinder(d = AYAK_D + TOL, h = AYAK_YUVA + e);                              // ayak yuvası
    translate([42, 26, -e]) yarik(30, 3.6, TABAN+2*e);                                               // yarık / köprü testi
  }
}

// =====================================================================
//  MONTAJ
// =====================================================================
module montaj() {
  color("#3e9b5a") tava();
  color("#4f7cc9", 0.95) translate([0,0,PATLAT]) kapak();
  color("#e07a1f") translate([0,-PATLAT,0]) on_panel();
  color("#e07a1f") translate([0,PATLAT,0]) arka_panel();
  color("#6b4fa0") for (x = [-AYAK_X, AYAK_X], y = [AYAK_Y, D-AYAK_Y]) translate([x, y, -AYAK_H+AYAK_YUVA]) ayak();
  translate([0,0,PATLAT]) sap_basit(112);
  if (KUKLA_GOSTER) kuklalar();
}
// basit, doğru yönlü sap gösterimi (montaj kontrolü için)
module sap_basit(aci) {
  P = [0, PIVOT_Y, PIVOT_Z];
  ucy = PIVOT_Y - SAP_R*cos(aci); ucz = PIVOT_Z + SAP_R*sin(aci);
  for (s = [-1,1]) color("orangered") hull() {
    translate([s*(W/2+BOSS_T+DIS_H+SAP_KOL_T/2+0.5), PIVOT_Y, PIVOT_Z]) rotate([0,90,0]) cylinder(d = SAP_DISK_D, h = SAP_KOL_T, center = true);
    translate([s*(W/2+BOSS_T+DIS_H+SAP_KOL_T/2+0.5), ucy, ucz]) rotate([0,90,0]) cylinder(d = 22, h = SAP_KOL_T, center = true);
  }
  if (SAP_BORU == "aluminyum") color("silver") translate([0, ucy, ucz]) rotate([0,90,0]) cylinder(d = 12, h = W + 2*(BOSS_T+DIS_H+SAP_KOL_T+1), center = true);
  else translate([0, ucy, ucz]) rotate([aci-90+180, 0, 0]) { color("orangered") sap_boru_a(); color("tomato") sap_boru_b(); }
}

// =====================================================================
//  BASKI YÖNLERİ
// =====================================================================
if (PARCA == "montaj") montaj();
else if (PARCA == "tava") tava();
else if (PARCA == "test_parcasi") test_parcasi();
else if (PARCA == "plaka_ch2") translate([-CH2_PCB0[0], -CH2_PCB0[1], -(TABAN+IZ_BOSS_H)]) adaptor_plaka(CH2_PLAKA);
else if (PARCA == "plaka_ch2_m2") translate([-CH2_PCB0[0], -CH2_PCB0[1], -(TABAN+IZ_BOSS_H)]) adaptor_plaka([for (i = [0:9]) i == 8 ? "m2" : CH2_PLAKA[i]]);
else if (PARCA == "plaka_ch2_kukla") translate([-CH2_PCB0[0], -CH2_PCB0[1], -(TABAN+IZ_BOSS_H)]) modul_kuklasi(CH2_PLAKA);
else if (PARCA == "plaka_mp1584") translate([0,0,-(TABAN+IZ_BOSS_H)]) mp_plaka([0,0]);   // 2 adet bas
else if (PARCA == "m_ins_tava") insert_isaret_tava();
else if (PARCA == "m_ins_kapak") insert_isaret_kapak();
else if (PARCA == "plaka_klemens") translate([-KL_CX, -KL_Y0, -(TABAN+IZ_BOSS_H)]) klemens_plaka();
else if (PARCA == "plaka_bara") translate([-BARA_X0, -BARA_DELIK_XY[1], -(TABAN+IZ_BOSS_H)]) bara_plaka();
else if (PARCA == "plaka_ch1_kukla") translate([-CH1_PCB0[0], -CH1_PCB0[1], -(TABAN+IZ_BOSS_H)]) modul_kuklasi(CH1_PLAKA);
else if (PARCA == "plaka_ch1") translate([-CH1_PCB0[0], -CH1_PCB0[1], -(TABAN+IZ_BOSS_H)]) adaptor_plaka(CH1_PLAKA);   // taban tablada                                 // taban tablada                                                   // taban tablada
// montaj koordinatlarında tek tek (önizleme / başka CAD'e aktarma için)
else if (PARCA == "m_kapak") kapak();
else if (PARCA == "m_on_panel") on_panel();
else if (PARCA == "m_arka_panel") arka_panel();
else if (PARCA == "m_sap") sap_basit(112);
else if (PARCA == "m_ayaklar") for (x = [-AYAK_X, AYAK_X], y = [AYAK_Y, D-AYAK_Y]) translate([x, y, -AYAK_H+AYAK_YUVA]) ayak();
else if (PARCA == "m_kukla") kuklalar();
else if (PARCA == "m_kontrol_plaka") kontrol_plaka();
else if (PARCA == "m_kontrol_pert") kontrol_kukla_pert();
else if (PARCA == "m_kontrol_metal") kontrol_kukla_metal();
else if (PARCA == "plaka_kontrol") translate([-KK_X0, -KK_Y0, -KK_PLAKA_Z]) kontrol_plaka();   // alt yüz tablada
else if (PARCA == "m_on_kirmizi") on_kukla_kirmizi();
else if (PARCA == "m_on_siyah") on_kukla_siyah();
else if (PARCA == "m_on_metal") on_kukla_metal();
else if (PARCA == "kapak") translate([0, D, H]) rotate([180,0,0]) kapak();           // üst yüz tablada
else if (PARCA == "on_panel") translate([0, 0, PANEL_T]) rotate([90,0,0]) on_panel(); // ön yüz tablada
else if (PARCA == "arka_panel") translate([0, 0, D+PANEL_T]) rotate([-90,0,0]) arka_panel(); // dış yüz tablada
else if (PARCA == "sap_kolu") sap_kolu();                                           // 2 adet bas
else if (PARCA == "sap_boru_a") translate([GECME_L, 0, BORU_DUZ]) sap_boru_a();      // düz yüz tablada
else if (PARCA == "sap_boru_b") translate([0, 0, BORU_DUZ]) rotate([0,0,180]) mirror([1,0,0]) sap_boru_b();
else if (PARCA == "topuz") topuz();                                                 // üst yüz tablada
else if (PARCA == "topuz_test") topuz_test();                                       // D mil oturma testi
else if (PARCA == "kablo_tek") kablo_tek();                                         // 09.12
else if (PARCA == "kablo_cift") kablo_cift();
else if (PARCA == "kablo_yapiskan") kablo_yapiskan();
else if (PARCA == "kablo_set") { for (i = [0:5]) translate([i*27, 0, 0]) kablo_tek(); for (i = [0:3]) translate([i*34, 22, 0]) kablo_cift(); for (i = [0:5]) translate([i*24, 44, 0]) kablo_yapiskan(); }
else if (PARCA == "ayak") ayak();                                                   // TPU, 4 adet bas


// =====================================================================
//  ENKODER TOPUZU  (D mil, tırtıllı kenar, etekli; üst yüz tablada basılır)
// =====================================================================
module d_mil(d, duz, h) intersection() { cylinder(d = d, h = h, $fn = 48); translate([-d/2, -d/2, 0]) cube([d, duz, h]); }
module topuz() {
  difference() {
    union() {
      cylinder(d = TOPUZ_D - 2, h = TOPUZ_H, $fn = 96);
      for (a = [0:10:350]) rotate(a) translate([TOPUZ_D/2 - 1.2, 0, 0]) cylinder(d = 2.2, h = TOPUZ_H - 1.5, $fn = 12);   // tırtıl
    }
    // üst yüz (tablada) işaret çizgisi
    translate([-0.6, TOPUZ_D/2 - 9, -e]) cube([1.2, 7, 0.6]);
    // etek: somun + pul boşluğu
    translate([0, 0, TOPUZ_H - 4]) cylinder(d = TOPUZ_ETEK_IC, h = 4 + e, $fn = 64);
    // D mil deliği (ağızda pah)
    translate([0, 0, TOPUZ_H - 4 - TOPUZ_MIL_DERIN]) d_mil(TOPUZ_MIL_D + 2*TOPUZ_PAY, TOPUZ_MIL_DUZ + TOPUZ_PAY, TOPUZ_D_BOY + e);
    translate([0, 0, TOPUZ_H - 4 - TOPUZ_MIL_DERIN + TOPUZ_D_BOY]) cylinder(d = TOPUZ_MIL_D + 2*TOPUZ_PAY, h = TOPUZ_MIL_DERIN - TOPUZ_D_BOY + e, $fn = 48);
    translate([0, 0, TOPUZ_H - 4 - 0.8]) cylinder(d1 = TOPUZ_MIL_D, d2 = TOPUZ_MIL_D + 1.6, h = 0.8 + e, $fn = 48);
  }
}
module topuz_test() difference() {
  cylinder(d = 12, h = 8, $fn = 48);
  translate([0, 0, 1]) d_mil(TOPUZ_MIL_D + 2*TOPUZ_PAY, TOPUZ_MIL_DUZ + TOPUZ_PAY, 8);
}

// =====================================================================
//  ÖN PANEL PARÇA KUKLALARI (08.12 ölçüleri) — önizleme renk grupları
// =====================================================================
module on_kukla_kirmizi() {
  translate([KOLON_X, -PANEL_T, ACIL_Z]) rotate([90,0,0]) { cylinder(d = 26, h = 4); translate([0,0,4]) cylinder(d1 = 33, d2 = 30, h = 10, $fn = 64); }   // Drn958 mantar
  for (cx = KANAL_X) translate([cx, -PANEL_T, BANANA_ARTI_Z]) rotate([90,0,0]) born_jak();
  translate([OUT_X, -PANEL_T-3, OUT_Z]) rotate([90,0,0]) cylinder(d = 12.8, h = 3, $fn = 48);                // OUT basma yüzü (LED'li)
  for (cx = KANAL_X) translate([cx + LED_DX, -PANEL_T-6.5, LED_Z]) rotate([90,0,0]) sphere(d = 5, $fn = 24);  // LED
}
module born_jak() { cylinder(d = 15, h = 8, $fn = 48); translate([0,0,8]) cylinder(d = 12, h = 7.6, $fn = 48); }
module on_kukla_siyah() {
  color("#222") translate([USB_X, -PANEL_T, USB_Z]) rotate([90,0,0]) yuvarlak_kutu_c([USB_CERCEVE[0], USB_CERCEVE[1], 5], 10);   // USB-PD çerçeve (5 mm)
  for (cx = KANAL_X) translate([cx, -PANEL_T, BANANA_EKSI_Z]) rotate([90,0,0]) born_jak();
  translate([OUT_X, -PANEL_T, OUT_Z]) rotate([90,0,0]) difference() { cylinder(d = 17.5, h = 3, $fn = 48); translate([0,0,-e]) cylinder(d = 13, h = 3+2*e, $fn = 48); }
  translate([OUT_X, 0, OUT_Z]) rotate([-90,0,0]) cylinder(d = 15.4, h = 23.5, $fn = 48);
  translate([KOLON_X, -PANEL_T-2.5, ENKODER_Z]) rotate([90,0,0]) topuz_kukla();                               // topuz (etek panele bakar)
  translate([KOLON_X, 0, ACIL_Z]) rotate([-90,0,0]) cylinder(d = 20, h = 29.5);                                // acil stop arkası
  translate([EKRAN_X, 0, EKRAN_Z]) {                                                                           // Nextion
    translate([-38.2+EKRAN_PENCERE_OFS-4.25, 0, -26-1.5]) cube([84.9, 3.6, 55]);                               // cam
    translate([-NEXTION_PCB[0]/2, 3.6, -NEXTION_PCB[1]/2]) cube([NEXTION_PCB[0], 1.5, NEXTION_PCB[1]]);
  }
  for (cx = KANAL_X) translate([cx-15.3/2, 0, TOGGLE_Z-14.4]) cube([15.3, 28.2, 28.8]);                       // toggle gövdesi
  translate([KOLON_X-8.35, -ENK_CEP[2]+6.2, ENKODER_Z-11]) cube([19, 1.3, 26.7]);                              // KY-040 kartı
  translate([MIC_X-7, 0.5, MIC_Z-7]) cube([14, 1.6, 14]);                                                      // INMP441
}
module topuz_kukla() translate([0,0,TOPUZ_H]) mirror([0,0,1]) topuz();
module on_kukla_metal() {
  for (cx = KANAL_X) {
    translate([cx, -PANEL_T, TOGGLE_Z]) rotate([90,0,0]) cylinder(d = 11.5, h = 3, $fn = 6);                  // somun
    translate([cx, -PANEL_T-3, TOGGLE_Z]) rotate([75,0,0]) cylinder(d1 = 4, d2 = 3, h = 16.8, $fn = 24);      // kol (yukarı = I)
    translate([cx + LED_DX, -PANEL_T, LED_Z]) rotate([90,0,0]) cylinder(d = 9, h = 4, $fn = 32);              // IC-224 yaka
  }
  translate([KOLON_X, -PANEL_T, ENKODER_Z]) rotate([90,0,0]) cylinder(d = 9, h = 2, $fn = 6);                  // M7 somun
}

// =====================================================================
//  KONTROL KARTI TAŞIYICI PLAKA  (metal M3 aralayıcıların üstüne vidalanır,
//  pertinaks plakadaki 6 boss'a M3 ile; baskı: alt yüz tablada, desteksiz)
// =====================================================================
function kk_ara_yerel(a) = [IZ_X0 + a[0]*IZ_ADIM - KK_X0, IZ_Y0 + a[1]*IZ_ADIM - KK_Y0];
module kk_seritler2d(w) {
  L = KK_PERT[0]; B = KK_PERT[1];
  difference() { square([L, B]); translate([w, w]) square([L-2*w, B-2*w]); }          // çerçeve
  for (a = KK_ARALAYICI) { p = kk_ara_yerel(a);
    translate([p[0]-w/2, 0]) square([w, B]); translate([0, p[1]-w/2]) square([L, w]); }
  translate([KK_PERT_DELIK[4][0]-w/2, 0]) square([w, B]);                              // orta şerit
}
module kontrol_plaka() {
  translate([KK_X0, KK_Y0, KK_PLAKA_Z]) difference() {
    union() {
      linear_extrude(KK_T) kk_seritler2d(KK_SERIT);
      for (a = KK_ARALAYICI) translate(concat(kk_ara_yerel(a), 0)) cylinder(d = 12, h = KK_T, $fn = 40);
      translate([0,0,KK_T-e]) linear_extrude(KK_KABURGA_H+e) offset(delta = -(KK_SERIT-2)/2) kk_seritler2d(KK_SERIT);   // 2 mm üst kaburgalar (sertlik)
      intersection() { cube([KK_PERT[0], KK_PERT[1], 30]);
        for (i = [0:len(KK_PERT_DELIK)-1]) translate([KK_PERT_DELIK[i][0], KK_PERT_DELIK[i][1], 0]) cylinder(d = (KK_KOSE_INSERT && i < 4) ? 8.5 : 7.5, h = KK_T + KK_BOSS_H, $fn = 32); }
    }
    for (a = KK_ARALAYICI) translate(concat(kk_ara_yerel(a), -e)) { cylinder(d = 3.4, h = 20, $fn = 24); translate([0,0,KK_T]) cylinder(d = 7, h = 10, $fn = 32); }  // vida + baş için kaburga boşluğu
    for (i = [0:len(KK_PERT_DELIK)-1]) { p = KK_PERT_DELIK[i];
      if (KK_KOSE_INSERT && i < 4) translate([p[0], p[1], KK_T + KK_BOSS_H - INSERT_L]) insert_delik(INSERT_L + e);   // M3 insert
      else translate([p[0], p[1], 1.5]) cylinder(d = 2.6, h = 20, $fn = 20); }      // M3 kılavuz (kör)
    // kablo bağı yarıkları (çerçevede)
    for (t = [20, 80]) { translate([t-2, KK_SERIT/2-1.25, -e]) cube([4, 2.5, 20]); translate([t-2, KK_PERT[1]-KK_SERIT/2-1.25, -e]) cube([4, 2.5, 20]); }
  }
}
module kontrol_kukla_metal() {
  for (a = KK_ARALAYICI) translate([IZ_X0 + a[0]*IZ_ADIM, IZ_Y0 + a[1]*IZ_ADIM, TABAN+IZ_BOSS_H]) cylinder(d = 5.5, h = KK_PLAKA_Z-(TABAN+IZ_BOSS_H), $fn = 6);
  if (KK_KAT2) for (i = [0:3]) translate([KK_X0 + KK_PERT_DELIK[i][0], KK_Y0 + KK_PERT_DELIK[i][1], KK_Z + KK_PERT[2]]) cylinder(d = 5.5, h = KK_KAT_ARALIK, $fn = 6);
}
module kontrol_kukla_metal_eski() for (a = KK_ARALAYICI) translate([IZ_X0 + a[0]*IZ_ADIM, IZ_Y0 + a[1]*IZ_ADIM, TABAN+IZ_BOSS_H]) cylinder(d = 5.5, h = KK_PLAKA_Z-(TABAN+IZ_BOSS_H), $fn = 6);
module kontrol_kukla_pert() { kk_pert1(); if (KK_KAT2) translate([0, 0, KK_PERT[2] + KK_KAT_ARALIK]) kk_pert1();
  // 1. kattaki en yüksek parça: ESP32 DevKitC-1 dişi header üstünde (~18 mm)
  translate([KK_X0 + 17, KK_Y0 + 64, KK_Z + KK_PERT[2]]) cube([63, 25.5, 18]); }
module kk_pert1() translate([KK_X0, KK_Y0, KK_Z]) difference() {
  cube(KK_PERT);
  for (p = KK_PERT_DELIK) translate([p[0], p[1], -e]) cylinder(d = 3.2, h = 5, $fn = 16);
}

// =====================================================================
//  KABLO BAĞI TUTUCULARI (09.12.2026) — kablo bağı ≤ 4.8 mm genişlik
//  kablo_tek     : tek ızgara boss'una M3×8 (döndürülebilir)
//  kablo_cift    : yan yana iki boss'a 2 × M3×8 (20.32 mm), dönmez
//  kablo_yapiskan: 20×20, çift taraflı bantla (duvar, panel, SMPS üstü)
//  Hepsi alt yüz tablada, desteksiz (tünel tavanı 5.4 mm köprü).
// =====================================================================
KB_TUNEL = [5.4, 2.4];               // kablo bağı tüneli: en × yükseklik
KB_TAVAN = 1.4;                      // tünel üstündeki et
module kb_tunel(L) translate([-L/2, -KB_TUNEL[0]/2, 0]) cube([L, KB_TUNEL[0], KB_TUNEL[1]]);   // X yönünde tünel
module kb_kemer(L, w = 10) {         // ortası tünelli kemer, X yönünde L uzunluk
  difference() {
    translate([-L/2, -w/2, 0]) cube([L, w, KB_TUNEL[1] + KB_TAVAN]);
    translate([0, 0, -e]) kb_tunel(L + 2);
  }
}
module m3_vidali_delik(t) { translate([0,0,-e]) cylinder(d = M3_GECIS, h = t + 2*e, $fn = 24); }
module kablo_tek() {
  t = 3; H = 0.8 + KB_TUNEL[1] + KB_TAVAN;
  difference() {
    union() {
      hull() { cylinder(d = 10, h = t, $fn = 40); translate([14, 0, 0]) cylinder(d = 10, h = t, $fn = 40); }
      translate([14 - 5, -5, 0]) cube([10, 10, H]);                 // kemer bloğu
    }
    translate([14, 0, 0.8]) rotate(90) kb_tunel(12);                // tünel Y yönünde (bağ kabloya dik)
    m3_vidali_delik(t);
    translate([0, 0, -e]) cylinder(d = 7.6, h = 1.2, $fn = 40);    // altta boss'a oturma cebi (Ø7 boss)
  }
}
module kablo_cift() {
  t = 3; a = IZ_ADIM; H = 0.8 + KB_TUNEL[1] + KB_TAVAN;
  difference() {
    union() {
      hull() for (x = [0, a]) translate([x, 0, 0]) cylinder(d = 10, h = t, $fn = 40);
      translate([a/2 - 4.5, -5, 0]) cube([9, 10, H]);
    }
    translate([a/2, 0, 0.8]) rotate(90) kb_tunel(12);              // bağ çubuğa dik → kablo çubuk boyunca yatar
    for (x = [0, a]) translate([x, 0, 0]) { m3_vidali_delik(t); translate([0, 0, -e]) cylinder(d = 7.6, h = 1.2, $fn = 40); }
  }
}
module kablo_yapiskan() {
  h = KB_TUNEL[1] + KB_TAVAN + 0.8;
  difference() {
    translate([-10, -10, 0]) cube([20, 20, h]);
    for (r = [0, 90]) rotate(r) translate([0, 0, 0.8]) kb_tunel(24);   // çapraz iki tünel: bağ iki yönden geçer
    for (i = [-1, 1], j = [-1, 1]) translate([i*10, j*10, -e]) rotate(45) cube([3, 3, 20], center = true);   // köşe pahları
  }
}
