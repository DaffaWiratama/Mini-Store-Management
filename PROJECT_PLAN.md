# Mini-Store-Management
Project Pemrograman Kelompok 9 dari PRG4
# Sistem Pengelolaan Stok Toko (C++)

Program konsol berbasis **array/vector of struct** untuk mengelola stok toko. Data dibaca dari `stok.txt` saat start dan disimpan kembali saat keluar (menu 0).

## Fitur

| Kebutuhan | Implementasi |
|---|---|
| Import data catatan sebelumnya | Baca `stok.txt` ke `vector<Barang>` saat program mulai |
| Edit data saat stok berubah | Menu 3 Ubah, 4 Hapus, 5 Transaksi, 6 Restok |
| Pencarian dengan klasifikasi | Menu 8: kode (Quick Sort + Binary Search), nama/kategori (Sequential Search), rentang harga/stok (Sequential Search) |
| Filter sesuai ketentuan admin | Menu 7 Laporan: stok menipis, kadaluarsa, nilai aset (threshold diinput admin) |

## Alur program

```
Start -> Baca stok.txt -> Tampilkan menu -> input pilihan
  1 Tambah (validasi + cek kode duplikat)     6 Restok
  2 Tampilkan data                            7 Laporan (menipis, kadaluarsa, nilai aset rekursif)
  3 Ubah data                                 8 Cari: Kode -> Quick Sort + Binary Search
  4 Hapus data (geser elemen)                          Nama/Kategori -> Sequential Search
  5 Transaksi (cek & kurangi stok)            9 Urut: Kode/Nama -> Quick Sort rekursif
  0 Simpan ke stok.txt -> End                          Harga/Stok/Kadaluarsa -> Selection Sort
  lainnya -> "Input tidak valid" -> kembali ke menu
```

## Kontrak bersama

Format `stok.txt`, satu barang per baris, dipisah `|`:

```
kode|nama|kategori|harga|stok|kadaluarsa
BRG001|Beras 5kg|Sembako|65000|40|2027-03-01
```

Tanggal kadaluarsa memakai format `YYYY-MM-DD` agar bisa dibandingkan sebagai string.

```cpp
// barang.h
struct Barang {
    std::string kode, nama, kategori;
    int harga;
    int stok;
    std::string kadaluarsa; // YYYY-MM-DD
};
// Semua modul menerima std::vector<Barang>& data
```

Aturan:
- Quick Sort, Selection Sort, Binary Search, dan Sequential Search **ditulis sendiri** (jangan pakai `std::sort` / `std::binary_search`), sesuai flowchart.
- Nilai aset dihitung **rekursif**.
- Satu modul = satu pasang file `.h` / `.cpp`.

## Struktur file

```
src/
  barang.h          (P1)  struct + deklarasi semua fungsi
  storage.cpp       (P1)  muat/simpan stok.txt
  main.cpp          (P1)  loop menu, validasi pilihan
  validasi.cpp      (P2)  helper validasi input
  crud.cpp          (P2, P1)  tampil, ubah, hapus, tambah
  algoritma.cpp     (P3)  quick sort, selection sort, binary/sequential search
  transaksi.cpp     (P4)  transaksi, restok
  laporan.cpp       (P4)  laporan, filter, nilai aset rekursif
data/stok.txt
docs/
```

## Pembagian tugas

| Anggota | Modul | Menu |
|---|---|---|
| **P1 (Lead)** | Core, file I/O, menu loop, integrasi, review PR | 1, 0 |
| **P2** | CRUD dasar dan validasi | 2, 3, 4 |
| **P3** | Algoritma pencarian dan pengurutan | 8, 9 |
| **P4** | Transaksi, restok, laporan, filter | 5, 6, 7 |

## Timeline

**Hari 1: Fondasi.** Program bisa jalan dengan stub.
- P1: `barang.h`, struktur repo, load/simpan file, menu loop dengan stub, `stok.txt` contoh (~20 data)
- P2: tampilkan data, helper validasi
- P3: Quick Sort rekursif, Selection Sort (uji dengan data dummy)
- P4: Restok, Transaksi (uji terpisah)

**Hari 2: Fitur lengkap.** Semua menu 0-9 berfungsi.
- P1: Tambah barang, merge branch, selesaikan konflik
- P2: Ubah, Hapus, validasi lengkap
- P3: Binary Search, Sequential Search, sambungkan menu 8 dan 9
- P4: Laporan, filter threshold admin, nilai aset rekursif

**Hari 3: Integrasi, uji, dokumen.** Code freeze malam hari.
- P1: integrasi akhir, perbaikan bug kritis, siapkan demo
- P2: tabel test case black-box semua menu
- P3: dokumen algoritma (kompleksitas, alasan pemilihan)
- P4: README dan manual penggunaan

## Aturan kerja

- **Git:** satu branch per orang (`p1-core`, `p2-crud`, `p3-algo`, `p4-laporan`). Merge ke `main` lewat Pull Request yang direview Lead.
- **Commit:** kecil dan sering, pesan jelas (`feat: tambah quick sort rekursif`).
- **Standup:** 15 menit tiap malam: selesai apa, besok apa, ada blocker apa.
- **Definition of Done:** lolos uji dengan data dummy, tanpa warning kompilasi (`-Wall -Wextra`), ada komentar singkat, PR sudah direview.
- **Blocker:** macet lebih dari 1 jam, langsung lapor di grup.
- **Cadangan:** jika ada yang tertinggal, P2 membantu P3 (Binary dan Sequential Search).
