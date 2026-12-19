# UAS Robotika — AI untuk Kendali

## Identitas
- **Nama:** Valan Akbar Saputra
- **NPM:** 24081010042
- **Program Studi:** Informatika, UPN "Veteran" Jawa Timur
- **Kelas:** Robotika A081
- **Mata Kuliah:** Robotika
- **Dosen Pengampu:** Prof. Basuki Rahmat
- **Kategori UAS:** AI untuk Kendali
- **Jenis laporan:** Individu

## Gambaran Proyek
Proyek ini menerapkan kendali gerak robot mobil menggunakan pengenalan gestur tangan. Kamera laptop menangkap citra tangan, OpenCV menyiapkan frame, dan MediaPipe Hand Landmarker mendeteksi 21 titik landmark. Program Python menghitung jumlah jari yang terbuka, memetakannya menjadi perintah, lalu mengirimkan karakter melalui komunikasi serial USB ke ESP32 untuk mengendalikan motor.

**Topik laporan:** Implementasi Kendali Gerak Robot Mobil Berbasis Pengenalan Gestur Tangan Menggunakan MediaPipe dan ESP32.

## Berkas Proyek
| Berkas | Keterangan |
|---|---|
| [PROJECT_REPORT_UAS.md](PROJECT_REPORT_UAS.md) | Draft paper/laporan UAS individu |
| [gesture_control.py](gesture_control.py) | Program utama deteksi gestur dan pengiriman perintah |
| [Robot.ino](Robot.ino) | Firmware ESP32 untuk kendali motor |
| [keyboard_control.py](keyboard_control.py) | Program kendali alternatif melalui keyboard |
| [yolo_robot.py](yolo_robot.py) | Program deteksi objek terpisah dari fokus laporan |
| [requirements.txt](requirements.txt) | Daftar dependensi Python |

## Pemetaan Gestur
| Jumlah jari | Perintah | Karakter serial |
|---:|---|---|
| 1 | Maju | `1` |
| 2 | Stop | `0` |
| 3 | Mundur | `4` |
| 4 | Belok kiri | `2` |
| 5 | Belok kanan | `3` |

## Status Kelengkapan UAS
- [x] Memilih kategori AI untuk Kendali.
- [x] Draft paper/laporan individu tersedia.
- [x] Source code Python dan firmware ESP32 tersedia.
- [ ] File presentasi UAS belum dimasukkan ke repository.
- [ ] Video demonstrasi perlu diunggah ke repository atau ditautkan dari layanan penyimpanan video.

## Cara Menjalankan
1. Instal dependensi: `python -m pip install -r requirements.txt`.
2. Unggah `Robot.ino` ke board ESP32 melalui Arduino IDE.
3. Pastikan port COM ESP32 benar dan Serial Monitor ditutup.
4. Jalankan: `python gesture_control.py --port COM9` (sesuaikan nomor COM).
5. Tekan `q` pada jendela aplikasi untuk mengakhiri program.

## Catatan Pengujian
Laporan membedakan hasil deteksi gestur pada laptop, pengiriman perintah serial, dan keberhasilan gerak robot secara fisik. Jangan menyatakan pengujian fisik berhasil atau mencantumkan angka akurasi/waktu respons apabila belum ada bukti dan pengukuran yang mendukungnya.
