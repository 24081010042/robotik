# 02 - UAS Robotika

**Nama:** Valan Akbar Saputra  
**NPM:** 24081010042  
**Kelas:** Robotika A081  
**Mata Kuliah:** Robotika  
**Dosen Pengampu:** Prof. Basuki Rahmat

## Metode AI
**Pilihan:** AI untuk Kendali

**Topik:** Implementasi Kendali Gerak Robot Mobil Menggunakan Gestur Tangan dengan MediaPipe dan ESP32.

## Isi Folder
- [paper](paper/) — draft paper UAS individu.
- [sourcecode](sourcecode/) — program Python dan firmware ESP32.
- [video](video/) — dokumentasi presentasi dan demonstrasi.

## Berkas Utama
- [Draft paper UAS](paper/PROJECT_REPORT_UAS.md)
- [Program pengenalan gestur](sourcecode/gesture_control.py)
- [Firmware ESP32](sourcecode/Robot.ino)
- [Program kendali keyboard](sourcecode/keyboard_control.py)
- [Program YOLO](sourcecode/yolo_robot.py)
- [Daftar dependensi](sourcecode/requirements.txt)

## Pemetaan Gestur

| Jumlah jari | Perintah | Karakter serial |
|---:|---|:---:|
| 1 | Maju | `1` |
| 2 | Berhenti | `0` |
| 3 | Mundur | `4` |
| 4 | Belok kiri | `2` |
| 5 | Belok kanan | `3` |

Laporan membedakan hasil yang terlihat pada aplikasi laptop, pengiriman perintah serial, dan gerakan robot secara fisik. Hasil pengujian hanya dinyatakan sejauh didukung oleh bukti yang tersedia.
