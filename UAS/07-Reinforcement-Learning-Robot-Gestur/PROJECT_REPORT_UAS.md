# Implementasi Q-Learning untuk Penghindaran Rintangan dan Kendali Gestur pada Robot Bergerak

## Identitas Penulis

| Keterangan | Informasi |
|---|---|
| Nama | Valan Akbar Saputra |
| NPM | 24081010042 |
| Kelas | Robotika A081 |
| Mata Kuliah | Robotika |
| Dosen Pengampu | Prof. Basuki Rahmat |
| Kategori UAS | AI untuk Kendali |

## Abstrak

Proyek ini mengembangkan sistem kendali robot bergerak dengan memanfaatkan pendekatan kecerdasan buatan. Bagian kendali otomatis menggunakan algoritma *Q-learning* yang dilatih pada lingkungan simulasi untuk menentukan tindakan robot ketika menghadapi rintangan. Lingkungan simulasi menggunakan tiga informasi jarak, yaitu sisi kiri, depan, dan kanan. Kombinasi pembacaan tersebut disederhanakan menjadi 27 kondisi (*state*) dan agen memilih satu dari empat tindakan. Pelatihan dilakukan selama 5.000 episode. Pada evaluasi terhadap 300 arena acak, kebijakan hasil pembelajaran memperoleh tingkat keberhasilan 91% tanpa tabrakan, sedangkan gerakan acak memperoleh 0%. Selain itu, proyek menyediakan kendali manual menggunakan gestur tangan. Kamera laptop digunakan untuk menangkap tangan, MediaPipe Hand Landmarker mendeteksi titik-titik tangan, dan program Python mengubah jumlah jari menjadi instruksi yang dikirimkan ke ESP32 melalui komunikasi serial. Pengujian kendali gestur telah dilakukan pada laptop dan pengiriman perintah ke ESP32. Hasil tersebut menunjukkan bahwa simulasi pembelajaran dan antarmuka kendali gestur dapat digunakan sebagai dua pendekatan kendali dalam satu proyek robot bergerak.

**Kata kunci:** robot bergerak, Reinforcement Learning, Q-learning, kendali gestur, MediaPipe, ESP32.

## 1. Pendahuluan

Robot bergerak perlu mengambil keputusan ketika kondisi lingkungan berubah, khususnya saat terdapat objek yang menghalangi jalur pergerakan. Sistem kendali yang hanya mengandalkan perintah tetap memiliki keterbatasan karena keputusan gerak tidak selalu menyesuaikan kondisi di sekitar robot.

Salah satu pendekatan yang dapat digunakan adalah *Reinforcement Learning* (RL). Pada metode ini, agen mempelajari tindakan melalui interaksi dengan lingkungan dan menerima nilai *reward* atau penalti berdasarkan hasil tindakannya. Dalam proyek ini, Q-learning dipilih karena memiliki konsep yang relatif sederhana dan menghasilkan tabel nilai yang dapat disimpan dalam ukuran kecil.

Selain kendali otomatis, proyek juga menyediakan kendali manual melalui gestur tangan. Pengguna dapat memberikan perintah gerak tanpa menyentuh keyboard. Sistem ini memanfaatkan kamera laptop dan MediaPipe untuk mengenali posisi jari, kemudian meneruskan perintah ke mikrokontroler ESP32.

Dengan demikian, fokus pekerjaan adalah penerapan AI untuk kendali robot, baik melalui kebijakan otomatis yang dipelajari pada simulasi maupun melalui antarmuka gestur tangan.

## 2. Tujuan

Tujuan pengembangan proyek ini adalah:

1. Membuat lingkungan simulasi robot bergerak yang memiliki rintangan.
2. Menerapkan Q-learning untuk mempelajari keputusan gerak dalam menghindari rintangan.
3. Mengevaluasi kebijakan yang dipelajari dan membandingkannya dengan gerakan acak.
4. Menghubungkan hasil kebijakan dengan platform ESP32 melalui firmware.
5. Membuat kendali manual menggunakan pengenalan gestur tangan dan komunikasi serial.

## 3. Dasar Teori

### 3.1 Reinforcement Learning

Reinforcement Learning merupakan pendekatan pembelajaran mesin ketika agen mempelajari tindakan berdasarkan interaksi dengan lingkungan. Pada setiap langkah, agen menerima informasi kondisi, memilih aksi, lalu memperoleh *reward* sesuai hasil tindakan tersebut.

Komponen utama RL meliputi:

- **Agent:** pihak yang menentukan tindakan, dalam proyek ini berupa program pengendali robot.
- **Environment:** lingkungan simulasi yang berisi area gerak dan rintangan.
- **State:** representasi kondisi lingkungan berdasarkan pembacaan sensor jarak.
- **Action:** pilihan gerakan yang dapat dilakukan robot.
- **Reward:** nilai umpan balik untuk mendorong tindakan yang diinginkan dan mengurangi tindakan yang berisiko.

### 3.2 Q-Learning

Q-learning adalah algoritma RL berbasis nilai yang menyimpan perkiraan kualitas suatu aksi pada kondisi tertentu dalam tabel Q. Pembaruan nilai dilakukan berdasarkan reward saat ini dan perkiraan nilai terbaik dari kondisi berikutnya.

Rumus pembaruan Q-learning:

\[
Q(s,a) \leftarrow Q(s,a) + \alpha [r + \gamma \max_{a'} Q(s',a') - Q(s,a)]
\]

Keterangan:
- \(s\): kondisi saat ini.
- \(a\): tindakan yang dipilih.
- \(r\): reward yang diterima.
- \(s'\): kondisi setelah tindakan.
- \(\alpha\): laju pembelajaran.
- \(\gamma\): faktor diskonto.

### 3.3 Pengenalan Gestur dengan MediaPipe

MediaPipe Hand Landmarker digunakan untuk mendeteksi landmark tangan dari citra kamera. Model menghasilkan 21 titik landmark pada tangan. Program kemudian menggunakan posisi titik-titik tersebut untuk memperkirakan jumlah jari yang terbuka. Dengan demikian, pemetaan gestur ke perintah dilakukan oleh logika program Python, bukan melalui pelatihan model klasifikasi gestur khusus.

### 3.4 ESP32 dan Komunikasi Serial

ESP32 bertugas menerima karakter perintah dari komputer melalui komunikasi serial USB. Firmware menerjemahkan karakter tersebut menjadi kendali motor melalui rangkaian driver motor. Komunikasi yang digunakan pada pengujian adalah 115200 baud.

## 4. Metodologi

### 4.1 Rancangan Sistem

Sistem dibagi menjadi dua jalur kendali:

1. **Mode otomatis:** sensor jarak pada lingkungan simulasi memberikan informasi kondisi kepada agen Q-learning. Agen memilih aksi berdasarkan tabel Q. Kebijakan yang dihasilkan diekspor agar dapat digunakan oleh firmware ESP32.
2. **Mode gestur:** kamera laptop menangkap tangan. MediaPipe mendeteksi landmark, program Python menentukan gestur, lalu mengirimkan karakter perintah melalui serial USB ke ESP32.

Kedua jalur tersebut merupakan bagian dari proyek yang sama, tetapi memiliki fungsi berbeda. Q-learning digunakan untuk pembelajaran keputusan penghindaran rintangan, sedangkan MediaPipe digunakan sebagai antarmuka kendali manual.

### 4.2 Lingkungan Simulasi

Simulasi menggunakan arena berukuran 3 × 3 meter dengan rintangan berbentuk lingkaran yang ditempatkan secara acak. Tiga sensor jarak virtual diarahkan ke sisi kiri, depan, dan kanan. Jangkauan sensor mencapai 150 cm dan pembacaannya diberi derau Gaussian dengan simpangan baku 2 cm.

Jarak sensor dikelompokkan menjadi tiga kategori:

| Kategori | Jarak |
|---|---|
| DEKAT | kurang dari 30 cm |
| SEDANG | 30–60 cm |
| JAUH | lebih dari 60 cm |

Karena terdapat tiga sensor dan setiap sensor mempunyai tiga kategori, jumlah kombinasi kondisi adalah \(3^3 = 27\) state.

### 4.3 Ruang Aksi dan Reward

Agen memiliki empat pilihan tindakan:

| Aksi | Gerakan |
|---|---|
| 0 | Maju sekitar 12 cm |
| 1 | Berputar ke kiri sekitar 25° |
| 2 | Berputar ke kanan sekitar 25° |
| 3 | Mundur sekitar 6 cm |

Reward dirancang untuk mendorong pergerakan maju dan menghindari tabrakan. Nilai yang digunakan meliputi maju +1,5; belok −0,5; mundur −1; kondisi sensor DEKAT −3; dan tabrakan −50 sekaligus mengakhiri episode.

### 4.4 Proses Pelatihan

Q-learning dijalankan selama 5.000 episode. Parameter pembelajaran yang digunakan adalah:

| Parameter | Nilai |
|---|---:|
| Learning rate (α) | 0,1 |
| Discount factor (γ) | 0,95 |
| Epsilon awal | 1,0 |
| Epsilon akhir | 0,05 |
| Penurunan epsilon | Linear hingga 70% episode |
| Jumlah episode | 5.000 |

Pada tahap pelatihan, agen menggunakan strategi eksplorasi dan eksploitasi. Setiap 250 episode, kebijakan diuji pada arena validasi untuk memilih checkpoint dengan performa terbaik. Tabel Q hasil pelatihan kemudian diekspor ke berkas header C agar dapat diintegrasikan ke firmware.

### 4.5 Kendali Gestur Tangan

Program kendali gestur menggunakan kamera laptop dan MediaPipe Hand Landmarker. Jumlah jari ditentukan dari posisi landmark. Untuk mengurangi perubahan perintah akibat pembacaan yang tidak stabil, gestur harus terdeteksi konsisten selama enam frame sebelum perintah baru dikirim. Perintah aktif dikirim ulang setiap 0,5 detik.

Pemetaan gestur yang digunakan adalah:

| Jumlah jari | Perintah | Karakter serial |
|---:|---|---|
| 1 | Maju | `1` |
| 2 | Stop | `0` |
| 3 | Mundur | `4` |
| 4 | Belok kiri | `2` |
| 5 | Belok kanan | `3` |

## 5. Hasil Pengujian

### 5.1 Hasil Pelatihan Q-Learning

Berdasarkan catatan eksperimen, rata-rata tingkat tabrakan selama 500 episode pertama mencapai 99,6%, sedangkan pada 500 episode terakhir turun menjadi 36,2%. Rata-rata total reward berubah dari −124,1 pada kelompok episode awal menjadi +21,9 pada kelompok episode akhir.

Tingkat tabrakan selama pelatihan masih dipengaruhi proses eksplorasi. Oleh karena itu, performa kebijakan lebih tepat dilihat melalui evaluasi terpisah menggunakan kebijakan greedy.

### 5.2 Evaluasi Kebijakan

Evaluasi dilakukan pada 300 arena acak dengan batas maksimal 500 langkah. Hasil yang dicatat adalah:

| Metode | Keberhasilan tanpa tabrakan | Rata-rata langkah bertahan |
|---|---:|---:|
| Q-learning (greedy) | 91,0% | 468 |
| Gerakan acak | 0,0% | 80 |

Hasil tersebut menunjukkan bahwa kebijakan Q-learning lebih baik dibandingkan pemilihan gerakan secara acak pada lingkungan simulasi yang digunakan.

### 5.3 Pengujian Kendali Gestur

Pengujian kendali gestur dilakukan menggunakan laptop Windows dan kamera. Program dapat mendeteksi gestur serta menampilkan label perintah. Pada pengujian komunikasi, program tersambung ke ESP32 melalui port COM9 dengan baud rate 115200. Gestur yang diuji menghasilkan perintah maju, stop, mundur, dan belok kiri; pemetaan gestur lima jari juga disediakan untuk perintah belok kanan.

Pengujian ini membuktikan pembacaan gestur dan pengiriman karakter serial. Hasil tersebut tidak boleh disamakan dengan pengukuran keberhasilan gerak robot secara fisik di lantai. Dokumentasi gerak fisik perlu dilampirkan secara terpisah apabila pengujian tersebut telah dilakukan.

## 6. Pembahasan

Hasil simulasi memperlihatkan bahwa Q-learning dapat mempelajari kebijakan penghindaran rintangan yang lebih baik daripada gerakan acak. Perubahan reward juga berpengaruh terhadap perilaku agen. Pada percobaan awal, reward yang kurang seimbang membuat agen cenderung berputar di tempat karena tindakan tersebut dianggap lebih aman daripada bergerak maju. Penyesuaian reward maju dan penalti belok membantu memperbaiki perilaku tersebut.

Walaupun tingkat keberhasilan evaluasi mencapai 91%, pendekatan ini masih memiliki keterbatasan. Representasi kondisi hanya terdiri dari 27 state sehingga informasi lingkungan menjadi sederhana. Rintangan yang berada di antara arah sensor juga berpotensi tidak terdeteksi secara optimal. Selain itu, performa pada simulasi belum otomatis menjamin hasil yang sama ketika diterapkan pada robot fisik.

Pada kendali gestur, MediaPipe berperan dalam memperoleh landmark tangan, sedangkan penghitungan jari dan penerjemahan perintah dilakukan melalui logika Python. Penyaringan enam frame membantu menjaga kestabilan perintah. Pengujian serial menunjukkan bahwa instruksi dapat diteruskan ke ESP32, tetapi evaluasi gerak fisik tetap diperlukan untuk menilai keseluruhan sistem.

## 7. Kendala dan Batasan

Beberapa hal yang menjadi perhatian dalam pengembangan proyek adalah:

1. **Perilaku agen pada pelatihan awal:** agen sempat terlalu sering memilih gerakan berputar. Perbaikan dilakukan melalui penyesuaian nilai reward.
2. **Representasi state yang sederhana:** tiga sensor dengan tiga kategori jarak menghasilkan 27 state. Informasi ini belum menggambarkan seluruh kondisi lingkungan.
3. **Perbedaan simulasi dan perangkat nyata:** hasil simulasi perlu diuji kembali pada robot fisik karena kondisi motor, sensor, dan permukaan lantai dapat memengaruhi gerakan.
4. **Pengujian kendali gestur:** keberhasilan deteksi gestur dan pengiriman serial belum dapat dianggap sebagai bukti kuantitatif keberhasilan navigasi robot di lingkungan nyata.

## 8. Kesimpulan

Proyek ini menerapkan AI untuk kendali robot melalui Q-learning dan menyediakan kendali manual berbasis gestur tangan. Pada simulasi, agen Q-learning dengan 27 state dan empat aksi mencapai tingkat keberhasilan 91% tanpa tabrakan dalam pengujian 300 arena, lebih tinggi dibandingkan gerakan acak yang memperoleh 0%. Di sisi lain, MediaPipe Hand Landmarker dapat digunakan untuk mendeteksi landmark tangan dan membantu program Python menerjemahkan jumlah jari menjadi perintah serial untuk ESP32.

Secara keseluruhan, eksperimen menunjukkan bahwa pembelajaran berbasis reward dapat digunakan untuk membentuk kebijakan penghindaran rintangan dalam simulasi, sementara pengenalan gestur menyediakan cara interaksi langsung dengan robot. Pengembangan berikutnya dapat difokuskan pada pengujian kebijakan RL di perangkat nyata, penambahan sensor, serta pengukuran performa kendali gestur pada robot yang bergerak.

## 9. Pengembangan Selanjutnya

- Melakukan pengujian Q-table pada robot fisik dan membandingkan hasilnya dengan simulasi.
- Melengkapi dokumentasi video yang memperlihatkan robot bergerak mengikuti perintah gestur.
- Menguji kestabilan pembacaan sensor jarak dan respons motor.
- Mengembangkan representasi state yang lebih rinci atau mencoba algoritma RL yang lebih lanjut.

## 10. Referensi

1. R. S. Sutton dan A. G. Barto, *Reinforcement Learning: An Introduction*, edisi ke-2, MIT Press, 2018. [Buku daring](http://incompleteideas.net/book/RLbook2018.pdf).
2. Google AI Edge, “Hand Landmarker Guide.” [Dokumentasi MediaPipe](https://ai.google.dev/edge/mediapipe/solutions/vision/hand_landmarker).
3. Dokumentasi Espressif Systems, [ESP32 Technical Documentation](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/).

---

**Catatan integritas pengujian:** angka evaluasi simulasi pada laporan mengikuti hasil eksperimen kelompok. Pengujian gestur yang dijelaskan dibatasi pada bukti deteksi gestur dan komunikasi serial yang tersedia. Jangan mengubah status menjadi pengujian gerak robot fisik sebelum ada bukti pengujian tersebut.
