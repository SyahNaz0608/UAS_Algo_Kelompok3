# Sistem Monitoring dan Pengelolaan Persediaan Barang Berbasis C++

Aplikasi konsol (*console-based application*) yang dibangun menggunakan bahasa pemrograman C++ dasar dengan struktur data **Parallel Arrays** untuk mengelola data inventaris, mencatat transaksi keluar-masuk barang, serta memantau batas stok minimum pada skala toko kecil.

## Informasi Proyek

| Atribut | Keterangan |
| :--- | :--- |
| **Mata Kuliah** | Algoritma dan Pemrograman Dasar (RKS103) |
| **Program Studi** | D4 Rekayasa Keamanan Siber, Jurusan Teknik Informatika dan Komputer |
| **Institusi** | Politeknik Negeri Jakarta (PNJ) |
| **Kelas** | Rekayasa Keamanan Siber 1A |
| **Dosen Pengampu** | Ariawan Andi |
| **Tahun Akademik** | 2026/2027 |

### Anggota Kelompok 3

| No | Nama Anggota | NIM | Tanggung Jawab Modul |
| :---: | :--- | :--- | :--- |
| 1 | Abdul Aziz Debay | 2607441008 | Menu utama dan validasi input numerik |
| 2 | Aisha Zakia Cherelle | 2601741058 | Deklarasi *parallel arrays* dan `TambahBarang()` |
| 3 | Arsyad Al Ghani | 2607441015 | Prosedur `TampilkanBarang()` dan `UbahBarang()` |
| 4 | Dicky Putra Alifandhi | 2607441022 | Fungsi `CariSequential()` dan pencarian linear |
| 5 | Dzaky Ahmad | 2607441004 | Prosedur `BubbleSort()` dan `BinarySearch()` |
| 6 | Muhamad Syah Gilbartar | 2607441011 | Prosedur `BarangMasuk()` dan `BarangKeluar()` |
| 7 | Raissa Rahmadhyta Putri | 2607441042 | Prosedur `MonitoringStok()` dan `LaporanPersediaan()` |

---

## Ruang Lingkup dan Batasan Teknis

Sesuai dengan batasan materi perkuliahan Algoritma dan Pemrograman Dasar, implementasi program mematuhi ketentuan berikut:

* Menggunakan bahasa C++ standar tanpa `pointer`, `struct`, kontainer dinamis `std::vector`, basis data, maupun *file handling*.
* Seluruh data disimpan sementara di dalam memori (*in-memory*) menggunakan *parallel arrays* yang dideklarasikan di dalam `main()` dan dikirim ke modul fungsi/prosedur melalui parameter (*pass-by-reference* untuk data yang dimodifikasi).
* Kapasitas penyimpanan statis ditetapkan sebesar `MAX_BARANG = 100` jenis barang dan `MAX_TRANSAKSI = 500` riwayat transaksi per sesi.
* Antarmuka berjalan pada terminal/konsol untuk penggunaan tunggal tanpa fitur autentikasi multi-pengguna.

---

## Struktur Data (Parallel Arrays)

Setiap indeks ke-$i$ pada kumpulan array merepresentasikan satu entitas data yang sama.

### 1. Entitas Barang (`MAX_BARANG = 100`)

| Nama Array | Tipe Data | Keterangan dan Validasi |
| :--- | :--- | :--- |
| `kode[100]` | `string` | Kode unik barang (contoh: `BRG001`), tidak boleh kosong atau duplikat. |
| `nama[100]` | `string` | Nama barang, wajib diisi (tidak boleh kosong). |
| `kategori[100]` | `string` | Kategori barang, wajib diisi (tidak boleh kosong). |
| `stok[100]` | `int` | Jumlah stok saat ini, bernilai $\ge 0$. |
| `batasMinimum[100]` | `int` | Ambang batas peringatan stok rendah, bernilai $\ge 0$. |
| `hargaModal[100]` | `double` | Harga modal per unit untuk valuasi aset, bernilai $\ge 0$. |

### 2. Entitas Riwayat Transaksi (`MAX_TRANSAKSI = 500`)

| Nama Array | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| `jenisTransaksi[500]` | `string` | Jenis mutasi barang (`"MASUK"` atau `"KELUAR"`). |
| `kodeTransaksi[500]` | `string` | Kode barang yang mengalami transaksi. |
| `jumlahTransaksi[500]` | `int` | Kuantitas barang yang masuk atau keluar ($> 0$). |
| `stokSetelahTransaksi[500]` | `int` | Saldo akhir stok barang setelah transaksi dicatat. |

### 3. Variabel Kontrol

| Nama Variabel | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| `jumlahBarang` | `int` | Pencacah jumlah jenis barang aktif (inisialisasi `0`). |
| `jumlahRiwayat` | `int` | Pencacah jumlah catatan transaksi aktif (inisialisasi `0`). |
| `dataTerurut` | `bool` | Penanda keterurutan array `kode[]`; bernilai `true` saat awal atau setelah pengurutan, dan `false` saat barang baru ditambahkan. |

---

## Daftar Fitur dan Menu Utama

Program menyediakan 12 opsi menu utama dalam siklus perulangan `do-while`:

1. **Tambah Barang (`TambahBarang`)**: Menambahkan data barang baru setelah memvalidasi kapasitas, kekosongan input, keunikan kode, dan nilai non-negatif.
2. **Tampilkan Barang (`TampilkanBarang`)**: Menampilkan seluruh daftar inventaris dalam format tabel rapi beserta status keterurutan data.
3. **Ubah Data Barang (`UbahBarang`)**: Memperbarui nama, kategori, batas minimum, dan harga modal. Perubahan stok dikunci agar hanya dapat dilakukan melalui menu transaksi.
4. **Cari Barang - Sequential Search (`MenuSequentialSearch`)**: Mencari kode barang secara linear tanpa syarat data terurut.
5. **Urutkan Barang - Bubble Sort (`BubbleSort`)**: Mengurutkan kode barang secara menaik (*ascending*) sambil menukar seluruh atribut paralel pada indeks yang sama.
6. **Cari Barang - Binary Search (`MenuBinarySearch`)**: Mencari kode barang secara biner. Jika `dataTerurut` bernilai `false`, program otomatis menjalankan `BubbleSort()` terlebih dahulu.
7. **Transaksi Barang Masuk (`BarangMasuk`)**: Menambah stok barang dan mencatat riwayat dengan status `"MASUK"`.
8. **Transaksi Barang Keluar (`BarangKeluar`)**: Mengurangi stok barang setelah memvalidasi kecukupan stok, mencatat riwayat `"KELUAR"`, dan memunculkan peringatan jika stok $\le$ batas minimum.
9. **Monitoring Stok Minimum (`MonitoringStok`)**: Menampilkan daftar seluruh barang yang jumlah stoknya berada pada atau di bawah batas minimum ($\text{stok} \le \text{batasMinimum}$).
10. **Laporan Nilai Persediaan (`LaporanPersediaan`)**: Menghitung subtotal ($\text{stok} \times \text{hargaModal}$) tiap barang dan total nilai aset persediaan dalam format Rupiah.
11. **Riwayat Transaksi (`RiwayatTransaksi`)**: Menampilkan seluruh catatan mutasi barang masuk dan keluar yang terjadi selama sesi berjalan.
12. **Keluar (`0`)**: Mengakhiri program.

---

## Analisis Kompleksitas Algoritma

| Algoritma / Operasi | Kondisi Penggunaan | Kompleksitas Waktu | Maksimum Langkah ($n = 100$) |
| :--- | :--- | :---: | :--- |
| **Sequential Search** | Mencari kode pada array tidak terurut | $O(n)$ | $100$ pemeriksaan |
| **Binary Search** | Mencari kode pada array terurut (*ascending*) | $O(\log n)$ | $\pm 7$ langkah pembagian |
| **Bubble Sort** | Mengurutkan kode beserta seluruh array paralel | $O(n^2)$ | $4.950$ perbandingan |
| **Monitoring & Laporan** | Penelusuran seluruh elemen (*traversal*) | $O(n)$ | $100$ iterasi |

---

## Validasi Masukan dan Secure Coding Dasar

Untuk menjaga stabilitas program saat dijalankan pada konsol, beberapa mekanisme validasi diterapkan pada modul *helper*:

* **Pemulihan Stream Input (`bacaInt`, `bacaDouble`)**: Memeriksa `cin.fail()` dan memulihkannya dengan `cin.clear()` serta `cin.ignore()` agar masukan non-numerik tidak menyebabkan *infinite loop*.
* **Penolakan Input Campuran**: Memeriksa karakter sisa pada buffer menggunakan `cin.peek()` sehingga input seperti `12abc` ditolak.
* **Penanganan EOF**: Memeriksa `cin.eof()` agar program berhenti secara bersih jika pengguna menekan `Ctrl+D` (Linux/macOS) atau `Ctrl+Z` (Windows).
* **Normalisasi Spasi (`trim`)**: Menghapus spasi berlebih di awal dan akhir teks sehingga input seperti `" BRG001"` tidak lolos sebagai kode unik baru.
* **Pengecekan Batas Kapasitas**: Memastikan `jumlahBarang < MAX_BARANG` dan `jumlahRiwayat < MAX_TRANSAKSI` sebelum menulis data ke indeks array baru.

---

## Cara Kompilasi dan Menjalankan Program

Pastikan kompilator C++ (`g++` atau `clang++`) sudah terpasang pada sistem Anda.

### Menggunakan GCC (`g++`)

```bash
g++ -Wall -Wextra -Wpedantic -o inventaris inventaris.cpp
./inventaris
```

### Menggunakan Clang (`clang++`)

```bash
clang++ -Wall -Wextra -Wpedantic -o inventaris inventaris.cpp
./inventaris
```

*(Untuk pengguna Windows pada Command Prompt/PowerShell, jalankan dengan perintah `inventaris.exe`.)*

---

## Skenario Pengujian (Black-Box Testing)

Program dirancang untuk lolos 17 skenario pengujian fungsional berikut:

| No | Skenario Uji | Data Uji Masukan | Hasil yang Diharapkan |
| :---: | :--- | :--- | :--- |
| 1 | Tambah barang baru | `BRG001`, `Mouse`, stok `15` | Data barang berhasil tersimpan. |
| 2 | Kode barang duplikat | Tambah `BRG001` kembali | Ditolak; data lama tidak berubah. |
| 3 | Nama barang kosong | Nama `""` (kosong / spasi) | Ditolak dengan pesan peringatan. |
| 4 | Stok awal negatif | $\text{Stok} = -1$ | Ditolak karena nilai negatif. |
| 5 | Sequential Search cocok | Cari `BRG001` yang tersedia | Mengembalikan indeks barang valid. |
| 6 | Sequential Search tidak cocok | Cari `BRG999` | Mengembalikan nilai `-1` (tidak ditemukan). |
| 7 | Bubble Sort | Urutan `BRG003`, `BRG001`, `BRG002` | Terurut `BRG001` sampai `BRG003` beserta atribut paralelnya. |
| 8 | Binary Search cocok | Cari `BRG002` setelah pengurutan | Mengembalikan indeks barang yang tepat. |
| 9 | Barang masuk normal | Stok `10`, masuk `5` | Stok menjadi `15`; riwayat bertambah. |
| 10 | Barang masuk nol | Jumlah masuk $= 0$ | Ditolak; stok tidak berubah. |
| 11 | Barang keluar normal | Stok `15`, keluar `4` | Stok menjadi `11`; riwayat bertambah. |
| 12 | Barang keluar melebihi stok | Stok `11`, keluar `15` | Ditolak; stok tetap `11`. |
| 13 | Monitoring stok minimum | Stok `3`, batas minimum `5` | Muncul peringatan stok rendah (`[PERLU RESTOK]`). |
| 14 | Laporan nilai persediaan | `10` unit $\times$ `Rp20.000` | Total nilai barang tampil `Rp200.000`. |
| 15 | Kapasitas barang penuh | `100` barang, tambah ke-`101` | Penambahan ditolak (kapasitas penuh). |
| 16 | Kapasitas riwayat penuh | `500` catatan, transaksi baru | Transaksi ditolak sebelum stok diubah. |
| 17 | Input menu bukan angka | Memasukkan huruf pada menu | Program meminta input ulang tanpa *crash*. |
