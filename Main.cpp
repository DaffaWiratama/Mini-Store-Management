#include <iostream>
#include  <fstream> //baca atau tulis file
#include <string>
#include <iomanip> //tabel biar rapi
#include <ctime> //tanggal
#include <limits> //ngebersihin input yang salah 

using namespace std;


// menyiimpan data barang toko
struct Barang{
   string kode; 
   string nama;
   string kategori;
   string kadaluarsa;
   int harga; 
   int stok;

   const int MAX_BARANG = 100; //batas maksimal barang
   Barang daftarBarang[MAX_BARANG]; //array untuk menyimpan data barang
   int jumlahBarang = 0; //jumlah barang yang ada di toko


   void tambahBarang() {
    if (jumlah >= MAX) {
        cout << "Data sudah penuh!\n";
        return;
    }

    cout << "\n=== TAMBAH BARANG ===\n";

    cout << "Kode       : ";
    cin >> data[jumlah].kode;

    cout << "Nama       : ";
    cin >> data[jumlah].nama;

    cout << "Kategori   : ";
    cin >> data[jumlah].kategori;

    cout << "Harga      : ";
    cin >> data[jumlah].harga;

    cout << "Stok       : ";
    cin >> data[jumlah].stok;

    cout << "Kadaluarsa : ";
    cin >> data[jumlah].kadaluarsa;

    jumlah++;

    cout << "Barang berhasil ditambahkan!\n";
}
};



//menampilkan pilihan menu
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

main(){
   
   cin.get();
   return 0; 
}