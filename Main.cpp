// =====================================================================
//  SISTEM PENGELOLAAN STOK TOKO
// =====================================================================
#include <iostream>
#include <fstream>   // baca atau tulis file
#include <sstream>   // memecah satu baris data file
#include <string>
#include <iomanip>   // tabel biar rapi
#include <ctime>     // tanggal hari ini
#include <limits>    // membersihkan input yang salah
#include <cctype>    // tolower
#include <cstdlib>   // exit

using namespace std;

const string NAMA_TOKO = "TOKO MAKMUR JAYA"; 
const string NAMA_FILE = "data_barang.txt";  
const int MAX_BARANG = 100;

// ===== DATA =====
struct Barang {
    string kode;
    string nama;
    string kategori;
    double harga; // pakai double karena harga di file ada yang memakai koma
    int stok;
    int stokMinimum;
    string kadaluarsa; // format YYYY-MM-DD
};

Barang daftarBarang[MAX_BARANG];
int jumlahBarang = 0;

void simpanFile();

// =====================================================================
//  Helper (Pembantu)
// =====================================================================

string hurufKecil(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = (char)tolower((unsigned char)teks[i]);
    }
    return teks;
}

// membuang spasi / enter di awal dan akhir teks
string bersihkan(const string& teks) {
    size_t awal = 0, akhir = teks.length();

    while (awal < akhir && isspace((unsigned char)teks[awal])) awal++;
    while (akhir > awal && isspace((unsigned char)teks[akhir - 1])) akhir--;

    return teks.substr(awal, akhir - awal);
}

// memotong teks yang kepanjangan supaya kolom tabel tetap rapi
string potong(const string& teks, size_t lebar) {
    if (teks.length() <= lebar) return teks;
    return teks.substr(0, lebar - 2) + "..";
}

// Pengaman getline: jika EOF (Ctrl+D / Ctrl+Z) muncul, langsung simpan file dan keluar
void inputHabis() {
    cout << "\nInput berakhir. ";
    simpanFile();
    exit(0);
}

void bacaBaris(string& nilai) {
    if (!getline(cin, nilai)) {
        inputHabis();
    }
    nilai = bersihkan(nilai);
}

// =====================================================================
//  VALIDASI
// =====================================================================

// meminta pengguna memasukkan teks dan memastikan teks tersebut tidak kosong.
// tanda ';' tidak boleh dipakai karena dipakai sebagai pemisah di file .txt
string inputString(string pesan) {
    string nilai;
    bool valid;

    do {
        cout << pesan;
        bacaBaris(nilai);

        valid = true;

        if (nilai.empty()) {
            cout << "Input tidak boleh kosong!\n";
            valid = false;
        } else if (nilai.find(';') != string::npos) {
            cout << "Tanda ';' tidak boleh dipakai!\n";
            valid = false;
        }

    } while (!valid);

    return nilai;
}

// mengubah teks menjadi bilangan bulat (hanya angka 0-9, maksimal 9 digit) 1 mas
bool keAngka(const string& input, int& nilai) {
    if (input.empty() || input.length() > 9) {
        return false;
    }

    nilai = 0;

    for (size_t i = 0; i < input.length(); i++) {

        if (input[i] < '0' || input[i] > '9') { // memastikan input hanya berisi angka 0-9, bukan huruf atau simbol lain
            return false;
        }

        nilai = nilai * 10 + (input[i] - '0'); // dikonversi dari karakter ke angka dan membentuk bilangan bulat
    }

    return true;
}

// Validasi bilangan bulat positif (0 termasuk jika bolehNol = true). Digunakan untuk input stok, stok minimum, dan pilihan menu.
int inputPositif(string pesan, bool bolehNol = false) {
    string input;
    int nilai;

    while (true) {
        cout << pesan;
        bacaBaris(input);

        if (keAngka(input, nilai) && (nilai > 0 || bolehNol)) {
            return nilai;
        }

        if (bolehNol) {
            cout << "Masukkan bilangan bulat 0 atau lebih!\n";
        } else {
            cout << "Masukkan bilangan bulat positif!\n";
        }
    }
}

// meminta pilihan angka dari 0 sampai maksimal (untuk submenu)
int inputPilihan(string pesan, int maksimal) {
    string input;
    int nilai;

    while (true) {
        cout << pesan;
        bacaBaris(input);

        if (keAngka(input, nilai) && nilai <= maksimal) {
            return nilai;
        }

        cout << "Input tidak valid! Pilih 0-" << maksimal << ".\n";
    }
}

double inputHarga(string pesan) {
    double nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai && nilai > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }

        if (cin.eof()) {
            inputHabis();
        }

        cout << "Masukkan harga yang valid!\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool inputYaTidak(string pesan) {
    string input;

    while (true) {
        cout << pesan << " (y/n): ";
        bacaBaris(input);
        input = hurufKecil(input);

        if (input == "y" || input == "ya") return true;
        if (input == "n" || input == "t" || input == "tidak") return false;

        cout << "Jawab dengan y atau n!\n";
    }
}

// validasi tanggal kadaluarsa
bool validTanggal(string tanggal) {

    if (tanggal.length() != 10 ||
        tanggal[4] != '-' || tanggal[7] != '-') { // sesuai format YYYY-MM-DD
        return false;
    }

    for (int i = 0; i < 10; i++) {

        if (i != 4 && i != 7 &&
            (tanggal[i] < '0' || tanggal[i] > '9')) {
            return false;
        }
    }

    // cek isi tanggalnya: bulan 1-12 dan hari sesuai jumlah hari pada bulan itu
    int tahun = (tanggal[0] - '0') * 1000 + (tanggal[1] - '0') * 100 +
                (tanggal[2] - '0') * 10 + (tanggal[3] - '0');
    int bulan = (tanggal[5] - '0') * 10 + (tanggal[6] - '0');
    int hari  = (tanggal[8] - '0') * 10 + (tanggal[9] - '0');

    if (tahun < 1900 || bulan < 1 || bulan > 12 || hari < 1) {
        return false;
    }

    int jumlahHari[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);

    if (bulan == 2 && kabisat) {
        return hari <= 29;
    }

    return hari <= jumlahHari[bulan - 1];
}

string inputTanggal(string pesan) {
    string tanggal;

    do {
        cout << pesan;
        bacaBaris(tanggal);

        if (!validTanggal(tanggal)) {
            cout << "Gunakan format YYYY-MM-DD dengan tanggal yang benar!\n";
        }

    } while (!validTanggal(tanggal));

    return tanggal;
}

// tanggal hari ini dalam format YYYY-MM-DD
string tanggalHariIni() {
    time_t sekarang = time(0);
    tm* waktu = localtime(&sekarang);
    char hasil[11];

    strftime(hasil, sizeof(hasil), "%Y-%m-%d", waktu);

    return string(hasil);
}

// =====================================================================
//  PENCARIAN DASAR & FILE
// =====================================================================

int cariIndeks(string kodeCari) {
    kodeCari = hurufKecil(kodeCari); // kode tidak membedakan huruf besar/kecil

    for (int i = 0; i < jumlahBarang; i++) {

        if (hurufKecil(daftarBarang[i].kode) == kodeCari) {
            return i;
        }
    }

    return -1;
}

void bacaFile() {
    ifstream file(NAMA_FILE.c_str());

    if (!file) {
        cout << "File " << NAMA_FILE << " belum ada. Memulai dengan data kosong.\n";
        return;
    }

    string baris;
    int nomorBaris = 0, dilewati = 0;

    while (jumlahBarang < MAX_BARANG && getline(file, baris)) {
        nomorBaris++;
        baris = bersihkan(baris);

        // melewati header (baris yang diawali '#') dan baris kosong
        if (baris.empty() || baris[0] == '#') {
            continue;
        }

        istringstream isi(baris);
        Barang barangBaru;
        string harga, stok, stokMinimum;

        getline(isi, barangBaru.kode, ';');
        getline(isi, barangBaru.nama, ';');
        getline(isi, barangBaru.kategori, ';');
        getline(isi, harga, ';');
        getline(isi, stok, ';');
        getline(isi, stokMinimum, ';');
        getline(isi, barangBaru.kadaluarsa);

        barangBaru.kode = bersihkan(barangBaru.kode);
        barangBaru.kadaluarsa = bersihkan(barangBaru.kadaluarsa);

        bool valid = !barangBaru.kode.empty() && !barangBaru.nama.empty();

        if (valid) {
            try {
                barangBaru.harga = stod(harga);
                barangBaru.stok = stoi(stok);
                barangBaru.stokMinimum = stoi(stokMinimum);
            } catch (...) { // angka tidak bisa dibaca
                valid = false;
            }
        }

        if (valid) {
            valid = barangBaru.harga >= 0 && barangBaru.stok >= 0 &&
                    barangBaru.stokMinimum >= 0 &&
                    validTanggal(barangBaru.kadaluarsa) &&
                    cariIndeks(barangBaru.kode) == -1; // kode tidak boleh dobel
        }

        if (!valid) {
            cout << "Peringatan: baris " << nomorBaris
                 << " dilewati (format salah atau kode dobel).\n";
            dilewati++;
            continue;
        }

        daftarBarang[jumlahBarang] = barangBaru;
        jumlahBarang++;
    }

    if (jumlahBarang >= MAX_BARANG && getline(file, baris) && !bersihkan(baris).empty()) {
        cout << "Peringatan: file melebihi kapasitas " << MAX_BARANG
             << " barang, sisanya tidak dibaca.\n";
    }

    file.close();

    cout << jumlahBarang << " data barang dimuat dari " << NAMA_FILE;
    if (dilewati > 0) cout << " (" << dilewati << " baris dilewati)";
    cout << ".\n";
}

void simpanFile() {
    ofstream file(NAMA_FILE.c_str());

    if (!file) {
        cout << "GAGAL menyimpan data ke " << NAMA_FILE << "!\n";
        return;
    }

    file << "# Database " << NAMA_TOKO << "\n";
    file << "# kode;nama;kategori;harga;stok;stok_minimum;kadaluarsa\n";

    for (int i = 0; i < jumlahBarang; i++) {

        file << daftarBarang[i].kode << ";"
             << daftarBarang[i].nama << ";"
             << daftarBarang[i].kategori << ";"
             << fixed << setprecision(2)
             << daftarBarang[i].harga << ";"
             << daftarBarang[i].stok << ";"
             << daftarBarang[i].stokMinimum << ";"
             << daftarBarang[i].kadaluarsa << endl;
    }

    file.close();

    cout << "Data berhasil disimpan!\n";
}

// =====================================================================
//  TAMPILAN TABEL
// =====================================================================

void cetakHeaderTabel() {
    cout << left
         << setw(8) << "Kode"
         << setw(27) << "Nama"
         << setw(15) << "Kategori"
         << setw(13) << "Harga"
         << setw(8) << "Stok"
         << setw(12) << "Stok Min."
         << setw(15) << "Kadaluarsa" << endl;

    cout << string(98, '-') << endl;
}

void cetakBaris(const Barang& b) {
    cout << left
         << setw(8) << potong(b.kode, 7)
         << setw(27) << potong(b.nama, 26)
         << setw(15) << potong(b.kategori, 14)
         << setw(13) << fixed << setprecision(2)
         << b.harga
         << setw(8) << b.stok
         << setw(12) << b.stokMinimum
         << setw(15) << b.kadaluarsa
         << endl;
}

// =====================================================================
//  MENU 1 - 4 : TAMBAH, TAMPILKAN, UBAH, HAPUS
// =====================================================================

// Fungsi buat nambahin barang (validasi + cek kode duplikat)
void tambahBarang() {

    if (jumlahBarang >= MAX_BARANG) {
        cout << "Data sudah penuh! (maksimum " << MAX_BARANG << " barang)\n";
        return;
    }

    cout << "\n=== TAMBAH BARANG ===\n";

    Barang barangBaru;

    while (true) {
        barangBaru.kode = inputString("Kode         : ");

        if (cariIndeks(barangBaru.kode) == -1) {
            break;
        }

        cout << "Kode sudah dipakai! Gunakan kode lain.\n";
    }

    barangBaru.nama = inputString("Nama         : ");
    barangBaru.kategori = inputString("Kategori     : ");
    barangBaru.harga = inputHarga("Harga        : ");
    barangBaru.stok = inputPositif("Stok         : ", true);
    barangBaru.stokMinimum = inputPositif("Stok minimum : ", true);
    barangBaru.kadaluarsa = inputTanggal("Kadaluarsa   : ");

    daftarBarang[jumlahBarang] = barangBaru;
    jumlahBarang++;

    simpanFile();

    cout << "Barang berhasil ditambahkan!\n";
}

// Menampilkan data barang
void tampilkanData() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n================ DATA BARANG ================\n";

    cetakHeaderTabel();

    for (int i = 0; i < jumlahBarang; i++) {
        cetakBaris(daftarBarang[i]);
    }
}

void ubahData() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    string kodeCari = inputString("Masukkan kode barang: ");

    int indeks = cariIndeks(kodeCari);

    if (indeks == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    cout << "\nData saat ini:\n";
    cetakHeaderTabel();
    cetakBaris(daftarBarang[indeks]);

    cout << "\nMasukkan data baru:\n";

    daftarBarang[indeks].nama =
        inputString("Nama         : ");

    daftarBarang[indeks].kategori =
        inputString("Kategori     : ");

    daftarBarang[indeks].harga =
        inputHarga("Harga        : ");

    daftarBarang[indeks].stok =
        inputPositif("Stok         : ", true);

    daftarBarang[indeks].stokMinimum =
        inputPositif("Stok minimum : ", true);

    daftarBarang[indeks].kadaluarsa =
        inputTanggal("Kadaluarsa   : ");

    simpanFile();

    cout << "Data berhasil diubah!\n";
}

void hapusData() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    string kodeCari = inputString("Masukkan kode barang: ");

    int indeks = cariIndeks(kodeCari);

    if (indeks == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    cetakHeaderTabel();
    cetakBaris(daftarBarang[indeks]);

    if (!inputYaTidak("Yakin hapus barang ini")) {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }

    // pergeseran array: semua data setelah indeks maju satu posisi
    for (int i = indeks; i < jumlahBarang - 1; i++) {
        daftarBarang[i] = daftarBarang[i + 1];
    }

    jumlahBarang--;

    simpanFile();

    cout << "Data berhasil dihapus!\n";
}

// =====================================================================
//  MENU 5 - 6 : TRANSAKSI & RESTOK
// =====================================================================

// Transaksi: cek stok lalu kurangi stok
void transaksi() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n=== TRANSAKSI PENJUALAN ===\n";
    cout << "(ketik 0 pada kode barang untuk selesai)\n";

    double total = 0;
    int jumlahItem = 0;

    while (true) {
        string kode = inputString("\nKode barang  : ");

        if (kode == "0") {
            break;
        }

        int indeks = cariIndeks(kode);

        if (indeks == -1) {
            cout << "Barang tidak ditemukan!\n";
            continue;
        }

        Barang& b = daftarBarang[indeks];

        cout << b.nama << " | harga " << fixed << setprecision(2) << b.harga
             << " | stok " << b.stok << "\n";

        if (b.stok == 0) {
            cout << "Stok habis! Barang ini tidak bisa dijual.\n";
            continue;
        }

        int jumlah = inputPositif("Jumlah beli  : ");

        if (jumlah > b.stok) {
            cout << "Stok tidak cukup! Tersedia " << b.stok
                 << ", diminta " << jumlah << ".\n";
            continue;
        }

        b.stok -= jumlah;

        double subtotal = b.harga * jumlah;
        total += subtotal;
        jumlahItem++;

        cout << "OK: " << jumlah << " x " << b.nama << " = "
             << fixed << setprecision(2) << subtotal
             << " (sisa stok " << b.stok << ")\n";

        if (b.stok <= b.stokMinimum) {
            cout << "Peringatan: stok " << b.nama << " menipis (minimum "
                 << b.stokMinimum << "), segera restok!\n";
        }
    }

    if (jumlahItem == 0) {
        cout << "Tidak ada barang yang dibeli.\n";
        return;
    }

    cout << "\nTotal transaksi (" << jumlahItem << " item): "
         << fixed << setprecision(2) << total << "\n";

    simpanFile();
}

// Restok: tambah stok
void restok() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n=== RESTOK BARANG ===\n";

    string kodeCari = inputString("Masukkan kode barang: ");

    int indeks = cariIndeks(kodeCari);

    if (indeks == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    Barang& b = daftarBarang[indeks];

    cout << b.nama << " | stok saat ini " << b.stok << "\n";

    int tambah = inputPositif("Jumlah tambah stok: ");

    b.stok += tambah;

    simpanFile();

    cout << "Restok berhasil! Stok " << b.nama << " sekarang " << b.stok << ".\n";
}

// =====================================================================
//  MENU 7 : LAPORAN & FILTER
// =====================================================================

// Nilai aset = total (harga x stok) semua barang, dihitung secara REKURSIF
double nilaiAsetRekursif(int indeks) {

    if (indeks >= jumlahBarang) { // basis rekursi
        return 0;
    }

    return daftarBarang[indeks].harga * daftarBarang[indeks].stok
           + nilaiAsetRekursif(indeks + 1);
}

// Stok menipis: stok <= stok minimum milik masing-masing barang
void laporanStokMenipis() {
    int ditemukan = 0;

    cout << "\n--- Barang dengan stok menipis (stok <= stok minimum) ---\n";

    for (int i = 0; i < jumlahBarang; i++) {

        if (daftarBarang[i].stok <= daftarBarang[i].stokMinimum) {

            if (ditemukan == 0) cetakHeaderTabel();

            cetakBaris(daftarBarang[i]);
            ditemukan++;
        }
    }

    if (ditemukan == 0) cout << "Tidak ada barang dengan stok menipis.\n";
    else cout << ditemukan << " barang perlu direstok.\n";
}

// Filter ketentuan admin: stok <= batas yang diinput
void laporanFilterStok() {
    int batas = inputPositif("Tampilkan barang dengan stok <= : ", true);
    int ditemukan = 0;

    cout << "\n--- Barang dengan stok <= " << batas << " ---\n";

    for (int i = 0; i < jumlahBarang; i++) {

        if (daftarBarang[i].stok <= batas) {

            if (ditemukan == 0) cetakHeaderTabel();

            cetakBaris(daftarBarang[i]);
            ditemukan++;
        }
    }

    if (ditemukan == 0) cout << "Tidak ada barang yang memenuhi.\n";
    else cout << ditemukan << " barang ditemukan.\n";
}

// Kadaluarsa: bandingkan teks YYYY-MM-DD (urutan teks = urutan tanggal)
void laporanKadaluarsa() {
    cout << "\n 1. Sudah kadaluarsa (sebelum hari ini)\n"
         << " 2. Kadaluarsa pada/sebelum tanggal tertentu\n";

    int pilihan = inputPilihan("Pilihan (0 = kembali): ", 2);

    if (pilihan == 0) return;

    string hariIni = tanggalHariIni();
    string batas;
    bool termasukBatas;

    if (pilihan == 1) {
        batas = hariIni;
        termasukBatas = false; // hanya yang sebelum hari ini
        cout << "\n--- Barang sudah kadaluarsa (sebelum " << batas << ") ---\n";
    } else {
        batas = inputTanggal("Tanggal batas (YYYY-MM-DD): ");
        termasukBatas = true;
        cout << "\n--- Barang kadaluarsa pada/sebelum " << batas << " ---\n";
    }

    int ditemukan = 0;

    for (int i = 0; i < jumlahBarang; i++) {

        bool cocok = termasukBatas ? (daftarBarang[i].kadaluarsa <= batas) : (daftarBarang[i].kadaluarsa < batas);

        if (cocok) {

            if (ditemukan == 0) cetakHeaderTabel();

            cetakBaris(daftarBarang[i]);
            ditemukan++;
        }
    }

    if (ditemukan == 0) cout << "Tidak ada barang yang memenuhi.\n";
    else cout << ditemukan << " barang ditemukan.\n";
}

void laporanNilaiAset() {
    cout << "\n--- Nilai Aset ---\n";
    cout << "Jumlah jenis barang : " << jumlahBarang << "\n";
    cout << "Total nilai aset    : " << fixed << setprecision(2)
         << nilaiAsetRekursif(0) << "\n";
}

void laporan() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    while (true) {
        cout << "\n=== LAPORAN ===\n";
        cout << "1. Stok menipis (berdasarkan stok minimum)\n";
        cout << "2. Filter stok (batas dari admin)\n";
        cout << "3. Barang kadaluarsa\n";
        cout << "4. Nilai aset (rekursif)\n";
        cout << "0. Kembali\n";

        int pilihan = inputPilihan("Pilihan: ", 4);

        if (pilihan == 0) return;

        switch (pilihan) {
            case 1: laporanStokMenipis(); break;
            case 2: laporanFilterStok(); break;
            case 3: laporanKadaluarsa(); break;
            case 4: laporanNilaiAset(); break;
        }
    }
}

// =====================================================================
//  MENU 8 - 9 : CARI & URUTKAN
// =====================================================================

void tukar(Barang& a, Barang& b) {
    Barang sementara = a;
    a = b;
    b = sementara;
}

// true jika a harus berada SEBELUM b (kriteria 1 = kode, 2 = nama)
bool urutKodeNama(const Barang& a, const Barang& b, int kriteria, bool naik) {
    string x = (kriteria == 1) ? hurufKecil(a.kode) : hurufKecil(a.nama);
    string y = (kriteria == 1) ? hurufKecil(b.kode) : hurufKecil(b.nama);

    return naik ? (x < y) : (x > y);
}

// ----- Quick Sort (rekursif) : untuk kode dan nama -----
void quickSort(Barang data[], int kiri, int kanan, int kriteria, bool naik) {

    if (kiri >= kanan) { // basis rekursi
        return;
    }

    // pivot diambil dari tengah lalu dipindah ke ujung kanan
    int tengah = kiri + (kanan - kiri) / 2;
    tukar(data[tengah], data[kanan]);

    Barang pivot = data[kanan];
    int batas = kiri - 1;

    for (int j = kiri; j < kanan; j++) {

        if (urutKodeNama(data[j], pivot, kriteria, naik)) {
            batas++;
            tukar(data[batas], data[j]);
        }
    }

    tukar(data[batas + 1], data[kanan]);

    int posisiPivot = batas + 1;

    quickSort(data, kiri, posisiPivot - 1, kriteria, naik);
    quickSort(data, posisiPivot + 1, kanan, kriteria, naik);
}

// true jika a harus berada SEBELUM b (kriteria 1 = harga, 2 = stok, 3 = kadaluarsa)
bool urutAngkaTanggal(const Barang& a, const Barang& b, int kriteria, bool naik) {

    if (kriteria == 1) return naik ? (a.harga < b.harga) : (a.harga > b.harga);
    if (kriteria == 2) return naik ? (a.stok < b.stok) : (a.stok > b.stok);

    return naik ? (a.kadaluarsa < b.kadaluarsa) : (a.kadaluarsa > b.kadaluarsa);
}

// ----- Selection Sort : untuk harga, stok, dan kadaluarsa -----
void selectionSort(int kriteria, bool naik) {

    for (int i = 0; i < jumlahBarang - 1; i++) {

        int terpilih = i;

        for (int j = i + 1; j < jumlahBarang; j++) {

            if (urutAngkaTanggal(daftarBarang[j], daftarBarang[terpilih], kriteria, naik)) {
                terpilih = j;
            }
        }

        if (terpilih != i) {
            tukar(daftarBarang[i], daftarBarang[terpilih]);
        }
    }
}

// ----- Binary Search : data HARUS sudah terurut berdasarkan kode (naik) -----
int binarySearchKode(Barang data[], int jumlah, string kodeCari) {
    kodeCari = hurufKecil(kodeCari);

    int kiri = 0, kanan = jumlah - 1;

    while (kiri <= kanan) {

        int tengah = kiri + (kanan - kiri) / 2;
        string kodeTengah = hurufKecil(data[tengah].kode);

        if (kodeTengah == kodeCari) return tengah;

        if (kodeTengah < kodeCari) kiri = tengah + 1;
        else kanan = tengah - 1;
    }

    return -1;
}

// ----- Sequential Search : nama dan kategori (mengandung kata kunci) -----
bool mengandung(const string& teks, const string& kataKunci) {
    return hurufKecil(teks).find(hurufKecil(kataKunci)) != string::npos;
}

// mode: 1 = nama, 2 = kategori
void sequentialSearchTeks(int mode, const string& kataKunci) {
    int ditemukan = 0;

    for (int i = 0; i < jumlahBarang; i++) {

        const string& teks = (mode == 1) ? daftarBarang[i].nama : daftarBarang[i].kategori;

        if (mengandung(teks, kataKunci)) {

            if (ditemukan == 0) cetakHeaderTabel();

            cetakBaris(daftarBarang[i]);
            ditemukan++;
        }
    }

    if (ditemukan == 0) cout << "Tidak ada barang yang cocok.\n";
    else cout << "Ditemukan: " << ditemukan << " barang.\n";
}

// mode: 1 = rentang harga, 2 = rentang stok
void sequentialSearchRentang(int mode, double bawah, double atas) {
    int ditemukan = 0;

    for (int i = 0; i < jumlahBarang; i++) {

        double nilai = (mode == 1) ? daftarBarang[i].harga : daftarBarang[i].stok;

        if (nilai >= bawah && nilai <= atas) {

            if (ditemukan == 0) cetakHeaderTabel();

            cetakBaris(daftarBarang[i]);
            ditemukan++;
        }
    }

    if (ditemukan == 0) cout << "Tidak ada barang yang cocok.\n";
    else cout << "Ditemukan: " << ditemukan << " barang.\n";
}

void cariBarang() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n=== CARI BARANG ===\n";
    cout << "1. Kode          (Quick Sort lalu Binary Search)\n";
    cout << "2. Nama          (Sequential Search)\n";
    cout << "3. Kategori      (Sequential Search)\n";
    cout << "4. Rentang harga (Sequential Search)\n";
    cout << "5. Rentang stok  (Sequential Search)\n";
    cout << "0. Kembali\n";

    int pilihan = inputPilihan("Pilihan: ", 5);

    if (pilihan == 0) return;

    if (pilihan == 1) {
        string kode = inputString("Kode barang: ");

        // Quick Sort tidak dilakukan pada data asli
        Barang salinan[MAX_BARANG];

        for (int i = 0; i < jumlahBarang; i++) {
            salinan[i] = daftarBarang[i];
        }

        quickSort(salinan, 0, jumlahBarang - 1, 1, true);

        int indeks = binarySearchKode(salinan, jumlahBarang, kode);

        if (indeks == -1) {
            cout << "Barang tidak ditemukan!\n";
        } else {
            cetakHeaderTabel();
            cetakBaris(salinan[indeks]);
        }

    } else if (pilihan == 2) {
        sequentialSearchTeks(1, inputString("Kata kunci nama     : "));

    } else if (pilihan == 3) {
        sequentialSearchTeks(2, inputString("Kata kunci kategori : "));

    } else if (pilihan == 4) {
        double bawah = inputHarga("Harga minimum : ");
        double atas = inputHarga("Harga maksimum : ");

        if (bawah > atas) {
            cout << "Harga minimum lebih besar dari maksimum, nilai ditukar.\n";
            double sementara = bawah;
            bawah = atas;
            atas = sementara;
        }

        sequentialSearchRentang(1, bawah, atas);

    } else {
        int bawah = inputPositif("Stok minimum  : ", true);
        int atas = inputPositif("Stok maksimum : ", true);

        if (bawah > atas) {
            cout << "Stok minimum lebih besar dari maksimum, nilai ditukar.\n";
            int sementara = bawah;
            bawah = atas;
            atas = sementara;
        }

        sequentialSearchRentang(2, bawah, atas);
    }
}

void urutkanBarang() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n=== URUTKAN BARANG ===\n";
    cout << "1. Kode        (Quick Sort rekursif)\n";
    cout << "2. Nama        (Quick Sort rekursif)\n";
    cout << "3. Harga       (Selection Sort)\n";
    cout << "4. Stok        (Selection Sort)\n";
    cout << "5. Kadaluarsa  (Selection Sort)\n";
    cout << "0. Kembali\n";

    int pilihan = inputPilihan("Pilihan: ", 5);

    if (pilihan == 0) return;

    cout << "1. Naik (A-Z / kecil ke besar)\n";
    cout << "2. Turun (Z-A / besar ke kecil)\n";

    int arah = inputPilihan("Urutan: ", 2);

    if (arah == 0) return;

    bool naik = (arah == 1);

    if (pilihan <= 2) {
        quickSort(daftarBarang, 0, jumlahBarang - 1, pilihan, naik);
    } else {
        selectionSort(pilihan - 2, naik); // 3 -> harga, 4 -> stok, 5 -> kadaluarsa
    }

    cout << "Data berhasil diurutkan!\n";
    tampilkanData();
}

// =====================================================================
//  MENU UTAMA
// =====================================================================

void tampilMenu() {
    cout << "\n===== " << NAMA_TOKO << " =====\n";
    cout << "1. Tambah Barang\n";
    cout << "2. Tampilkan Data\n";
    cout << "3. Ubah Data\n";
    cout << "4. Hapus Data\n";
    cout << "5. Transaksi\n";
    cout << "6. Restok\n";
    cout << "7. Laporan\n";
    cout << "8. Cari Barang\n";
    cout << "9. Urutkan Barang\n";
    cout << "0. Simpan & Keluar\n";
}

// PROGRAM UTAMA
int main() {

    bacaFile();

    int pilihan;

    do {
        tampilMenu();

        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {

            if (cin.eof()) {
                inputHabis();
            }

            cout << "Input harus berupa angka!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            pilihan = -1; // supaya loop tetap berjalan
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {

            case 1:
                tambahBarang();
                break;

            case 2:
                tampilkanData();
                break;

            case 3:
                ubahData();
                break;

            case 4:
                hapusData();
                break;

            case 5:
                transaksi();
                break;

            case 6:
                restok();
                break;

            case 7:
                laporan();
                break;

            case 8:
                cariBarang();
                break;

            case 9:
                urutkanBarang();
                break;

            case 0:
                simpanFile();
                cout << "Program selesai!\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);

    return 0;
}
