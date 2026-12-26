# SiCepatREG: Sistem Distribusi Paket Kurir

![C++11](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
![Code::Blocks](https://img.shields.io/badge/IDE-Code%3A%3ABlocks-41AD48)

Aplikasi CLI untuk membagi paket ke kurir dan melacaknya lewat nomor resi. Dibuat untuk Tugas Besar Struktur Data dengan Multi Linked List (MLL) dan Binary Search Tree (BST).

## Fitur

- Tambah, cari, tampilkan, dan hapus data kurir serta paketnya.
- Lacak paket dan kurir pembawanya dari nomor resi.
- Ubah status paket: `diproses`, `dikirim`, atau `diterima`.
- Pindahkan semua paket ke kurir lain di wilayah yang sama.
- Tampilkan kurir dengan total berat paket terbesar.
- Tampilkan traversal dan statistik BST.

## Struktur Data

- **MLL** menyimpan kurir sebagai parent dan paket sebagai child. Satu paket hanya dibawa oleh satu kurir.
- **BST** menyimpan paket dengan nomor resi sebagai key untuk pelacakan.

Perubahan pada paket diterapkan ke keduanya. Paket yang sudah `diterima` dihapus dari daftar kurir, tetapi tetap bisa dilacak lewat BST.

## Cara Menjalankan

Buka `SiCepatREG/SiCepatREG.cbp` di Code::Blocks, lalu pilih **Build and run**.

Lewat terminal, dengan `g++`:

```bash
git clone https://github.com/dpndri/distribusi-paket-kurir.git
cd distribusi-paket-kurir/SiCepatREG
g++ -std=c++11 *.cpp -o sicepat
./sicepat
```

Data hanya tersimpan selama program berjalan.

## Struktur File

```text
SiCepatREG/
├── main.cpp                menu utama
├── Menu.h / Menu.cpp       submenu dan validasi input
├── MLL.h / MLL.cpp         ADT Multi Linked List
├── BST.h / BST.cpp         ADT Binary Search Tree
├── Distribusi.h / .cpp     fungsi kurir dan paket, sinkronisasi MLL dan BST
└── SiCepatREG.cbp          proyek Code::Blocks
```

## Tim

- Muhammad Irgie Dapiandri ([@dpndri](https://github.com/dpndri))
- Adrian Hermawan
- Fikri Ahmad Fadilah
