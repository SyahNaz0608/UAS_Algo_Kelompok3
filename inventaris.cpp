#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

// Konstanta kapasitas sesuai perancangan
const int MAX_BARANG = 100;
const int MAX_TRANSAKSI = 500;

// ================= HELPER FORMAT & VALIDASI INPUT =================

string trim(string teks) {
  int awal = 0;
  int akhir = static_cast<int>(teks.length()) - 1;

  while (awal <= akhir &&
         (teks[awal] == ' ' || teks[awal] == '\t' || teks[awal] == '\r')) {
    awal++;
  }
  while (akhir >= awal &&
         (teks[akhir] == ' ' || teks[akhir] == '\t' || teks[akhir] == '\r')) {
    akhir--;
  }

  if (awal > akhir) {
    return "";
  }
  return teks.substr(awal, akhir - awal + 1);
}

string potongTeks(string teks, int maxLebar) {
  if (static_cast<int>(teks.length()) <= maxLebar) {
    return teks;
  }
  if (maxLebar <= 3) {
    return teks.substr(0, maxLebar);
  }
  return teks.substr(0, maxLebar - 3) + "...";
}

string formatRupiah(double nilai) {
  bool negatif = nilai < 0;
  if (negatif) {
    nilai = -nilai;
  }

  long long totalSen = llround(nilai * 100.0);
  long long rupiah = totalSen / 100;
  long long sen = totalSen % 100;

  string angka = to_string(rupiah);
  string terformat = "";
  int hitung = 0;

  for (int i = static_cast<int>(angka.length()) - 1; i >= 0; i--) {
    if (hitung > 0 && hitung % 3 == 0) {
      terformat = "." + terformat;
    }
    terformat = angka[i] + terformat;
    hitung++;
  }

  string hasil = (negatif ? "-Rp" : "Rp") + terformat;
  if (sen > 0) {
    hasil += ",";
    if (sen < 10) {
      hasil += "0";
    }
    hasil += to_string(sen);
  }
  return hasil;
}

bool bacaString(string prompt, string &hasil) {
  cout << prompt;
  if (!getline(cin, hasil)) {
    return false;
  }
  hasil = trim(hasil);
  return true;
}

bool bacaInt(string prompt, int &hasil) {
  while (true) {
    cout << prompt;
    cin >> hasil;

    if (cin.fail()) {
      if (cin.eof()) {
        return false;
      }
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "[!] Input tidak valid. Harap masukkan angka bulat.\n";
      continue;
    }

    bool adaKarakterSisa = false;
    while (true) {
      int c = cin.peek();
      if (c == '\n' || c == char_traits<char>::eof()) {
        if (c == '\n') {
          cin.get();
        }
        break;
      } else if (c == ' ' || c == '\t' || c == '\r') {
        cin.get();
      } else {
        adaKarakterSisa = true;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        break;
      }
    }

    if (adaKarakterSisa) {
      cout << "[!] Input tidak valid. Jangan campurkan angka dengan "
              "huruf/simbol.\n";
      continue;
    }

    return true;
  }
}

bool bacaDouble(string prompt, double &hasil) {
  while (true) {
    cout << prompt;
    cin >> hasil;

    if (cin.fail()) {
      if (cin.eof()) {
        return false;
      }
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "[!] Input tidak valid. Harap masukkan angka.\n";
      continue;
    }

    bool adaKarakterSisa = false;
    while (true) {
      int c = cin.peek();
      if (c == '\n' || c == char_traits<char>::eof()) {
        if (c == '\n') {
          cin.get();
        }
        break;
      } else if (c == ' ' || c == '\t' || c == '\r') {
        cin.get();
      } else {
        adaKarakterSisa = true;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        break;
      }
    }

    if (adaKarakterSisa) {
      cout << "[!] Input tidak valid. Jangan campurkan angka dengan "
              "huruf/simbol.\n";
      continue;
    }

    return true;
  }
}

void tampilkanDetailBarang(const string kode[], const string nama[],
                           const string kategori[], const int stok[],
                           const int batasMinimum[], const double hargaModal[],
                           int idx) {
  cout << "\n--- Detail Barang (Indeks " << idx << ") ---\n";
  cout << "Kode          : " << kode[idx] << "\n";
  cout << "Nama          : " << nama[idx] << "\n";
  cout << "Kategori      : " << kategori[idx] << "\n";
  cout << "Stok          : " << stok[idx] << "\n";
  cout << "Batas Minimum : " << batasMinimum[idx] << "\n";
  cout << "Harga Modal   : " << formatRupiah(hargaModal[idx]) << "\n";
}

// ================= ALGORITMA PENCARIAN & PENGURUTAN =================

int CariSequential(const string kode[], int jumlahBarang, string targetKode) {
  for (int i = 0; i < jumlahBarang; i++) {
    if (kode[i] == targetKode) {
      return i;
    }
  }
  return -1;
}

void BubbleSort(string kode[], string nama[], string kategori[], int stok[],
                int batasMinimum[], double hargaModal[], int jumlahBarang,
                bool &dataTerurut) {
  if (jumlahBarang == 0) {
    cout << "[!] Data barang masih kosong.\n";
    return;
  }

  for (int i = 0; i < jumlahBarang - 1; i++) {
    bool adaPertukaran = false;
    for (int j = 0; j < jumlahBarang - i - 1; j++) {
      if (kode[j] > kode[j + 1]) {
        string tempStr;
        int tempInt;
        double tempDbl;

        tempStr = kode[j];
        kode[j] = kode[j + 1];
        kode[j + 1] = tempStr;
        tempStr = nama[j];
        nama[j] = nama[j + 1];
        nama[j + 1] = tempStr;
        tempStr = kategori[j];
        kategori[j] = kategori[j + 1];
        kategori[j + 1] = tempStr;

        tempInt = stok[j];
        stok[j] = stok[j + 1];
        stok[j + 1] = tempInt;
        tempInt = batasMinimum[j];
        batasMinimum[j] = batasMinimum[j + 1];
        batasMinimum[j + 1] = tempInt;

        tempDbl = hargaModal[j];
        hargaModal[j] = hargaModal[j + 1];
        hargaModal[j + 1] = tempDbl;

        adaPertukaran = true;
      }
    }
    if (!adaPertukaran) {
      break;
    }
  }

  dataTerurut = true;
  cout << "[OK] Data barang berhasil diurutkan berdasarkan kode (ascending).\n";
}

int BinarySearch(string kode[], string nama[], string kategori[], int stok[],
                 int batasMinimum[], double hargaModal[], int jumlahBarang,
                 bool &dataTerurut, string targetKode) {
  if (jumlahBarang == 0) {
    return -1;
  }

  if (!dataTerurut) {
    cout << "[i] Data belum terurut. Menjalankan Bubble Sort otomatis...\n";
    BubbleSort(kode, nama, kategori, stok, batasMinimum, hargaModal,
               jumlahBarang, dataTerurut);
  }

  int low = 0;
  int high = jumlahBarang - 1;

  while (low <= high) {
    int mid = low + (high - low) / 2;
    if (kode[mid] == targetKode) {
      return mid;
    } else if (kode[mid] < targetKode) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  return -1;
}

// ================= MODUL MANAJEMEN BARANG =================

void TambahBarang(string kode[], string nama[], string kategori[], int stok[],
                  int batasMinimum[], double hargaModal[], int &jumlahBarang,
                  bool &dataTerurut) {
  cout << "\n=== TAMBAH BARANG BARU ===\n";
  if (jumlahBarang >= MAX_BARANG) {
    cout << "[!] Penambahan ditolak: kapasitas barang penuh (" << MAX_BARANG
         << " barang).\n";
    return;
  }

  string kodeBaru, namaBaru, kategoriBaru;
  int stokBaru, batasMinBaru;
  double hargaBaru;

  if (!bacaString("Kode Barang (contoh BRG001): ", kodeBaru))
    return;
  if (kodeBaru.empty()) {
    cout << "[!] Penambahan ditolak: kode barang tidak boleh kosong.\n";
    return;
  }
  if (CariSequential(kode, jumlahBarang, kodeBaru) != -1) {
    cout << "[!] Penambahan ditolak: kode barang '" << kodeBaru
         << "' sudah terdaftar.\n";
    return;
  }

  if (!bacaString("Nama Barang                : ", namaBaru))
    return;
  if (namaBaru.empty()) {
    cout << "[!] Penambahan ditolak: nama barang tidak boleh kosong.\n";
    return;
  }

  if (!bacaString("Kategori Barang            : ", kategoriBaru))
    return;
  if (kategoriBaru.empty()) {
    cout << "[!] Penambahan ditolak: kategori barang tidak boleh kosong.\n";
    return;
  }

  if (!bacaInt("Stok Awal                  : ", stokBaru))
    return;
  if (stokBaru < 0) {
    cout << "[!] Penambahan ditolak: stok awal tidak boleh negatif.\n";
    return;
  }

  if (!bacaInt("Batas Stok Minimum         : ", batasMinBaru))
    return;
  if (batasMinBaru < 0) {
    cout << "[!] Penambahan ditolak: batas minimum tidak boleh negatif.\n";
    return;
  }

  if (!bacaDouble("Harga Modal per Unit (Rp)  : ", hargaBaru))
    return;
  if (hargaBaru < 0) {
    cout << "[!] Penambahan ditolak: harga modal tidak boleh negatif.\n";
    return;
  }

  kode[jumlahBarang] = kodeBaru;
  nama[jumlahBarang] = namaBaru;
  kategori[jumlahBarang] = kategoriBaru;
  stok[jumlahBarang] = stokBaru;
  batasMinimum[jumlahBarang] = batasMinBaru;
  hargaModal[jumlahBarang] = hargaBaru;

  jumlahBarang++;
  dataTerurut = false;

  cout << "[OK] Barang '" << kodeBaru << "' berhasil ditambahkan.\n";
}

void TampilkanBarang(const string kode[], const string nama[],
                     const string kategori[], const int stok[],
                     const int batasMinimum[], const double hargaModal[],
                     int jumlahBarang, bool dataTerurut) {
  cout << "\n=== DAFTAR PERSEDIAAN BARANG ===\n";
  if (jumlahBarang == 0) {
    cout << "Belum ada data barang tersimpan.\n";
    return;
  }

  cout << left << setw(4) << "No" << setw(12) << "Kode" << setw(22) << "Nama"
       << setw(16) << "Kategori" << right << setw(8) << "Stok" << setw(10)
       << "Min.Stok" << setw(18) << "Harga Modal" << "\n";
  cout << string(90, '-') << "\n";

  for (int i = 0; i < jumlahBarang; i++) {
    cout << left << setw(4) << (i + 1) << setw(12) << potongTeks(kode[i], 10)
         << setw(22) << potongTeks(nama[i], 20) << setw(16)
         << potongTeks(kategori[i], 14) << right << setw(8) << stok[i]
         << setw(10) << batasMinimum[i] << setw(18)
         << formatRupiah(hargaModal[i]) << "\n";
  }
  cout << string(90, '-') << "\n";
  cout << "Total jenis barang: " << jumlahBarang << "/" << MAX_BARANG
       << " | Status urut: " << (dataTerurut ? "TERURUT" : "BELUM TERURUT")
       << "\n";
}

void UbahBarang(const string kode[], string nama[], string kategori[],
                const int stok[], int batasMinimum[], double hargaModal[],
                int jumlahBarang) {
  cout << "\n=== UBAH DATA BARANG ===\n";
  if (jumlahBarang == 0) {
    cout << "[!] Data barang masih kosong.\n";
    return;
  }

  string targetKode;
  if (!bacaString("Masukkan kode barang yang akan diubah: ", targetKode))
    return;

  int idx = CariSequential(kode, jumlahBarang, targetKode);
  if (idx == -1) {
    cout << "[!] Barang dengan kode '" << targetKode << "' tidak ditemukan.\n";
    return;
  }

  tampilkanDetailBarang(kode, nama, kategori, stok, batasMinimum, hargaModal,
                        idx);
  cout
      << "\n[i] Perubahan stok hanya dapat dilakukan melalui menu Transaksi.\n";

  string namaBaru, kategoriBaru;
  int batasMinBaru;
  double hargaBaru;

  if (!bacaString("Nama Baru               : ", namaBaru))
    return;
  if (namaBaru.empty()) {
    cout << "[!] Perubahan ditolak: nama barang tidak boleh kosong.\n";
    return;
  }

  if (!bacaString("Kategori Baru           : ", kategoriBaru))
    return;
  if (kategoriBaru.empty()) {
    cout << "[!] Perubahan ditolak: kategori barang tidak boleh kosong.\n";
    return;
  }

  if (!bacaInt("Batas Minimum Baru      : ", batasMinBaru))
    return;
  if (batasMinBaru < 0) {
    cout << "[!] Perubahan ditolak: batas minimum tidak boleh negatif.\n";
    return;
  }

  if (!bacaDouble("Harga Modal Baru (Rp)   : ", hargaBaru))
    return;
  if (hargaBaru < 0) {
    cout << "[!] Perubahan ditolak: harga modal tidak boleh negatif.\n";
    return;
  }

  nama[idx] = namaBaru;
  kategori[idx] = kategoriBaru;
  batasMinimum[idx] = batasMinBaru;
  hargaModal[idx] = hargaBaru;

  cout << "[OK] Data barang '" << kode[idx] << "' berhasil diperbarui.\n";
}

void MenuSequentialSearch(const string kode[], const string nama[],
                          const string kategori[], const int stok[],
                          const int batasMinimum[], const double hargaModal[],
                          int jumlahBarang) {
  cout << "\n=== PENCARIAN SEQUENTIAL SEARCH ===\n";
  if (jumlahBarang == 0) {
    cout << "[!] Data barang masih kosong.\n";
    return;
  }

  string targetKode;
  if (!bacaString("Masukkan kode barang yang dicari: ", targetKode))
    return;

  int idx = CariSequential(kode, jumlahBarang, targetKode);
  if (idx != -1) {
    tampilkanDetailBarang(kode, nama, kategori, stok, batasMinimum, hargaModal,
                          idx);
  } else {
    cout << "[!] Barang dengan kode '" << targetKode
         << "' tidak ditemukan (hasil: -1).\n";
  }
}

void MenuBinarySearch(string kode[], string nama[], string kategori[],
                      int stok[], int batasMinimum[], double hargaModal[],
                      int jumlahBarang, bool &dataTerurut) {
  cout << "\n=== PENCARIAN BINARY SEARCH ===\n";
  if (jumlahBarang == 0) {
    cout << "[!] Data barang masih kosong.\n";
    return;
  }

  string targetKode;
  if (!bacaString("Masukkan kode barang yang dicari: ", targetKode))
    return;

  int idx = BinarySearch(kode, nama, kategori, stok, batasMinimum, hargaModal,
                         jumlahBarang, dataTerurut, targetKode);
  if (idx != -1) {
    tampilkanDetailBarang(kode, nama, kategori, stok, batasMinimum, hargaModal,
                          idx);
  } else {
    cout << "[!] Barang dengan kode '" << targetKode
         << "' tidak ditemukan (hasil: -1).\n";
  }
}

// ================= MODUL TRANSAKSI =================

void CatatTransaksi(string jenisTransaksi[], string kodeTransaksi[],
                    int jumlahTransaksi[], int stokSetelahTransaksi[],
                    int &jumlahRiwayat, string jenis, string kodeBrg,
                    int jumlah, int stokAkhir) {
  jenisTransaksi[jumlahRiwayat] = jenis;
  kodeTransaksi[jumlahRiwayat] = kodeBrg;
  jumlahTransaksi[jumlahRiwayat] = jumlah;
  stokSetelahTransaksi[jumlahRiwayat] = stokAkhir;
  jumlahRiwayat++;
}

void BarangMasuk(const string kode[], int stok[], int jumlahBarang,
                 string jenisTransaksi[], string kodeTransaksi[],
                 int jumlahTransaksi[], int stokSetelahTransaksi[],
                 int &jumlahRiwayat) {
  cout << "\n=== TRANSAKSI BARANG MASUK ===\n";
  if (jumlahBarang == 0) {
    cout << "[!] Data barang masih kosong.\n";
    return;
  }

  string targetKode;
  if (!bacaString("Masukkan kode barang : ", targetKode))
    return;

  int idx = CariSequential(kode, jumlahBarang, targetKode);
  if (idx == -1) {
    cout << "[!] Transaksi ditolak: kode barang tidak ditemukan.\n";
    return;
  }

  int qty;
  if (!bacaInt("Jumlah barang masuk  : ", qty))
    return;
  if (qty <= 0) {
    cout << "[!] Transaksi ditolak: kuantitas harus lebih dari 0.\n";
    return;
  }

  if (jumlahRiwayat >= MAX_TRANSAKSI) {
    cout << "[!] Transaksi ditolak: kapasitas riwayat penuh (" << MAX_TRANSAKSI
         << " catatan).\n";
    return;
  }

  stok[idx] += qty;
  CatatTransaksi(jenisTransaksi, kodeTransaksi, jumlahTransaksi,
                 stokSetelahTransaksi, jumlahRiwayat, "MASUK", kode[idx], qty,
                 stok[idx]);

  cout << "[OK] Barang masuk dicatat. Stok '" << kode[idx]
       << "' sekarang: " << stok[idx] << "\n";
}

void BarangKeluar(const string kode[], const string nama[], int stok[],
                  const int batasMinimum[], int jumlahBarang,
                  string jenisTransaksi[], string kodeTransaksi[],
                  int jumlahTransaksi[], int stokSetelahTransaksi[],
                  int &jumlahRiwayat) {
  cout << "\n=== TRANSAKSI BARANG KELUAR ===\n";
  if (jumlahBarang == 0) {
    cout << "[!] Data barang masih kosong.\n";
    return;
  }

  string targetKode;
  if (!bacaString("Masukkan kode barang : ", targetKode))
    return;

  int idx = CariSequential(kode, jumlahBarang, targetKode);
  if (idx == -1) {
    cout << "[!] Transaksi ditolak: kode barang tidak ditemukan.\n";
    return;
  }

  cout << "[i] Stok tersedia untuk '" << nama[idx] << "': " << stok[idx]
       << "\n";

  int qty;
  if (!bacaInt("Jumlah barang keluar : ", qty))
    return;
  if (qty <= 0) {
    cout << "[!] Transaksi ditolak: kuantitas harus lebih dari 0.\n";
    return;
  }

  if (qty > stok[idx]) {
    cout << "[!] Transaksi ditolak: stok tidak mencukupi (stok saat ini: "
         << stok[idx] << ").\n";
    return;
  }

  if (jumlahRiwayat >= MAX_TRANSAKSI) {
    cout << "[!] Transaksi ditolak: kapasitas riwayat penuh (" << MAX_TRANSAKSI
         << " catatan).\n";
    return;
  }

  stok[idx] -= qty;
  CatatTransaksi(jenisTransaksi, kodeTransaksi, jumlahTransaksi,
                 stokSetelahTransaksi, jumlahRiwayat, "KELUAR", kode[idx], qty,
                 stok[idx]);

  cout << "[OK] Barang keluar dicatat. Stok '" << kode[idx]
       << "' sekarang: " << stok[idx] << "\n";
  if (stok[idx] <= batasMinimum[idx]) {
    cout << "[PERINGATAN] Stok '" << nama[idx]
         << "' sudah mencapai/di bawah batas minimum (" << batasMinimum[idx]
         << ")!\n";
  }
}

// ================= MODUL MONITORING & LAPORAN =================

void MonitoringStok(const string kode[], const string nama[], const int stok[],
                    const int batasMinimum[], int jumlahBarang) {
  cout << "\n=== MONITORING STOK MINIMUM ===\n";
  if (jumlahBarang == 0) {
    cout << "Belum ada data barang tersimpan.\n";
    return;
  }

  int jumlahPeringatan = 0;
  cout << left << setw(12) << "Kode" << setw(24) << "Nama Barang" << right
       << setw(8) << "Stok" << setw(12) << "Batas Min"
       << "   Status\n";
  cout << string(72, '-') << "\n";

  for (int i = 0; i < jumlahBarang; i++) {
    if (stok[i] <= batasMinimum[i]) {
      cout << left << setw(12) << potongTeks(kode[i], 10) << setw(24)
           << potongTeks(nama[i], 22) << right << setw(8) << stok[i] << setw(12)
           << batasMinimum[i] << "   [PERLU RESTOK]\n";
      jumlahPeringatan++;
    }
  }

  if (jumlahPeringatan == 0) {
    cout << "Semua barang memiliki stok aman di atas batas minimum.\n";
  } else {
    cout << string(72, '-') << "\n";
    cout << "Total barang dengan stok rendah: " << jumlahPeringatan << "\n";
  }
}

void LaporanPersediaan(const string kode[], const string nama[],
                       const int stok[], const double hargaModal[],
                       int jumlahBarang) {
  cout << "\n=== LAPORAN NILAI PERSEDIAAN ===\n";
  if (jumlahBarang == 0) {
    cout << "Belum ada data barang tersimpan.\n";
    return;
  }

  double totalNilaiAset = 0.0;

  cout << left << setw(12) << "Kode" << setw(22) << "Nama Barang" << right
       << setw(8) << "Stok" << setw(18) << "Harga Modal" << setw(20)
       << "Subtotal" << "\n";
  cout << string(80, '-') << "\n";

  for (int i = 0; i < jumlahBarang; i++) {
    double subtotal = stok[i] * hargaModal[i];
    totalNilaiAset += subtotal;
    cout << left << setw(12) << potongTeks(kode[i], 10) << setw(22)
         << potongTeks(nama[i], 20) << right << setw(8) << stok[i] << setw(18)
         << formatRupiah(hargaModal[i]) << setw(20) << formatRupiah(subtotal)
         << "\n";
  }

  cout << string(80, '-') << "\n";
  cout << "Total Nilai Aset Persediaan: " << formatRupiah(totalNilaiAset)
       << "\n";
}

void RiwayatTransaksi(const string jenisTransaksi[],
                      const string kodeTransaksi[], const int jumlahTransaksi[],
                      const int stokSetelahTransaksi[], int jumlahRiwayat) {
  cout << "\n=== RIWAYAT TRANSAKSI ===\n";
  if (jumlahRiwayat == 0) {
    cout << "Belum ada transaksi yang tercatat.\n";
    return;
  }

  cout << left << setw(5) << "No" << setw(10) << "Jenis" << setw(14)
       << "Kode Barang" << right << setw(10) << "Jumlah" << setw(15)
       << "Stok Akhir" << "\n";
  cout << string(54, '-') << "\n";

  for (int i = 0; i < jumlahRiwayat; i++) {
    cout << left << setw(5) << (i + 1) << setw(10) << jenisTransaksi[i]
         << setw(14) << potongTeks(kodeTransaksi[i], 12) << right << setw(10)
         << jumlahTransaksi[i] << setw(15) << stokSetelahTransaksi[i] << "\n";
  }
  cout << string(54, '-') << "\n";
  cout << "Total riwayat: " << jumlahRiwayat << "/" << MAX_TRANSAKSI << "\n";
}

// ================= MENU UTAMA =================

void tampilkanMenu() {
  cout << "\n=============================================\n";
  cout << "   SISTEM MONITORING & PERSEDIAAN BARANG     \n";
  cout << "=============================================\n";
  cout << " 1. Tambah Barang\n";
  cout << " 2. Tampilkan Barang\n";
  cout << " 3. Ubah Data Barang\n";
  cout << " 4. Cari Barang (Sequential Search)\n";
  cout << " 5. Urutkan Barang (Bubble Sort)\n";
  cout << " 6. Cari Barang (Binary Search)\n";
  cout << " 7. Transaksi Barang Masuk\n";
  cout << " 8. Transaksi Barang Keluar\n";
  cout << " 9. Monitoring Stok Minimum\n";
  cout << "10. Laporan Nilai Persediaan\n";
  cout << "11. Riwayat Transaksi\n";
  cout << " 0. Keluar\n";
  cout << "=============================================\n";
}

int main() {
  // Parallel Arrays: Data Barang
  string kode[MAX_BARANG];
  string nama[MAX_BARANG];
  string kategori[MAX_BARANG];
  int stok[MAX_BARANG];
  int batasMinimum[MAX_BARANG];
  double hargaModal[MAX_BARANG];

  // Parallel Arrays: Riwayat Transaksi
  string jenisTransaksi[MAX_TRANSAKSI];
  string kodeTransaksi[MAX_TRANSAKSI];
  int jumlahTransaksi[MAX_TRANSAKSI];
  int stokSetelahTransaksi[MAX_TRANSAKSI];

  // Pencacah data dan status keterurutan
  int jumlahBarang = 0;
  int jumlahRiwayat = 0;
  bool dataTerurut = true;

  int pilihan = -1;

  do {
    tampilkanMenu();
    if (!bacaInt("Pilih menu (0-11): ", pilihan)) {
      cout << "\nInput dihentikan (EOF). Program selesai.\n";
      break;
    }

    switch (pilihan) {
    case 1:
      TambahBarang(kode, nama, kategori, stok, batasMinimum, hargaModal,
                   jumlahBarang, dataTerurut);
      break;
    case 2:
      TampilkanBarang(kode, nama, kategori, stok, batasMinimum, hargaModal,
                      jumlahBarang, dataTerurut);
      break;
    case 3:
      UbahBarang(kode, nama, kategori, stok, batasMinimum, hargaModal,
                 jumlahBarang);
      break;
    case 4:
      MenuSequentialSearch(kode, nama, kategori, stok, batasMinimum, hargaModal,
                           jumlahBarang);
      break;
    case 5:
      BubbleSort(kode, nama, kategori, stok, batasMinimum, hargaModal,
                 jumlahBarang, dataTerurut);
      break;
    case 6:
      MenuBinarySearch(kode, nama, kategori, stok, batasMinimum, hargaModal,
                       jumlahBarang, dataTerurut);
      break;
    case 7:
      BarangMasuk(kode, stok, jumlahBarang, jenisTransaksi, kodeTransaksi,
                  jumlahTransaksi, stokSetelahTransaksi, jumlahRiwayat);
      break;
    case 8:
      BarangKeluar(kode, nama, stok, batasMinimum, jumlahBarang, jenisTransaksi,
                   kodeTransaksi, jumlahTransaksi, stokSetelahTransaksi,
                   jumlahRiwayat);
      break;
    case 9:
      MonitoringStok(kode, nama, stok, batasMinimum, jumlahBarang);
      break;
    case 10:
      LaporanPersediaan(kode, nama, stok, hargaModal, jumlahBarang);
      break;
    case 11:
      RiwayatTransaksi(jenisTransaksi, kodeTransaksi, jumlahTransaksi,
                       stokSetelahTransaksi, jumlahRiwayat);
      break;
    case 0:
      cout << "\nTerima kasih. Program selesai.\n";
      break;
    default:
      cout << "[!] Pilihan tidak valid. Pilih angka 0 sampai 11.\n";
      break;
    }

    if (cin.eof()) {
      cout << "\nInput dihentikan (EOF). Program selesai.\n";
      break;
    }
  } while (pilihan != 0);

  return 0;
}
