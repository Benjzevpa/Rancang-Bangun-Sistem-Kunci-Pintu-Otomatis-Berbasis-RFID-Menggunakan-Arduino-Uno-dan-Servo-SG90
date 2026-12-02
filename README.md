# RFID Door Lock

Prototipe kunci pintu otomatis: tempel kartu RFID terdaftar, pintu maket terbuka. Tempel lagi, pintu tertutup. Kartu tak dikenal ditolak.

![Platform](https://img.shields.io/badge/platform-Arduino%20Uno%20R3-00979D?logo=arduino&logoColor=white)
![Bahasa](https://img.shields.io/badge/bahasa-C%2FC%2B%2B-blue)
![Status](https://img.shields.io/badge/status-prototipe-orange)

![Arsitektur sistem](images/arsitektur.png)

## Cara Kerja

1. RC522 membaca UID kartu yang didekatkan.
2. Arduino mencocokkannya dengan `authorizedUID` di program.
3. Cocok → servo bergantian ke **90°** (buka) dan **0°** (tutup). Tidak cocok → servo diam, pintu tetap terkunci.

Status akses tampil di Serial Monitor (9600 baud).

## Komponen

- Arduino Uno R3
- Modul RFID RC522 + kartu/tag 13,56 MHz
- Micro Servo SG90
- Kabel jumper (7 Male-to-Female untuk RC522, 3 Male-to-Male untuk servo) dan kabel USB Type-B
- Maket pintu dengan batang penghubung ke lengan servo

Tanpa breadboard dan tanpa relay. Daya dari USB.

## Wiring

| RC522 | Arduino |
| --- | --- |
| SDA | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| RST | D9 |
| GND | GND |
| 3.3V | **3.3V** |
| IRQ | tidak dipakai |

| Servo SG90 | Arduino |
| --- | --- |
| Merah (VCC) | 5V |
| Cokelat/Hitam (GND) | GND |
| Oranye/Kuning (Signal) | D7 |

> ⚠️ VCC RC522 harus ke **3.3V**, bukan 5V.

## Memulai

1. Pasang library **MFRC522** lewat *Sketch → Include Library → Manage Libraries*, lalu pilih board **Arduino Uno**.
2. Rakit rangkaian sesuai tabel di atas.
3. Buka [`rfid_door_lock/rfid_door_lock.ino`](rfid_door_lock/rfid_door_lock.ino) dan unggah ke Arduino.
4. Buka Serial Monitor (9600 baud), tempelkan kartu, dan salin UID yang muncul.
5. Isi `authorizedUID` dengan UID tersebut, lalu unggah ulang.
6. Dekatkan kartu ke RC522 (jarak 1–3 cm) untuk membuka dan menutup pintu.

```cpp
String authorizedUID = "XX XX XX XX";  // ganti dengan UID kartu Anda
```

## Hasil Pengujian

| Skenario | Output Serial Monitor | Servo | Status |
| --- | --- | --- | --- |
| Kartu terdaftar, pintu tertutup | `Akses Diterima - Pintu Terbuka` | → 90° | ✅ |
| Kartu sama, pintu terbuka | `Akses Diterima - Pintu Tertutup` | → 0° | ✅ |
| Kartu tidak terdaftar | `Akses Ditolak - Kartu Tidak Terdaftar` | diam di 0° | ✅ |

## Keterbatasan

- Hanya satu UID, tertulis langsung di kode.
- Daya bergantung pada USB laptop. Servo yang menahan beban bisa menurunkan tegangan, jadi pemakaian lama butuh catu daya eksternal.
- Tidak ada LED/buzzer, umpan balik hanya lewat Serial Monitor.
- Pengujian baru kualitatif (3 skenario).

## Rencana Pengembangan

- [ ] LED hijau/merah dan buzzer
- [ ] Catu daya eksternal (adaptor DC 7–9 V atau baterai)
- [ ] Pengujian kuantitatif (waktu respons, jarak baca maksimum)
- [ ] Solenoid door lock 12 V + relay 1-channel
- [ ] ESP32 untuk pencatatan riwayat akses (IoT)

## Tim

Kelompok 8, KOM B'26, D-3 Teknik Informatika, Fakultas Vokasi, Universitas Sumatera Utara. Proyek mata kuliah Pengantar Teknologi Informasi.

- Giovano Putra Mangaraja
- Berma Benjeva Tambun
- Dance Trisindo Sianturi
- Hesekiel Sihite
- Hendrikson Sinaga
