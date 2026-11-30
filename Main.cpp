#include <iostream>
#include  <fstream> //baca atau tulis file
#include <string>
#include <iomanip> //tabel biar rapi
#include <ctime> //tanggal
#include <limits> //ngebersihin input yang salah 

using namespace std;

struct Barang{
   string kode; 
   string nama;
   string kategori;
   string kadaluarsa;
   int harga; 
   int stok;
};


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