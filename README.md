# Smart Parking System Berbasis Arduino Uno

Purwarupa sistem parkir otomatis (*stand-alone*) menggunakan mikrokontroler **Arduino Uno** yang mampu mendeteksi kendaraan masuk dan keluar, menghitung ketersediaan slot secara *real-time*, menggerakkan palang servo otomatis, serta menampilkan status melalui LED indikator dan buzzer. Seluruh logika pewaktuan menggunakan pendekatan *non-blocking* (`millis()`).

## Fitur Utama

- **Deteksi Masuk & Keluar Otomatis:** Menggunakan dua sensor ultrasonik dengan ambang deteksi ≤ 12 cm dan jeda *cooldown* 2,5 detik untuk mencegah penghitungan ganda.
- **Palang Otomatis Berbasis Servo:** Membuka ke sudut `90°` selama 3 detik dan menutup otomatis ke `0°` menggunakan library standar `Servo.h`.
- **Proteksi Kapasitas Penuh:** Saat slot terisi penuh (`2/2`), LED merah menyala dan palang tidak membuka untuk kendaraan masuk.
- **Indikator Audio & Visual:** LED hijau (slot tersedia), LED merah (penuh), serta buzzer terpisah (250 ms) untuk kendaraan masuk dan keluar.
- **Kontrol Manual via Serial Monitor:** Mendukung perintah `OPEN`, `CLOSE`, dan `TEST` pada baud rate `115200`.

## Daftar Komponen

| No | Komponen | Jumlah | Keterangan |
| :--- | :--- | :---: | :--- |
| 1 | Arduino Uno | 1 | Mikrokontroler utama |
| 2 | Sensor Ultrasonik (HC-SR04) | 2 | Sensor pintu masuk dan pintu keluar |
| 3 | Motor Servo | 1 | Penggerak palang parkir (`0°`–`90°`) |
| 4 | LED Hijau & LED Merah | 2 | Indikator slot tersedia / penuh |
| 5 | Buzzer | 2 | Notifikasi suara masuk dan keluar |
| 6 | Resistor & Kabel Jumper | Secukupnya | Penghubung rangkaian |

## Pemetaan Pin (*Pin Mapping* Arduino Uno)

| Komponen | Pin Modul | Pin Arduino Uno | Fungsi |
| :--- | :---: | :---: | :--- |
| Sensor Ultrasonik Masuk | `TRIG` / `ECHO` | `D4` / `D5` | Deteksi kendaraan masuk |
| Sensor Ultrasonik Keluar | `TRIG` / `ECHO` | `D6` / `D7` | Deteksi kendaraan keluar |
| Motor Servo Palang | `Signal` | `D9` | Kontrol sudut palang (`0°` / `90°`) |
| LED Hijau | Anoda | `D10` | Indikator masih ada slot kosong |
| LED Merah | Anoda | `D11` | Indikator parkiran penuh |
| Buzzer Masuk | Positif | `D12` | Bunyi saat kendaraan masuk |
| Buzzer Keluar | Positif | `D13` | Bunyi saat kendaraan keluar |

## Cara Menjalankan Program

1. Buka kode program di **Arduino IDE** (library `Servo.h` sudah tersedia secara bawaan).
2. Pilih board **Arduino Uno** dan port COM yang sesuai.
3. Klik **Upload** untuk mengunggah program ke Arduino Uno.
4. Buka **Serial Monitor** dengan baud rate **`115200`** untuk memantau jarak sensor dan jumlah slot.
5. Ketik `TEST`, `OPEN`, atau `CLOSE` di Serial Monitor untuk menguji gerak palang secara manual.

## Demo

[Tonton Video Demo Smart Parking System](TEMPEL_LINK_GOOGLE_DRIVE_DI_SINI)
