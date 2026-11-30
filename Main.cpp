#include <iostream>
#include  <fstream> //baca atau tulis file
#include <string>
#include <iomanip> //tabel biar rapi
#include <ctime> //tanggal
#include <limits> //ngebersihin input yang salah 

using namespace std;

// Menyimpan data barang
struct Barang {
    string kode;
    string nama;
    string kategori;
    string kadaluarsa;
    int harga;
    int stok;
};

const int MAX_BARANG = 100;
Barang daftarBarang[MAX_BARANG];
int jumlahBarang = 0;

// Fungsi buat nambahin barang
void tambahBarang() {

    if (jumlahBarang >= MAX_BARANG) {
        cout << "Data sudah penuh!\n";
        return;
    }

    cout << "\n=== TAMBAH BARANG ===\n";

    cout << "Kode       : ";
    cin >> daftarBarang[jumlahBarang].kode;

    cout << "Nama       : ";
    cin >> daftarBarang[jumlahBarang].nama;

    cout << "Kategori   : ";
    cin >> daftarBarang[jumlahBarang].kategori;

    cout << "Harga      : ";
    cin >> daftarBarang[jumlahBarang].harga;

    cout << "Stok       : ";
    cin >> daftarBarang[jumlahBarang].stok;

    cout << "Kadaluarsa : ";
    cin >> daftarBarang[jumlahBarang].kadaluarsa;

    jumlahBarang++;

    cout << "Barang berhasil ditambahkan!\n";
}

// Menampilkan data barang
void tampilkanData() {

    if (jumlahBarang == 0) {
        cout << "Data barang masih kosong!\n";
        return;
    }

    cout << "\n================ DATA BARANG ================\n";

    cout << left
         << setw(10) << "Kode"
         << setw(15) << "Nama"
         << setw(15) << "Kategori"
         << setw(12) << "Harga"
         << setw(8) << "Stok"
         << "Kadaluarsa\n";

    for (int i = 0; i < jumlahBarang; i++) {

        cout << left
             << setw(10) << daftarBarang[i].kode
             << setw(15) << daftarBarang[i].nama
             << setw(15) << daftarBarang[i].kategori
             << setw(12) << daftarBarang[i].harga
             << setw(8) << daftarBarang[i].stok
             << daftarBarang[i].kadaluarsa << endl;
    }
}

// Menampilkan pilihan menu
void tampilMenu() {

    cout << "\n===== MENU MANAJEMEN STOK TOKO =====\n";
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
    cout << "Pilihan: ";
}

// Program utama
int main() {

    int pilihan;

    do {
        tampilMenu();
        cin >> pilihan;

        switch (pilihan) {

            case 1:
                tambahBarang();
                break;

            case 2:
                tampilkanData();
                break;

            case 0:
                cout << "Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);

    return 0;
}
