#ifndef DISTRIBUSI_H_INCLUDED
#define DISTRIBUSI_H_INCLUDED

#include <iostream>
#include <string>
#include "MLL.h"
#include "BST.h"

using namespace std;

/* Modul Distribusi Paket Kurir (Topik 5).
   Berisi fungsionalitas umum MLL untuk kurir dan paket, aturan bisnis Topik 5 serta sinkronisasi MLL-BST, dibangun di atas
   primitif ADT MLL dan ADT BST tanpa mengubah keduanya. */

// Fungsionalitas Umum MLL untuk Kurir dan Paket
bool tambahKurir(listinduk &L, infotypeinduk X);
/* I.S. L dan X terdefinisi
   F.S. jika id kurir belum ada di L, elemen kurir dialokasikan dan ditambahkan
        ke L menggunakan insertFirst lalu mengembalikan true;
        jika id sudah ada, L tetap dan mengembalikan false */

bool tambahPaketKeKurir(listinduk &L, string idKurir, infotypeanak X);
/* I.S. L, idKurir, dan X terdefinisi
   F.S. jika kurir ditemukan dan noResi belum terdaftar pada kurir manapun di L,
        elemen paket dialokasikan dan ditambahkan ke lanak kurir menggunakan insertLastAnak
        lalu mengembalikan true; jika gagal, mengembalikan false */

bool hapusKurir(listinduk &L, string idKurir);
/* I.S. L dan idKurir terdefinisi
   F.S. jika kurir dengan idKurir ditemukan, kurir beserta seluruh paket (relasi)
        miliknya dihapus dan didealokasi lalu mengembalikan true;
        jika tidak ditemukan, mengembalikan false */

bool hapusPaketGlobal(listinduk &L, string noResi);
/* I.S. L dan noResi terdefinisi
   F.S. jika paket dengan noResi ditemukan pada salah satu kurir di L,
        paket beserta relasinya dihapus dan didealokasi lalu mengembalikan true;
        jika tidak ditemukan, mengembalikan false */

bool hapusRelasi(listinduk &L, string idKurir, string noResi);
/* I.S. L, idKurir, dan noResi terdefinisi
   F.S. jika kurir idKurir membawa paket noResi, relasi (paket pada kurir tsb)
        dihapus dan didealokasi lalu mengembalikan true; jika tidak, mengembalikan false */

address_anak findPaketGlobal(listinduk L, string noResi);
/* I.S. L dan noResi terdefinisi
   F.S. mengembalikan address_anak paket dengan nomor resi noResi di seluruh MLL,
        atau nullptr jika tidak ditemukan */

address findKurirDariPaket(listinduk L, string noResi);
/* I.S. L dan noResi terdefinisi
   F.S. mengembalikan address kurir (parent) yang membawa paket noResi,
        atau nullptr jika tidak ditemukan */

bool cekRelasi(listinduk L, string idKurir, string noResi);
/* I.S. L, idKurir, dan noResi terdefinisi
   F.S. mengembalikan true jika kurir idKurir membawa paket noResi, false jika tidak */

void printAllChildWithParent(listinduk L);
/* I.S. L mungkin kosong
   F.S. menampilkan seluruh paket (child) beserta data kurir (parent) yang membawanya */

int hitungChildDariParent(listinduk L, string idKurir);
/* I.S. L dan idKurir terdefinisi
   F.S. mengembalikan jumlah paket dari kurir idKurir,
        atau -1 jika kurir tidak ditemukan */

int hitungParentDariChild(listinduk L, string noResi);
/* I.S. L dan noResi terdefinisi
   F.S. mengembalikan jumlah kurir (parent) yang membawa paket noResi
        (pada MLL-00 bernilai 1 jika ditemukan, 0 jika tidak ditemukan) */

double hitungTotalBeratKurir(listanak Lanak);
/* I.S. Lanak terdefinisi
   F.S. mengembalikan jumlah total berat (kg) dari seluruh paket pada Lanak */

// Subprogram Bantu
string hurufKecil(string teks);
/* I.S. teks terdefinisi
   F.S. mengembalikan salinan teks dengan seluruh huruf besar diubah menjadi huruf kecil */

// Fungsionalitas Khusus Topik 5 pada MLL
bool ubahStatusPaketMLL(listinduk &L, string noResi, string statusBaru, bool &terhapusDariKurir);
/* I.S. L, noResi, statusBaru terdefinisi; terhapusDariKurir sembarang
   F.S. jika paket ditemukan di L, status paket diubah menjadi statusBaru;
        jika statusBaru == "diterima", paket dihapus dari daftar kurir dan
        terhapusDariKurir = true; sebaliknya terhapusDariKurir = false;
        mengembalikan true jika paket ditemukan, false jika tidak */

int alihkanSemuaPaket(listinduk &L, string idAsal, string idTujuan);
/* I.S. L, idAsal, dan idTujuan terdefinisi
   F.S. jika kurir asal dan tujuan ditemukan, berbeda, memiliki wilayah sama,
        dan kurir asal memiliki paket, seluruh paket dari kurir asal dipindahkan
        ke akhir daftar paket kurir tujuan dan mengembalikan jumlah paket dipindahkan;
        kode kesalahan: -1 (kurir tidak ditemukan), -2 (kurir sama),
        -3 (wilayah berbeda), 0 (kurir asal tidak memiliki paket) */

address cariKurirBeratTerbesar(listinduk L);
/* I.S. L terdefinisi
   F.S. mengembalikan address kurir dengan total berat paket terbesar,
        atau nullptr jika list kurir kosong */

void tampilKurirBeratTerbesar(listinduk L);
/* I.S. L mungkin kosong
   F.S. menampilkan semua kurir dengan total berat paket terbesar beserta total berat
        masing-masing; kurir tanpa paket tidak ditampilkan */

// Operasi Sinkronisasi Pelacakan Paket pada BST
void updateStatusBST(adrBST root, string noResi, string statusBaru);
/* I.S. root, noResi, dan statusBaru terdefinisi
   F.S. jika node dengan key noResi ditemukan pada BST, field status diperbarui menjadi statusBaru */

void updateKurirBST(adrBST root, string idKurirLama, string idKurirBaru);
/* I.S. root, idKurirLama, dan idKurirBaru terdefinisi
   F.S. seluruh node paket aktif (status != "diterima") pada BST yang memiliki
        idKurir == idKurirLama diperbarui menjadi idKurirBaru */

// Subprogram Integrasi MLL & BST
bool kurirDipakaiPaketAktifBST(adrBST root, string idKurir);
/* I.S. root dan idKurir terdefinisi
   F.S. mengembalikan true jika ada node BST berstatus selain "diterima" yang
        mencatat idKurir sebagai kurirnya, false jika tidak ada */

void hapusSemuaPaketKurirDiBST(listanak Lanak, adrBST &root);
/* I.S. Lanak dan root terdefinisi
   F.S. seluruh node pada BST yang nomor resinya berada dalam Lanak dihapus dari BST */

void lacakPaketViaBST(listinduk L, adrBST root, string noResi);
/* I.S. L, root, dan noResi terdefinisi
   F.S. menampilkan hasil pelacakan paket berdasarkan noResi melalui BST
        beserta informasi kurir yang membawanya */

#endif // DISTRIBUSI_H_INCLUDED
