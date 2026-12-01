#include <iostream>
#include <fstream> //baca atau tulis file
#include <string>
#include <iomanip> //tabel biar rapi
#include <ctime> //tanggal
#include <limits> //ngebersihin input yang salah

using namespace std;

struct Barang {
    string kode;
    string nama;
    string kategori;
    double harga; // pakai double karena ada harga yang memakai koma
    int stok;
    int stokMinimum;
    string kadaluarsa;
};

const int MAX_BARANG = 100;
Barang daftarBarang[MAX_BARANG];
int jumlahBarang = 0;

// === VALIDASI ===

// meminta pengguna memasukkan teks dan memastikan teks tersebut tidak kosong.
string inputString(string pesan) {
    string nilai;

    do {
        cout << pesan;
        getline(cin, nilai);

        if (nilai.empty()) {
            cout << "Input tidak boleh kosong!\n";
        }

    } while (nilai.empty()); //Jika kosong, pengguna bakal disuruh mengulang

    return nilai;
}

//Validasi bilangan bulat positif
int inputPositif(string pesan) {
    string input;
    int nilai;
    bool valid;

    while (true) {
        cout << pesan;
        getline(cin, input);

        nilai = 0;
        valid = !input.empty(); // memastikan input tidak kosong

        for (int i = 0; i < (int)input.length(); i++) {

            if (input[i] < '0' || input[i] > '9') { // hanya boleh angka 0-9
                valid = false;
                break;
            }

            nilai = nilai * 10 + (input[i] - '0'); // karakter dikonversi ke angka
        }

        if (valid && nilai > 0) {
            return nilai;
        }

        cout << "Masukkan bilangan bulat positif!\n";
    }
}

double inputHarga(string pesan) {
    double nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai && nilai > 0) {
            cin.ignore(1000, '\n');
            return nilai;
        }

        cout << "Masukkan harga yang valid!\n";

        cin.clear();
        cin.ignore(1000, '\n');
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

    return true;
}

string inputTanggal(string pesan) {
    string tanggal;

    do {
        cout << pesan;
        getline(cin, tanggal);

        if (!validTanggal(tanggal)) {
            cout << "Gunakan format YYYY-MM-DD!\n";
        }

    } while (!validTanggal(tanggal));

    return tanggal;
}

// === FILE ===

void bacaFile() {
    ifstream file("data_barang.txt");

    string baris;
    string harga, stok, stokMinimum;

    // Melewati dua baris header
    getline(file, baris);
    getline(file, baris);

    while (jumlahBarang < MAX_BARANG) {

        Barang barangBaru;

        if (!getline(file, barangBaru.kode, ';')) {
            break;
        }

        getline(file, barangBaru.nama, ';');
        getline(file, barangBaru.kategori, ';');
        getline(file, harga, ';');
        getline(file, stok, ';');
        getline(file, stokMinimum, ';');
        getline(file, barangBaru.kadaluarsa);

        barangBaru.harga = stod(harga);
        barangBaru.stok = stoi(stok);
        barangBaru.stokMinimum = stoi(stokMinimum);

        daftarBarang[jumlahBarang] = barangBaru;
        jumlahBarang++;
    }

    file.close();
}

void simpanFile() {
    ofstream file("data_barang.txt");

    file << "# Database Toko Makmur Jaya\n";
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

int cariIndeks(string kodeCari) {

    for (int i = 0; i < jumlahBarang; i++) {

        if (daftarBarang[i].kode == kodeCari) {
            return i;
        }
    }

    return -1;
}

// === TAMPILAN ===

void cetakHeader() {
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

void cetakBaris(Barang b) {
    cout << left
         << setw(8) << b.kode
         << setw(27) << b.nama
         << setw(15) << b.kategori
         << setw(13) << fixed << setprecision(2)
         << b.harga
         << setw(8) << b.stok
         << setw(12) << b.stokMinimum
         << setw(15) << b.kadaluarsa
         << endl;
}

void tampilkanData() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n================ DATA BARANG ================\n";

    cetakHeader();

    for (int i = 0; i < jumlahBarang; i++) {
        cetakBaris(daftarBarang[i]);
    }
}

// === MENU 1 - 4 ===

void tambahBarang() {

    if (jumlahBarang >= MAX_BARANG) {
        cout << "Data sudah penuh!\n";
        return;
    }

    cout << "\n=== TAMBAH BARANG ===\n";

    Barang b;

    b.kode = inputString("Kode         : ");

    if (cariIndeks(b.kode) != -1) { // cek kode duplikat
        cout << "Kode sudah dipakai!\n";
        return;
    }

    b.nama = inputString("Nama         : ");
    b.kategori = inputString("Kategori     : ");
    b.harga = inputHarga("Harga        : ");
    b.stok = inputPositif("Stok         : ");
    b.stokMinimum = inputPositif("Stok minimum : ");
    b.kadaluarsa = inputTanggal("Kadaluarsa   : ");

    daftarBarang[jumlahBarang] = b;
    jumlahBarang++;

    cout << "Barang berhasil ditambahkan!\n";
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

    cout << "\nMasukkan data baru:\n";

    daftarBarang[indeks].nama =
        inputString("Nama         : ");

    daftarBarang[indeks].kategori =
        inputString("Kategori     : ");

    daftarBarang[indeks].harga =
        inputHarga("Harga        : ");

    daftarBarang[indeks].stok =
        inputPositif("Stok         : ");

    daftarBarang[indeks].stokMinimum =
        inputPositif("Stok minimum : ");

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

    for (int i = indeks; i < jumlahBarang - 1; i++) {
        daftarBarang[i] = daftarBarang[i + 1]; // geser array
    }

    jumlahBarang--;

    simpanFile();

    cout << "Data berhasil dihapus!\n";
}

// === MENU 5 - 6 ===

void transaksi() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    string kode = inputString("Kode barang  : ");

    int indeks = cariIndeks(kode);

    if (indeks == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    cout << daftarBarang[indeks].nama << " | stok " << daftarBarang[indeks].stok << "\n";

    int jumlah = inputPositif("Jumlah beli  : ");

    if (jumlah > daftarBarang[indeks].stok) { // cek stok
        cout << "Stok tidak cukup!\n";
        return;
    }

    daftarBarang[indeks].stok -= jumlah; // kurangi stok

    cout << "Total bayar : " << fixed << setprecision(2)
         << daftarBarang[indeks].harga * jumlah << "\n";

    if (daftarBarang[indeks].stok <= daftarBarang[indeks].stokMinimum) {
        cout << "Peringatan: stok menipis!\n";
    }
}

void restok() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    string kode = inputString("Kode barang  : ");

    int indeks = cariIndeks(kode);

    if (indeks == -1) {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    daftarBarang[indeks].stok += inputPositif("Tambah stok   : ");

    cout << "Stok sekarang: " << daftarBarang[indeks].stok << "\n";
}

// === MENU 7 : LAPORAN ===

// nilai aset dihitung secara rekursif
double nilaiAsetRekursif(int indeks) {

    if (indeks >= jumlahBarang) {
        return 0;
    }

    return daftarBarang[indeks].harga * daftarBarang[indeks].stok
           + nilaiAsetRekursif(indeks + 1);
}

void laporan() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n1. Stok menipis\n2. Kadaluarsa\n3. Nilai aset\n";
    int pilihan = inputPositif("Pilihan: ");

    if (pilihan == 1) {
        cetakHeader();
        for (int i = 0; i < jumlahBarang; i++) {
            if (daftarBarang[i].stok <= daftarBarang[i].stokMinimum) {
                cetakBaris(daftarBarang[i]);
            }
        }

    } else if (pilihan == 2) {
        string batas = inputTanggal("Kadaluarsa sampai tanggal (YYYY-MM-DD): ");
        cetakHeader();
        for (int i = 0; i < jumlahBarang; i++) {
            if (daftarBarang[i].kadaluarsa <= batas) {
                cetakBaris(daftarBarang[i]);
            }
        }

    } else if (pilihan == 3) {
        cout << "Total nilai aset: " << fixed << setprecision(2)
             << nilaiAsetRekursif(0) << "\n";

    } else {
        cout << "Pilihan tidak valid!\n";
    }
}

// === MENU 8 - 9 : CARI & URUTKAN ===

void tukar(Barang& a, Barang& b) {
    Barang sementara = a;
    a = b;
    b = sementara;
}

string kunci(Barang b, int kriteria) {
    return (kriteria == 1) ? b.kode : b.nama;
}

// Quick Sort rekursif (kriteria 1 = kode, 2 = nama)
void quickSort(Barang data[], int kiri, int kanan, int kriteria) {

    if (kiri >= kanan) {
        return;
    }

    string pivot = kunci(data[kanan], kriteria);
    int i = kiri - 1;

    for (int j = kiri; j < kanan; j++) {
        if (kunci(data[j], kriteria) < pivot) {
            i++;
            tukar(data[i], data[j]);
        }
    }

    tukar(data[i + 1], data[kanan]);

    quickSort(data, kiri, i, kriteria);
    quickSort(data, i + 2, kanan, kriteria);
}

// Selection Sort (kriteria 1 = harga, 2 = stok, 3 = kadaluarsa)
bool lebihKecil(Barang a, Barang b, int kriteria) {
    if (kriteria == 1) return a.harga < b.harga;
    if (kriteria == 2) return a.stok < b.stok;
    return a.kadaluarsa < b.kadaluarsa;
}

void selectionSort(int kriteria) {

    for (int i = 0; i < jumlahBarang - 1; i++) {

        int terkecil = i;

        for (int j = i + 1; j < jumlahBarang; j++) {
            if (lebihKecil(daftarBarang[j], daftarBarang[terkecil], kriteria)) {
                terkecil = j;
            }
        }

        tukar(daftarBarang[i], daftarBarang[terkecil]);
    }
}

// Binary Search (data harus sudah terurut berdasarkan kode)
int binarySearch(Barang data[], int jumlah, string kodeCari) {
    int kiri = 0, kanan = jumlah - 1;

    while (kiri <= kanan) {

        int tengah = (kiri + kanan) / 2;

        if (data[tengah].kode == kodeCari) return tengah;

        if (data[tengah].kode < kodeCari) kiri = tengah + 1;
        else kanan = tengah - 1;
    }

    return -1;
}

void cariBarang() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n1. Kode (Quick Sort + Binary Search)\n2. Nama (Sequential)\n3. Kategori (Sequential)\n";
    int pilihan = inputPositif("Pilihan: ");

    if (pilihan == 1) {
        string kode = inputString("Kode barang: ");

        Barang salinan[MAX_BARANG]; // urutan data asli tidak diubah
        for (int i = 0; i < jumlahBarang; i++) {
            salinan[i] = daftarBarang[i];
        }

        quickSort(salinan, 0, jumlahBarang - 1, 1);

        int indeks = binarySearch(salinan, jumlahBarang, kode);

        if (indeks == -1) {
            cout << "Barang tidak ditemukan!\n";
        } else {
            cetakHeader();
            cetakBaris(salinan[indeks]);
        }

    } else if (pilihan == 2 || pilihan == 3) {
        string kata = inputString("Kata kunci: ");
        int ditemukan = 0;

        for (int i = 0; i < jumlahBarang; i++) {

            string teks = (pilihan == 2) ? daftarBarang[i].nama : daftarBarang[i].kategori;

            if (teks.find(kata) != string::npos) {
                if (ditemukan == 0) cetakHeader();
                cetakBaris(daftarBarang[i]);
                ditemukan++;
            }
        }

        if (ditemukan == 0) cout << "Barang tidak ditemukan!\n";

    } else {
        cout << "Pilihan tidak valid!\n";
    }
}

void urutBarang() {

    if (jumlahBarang == 0) {
        cout << "Data barang kosong!\n";
        return;
    }

    cout << "\n1. Kode\n2. Nama\n3. Harga\n4. Stok\n5. Kadaluarsa\n";
    int pilihan = inputPositif("Urutkan berdasarkan: ");

    if (pilihan == 1 || pilihan == 2) {
        quickSort(daftarBarang, 0, jumlahBarang - 1, pilihan);
    } else if (pilihan >= 3 && pilihan <= 5) {
        selectionSort(pilihan - 2);
    } else {
        cout << "Pilihan tidak valid!\n";
        return;
    }

    tampilkanData();
}

// === MENU UTAMA ===

void tampilMenu() {
    cout << "\n===== TOKO SAWIT88 =====\n";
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
            cout << "Input harus berupa angka!\n";

            cin.clear();
            cin.ignore(1000, '\n');

            pilihan = -1;
            continue;
        }

        cin.ignore(1000, '\n');

        switch (pilihan) {

            case 1: tambahBarang(); break;
            case 2: tampilkanData(); break;
            case 3: ubahData(); break;
            case 4: hapusData(); break;
            case 5: transaksi(); break;
            case 6: restok(); break;
            case 7: laporan(); break;
            case 8: cariBarang(); break;
            case 9: urutBarang(); break;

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