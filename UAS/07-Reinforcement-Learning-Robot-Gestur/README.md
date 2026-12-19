# UAS Robotika — Kendali Cerdas Robot dengan Reinforcement Learning dan Gestur Tangan

**Nama:** Valan Akbar Saputra  
**NPM:** 24081010042  
**Kelas:** Robotika A081  
**Mata Kuliah:** Robotika  
**Dosen Pengampu:** Prof. Basuki Rahmat

## Gambaran Proyek

Proyek UAS ini membahas penerapan kecerdasan buatan pada robot bergerak melalui dua bagian yang saling melengkapi:

1. **Kendali otomatis berbasis Reinforcement Learning (Q-learning).** Agen dilatih pada lingkungan simulasi untuk memilih gerakan berdasarkan kondisi jarak terhadap rintangan.
2. **Kendali manual berbasis gestur tangan.** Kamera laptop menangkap tangan, MediaPipe mendeteksi landmark tangan, kemudian program Python menerjemahkan jumlah jari menjadi perintah gerak yang dikirim ke ESP32 melalui komunikasi serial.

Kategori tugas yang dipilih adalah **AI untuk Kendali**.

## Struktur

- [Laporan UAS individu](07-Reinforcement-Learning-Robot-Gestur/PROJECT_REPORT_UAS.md)
- [Petunjuk dan dokumentasi proyek](07-Reinforcement-Learning-Robot-Gestur/README.md)

## Berkas Source Code

- [`gesture_control.py`](gesture_control.py) — program utama pengenalan gestur tangan dan pengiriman perintah ke ESP32.
- [`keyboard_control.py`](keyboard_control.py) — kendali robot melalui input keyboard.
- [`yolo_robot.py`](yolo_robot.py) — program deteksi objek YOLO yang terpisah dari fokus laporan kendali gestur.
- [`requirements.txt`](requirements.txt) — dependensi Python.

Firmware `Robot.ino` belum dimasukkan karena berkas sumber lengkapnya tidak ditemukan pada lampiran yang tersedia saat penyusunan repository ini.

## Catatan Status Pengujian

Hasil simulasi Q-learning dan hasil uji kendali gestur di laptop dijelaskan pada laporan. Pengujian gerak robot secara fisik di lantai harus dibedakan dari pengujian simulasi maupun pengiriman perintah serial. Dokumentasi video dan bukti pengujian fisik dapat ditambahkan setelah tersedia.

## Catatan

Proyek dikerjakan dalam konteks kelompok, sedangkan dokumen laporan di repository ini disusun secara individual. Uraian laporan ditulis ulang dengan susunan dan kalimat berbeda, tanpa mengubah fakta teknis dan hasil eksperimen kelompok.
