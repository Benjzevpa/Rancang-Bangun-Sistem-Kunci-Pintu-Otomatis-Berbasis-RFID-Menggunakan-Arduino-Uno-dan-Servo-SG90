# 🔐 Sistem Kunci Pintu Otomatis Berbasis RFID

**Rancang Bangun Sistem Kunci Pintu Otomatis Berbasis RFID Menggunakan Arduino Uno dan Servo SG90**

![Platform](https://img.shields.io/badge/platform-Arduino%20Uno%20R3-00979D?logo=arduino&logoColor=white)
![Bahasa](https://img.shields.io/badge/bahasa-C%2FC%2B%2B-blue)
![Status](https://img.shields.io/badge/status-prototipe-orange)

Prototipe *RFID Door Lock Access Control System*: pintu pada maket terbuka dan tertutup secara otomatis ketika kartu RFID yang **terdaftar** ditempelkan ke modul pembaca. Kartu yang tidak terdaftar ditolak dan pintu tetap terkunci.

Proyek ini dikerjakan sebagai tugas mata kuliah **Pengantar Teknologi Informasi**, Program Studi D-3 Teknik Informatika, Fakultas Vokasi, Universitas Sumatera Utara (Kelompok 8, KOM B'26, 2026).

---

## 📑 Daftar Isi

- [Ringkasan Cara Kerja](#-ringkasan-cara-kerja)
- [Komponen Perangkat Keras](#-komponen-perangkat-keras)
- [Konfigurasi Rangkaian](#-konfigurasi-rangkaian)
- [Kode Program](#-kode-program)
- [Panduan Penggunaan](#-panduan-penggunaan)
- [Hasil Pengujian](#-hasil-pengujian)
- [Keterbatasan dan Saran Pengembangan](#-keterbatasan-dan-saran-pengembangan)
- [Landasan Teori](#-landasan-teori)
- [Perancangan dan Jadwal Pengerjaan](#-perancangan-dan-jadwal-pengerjaan)
- [Tim Pengembang](#-tim-pengembang)
- [Daftar Pustaka](#-daftar-pustaka)

---

## ⚙️ Ringkasan Cara Kerja

1. Modul RFID RC522 membaca **UID** (*Unique Identifier*) kartu yang didekatkan.
2. Arduino Uno membandingkan UID tersebut dengan UID yang terdaftar di dalam program (`authorizedUID`).
3. Jika **cocok**, servo SG90 berputar dengan logika *toggle*:
   - pemindaian pertama: servo ke **90°** → pintu **terbuka**
   - pemindaian berikutnya: servo kembali ke **0°** → pintu **tertutup**
4. Jika **tidak cocok**, servo diam di 0° dan pintu tetap terkunci. Hasilnya ditampilkan di *Serial Monitor*.

![Peran Arduino Uno dalam sistem kontrol akses](images/gambar-2-1-peran-arduino-uno.png)

*Gambar 1. Peran Arduino Uno dalam sistem kontrol akses.*

Rangkaian dibuat ringkas **tanpa breadboard dan tanpa modul relay**. Seluruh daya diambil dari komputer lewat kabel USB.

---

## 🧰 Komponen Perangkat Keras

| No. | Komponen | Jumlah | Keterangan |
| --- | --- | --- | --- |
| 1 | Arduino Uno R3 | 1 | Unit pemroses utama |
| 2 | Modul RFID RC522 | 1 | *Pin header* tersolder, beserta kartu RFID pasif 13,56 MHz |
| 3 | Micro Servo SG90 | 1 | Penggerak mekanisme pengunci/daun pintu |
| 4 | Kabel jumper Dupont | 10 | 7 helai *Male-to-Female* (RFID) dan 3 helai *Male-to-Male* (servo) |
| 5 | Kabel USB Type-B | 1 | Unggah program dan sumber daya dari komputer |
| 6 | Maket/replika pintu | 1 | Dengan batang penghubung (*linkage*) dari kawat klip kertas yang diluruskan, menghubungkan lengan servo (*horn*) ke daun pintu |

---

## 🔌 Konfigurasi Rangkaian

### Modul RFID RC522 → Arduino Uno

| No. | Pin RC522 | Pin Arduino Uno | Fungsi |
| --- | --- | --- | --- |
| 1 | SDA (SS) | D10 | Chip Select SPI |
| 2 | SCK | D13 | Serial Clock SPI |
| 3 | MOSI | D11 | Master Out Slave In |
| 4 | MISO | D12 | Master In Slave Out |
| 5 | IRQ | *Tidak dihubungkan* | Interupsi (opsional) |
| 6 | GND | GND | Ground |
| 7 | RST | D9 | Reset modul |
| 8 | 3.3V | 3.3V | Catu daya 3,3 V |

### Motor Servo SG90 → Arduino Uno

| No. | Kabel Servo | Pin Arduino Uno | Fungsi |
| --- | --- | --- | --- |
| 1 | Merah (VCC) | 5V | Catu daya servo |
| 2 | Cokelat/Hitam (GND) | GND | Ground |
| 3 | Oranye/Kuning (Signal) | D7 | Sinyal kontrol sudut (PWM) |

> ⚠️ **Perhatian:** pin tegangan RC522 harus dihubungkan ke **3.3V**, bukan 5V. Servo mendapat daya langsung dari pin 5V Arduino. Daya USB cukup untuk satu SG90 pada prototipe ini, tetapi arus servo yang naik saat menahan beban dapat menurunkan tegangan. Untuk pemakaian jangka panjang, gunakan catu daya eksternal.

---

## 💻 Kode Program

Program ditulis dalam C/C++ memakai Arduino IDE dengan pustaka `SPI.h`, `MFRC522.h`, dan `Servo.h`.

```cpp
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9
#define SERVO_PIN 7

MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo doorServo;

String authorizedUID = "XX XX XX XX";  // GANTI dengan UID kartu Anda
bool isDoorOpen = false;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  doorServo.attach(SERVO_PIN);
  doorServo.write(0);  // pintu terkunci saat sistem menyala
  Serial.println("Tempelkan Kartu RFID ke Sensor...");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  String content = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    content.concat(String(
        mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  content.toUpperCase();
  String scannedUID = content.substring(1);

  Serial.print("UID Kartu Terdeteksi: ");
  Serial.println(scannedUID);

  if (scannedUID == authorizedUID) {
    if (!isDoorOpen) {
      Serial.println("Akses Diterima - Pintu Terbuka");
      doorServo.write(90);
      isDoorOpen = true;
    } else {
      Serial.println("Akses Diterima - Pintu Tertutup");
      doorServo.write(0);
      isDoorOpen = false;
    }
    delay(1500);
  } else {
    Serial.println("Akses Ditolak - Kartu Tidak Terdaftar");
    delay(1000);
  }
  mfrc522.PICC_HaltA();
}
```

**Alur program**

- `setup()` menginisialisasi komunikasi serial, bus SPI, dan modul RFID. Servo dipasang di pin D7 dan diposisikan ke 0° sehingga pintu terkunci saat pertama menyala.
- `loop()` menunggu kartu baru, membaca UID-nya, menyusunnya menjadi teks heksadesimal berhuruf kapital, lalu membandingkannya dengan `authorizedUID`.
- Variabel `isDoorOpen` menyimpan status pintu agar setiap pemindaian kartu terdaftar bergantian membuka dan menutup pintu.
- `delay()` singkat mencegah satu kali tempel terbaca berulang kali, dan `PICC_HaltA()` di akhir menghentikan komunikasi dengan kartu agar pembacaan berikutnya bisa dilakukan.

> Nilai `"XX XX XX XX"` pada `authorizedUID` hanyalah penanda. **Wajib diganti** dengan UID kartu yang dipakai (lihat [Panduan Penggunaan](#-panduan-penggunaan)).

---

## 🚀 Panduan Penggunaan

1. **Pasang perangkat lunak dan pustaka.** Buka Arduino IDE, masuk ke **Sketch → Include Library → Manage Libraries**, lalu cari dan pasang pustaka **MFRC522** (oleh GithubCommunity). Pastikan *board* diatur ke **Arduino Uno**.
2. **Rakit rangkaian.** Sambungkan RC522 dan servo ke Arduino sesuai [tabel konfigurasi](#-konfigurasi-rangkaian) menggunakan kabel jumper. Pastikan pin tegangan RC522 terpasang ke **3.3V**.
3. **Daftarkan UID kartu.**
   - Hubungkan Arduino ke laptop dengan kabel USB Type-B, pilih *port* COM yang sesuai, lalu unggah kode program.
   - Buka **Serial Monitor** (*baud rate* **9600**) dan tempelkan kartu RFID ke sensor untuk melihat UID heksadesimalnya.
   - Salin UID tersebut ke variabel `authorizedUID`, lalu unggah ulang program.
4. **Operasikan sistem.** Setelah program terunggah dan sistem mendapat daya, dekatkan kartu terdaftar ke permukaan sensor RC522 pada jarak **1–3 cm** untuk membuka pintu. Dekatkan kartu yang sama sekali lagi untuk menutup dan mengunci pintu.

---

## ✅ Hasil Pengujian

Pengujian dilakukan dengan tiga skenario.

| No. | Skenario | Respons Serial Monitor | Respons Aktuator | Status |
| --- | --- | --- | --- | --- |
| 1 | Kartu terdaftar ditempel saat pintu tertutup | `Akses Diterima - Pintu Terbuka` | Servo SG90 berputar ke 90° dan menarik tuas pintu hingga terbuka | Berhasil |
| 2 | Kartu yang sama ditempel lagi saat pintu terbuka | `Akses Diterima - Pintu Tertutup` | Servo kembali ke 0° dan mendorong pintu hingga tertutup | Berhasil |
| 3 | Kartu/tag yang tidak terdaftar ditempel | `Akses Ditolak - Kartu Tidak Terdaftar` | Servo diam di 0° (pintu tetap terkunci) | Berhasil |

Ketiga skenario berjalan sesuai rancangan: pintu membuka dan menutup bergantian untuk kartu terdaftar, dan tetap terkunci untuk kartu yang tidak terdaftar.

---

## 🧭 Keterbatasan dan Saran Pengembangan

**Keterbatasan prototipe saat ini**

- Hanya satu UID yang terdaftar, tertulis langsung (*hard-coded*) di dalam program.
- Daya bergantung pada kabel USB laptop.
- Umpan balik hanya lewat Serial Monitor, tanpa LED atau suara.
- Pengujian baru tiga skenario kualitatif, belum ada pengukuran waktu respons, jarak baca maksimum, maupun jumlah percobaan yang banyak.
- Tanpa integrasi biometrik, basis data eksternal, maupun konektivitas internet/*cloud*.

**Saran pengembangan**

- [ ] Tambah indikator **LED** hijau/merah dan **buzzer** untuk umpan balik langsung.
- [ ] Pakai **catu daya eksternal** (adaptor DC 7–9 V atau baterai) agar sistem mandiri.
- [ ] Perluas pengujian dengan data kuantitatif (waktu respons, jarak baca maksimum, jumlah percobaan lebih banyak).
- [ ] Naik ke skala nyata dengan **solenoid door lock 12 V** dan modul **relay 1-channel**.
- [ ] Beralih ke mikrokontroler ber-Wi-Fi seperti **ESP32** agar riwayat akses dapat dicatat secara daring (IoT).

---

## 📚 Landasan Teori

<details>
<summary><b>Mikrokontroler Arduino Uno</b></summary>

<br>

Mikrokontroler adalah chip yang mengintegrasikan prosesor, memori, dan antarmuka masukan/keluaran dalam satu komponen. Arduino Uno adalah papan mikrokontroler berbasis chip **ATmega328P** yang bersifat *open source*, diprogram lewat Arduino IDE (berbasis C/C++) dan diunggah melalui kabel USB (Arduino, n.d.-a; Banzi & Shiloh, 2014).

| No. | Parameter | Spesifikasi |
| --- | --- | --- |
| 1 | Mikrokontroler | ATmega328P |
| 2 | Tegangan kerja | 5 V |
| 3 | Tegangan masukan (disarankan) | 7–12 V |
| 4 | Pin digital masukan/keluaran | 14 pin (6 di antaranya dapat berfungsi sebagai keluaran PWM) |
| 5 | Pin masukan analog | 6 pin |
| 6 | Arus DC per pin masukan/keluaran | 20 mA |
| 7 | Memori flash | 32 KB (0,5 KB digunakan oleh bootloader) |
| 8 | SRAM | 2 KB |
| 9 | EEPROM | 1 KB |
| 10 | Frekuensi clock | 16 MHz |

*Sumber: Arduino (n.d.-a).*

Komunikasi SPI pada Arduino Uno memakai pin 10 (SS), 11 (MOSI), 12 (MISO), dan 13 (SCK). Arus maksimal yang disarankan per pin (20 mA) tidak cukup untuk menggerakkan perangkat berdaya besar secara langsung, sehingga perangkat semacam itu memerlukan sumber daya terpisah dan komponen tambahan seperti relay (Arduino, n.d.-a).

</details>

<details>
<summary><b>Radio Frequency Identification (RFID)</b></summary>

<br>

RFID adalah teknologi identifikasi otomatis yang memakai gelombang radio untuk membaca data pada sebuah *tag* tanpa kontak fisik dan tanpa garis pandang langsung (Finkenzeller, 2010). Pada kontrol akses, setiap kartu atau *tag* punya nomor identitas unik bernama **UID**, yang dibaca pembaca RFID lalu dicocokkan dengan daftar UID terdaftar untuk menentukan akses diterima atau ditolak.

**Tiga komponen utama sistem RFID pada proyek ini**

- **Tag/kartu RFID:** berisi chip dan antena. *Tag* yang dipakai bersifat pasif (tanpa baterai) dan memperoleh daya dari medan elektromagnetik pembaca.
- **Pembaca (*reader*):** antena dan modul pemancar/penerima yang memancarkan medan radio dan menerima data dari *tag*.
- **Mikrokontroler:** Arduino Uno, yang menerima data dari pembaca dan menjalankan logika keputusan akses.

![Komponen dan alur komunikasi sistem RFID](images/gambar-2-2-sistem-rfid.png)

*Gambar 2. Komponen dan alur komunikasi sistem RFID.*

**Prinsip kerja**

1. Pembaca memancarkan medan elektromagnetik 13,56 MHz secara terus-menerus.
2. Saat kartu mendekat, antena kartu menerima energi sehingga chip aktif.
3. Chip mengirim UID yang tersimpan kembali ke pembaca lewat gelombang radio.
4. Pembaca meneruskan UID ke Arduino Uno melalui SPI.
5. Arduino membandingkan UID dengan daftar UID terdaftar di program.
6. Cocok → akses diterima dan aktuator membuka kunci. Tidak cocok → akses ditolak dan kunci tetap tertutup.

</details>

<details>
<summary><b>Modul RFID RC522</b></summary>

<br>

RC522 adalah modul pembaca RFID berbasis chip **MFRC522**. Modul ini bekerja pada frekuensi 13,56 MHz, mendukung kartu ISO/IEC 14443A seperti MIFARE, berkomunikasi lewat SPI, memakai tegangan 3,3 V, dan umumnya mampu membaca kartu pada jarak beberapa sentimeter (NXP Semiconductors, 2016). Pustaka yang dipakai adalah MFRC522 (Balboa, n.d.).

Contoh program sederhana untuk menampilkan UID kartu di *Serial Monitor*:

```cpp
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print("UID:");
  for (byte i = 0; i < rfid.uid.size; i++) {
    byte b = rfid.uid.uidByte[i];
    if (b < 0x10) Serial.print(" 0");
    else Serial.print(" ");
    Serial.print(b, HEX);
  }
  Serial.println();
  rfid.PICC_HaltA();
}
```

</details>

<details>
<summary><b>Motor Servo SG90</b></summary>

<br>

Motor servo adalah aktuator putar yang sudut porosnya dapat diatur dan dipertahankan. Micro Servo SG90 berukuran kecil dan ringan (sekitar 9 g), bekerja pada sekitar 5 V, dan menghasilkan torsi sekitar 1,8 kgf·cm pada 4,8 V, cukup untuk menggerakkan daun pintu pada maket (TowerPro, n.d.).

Servo punya tiga kabel: catu daya (merah), *ground* (cokelat/hitam), dan sinyal kendali (oranye/kuning). Sudut poros ditentukan oleh lebar pulsa PWM pada kabel sinyal dengan siklus sekitar 20 ms. Lebar pulsa sekitar 1–2 ms menggerakkan poros pada rentang sekitar 180°. Pada Arduino, pustaka `Servo` menyederhanakannya menjadi perintah `write()`, misalnya 0° untuk tertutup dan 90° untuk terbuka (Arduino, n.d.-b).

**Integrasi RC522 dan servo:** setelah RC522 membaca UID dan Arduino memvalidasinya, Arduino mengirim sinyal PWM ke pin sinyal servo. Hasil validasi kartu pun langsung menjadi gerakan mekanis membuka atau menutup pintu.

</details>

---

## 🗺️ Perancangan dan Jadwal Pengerjaan

### Tahapan pengerjaan

Proyek dikerjakan melalui sembilan tahap, dari penyiapan alat dan bahan hingga penyelesaian proyek.

![Flowchart pembuatan proyek](images/gambar-3-1-flowchart.png)

*Gambar 3. Flowchart pembuatan proyek.*

1. **Menyiapkan alat dan bahan:** Arduino Uno, modul RFID RC522, kartu RFID, servo SG90, kabel USB, kabel jumper, serta maket pintu beserta batang penghubungnya.
2. **Menghubungkan Arduino ke komputer** dengan kabel USB.
3. **Memasang modul RFID** ke Arduino dengan kabel jumper sesuai pin.
4. **Memasang motor servo** ke pin 5V, GND, dan D7 Arduino.
5. **Memasang maket pintu:** lengan servo (*horn*) dipasang pada batang penghubung yang menggerakkan daun pintu.
6. **Memasukkan program** ke Arduino melalui komputer.
7. **Mengaktifkan sistem** dengan menghubungkan sumber daya.
8. **Melakukan pengujian:** tempelkan kartu RFID untuk menguji apakah akses diterima atau ditolak.
9. **Penyelesaian proyek:** memastikan sistem bekerja sesuai rancangan dan melakukan pemeriksaan akhir.

### Jadwal pengerjaan

Dua minggu pengerjaan. ■ = hari kegiatan berlangsung. Kolom: Sen, Sel, Rab, Kam, Jum, Sab, Min.

| No. | Kegiatan | M1 Sen | M1 Sel | M1 Rab | M1 Kam | M1 Jum | M1 Sab | M1 Min | M2 Sen | M2 Sel | M2 Rab | M2 Kam | M2 Jum | M2 Sab | M2 Min |
| --- | --- | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
| 1 | Identifikasi Masalah | ■ | ■ |  |  |  |  |  |  |  |  |  |  |  |  |
| 2 | Analisis Kebutuhan |  |  | ■ | ■ |  |  |  |  |  |  |  |  |  |  |
| 3 | Studi Literatur |  |  |  | ■ | ■ | ■ |  |  |  |  |  |  |  |  |
| 4 | Perancangan Konsep Proyek |  |  |  |  | ■ | ■ | ■ |  |  |  |  |  |  |  |
| 5 | Implementasi Proyek (Coding) |  |  |  |  |  |  |  | ■ | ■ | ■ |  |  |  |  |
| 6 | Pengujian Proyek |  |  |  |  |  |  |  |  |  |  | ■ | ■ |  |  |
| 7 | Pengembangan Fitur Proyek |  |  |  |  |  |  |  |  |  |  |  | ■ | ■ |  |
| 8 | Penyusunan Laporan Akhir |  |  |  |  |  |  |  |  |  |  |  |  | ■ | ■ |

---

## 👥 Tim Pengembang

**Kelompok 8 — KOM B'26**, Program Studi D-3 Teknik Informatika, Fakultas Vokasi, Universitas Sumatera Utara.

| Nama | NIM |
| --- | --- |
| Giovano Putra Mangaraja | 261712050 |
| Berma Benjeva Tambun | 261712047 |
| Dance Trisindo Sianturi | 261712051 |
| Hesekiel Sihite | 261712083 |
| Hendrikson Sinaga | 261712070 |

**Ucapan terima kasih:** Bapak Yudhistira Adhitya Pratama, S.Kom., M.Kom. (dosen pengajar mata kuliah Pengantar Teknologi Informasi) dan Saudara Faizun Aslam (asisten laboratorium) yang telah membimbing selama pengerjaan proyek.

---

## 📖 Daftar Pustaka

- Arduino. (n.d.-a). *Arduino UNO R3*. https://docs.arduino.cc/hardware/uno-rev3/
- Arduino. (n.d.-b). *Servo library*. https://www.arduino.cc/reference/en/libraries/servo/
- Balboa, M. (n.d.). *MFRC522* [Source code]. GitHub. https://github.com/miguelbalboa/rfid
- Banzi, M., & Shiloh, M. (2014). *Getting started with Arduino* (3rd ed.). Maker Media.
- Finkenzeller, K. (2010). *RFID handbook: Fundamentals and applications in contactless smart cards, radio frequency identification and near-field communication* (3rd ed.). John Wiley & Sons.
- NXP Semiconductors. (2016). *MFRC522 standard performance MIFARE and NTAG frontend (Rev. 3.9)*. https://www.nxp.com/docs/en/data-sheet/MFRC522.pdf
- TowerPro. (n.d.). *SG90 9 g micro servo* [Data sheet]. https://bit.nkust.edu.tw/~csshieh/teach/111A/mc/datasheet/SG90.pdf
