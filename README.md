# TUGAS BESAR ANALISIS KOMPLEKSITAS ALGORITMA

## Perbandingan DFS Iteratif dan DFS Rekursif untuk Identifikasi Kelompok Wilayah Terdampak Banjir pada Grid

### Identitas Kelompok

Virgin Sekha Bonis Ananda - 103042500032 
Nabila Aqmalia Nur Setiyowati - 103042500050

### Deskripsi Proyek

Program ini dibuat untuk menganalisis dan membandingkan kinerja algoritma Depth First Search (DFS) menggunakan pendekatan iteratif dan rekursif dalam mengidentifikasi kelompok sel terdampak banjir pada grid dua dimensi.

Setiap sel pada grid direpresentasikan menggunakan nilai biner:
- 1 = wilayah terdampak banjir.
- 0 = wilayah tidak terdampak banjir.

Hubungan antarsel ditentukan berdasarkan empat arah, yaitu atas, bawah, kiri, dan kanan.

### Tujuan

1. Mengimplementasikan DFS Iteratif dan DFS Rekursif menggunakan C++.
2. Membandingkan kompleksitas waktu kedua algoritma.
3. Mengukur jumlah operasi dasar.
4. Menganalisis kedalaman rekursi maksimum.
5. Memvalidasi kesesuaian hasil kedua algoritma.

### Teknologi

- Bahasa: C++
- Standar: C++11 atau lebih baru
- IDE: Code::Blocks
- Compiler: GCC/MinGW
- Library: C++ Standard Library

### Konfigurasi Eksperimen

- Seed kelompok: 206085000082
- Probabilitas sel banjir: 40%
- Ukuran grid: 50×50 sampai 500×500
- Jumlah variasi ukuran: 10
- Pengulangan: 5 kali setiap ukuran
- Generator data: SplitMix64

### Struktur Repository

- `Tubes_DFS_Banjir_CPP.cpp`: implementasi program utama.
- `hasil_dfs_cpp.csv`: data mentah pengukuran.
- `ringkasan_dfs_cpp.csv`: ringkasan hasil eksperimen.
- `dokumentasi/`: tangkapan layar pengujian program.

### Cara Menjalankan Program

1. Buka Code::Blocks.
2. Buat project Console Application menggunakan C++.
3. Masukkan file `Tubes_DFS_Banjir_CPP.cpp`.
4. Pastikan standar compiler menggunakan C++11 atau lebih baru.
5. Klik Build and Run atau tekan F9.
6. Tunggu hingga seluruh pengujian selesai.
7. Periksa file CSV yang dihasilkan pada working directory program.

### Analisis Kompleksitas

Secara teoretis, kedua algoritma memiliki kompleksitas waktu O(R × C), dengan R sebagai jumlah baris dan C sebagai jumlah kolom grid.

Kompleksitas ruang tambahan terburuk kedua pendekatan adalah O(R × C).

Perbedaan kedua algoritma terletak pada mekanisme pengelolaan struktur penyimpanan, yaitu Stack eksplisit pada DFS iteratif dan call stack pada DFS rekursif.

### Reproduksibilitas

Eksperimen menggunakan seed dan konfigurasi tetap agar dataset dapat dibangkitkan kembali dengan versi kode dan urutan pembangkitan yang sama.

Waktu eksekusi dapat berbeda sesuai spesifikasi perangkat dan kondisi sistem.

### Keterangan

Repository ini merupakan dokumentasi source code dan hasil eksperimen Tugas Besar mata kuliah Analisis Kompleksitas Algoritma.
