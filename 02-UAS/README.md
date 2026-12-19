# 02 - UAS Robotika

**Nama:** Valan Akbar Saputra  
**NPM:** 24081010042  
**Kelas:** Robotika A081  
**Mata Kuliah:** Robotika  
**Dosen Pengampu:** Prof. Basuki Rahmat

## Kategori dan Topik
**Kategori:** AI untuk Kendali

**Topik:** Implementasi Kendali Gerak Robot Mobil Berbasis Pengenalan Gestur Tangan Menggunakan MediaPipe dan ESP32.

## Struktur Folder
- [paper](paper/) — draft paper/laporan UAS individu.
- [sourcecode](sourcecode/) — program Python dan firmware ESP32.
- [video](video/) — tempat video demonstrasi UAS.

## Berkas Utama
- [Draft paper UAS](paper/PROJECT_REPORT_UAS.md)
- [Program utama pengenalan gestur](sourcecode/gesture_control.py)
- [Firmware ESP32](sourcecode/Robot.ino)
- [Program kendali keyboard](sourcecode/keyboard_control.py)
- [Program YOLO terpisah](sourcecode/yolo_robot.py)
- [Dependensi Python](sourcecode/requirements.txt)

## Pemetaan Gestur
| Jumlah jari | Perintah | Karakter serial |
|---:|---|---|
| 1 | Maju | `1` |
| 2 | Stop | `0` |
| 3 | Mundur | `4` |
| 4 | Belok kiri | `2` |
| 5 | Belok kanan | `3` |

## Status Berkas UAS
- [x] Kategori AI untuk Kendali dipilih.
- [x] Draft paper/laporan individu tersedia.
- [x] Source code dan firmware tersedia.
- [ ] Presentasi UAS belum ditambahkan.
- [ ] Video demonstrasi belum ditambahkan.

**Catatan:** Laporan disusun secara individu. Hasil deteksi gestur pada laptop, pengiriman perintah serial, dan keberhasilan gerak robot secara fisik dibedakan dalam pembahasan. Klaim hasil pengujian hanya dicantumkan jika didukung bukti.
