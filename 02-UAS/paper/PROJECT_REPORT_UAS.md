# PROJECT REPORT UAS --- ROBOTIKA

## Implementasi Kendali Gerak Robot Mobil Berbasis Pengenalan Gestur Tangan Menggunakan MediaPipe dan ESP32

  Keterangan       Identitas
  ---------------- ---------------------------------------
  Nama             Valan Akbar Saputra
  NPM              24081010042
  Program Studi    Informatika, UPN "Veteran" Jawa Timur
  Mata Kuliah      Robotika
  Kelas            Robotika A081
  Dosen Pengampu   Prof. Basuki Rahmat
  Jenis Laporan    Individu

------------------------------------------------------------------------

## Abstrak

Perkembangan kecerdasan buatan memungkinkan interaksi manusia dan robot
dilakukan melalui cara yang lebih alami, salah satunya menggunakan
gestur tangan. Proyek ini membahas implementasi sistem kendali gerak
robot mobil berbasis pengenalan gestur tangan dengan MediaPipe dan
mikrokontroler ESP32. Kamera pada laptop digunakan untuk menangkap citra
tangan, kemudian MediaPipe Hand Landmarker mendeteksi titik-titik
landmark tangan. Program Python menghitung jumlah jari yang terangkat
berdasarkan posisi relatif landmark, lalu menerjemahkannya menjadi
perintah gerak. Perintah dikirimkan melalui komunikasi serial USB pada
baud rate 115200 ke ESP32. Mikrokontroler meneruskan perintah tersebut
ke rangkaian penggerak dua motor DC. Lima jenis gestur digunakan untuk
menghasilkan perintah maju, berhenti, mundur, belok kiri, dan belok
kanan. Berdasarkan pemeriksaan kode dan dokumentasi demonstrasi, sistem
menampilkan hasil deteksi tangan, jumlah jari, serta label perintah pada
layar. Dokumentasi video memperlihatkan proses program berjalan dan
salah satu contoh pengenalan tiga jari yang menghasilkan perintah
mundur. Pengujian ini menunjukkan bahwa pengenalan landmark tangan dapat
dimanfaatkan sebagai antarmuka kendali robot. Namun, pengujian belum
menghasilkan data kuantitatif mengenai akurasi, waktu respons, maupun
keberhasilan gerak pada sejumlah percobaan tertentu. Oleh karena itu,
pengukuran tersebut menjadi bagian yang disarankan untuk pengembangan
berikutnya.

**Kata kunci:** kecerdasan buatan, MediaPipe, hand gesture recognition,
ESP32, robot mobil, kendali robot.

## 1. Pendahuluan

Robot bergerak umumnya dikendalikan melalui perangkat masukan seperti
tombol, joystick, atau aplikasi. Cara tersebut dapat berfungsi dengan
baik, tetapi membutuhkan perangkat kendali khusus atau interaksi
langsung dengan antarmuka. Pengenalan gestur tangan menawarkan
alternatif interaksi yang lebih alami karena pengguna dapat memberikan
perintah melalui gerakan tangan yang ditangkap kamera.

Salah satu teknologi yang dapat digunakan untuk mengenali posisi tangan
adalah MediaPipe Hand Landmarker. Teknologi ini menghasilkan landmark
tangan yang dapat digunakan untuk mengetahui posisi bagian-bagian
tangan. Pada proyek ini, hasil deteksi landmark dimanfaatkan oleh
program Python untuk memperkirakan jumlah jari yang sedang terbuka.
Jumlah jari tersebut kemudian dipetakan menjadi perintah gerak robot.

Sistem dibangun dengan membagi proses menjadi dua bagian. Laptop
menjalankan pemrosesan citra dan pengenalan gestur menggunakan Python,
sedangkan ESP32 bertugas menerima karakter perintah melalui komunikasi
serial dan mengendalikan motor robot. Pembagian ini memungkinkan proses
pengenalan gestur dilakukan pada komputer, sementara mikrokontroler
menjalankan fungsi kendali perangkat keras.

Berdasarkan latar belakang tersebut, proyek ini berfokus pada penerapan
pengenalan gestur tangan sebagai metode kendali robot mobil. Pembahasan
diarahkan pada alur deteksi tangan, pemetaan gestur, komunikasi serial,
implementasi pada ESP32, serta hasil demonstrasi sistem.

## 2. Tujuan

Tujuan pelaksanaan proyek ini adalah:

1.  Menerapkan MediaPipe Hand Landmarker untuk mendeteksi landmark
    tangan melalui kamera.
2.  Mengembangkan logika penghitungan jumlah jari yang terangkat
    berdasarkan posisi landmark.
3.  Memetakan gestur tangan menjadi lima perintah gerak robot.
4.  Mengintegrasikan program Python dengan ESP32 melalui komunikasi
    serial USB.
5.  Mengimplementasikan perintah gerak pada robot mobil dan
    mendokumentasikan demonstrasinya.

## 3. Landasan Teori

### 3.1 Artificial Intelligence dan Computer Vision

Artificial Intelligence (AI) merupakan bidang yang mengembangkan sistem
agar dapat melakukan tugas yang membutuhkan kemampuan tertentu, seperti
mengenali pola dan mengambil keputusan berdasarkan masukan. Computer
vision merupakan salah satu bidang yang memungkinkan komputer memproses
dan memahami informasi visual dari gambar atau video.

Dalam proyek ini, pemrosesan visual digunakan untuk memperoleh informasi
posisi tangan dari citra kamera. Hasil deteksi tersebut menjadi masukan
bagi logika kendali robot.

### 3.2 MediaPipe Hand Landmarker

MediaPipe Hand Landmarker merupakan solusi visi komputer yang mendeteksi
titik-titik penting pada tangan. Dokumentasi Google menjelaskan bahwa
keluaran Hand Landmarker mencakup landmark tangan pada koordinat citra
dan koordinat dunia, serta informasi handedness. Setiap tangan
direpresentasikan oleh 21 landmark.

Pada implementasi ini, program menggunakan landmark dengan indeks 0
sebagai pergelangan tangan. Ujung dan sendi jari digunakan untuk
menentukan apakah jari dianggap terbuka. Untuk empat jari selain ibu
jari, program membandingkan jarak ujung jari terhadap pergelangan tangan
dengan jarak sendi tengah terhadap pergelangan tangan. Ibu jari
diperiksa menggunakan perbandingan jarak terhadap landmark lain.

Dengan demikian, MediaPipe berperan dalam mendeteksi landmark, sedangkan
penentuan jumlah jari dan pemetaan perintah dilakukan melalui logika
program Python. Proyek ini tidak melatih model klasifikasi gestur dari
dataset sendiri.

### 3.3 OpenCV

OpenCV digunakan untuk mengambil gambar dari kamera, membalik tampilan
kamera secara horizontal, mengubah format warna citra sebelum diproses
MediaPipe, menggambar koneksi landmark, serta menampilkan informasi
jumlah jari dan perintah pada jendela aplikasi.

### 3.4 ESP32 dan Kendali Motor

ESP32 merupakan mikrokontroler yang digunakan untuk menerima perintah
serial dan mengatur keluaran digital untuk penggerak motor. Program
firmware mengatur pin arah motor kiri dan kanan serta menggunakan PWM
untuk pengaturan sinyal enable motor. Pada program yang digunakan,
frekuensi PWM ditetapkan sebesar 30.000 Hz dengan resolusi 8-bit dan
nilai duty cycle 215.

Dokumentasi Arduino-ESP32 menjelaskan bahwa periferal LEDC dapat
digunakan untuk menghasilkan sinyal PWM. Dalam proyek ini, PWM digunakan
pada pin enable penggerak motor, sedangkan pin arah digunakan untuk
menentukan arah putaran motor.

### 3.5 Komunikasi Serial

Komunikasi serial digunakan sebagai penghubung antara laptop dan ESP32
melalui kabel USB. Program Python mengirimkan satu karakter untuk
mewakili perintah gerak. Firmware ESP32 membaca karakter tersebut dan
menjalankan fungsi motor yang sesuai. Baud rate yang digunakan adalah
115200.

## 4. Metodologi

### 4.1 Alat dan Perangkat Lunak

Perangkat yang teridentifikasi dari source code dan dokumentasi proyek
adalah sebagai berikut.

  -----------------------------------------------------------------------
  Komponen                            Fungsi
  ----------------------------------- -----------------------------------
  Robot mobil dengan dua motor DC     Platform gerak robot

  ESP32                               Pengendali motor dan penerima
                                      perintah

  Driver motor                        Penghubung keluaran ESP32 dengan
                                      motor

  Laptop dan kamera                   Mengambil citra tangan dan
                                      menjalankan pemrosesan AI

  Kabel USB                           Komunikasi serial laptop dengan
                                      ESP32

  Python                              Menjalankan program pengenalan
                                      gestur

  MediaPipe                           Mendeteksi landmark tangan

  OpenCV                              Mengakses kamera dan menampilkan
                                      hasil visual

  PySerial                            Mengirim perintah melalui port
                                      serial

  Arduino IDE                         Mengunggah firmware ke ESP32
  -----------------------------------------------------------------------

Library Python yang tercantum pada `requirements.txt` adalah
`opencv-python`, `mediapipe`, `pyserial`, dan `ultralytics`. Library
`ultralytics` digunakan oleh program YOLO terpisah dalam repository
kelompok, bukan sebagai metode utama pada artikel ini.

### 4.2 Arsitektur Sistem

Alur kerja sistem dapat dijelaskan sebagai berikut:

1.  Kamera laptop menangkap citra tangan pengguna.
2.  OpenCV membaca frame kamera dan menyiapkan citra untuk pemrosesan.
3.  MediaPipe Hand Landmarker mendeteksi landmark tangan.
4.  Program Python menghitung jumlah jari yang terangkat.
5.  Jumlah jari dipetakan menjadi perintah gerak.
6.  Program mengirim karakter perintah melalui serial USB.
7.  ESP32 membaca karakter dan mengatur pin motor.
8.  Motor menjalankan gerakan robot sesuai perintah.

**Diagram alur sistem:**

``` text
Pengguna melakukan gestur tangan
              |
              v
       Kamera laptop
              |
              v
       OpenCV membaca frame
              |
              v
  MediaPipe mendeteksi 21 landmark
              |
              v
  Program menghitung jumlah jari
              |
              v
    Pemetaan gestur ke perintah
              |
              v
       Komunikasi serial USB
              |
              v
             ESP32
              |
              v
       Driver dan motor DC
              |
              v
       Gerakan robot mobil
```

### 4.3 Pemetaan Gestur

Program `gesture_control.py` menggunakan pemetaan berikut.

    Jumlah jari terdeteksi Perintah       Karakter serial
  ------------------------ ------------- -----------------
                         1 Maju                 `1`
                         2 Stop                 `0`
                         3 Mundur               `4`
                         4 Belok kiri           `2`
                         5 Belok kanan          `3`

Pemetaan tersebut disesuaikan dengan protokol serial yang dibaca oleh
firmware ESP32. Program juga menerapkan kestabilan deteksi dengan
parameter `--stabil` bernilai awal 6 frame. Artinya, kandidat perintah
harus terdeteksi secara konsisten selama enam frame sebelum perintah
baru dikirim. Program mengirim ulang perintah aktif setiap 0,5 detik.

### 4.4 Implementasi Firmware ESP32

Firmware pada `Robot.ino` mengatur pin motor kiri pada GPIO 22, 23, dan
enable GPIO 21. Motor kanan menggunakan GPIO 17, 18, dan enable GPIO 16.
Kecepatan motor diatur melalui PWM dengan duty cycle 215.

Firmware menerima karakter serial pada baud rate 115200. Karakter `1`
menggerakkan robot maju, `2` untuk belok kiri, `3` untuk belok kanan,
`4` untuk mundur, dan `0` untuk berhenti. Firmware juga memiliki
perintah `5` untuk berhenti kemudian belok kiri, tetapi perintah
tersebut tidak termasuk dalam lima pemetaan gestur pada program utama
yang dibahas.

### 4.5 Prosedur Pengujian

Pengujian sistem dilakukan melalui tahapan berikut:

1.  Menghubungkan ESP32 dengan laptop menggunakan kabel USB.
2.  Memastikan nomor port serial sesuai dengan perangkat ESP32.
3.  Mengunggah firmware `Robot.ino` ke ESP32 melalui Arduino IDE.
4.  Menutup Serial Monitor agar port dapat digunakan oleh program
    Python.
5.  Menjalankan program `gesture_control.py` dengan port serial yang
    sesuai.
6.  Mengarahkan tangan ke kamera dan mencoba gestur yang telah
    ditentukan.
7.  Mengamati jumlah jari dan label perintah pada layar.
8.  Mengamati respons robot terhadap perintah yang dikirim.
9.  Mengakhiri program menggunakan tombol `q`; program akan mengirim
    perintah STOP sebelum menutup koneksi serial.

## 5. Implementasi dan Hasil

### 5.1 Implementasi Pengenalan Gestur

Program utama dijalankan melalui file `gesture_control.py`. Program
menginisialisasi kamera, memuat model Hand Landmarker, dan memproses
frame secara berulang. Ketika tangan terdeteksi, program mengambil
landmark tangan untuk menghitung jumlah jari yang terbuka. Hasilnya
ditampilkan pada layar bersama label perintah yang sedang aktif.

Parameter deteksi yang tercantum dalam program adalah
`min_hand_detection_confidence` sebesar 0,6,
`min_hand_presence_confidence` sebesar 0,6, dan
`min_tracking_confidence` sebesar 0,5. Program membatasi jumlah tangan
yang diproses menjadi satu tangan.

### 5.2 Hasil Demonstrasi

Dokumentasi video demonstrasi berdurasi sekitar 21 detik memperlihatkan
program kendali gestur berjalan pada laptop. Pada tampilan aplikasi
terlihat kerangka landmark tangan, informasi jumlah jari, dan label
perintah. Salah satu bagian video memperlihatkan jumlah tiga jari dengan
label **MUNDUR**, sesuai pemetaan yang ditetapkan pada program.

Hasil yang dapat dinyatakan berdasarkan dokumentasi tersebut adalah
bahwa aplikasi dapat menampilkan hasil pengenalan landmark dan
menerjemahkan gestur yang terlihat menjadi label perintah. Video juga
memperlihatkan proses program dijalankan melalui laptop. Dokumentasi
yang tersedia lebih dominan merekam layar laptop, sehingga tidak
digunakan sebagai dasar untuk menyatakan nilai akurasi gerak atau waktu
respons robot secara kuantitatif.

### 5.3 Ringkasan Hasil Berdasarkan Implementasi

  -----------------------------------------------------------------------
  Aspek                               Hasil yang dapat diverifikasi
  ----------------------------------- -----------------------------------
  Pembacaan kamera                    Program menggunakan OpenCV untuk
                                      membaca frame kamera

  Deteksi tangan                      MediaPipe Hand Landmarker digunakan
                                      untuk menghasilkan landmark

  Penghitungan jari                   Program menghitung jumlah jari
                                      berdasarkan posisi relatif landmark

  Pemetaan perintah                   Lima pemetaan gestur tersedia dalam
                                      source code

  Komunikasi                          Perintah dikirim melalui serial USB
                                      pada 115200 baud

  Pengendalian motor                  Firmware ESP32 memetakan karakter
                                      serial ke keluaran motor

  Dokumentasi                         Video memperlihatkan tampilan
                                      deteksi tangan dan label MUNDUR
                                      pada contoh tiga jari
  -----------------------------------------------------------------------

Pengujian belum dilengkapi tabel pengukuran berulang, nilai akurasi,
latensi, jarak kamera, atau tingkat keberhasilan setiap gestur. Data
tersebut tidak dicantumkan agar laporan tidak menyajikan angka yang
belum diukur.

## 6. Pembahasan

Implementasi ini menunjukkan pembagian tugas yang jelas antara komputer
dan mikrokontroler. Komputer menjalankan pemrosesan citra dan pengenalan
landmark tangan, sedangkan ESP32 menjalankan perintah motor. Pendekatan
tersebut membuat proses pengenalan gestur tidak perlu dijalankan
langsung pada mikrokontroler.

Penggunaan 21 landmark membantu program memperoleh informasi posisi
bagian-bagian tangan. Namun, keputusan jumlah jari pada proyek ini
dibuat melalui aturan geometris berdasarkan jarak antarlandmark, bukan
melalui model klasifikasi gestur khusus yang dilatih oleh pengembang.
Oleh karena itu, istilah yang paling tepat untuk menjelaskan sistem
adalah pengenalan gestur berbasis landmark tangan dengan logika
penghitungan jari.

Parameter kestabilan enam frame berfungsi mengurangi pergantian perintah
akibat perubahan deteksi sesaat. Pengiriman ulang perintah setiap 0,5
detik juga diterapkan pada program Python. Meskipun demikian, sistem
masih bergantung pada kualitas pencahayaan, posisi tangan, jarak kamera,
dan keberhasilan kamera menangkap tangan.

Terdapat pula batasan keselamatan yang perlu diperhatikan. Pada program
saat ini, jika tangan tidak terdeteksi, perintah aktif sebelumnya tidak
langsung diganti menjadi STOP. Program mengirimkan perintah STOP ketika
pengguna menekan tombol `q` dan saat program ditutup secara normal.
Untuk pengembangan berikutnya, sistem sebaiknya menerapkan timeout atau
mekanisme berhenti otomatis ketika tangan hilang dari kamera atau
komunikasi serial terputus.

## 7. Kendala dan Solusi

  -----------------------------------------------------------------------
  Potensi kendala                     Penanganan atau pengembangan
  ----------------------------------- -----------------------------------
  Port serial sedang digunakan        Tutup Serial Monitor Arduino IDE
  aplikasi lain                       sebelum menjalankan program Python

  Nomor COM tidak sesuai              Periksa port ESP32 melalui Device
                                      Manager atau Arduino IDE

  Kamera tidak terbuka                Periksa indeks kamera dan pastikan
                                      kamera tidak sedang digunakan
                                      aplikasi lain

  Deteksi gestur berubah-ubah         Gunakan parameter kestabilan frame
                                      dan pencahayaan yang memadai

  Model Hand Landmarker belum         Program mengunduh file model ketika
  tersedia                            file belum ditemukan

  Tangan hilang dari frame saat robot Tambahkan timeout yang mengirim
  bergerak                            STOP secara otomatis

  Belum tersedia data performa        Lakukan pengujian berulang dan
  kuantitatif                         catat akurasi serta waktu respons
  -----------------------------------------------------------------------

## 8. Kesimpulan dan Rencana Pengembangan

### 8.1 Kesimpulan

Berdasarkan implementasi program dan dokumentasi demonstrasi, sistem
kendali robot mobil menggunakan pengenalan gestur tangan berhasil
dibangun dengan mengintegrasikan MediaPipe, Python, komunikasi serial
USB, dan ESP32. MediaPipe digunakan untuk mendeteksi landmark tangan,
sedangkan program Python menghitung jumlah jari dan memetakannya menjadi
lima perintah, yaitu maju, stop, mundur, belok kiri, dan belok kanan.

Perintah yang dihasilkan dikirimkan ke ESP32 melalui komunikasi serial
dengan baud rate 115200. Firmware ESP32 kemudian mengatur keluaran motor
sesuai karakter perintah yang diterima. Dokumentasi video memperlihatkan
proses deteksi landmark dan contoh pengenalan tiga jari yang
menghasilkan label MUNDUR.

Dengan demikian, proyek ini memperlihatkan penerapan AI untuk kendali
robot melalui gestur tangan. Meskipun demikian, evaluasi kuantitatif
seperti akurasi pengenalan, waktu respons, dan konsistensi gerak masih
perlu dilakukan agar performa sistem dapat dinilai secara lebih terukur.

### 8.2 Rencana Pengembangan

Pengembangan selanjutnya dapat dilakukan dengan menambahkan mekanisme
berhenti otomatis ketika tangan tidak terdeteksi atau koneksi serial
terputus, melakukan pengujian berulang untuk mengukur akurasi setiap
gestur, mengukur waktu respons dari gestur hingga motor bergerak, serta
menguji sistem pada variasi pencahayaan dan jarak kamera.

## 9. Struktur Berkas Proyek

Berkas yang berkaitan dengan implementasi kendali gestur meliputi:

  -----------------------------------------------------------------------
  Berkas                              Keterangan
  ----------------------------------- -----------------------------------
  `Robot.ino`                         Firmware ESP32 untuk mengendalikan
                                      motor

  `gesture_control.py`                Program pengenalan gestur dan
                                      pengiriman perintah

  `requirements.txt`                  Daftar dependensi Python

  `hand_landmarker.task`              Berkas model Hand Landmarker yang
                                      digunakan saat runtime

  `keyboard_control.py`               Program kendali manual melalui
                                      keyboard

  `yolo_robot.py`                     Program deteksi objek terpisah,
                                      bukan fokus artikel ini
  -----------------------------------------------------------------------

## 10. Cara Menjalankan Program

### 10.1 Persiapan

Pastikan Python, Arduino IDE, dan driver USB yang sesuai telah tersedia.
Hubungkan ESP32 ke laptop dan periksa nomor port COM.

Instal dependensi dari folder proyek:

``` bash
python -m pip install -r requirements.txt
```

### 10.2 Mengunggah Firmware

1.  Buka `Robot.ino` menggunakan Arduino IDE.
2.  Pilih board ESP32 yang sesuai, misalnya ESP32 Dev Module jika sesuai
    dengan perangkat.
3.  Pilih port COM ESP32.
4.  Unggah program ke board.
5.  Setelah proses selesai, tutup Serial Monitor.

### 10.3 Menjalankan Kendali Gestur

Jalankan perintah berikut dan sesuaikan `COM9` dengan port perangkat:

``` bash
python gesture_control.py --port COM9
```

Jika ingin menggunakan kamera lain:

``` bash
python gesture_control.py --port COM9 --kamera 1
```

Untuk mencoba deteksi kamera tanpa menghubungkan robot:

``` bash
python gesture_control.py --tanpa-robot
```

Tekan tombol `q` pada jendela aplikasi untuk mengakhiri program. Program
akan mengirim karakter STOP sebelum menutup koneksi.

## Referensi

1.  Google AI Edge. (n.d.). *Hand Landmarker guide for Python*. Google
    for Developers.
    https://developers.google.com/edge/mediapipe/solutions/vision/hand_landmarker?tab=Python
2.  Google AI Edge. (n.d.). *MediaPipe Hand Landmarker*. Google for
    Developers.
    https://developers.google.com/edge/mediapipe/solutions/vision/hand_landmarker
3.  Espressif Systems. (n.d.). *LED Control (LEDC) --- Arduino-ESP32
    Documentation*.
    https://documentation.espressif.com/projects/arduino-esp32/en/latest/libraries/ledc.html
4.  Bradski, G. (2000). The OpenCV Library. *Dr. Dobb's Journal of
    Software Tools*.
5.  Sumber implementasi primer: `gesture_control.py`, `Robot.ino`,
    `requirements.txt`, dan video demonstrasi proyek.

------------------------------------------------------------------------

**Catatan integritas akademik:** Laporan ini disusun berdasarkan source
code dan dokumentasi proyek yang tersedia. Bagian hasil tidak
menambahkan angka akurasi, kecepatan, atau waktu respons yang belum
diukur. Sebelum pengumpulan, lengkapi dokumentasi identitas jika format
kampus mewajibkan informasi tambahan dan tambahkan foto atau tangkapan
layar pengujian yang benar-benar berasal dari demonstrasi.