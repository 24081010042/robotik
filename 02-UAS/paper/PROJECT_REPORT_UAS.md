# Laporan UAS Robotika

## Implementasi Kendali Gerak Robot Mobil Menggunakan Gestur Tangan dengan MediaPipe dan ESP32

**Nama:** Valan Akbar Saputra  
**NPM:** 24081010042  
**Program Studi:** Informatika, UPN "Veteran" Jawa Timur  
**Mata Kuliah:** Robotika  
**Kelas:** Robotika A081  
**Dosen Pengampu:** Prof. Basuki Rahmat  
**Jenis laporan:** Individu

## Abstrak

Laporan ini membahas pembuatan sistem kendali robot mobil menggunakan gestur tangan. Kamera laptop menangkap gerakan tangan, kemudian MediaPipe Hand Landmarker mendeteksi titik-titik penting pada tangan. Program Python membaca posisi landmark tersebut, menghitung jumlah jari yang terbuka, lalu mengubahnya menjadi perintah untuk robot. Perintah dikirim ke ESP32 melalui komunikasi serial USB dengan baud rate 115200. ESP32 menerjemahkan karakter yang diterima menjadi kendali motor.

Sistem menggunakan lima gestur: satu jari untuk maju, dua jari untuk berhenti, tiga jari untuk mundur, empat jari untuk belok kiri, dan lima jari untuk belok kanan. Pada rekaman demonstrasi yang tersedia, aplikasi menampilkan landmark tangan, jumlah jari, dan label perintah. Salah satu contoh yang terlihat adalah gestur tiga jari dengan label MUNDUR. Rekaman tersebut terutama menunjukkan tampilan aplikasi di laptop, sehingga belum cukup untuk menghitung akurasi, waktu respons, atau keberhasilan gerak robot secara menyeluruh. Pengukuran tersebut masih perlu dilakukan melalui pengujian berulang.

**Kata kunci:** MediaPipe, pengenalan gestur tangan, ESP32, Python, robot mobil, kendali.

## 1. Pendahuluan

Pengendalian robot mobil dapat dilakukan menggunakan tombol, joystick, atau aplikasi. Pada proyek ini, cara tersebut dicoba dengan pendekatan lain, yaitu menggunakan gestur tangan yang ditangkap kamera laptop. Pengguna cukup menunjukkan bentuk jari tertentu, kemudian program menerjemahkannya menjadi perintah gerak.

Sistem dibagi menjadi dua bagian. Laptop menjalankan program Python untuk membaca kamera dan mengenali posisi tangan. ESP32 menerima perintah dari laptop melalui kabel USB, lalu mengatur motor robot. Pembagian ini membuat proses pengolahan gambar dilakukan oleh laptop, sedangkan ESP32 menangani kendali perangkat keras.

Fokus pekerjaan ini adalah menghubungkan hasil deteksi tangan dengan perintah gerak robot. Pembahasan meliputi perangkat yang digunakan, alur program, pemetaan gestur, komunikasi serial, serta hasil yang dapat diamati dari demonstrasi.

## 2. Tujuan

Proyek ini memiliki beberapa tujuan:
1. Menggunakan MediaPipe Hand Landmarker untuk mendeteksi titik-titik tangan dari kamera.
2. Menghitung jumlah jari yang terbuka berdasarkan posisi landmark.
3. Mengubah lima bentuk gestur menjadi perintah gerak robot.
4. Mengirimkan perintah dari laptop ke ESP32 melalui komunikasi serial.
5. Mendokumentasikan proses implementasi dan hasil demonstrasi.

## 3. Dasar Teori

### 3.1 Kecerdasan Buatan dan Computer Vision

Kecerdasan buatan (Artificial Intelligence/AI) mencakup metode yang membuat komputer dapat melakukan tugas seperti mengenali pola dari masukan. Salah satu bidang yang mendukung pekerjaan ini adalah computer vision, yaitu pengolahan informasi dari gambar atau video.

Dalam proyek ini, citra dari kamera digunakan untuk memperoleh informasi posisi tangan. Informasi tersebut kemudian dipakai sebagai masukan bagi logika kendali robot.

### 3.2 MediaPipe Hand Landmarker

MediaPipe Hand Landmarker mendeteksi 21 titik landmark pada setiap tangan. Titik-titik ini mewakili posisi bagian tangan, mulai dari pergelangan hingga ujung jari. Hasil deteksi dapat berupa koordinat landmark pada citra maupun koordinat dunia (world landmarks) [1]. Program menggunakan posisi landmark untuk memperkirakan apakah jari sedang terbuka atau terlipat.

Perlu dibedakan bahwa MediaPipe bertugas mendeteksi landmark. Penghitungan jumlah jari dan pemilihan perintah dilakukan oleh logika Python yang dibuat pada program [4]. Proyek ini tidak melatih model klasifikasi gestur sendiri menggunakan dataset.

### 3.3 OpenCV dan Python

OpenCV digunakan untuk mengambil frame dari kamera, menyiapkan citra sebelum diproses, serta menampilkan hasil deteksi pada jendela aplikasi. OpenCV merupakan pustaka computer vision yang digunakan secara luas untuk pengolahan citra dan video [3]. Python mengatur alur program, membaca hasil landmark, menghitung jari, dan menentukan karakter perintah yang akan dikirim.

### 3.4 ESP32, PWM, dan Motor DC

ESP32 berfungsi sebagai pengendali motor. Firmware mengatur pin arah motor kiri dan kanan serta sinyal PWM pada pin enable driver motor. PWM pada Arduino-ESP32 dapat dikonfigurasi melalui periferal LEDC, termasuk pengaturan frekuensi dan resolusi [2]. Pada berkas firmware proyek, PWM diatur dengan frekuensi 30.000 Hz, resolusi 8-bit, dan duty cycle 215.

### 3.5 Komunikasi Serial

Laptop dan ESP32 berkomunikasi melalui kabel USB menggunakan serial dengan baud rate 115200. Python mengirim karakter tertentu, kemudian firmware membaca karakter tersebut dan menjalankan fungsi motor yang sesuai.

## 4. Metode dan Perancangan Sistem

### 4.1 Perangkat yang Digunakan

| Perangkat/perangkat lunak | Kegunaan |
|---|---|
| Robot mobil dengan dua motor DC | Platform gerak |
| ESP32 | Menerima perintah dan mengendalikan motor |
| Driver motor | Menghubungkan ESP32 dengan motor |
| Laptop dan kamera | Mengambil citra tangan dan menjalankan program |
| Kabel USB | Komunikasi serial laptop dengan ESP32 |
| Python | Menjalankan logika pengenalan gestur |
| MediaPipe | Mendeteksi landmark tangan |
| OpenCV | Membaca kamera dan menampilkan hasil |
| PySerial | Mengirim karakter melalui port serial |
| Arduino IDE | Mengunggah firmware ke ESP32 |

Dependensi Python yang tercantum pada `requirements.txt` adalah `opencv-python`, `mediapipe`, `pyserial`, dan `ultralytics`. Library `ultralytics` digunakan oleh program YOLO terpisah di repository dan bukan bagian dari metode utama yang dibahas dalam laporan ini.

### 4.2 Alur Kerja

Alur kerja sistem dimulai ketika kamera laptop menangkap tangan pengguna. OpenCV membaca frame, lalu MediaPipe mendeteksi landmark tangan. Program Python menghitung jumlah jari yang terbuka dan mencocokkannya dengan pemetaan perintah. Karakter perintah dikirim melalui serial USB ke ESP32. Setelah menerima karakter, ESP32 mengatur keluaran motor.

Urutan prosesnya adalah:
1. Pengguna menunjukkan gestur di depan kamera.
2. OpenCV mengambil frame kamera.
3. MediaPipe mendeteksi landmark tangan.
4. Python menghitung jumlah jari yang terbuka.
5. Program menentukan perintah berdasarkan jumlah jari.
6. Perintah dikirim ke ESP32 melalui serial USB.
7. ESP32 mengatur driver dan motor robot.

### 4.3 Pemetaan Gestur

Pemetaan yang digunakan pada program utama adalah sebagai berikut.

| Jumlah jari terbuka | Perintah | Karakter serial |
|---:|---|:---:|
| 1 | Maju | `1` |
| 2 | Berhenti | `0` |
| 3 | Mundur | `4` |
| 4 | Belok kiri | `2` |
| 5 | Belok kanan | `3` |

Program menggunakan parameter kestabilan awal sebanyak enam frame. Dengan pengaturan ini, kandidat gestur perlu terdeteksi secara konsisten sebelum perintah baru dikirim. Perintah aktif juga dikirim ulang setiap 0,5 detik.

### 4.4 Firmware ESP32

Berdasarkan `Robot.ino`, motor kiri menggunakan GPIO 22 dan 23 untuk arah serta GPIO 21 untuk enable. Motor kanan menggunakan GPIO 17 dan 18 untuk arah serta GPIO 16 untuk enable. Firmware membaca komunikasi serial pada baud rate 115200.

Karakter `1` digunakan untuk maju, `2` untuk belok kiri, `3` untuk belok kanan, `4` untuk mundur, dan `0` untuk berhenti. Firmware juga memiliki karakter `5` untuk berhenti kemudian belok kiri. Karakter tersebut tidak termasuk dalam lima gestur utama pada program Python.

### 4.5 Langkah Pengujian

Langkah pengujian yang digunakan dalam menjalankan program adalah:
1. Menghubungkan ESP32 ke laptop dengan kabel USB.
2. Memastikan port COM yang digunakan sudah benar.
3. Mengunggah `Robot.ino` ke ESP32 melalui Arduino IDE.
4. Menutup Serial Monitor agar port dapat digunakan oleh Python.
5. Menjalankan `gesture_control.py` dengan port serial yang sesuai.
6. Menunjukkan gestur tangan di depan kamera.
7. Mengamati landmark, jumlah jari, dan label perintah pada layar.
8. Memeriksa respons robot terhadap perintah yang dikirim.
9. Mengakhiri program dengan tombol `q`.

## 5. Hasil Implementasi

### 5.1 Tampilan Pengenalan Gestur

Program utama dijalankan melalui `gesture_control.py`. Program membuka kamera, memuat model Hand Landmarker, kemudian memproses frame secara berulang. Ketika tangan terdeteksi, landmark ditampilkan pada layar dan program menghitung jumlah jari yang terbuka. Hasil perhitungan digunakan untuk menampilkan label perintah.

Pengaturan deteksi pada source code meliputi nilai minimum hand detection confidence 0,6, hand presence confidence 0,6, dan tracking confidence 0,5. Program disiapkan untuk memproses satu tangan.

### 5.2 Hasil yang Terlihat pada Demonstrasi

Rekaman demonstrasi yang disertakan memperlihatkan aplikasi berjalan di laptop. Pada layar terlihat titik dan garis landmark tangan, jumlah jari, serta label perintah. Salah satu contoh yang tampak adalah tiga jari terdeteksi dan aplikasi menampilkan label MUNDUR.

Dari rekaman tersebut dapat diamati bahwa program menampilkan hasil deteksi tangan dan mengubah hasil penghitungan jari menjadi label perintah. Namun, rekaman layar aplikasi saja belum dapat dijadikan bukti lengkap untuk menyatakan bahwa seluruh perintah telah berhasil menggerakkan robot secara fisik. Karena itu, laporan ini tidak mencantumkan angka akurasi, waktu respons, maupun persentase keberhasilan yang belum diukur.

### 5.3 Ringkasan Hasil

| Bagian yang diperiksa | Hasil implementasi |
|---|---|
| Kamera | Program membaca frame menggunakan OpenCV |
| Deteksi tangan | MediaPipe menghasilkan landmark tangan |
| Penghitungan jari | Python menghitung jari berdasarkan posisi landmark |
| Pemetaan gestur | Lima perintah tersedia pada program utama |
| Komunikasi | Karakter perintah dikirim melalui serial USB 115200 baud |
| Kendali motor | Firmware ESP32 memetakan karakter serial ke fungsi motor |
| Demonstrasi | Layar aplikasi menampilkan landmark dan contoh label MUNDUR |

Pengujian lanjutan masih diperlukan untuk mencatat hasil setiap gestur dalam beberapa kali percobaan. Pengukuran dapat mencakup keberhasilan deteksi, waktu dari gestur hingga perintah dikirim, dan respons gerak robot.

## 6. Pembahasan

Sistem ini membagi pekerjaan antara laptop dan ESP32. Laptop menangani kamera serta pengolahan landmark, sementara ESP32 menjalankan perintah untuk motor. Pembagian tersebut membuat proses computer vision tidak perlu dijalankan langsung pada mikrokontroler.

Penghitungan jari dilakukan dengan membandingkan posisi beberapa landmark. Cara ini cukup sederhana untuk memetakan bentuk tangan menjadi perintah, tetapi hasilnya dapat dipengaruhi oleh posisi tangan terhadap kamera, pencahayaan, dan sudut pengambilan gambar. Jika jari saling menutupi atau tangan berada di luar area kamera, hasil deteksi dapat berubah.

Program juga menerapkan kestabilan enam frame agar perintah tidak mudah berganti karena perubahan deteksi sesaat. Meskipun demikian, masih ada hal yang perlu diperbaiki. Pada implementasi saat ini, ketika tangan tidak terdeteksi, perintah aktif sebelumnya tidak langsung diganti menjadi STOP. Untuk penggunaan robot yang lebih aman, program sebaiknya dilengkapi batas waktu (timeout) yang menghentikan motor ketika tangan hilang dari kamera atau komunikasi serial terputus.

Selain itu, evaluasi performa belum dilakukan secara kuantitatif. Pengujian berikutnya perlu dilakukan berulang dengan kondisi kamera dan jarak yang bervariasi. Hasilnya dapat dicatat dalam tabel agar tingkat keberhasilan tiap gestur dan waktu respons dapat dibandingkan.

## 7. Kendala dan Perbaikan

| Kendala yang mungkin ditemui | Penanganan |
|---|---|
| Port serial sedang digunakan aplikasi lain | Tutup Serial Monitor sebelum menjalankan Python |
| Nomor COM tidak sesuai | Periksa port ESP32 melalui Device Manager atau Arduino IDE |
| Kamera tidak terbuka | Periksa indeks kamera dan pastikan tidak digunakan aplikasi lain |
| Hasil deteksi berubah-ubah | Atur pencahayaan dan posisi tangan; gunakan kestabilan frame |
| Model Hand Landmarker belum tersedia | Pastikan program dapat mengunduh atau menemukan file model |
| Tangan hilang saat robot bergerak | Tambahkan timeout untuk mengirim perintah STOP |
| Belum ada data performa terukur | Lakukan percobaan berulang dan catat hasilnya |

## 8. Kesimpulan dan Pengembangan

### 8.1 Kesimpulan

Pada proyek ini dibuat sistem kendali robot mobil menggunakan gestur tangan dengan bantuan MediaPipe, Python, dan ESP32. MediaPipe mendeteksi landmark tangan, kemudian program Python menghitung jumlah jari yang terbuka dan memetakannya menjadi lima perintah: maju, berhenti, mundur, belok kiri, dan belok kanan.

Perintah dikirim dari laptop ke ESP32 melalui komunikasi serial USB dengan baud rate 115200. Firmware ESP32 membaca karakter yang diterima dan mengatur keluaran untuk motor. Demonstrasi yang tersedia memperlihatkan proses deteksi landmark serta contoh gestur tiga jari yang menghasilkan label MUNDUR.

Implementasi ini menunjukkan alur pengenalan gestur hingga pembentukan perintah kendali. Akan tetapi, pengukuran akurasi, waktu respons, dan keberhasilan gerak robot secara berulang masih perlu dilakukan agar kinerja sistem dapat dinilai dengan lebih lengkap.

### 8.2 Pengembangan Berikutnya

Beberapa hal yang dapat dikembangkan adalah menambahkan penghentian otomatis ketika tangan tidak terdeteksi atau koneksi serial terputus, menguji setiap gestur dalam sejumlah percobaan, mencatat waktu respons, serta menguji sistem pada kondisi pencahayaan dan jarak kamera yang berbeda.

## 9. Berkas Proyek

Berkas utama yang berkaitan dengan implementasi ini berada di folder `sourcecode`:
- `gesture_control.py`: program pengenalan gestur dan pengiriman perintah.
- `Robot.ino`: firmware ESP32 untuk kendali motor.
- `requirements.txt`: daftar dependensi Python.
- `keyboard_control.py`: program kendali manual melalui keyboard.
- `yolo_robot.py`: program deteksi objek terpisah dan bukan fokus laporan ini.

File model `hand_landmarker.task` digunakan saat program berjalan. Program dapat mengambil file tersebut jika belum tersedia di lokasi yang diharapkan.

## 10. Cara Menjalankan Program

### 10.1 Instalasi dependensi

Buka terminal pada folder source code, kemudian jalankan:

```bash
python -m pip install -r requirements.txt
```

### 10.2 Mengunggah firmware

1. Buka `Robot.ino` melalui Arduino IDE.
2. Pilih board ESP32 yang sesuai dengan perangkat.
3. Pilih port COM ESP32.
4. Unggah program ke board.
5. Setelah proses selesai, tutup Serial Monitor.

### 10.3 Menjalankan program gestur

Sesuaikan nama port dengan perangkat yang digunakan:

```bash
python gesture_control.py --port COM9
```

Untuk menggunakan kamera lain, misalnya indeks 1:

```bash
python gesture_control.py --port COM9 --kamera 1
```

Untuk mencoba deteksi kamera tanpa menghubungkan robot:

```bash
python gesture_control.py --tanpa-robot
```

Tekan tombol `q` pada jendela aplikasi untuk mengakhiri program.

## Referensi

[1] Google AI Edge. (n.d.). *Hand Landmarker*. Google for Developers. https://developers.google.com/edge/mediapipe/solutions/vision/hand_landmarker?tab=Python

[2] Espressif Systems. (n.d.). *LED Control (LEDC) — Arduino-ESP32 Documentation*. https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html

[3] Bradski, G. (2000). The OpenCV Library. *Dr. Dobb's Journal of Software Tools, 25*(11), 120–125.

[4] Valan Akbar Saputra. (2026). *Implementasi Kendali Gerak Robot Mobil Menggunakan Gestur Tangan dengan MediaPipe dan ESP32* [Source code proyek UAS Robotika]. GitHub. https://github.com/24081010042/robotik/tree/main/02-UAS/sourcecode
