#include "MLL.h"

// Pengecekan apakah list kosong
bool ListEmpty(listinduk L) {
    /* I.S. L terdefinisi
       F.S. mengembalikan true jika list induk kosong, false jika tidak */
    return (L.first == nullptr);
}

bool ListEmptyAnak(listanak L) {
    /* I.S. L terdefinisi
       F.S. mengembalikan true jika list anak kosong, false jika tidak */
    return (L.first == nullptr);
}

// Pembuatan list kosong
void CreateList(listinduk &L) {
    /* I.S. sembarang
       F.S. terbentuk list induk kosong */
    L.first = nullptr;
    L.last = nullptr;
}

void CreateListAnak(listanak &L) {
    /* I.S. sembarang
       F.S. terbentuk list anak kosong */
    L.first = nullptr;
    L.last = nullptr;
}

// Manajemen memori
address alokasi(infotypeinduk X) {
    /* I.S. X terdefinisi
       F.S. mengembalikan address elemen induk baru dengan info X dan lanak kosong */
    address P = new elemen_list_induk;
    P->info = X;
    CreateListAnak(P->lanak);
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

address_anak alokasiAnak(infotypeanak X) {
    /* I.S. X terdefinisi
       F.S. mengembalikan address_anak elemen anak baru dengan info X */
    address_anak P = new elemen_list_anak;
    P->info = X;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void dealokasi(address P) {
    /* I.S. P terdefinisi
       F.S. memori yang digunakan P dikembalikan ke sistem */
    delete P;
}

void dealokasiAnak(address_anak P) {
    /* I.S. P terdefinisi
       F.S. memori yang digunakan P dikembalikan ke sistem */
    delete P;
}

// Pencarian elemen list dasar
address findElm(listinduk L, infotypeinduk X) {
    /* I.S. L dan X terdefinisi
       F.S. mengembalikan address elemen induk dengan id == X.id atau nullptr */
    address P = L.first;
    while (P != nullptr && P->info.id != X.id) {
        P = P->next;
    }
    return P;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    /* I.S. Lanak dan X terdefinisi
       F.S. mengembalikan address_anak elemen anak dengan noResi == X.noResi atau nullptr */
    address_anak P = Lanak.first;
    while (P != nullptr && P->info.noResi != X.noResi) {
        P = P->next;
    }
    return P;
}

bool fFindElm(listinduk L, address P) {
    /* I.S. L dan P terdefinisi
       F.S. mengembalikan true jika P ada pada list induk L, false jika tidak */
    address Q = L.first;
    while (Q != nullptr && Q != P) {
        Q = Q->next;
    }
    return (Q == P && P != nullptr);
}

bool fFindElmanak(listanak Lanak, address_anak P) {
    /* I.S. Lanak dan P terdefinisi
       F.S. mengembalikan true jika P ada pada list anak Lanak, false jika tidak */
    address_anak Q = Lanak.first;
    while (Q != nullptr && Q != P) {
        Q = Q->next;
    }
    return (Q == P && P != nullptr);
}

address findBefore(listinduk L, address P) {
    /* I.S. L dan P terdefinisi
       F.S. mengembalikan address sebelum P pada list induk L, atau nullptr */
    address Prec = nullptr;
    if (!ListEmpty(L) && P != nullptr && P != L.first) {
        address Q = L.first;
        while (Q != nullptr && Q->next != P) {
            Q = Q->next;
        }
        Prec = Q;
    }
    return Prec;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    /* I.S. Lanak, X, dan P terdefinisi (X mengikuti prototipe Modul 10)
       F.S. mengembalikan address_anak sebelum P pada list anak Lanak, atau nullptr */
    address_anak Prec = nullptr;
    if (!ListEmptyAnak(Lanak) && P != nullptr && P != Lanak.first) {
        address_anak Q = Lanak.first;
        while (Q != nullptr && Q->next != P) {
            Q = Q->next;
        }
        Prec = Q;
    }
    return Prec;
}

// Penambahan elemen list dasar
void insertFirst(listinduk &L, address P) {
    /* I.S. L mungkin kosong, P sudah dialokasikan
       F.S. P ditempatkan pada awal list induk L */
    if (P != nullptr) {
        if (ListEmpty(L)) {
            L.first = P;
            L.last = P;
            P->next = nullptr;
            P->prev = nullptr;
        } else {
            P->next = L.first;
            P->prev = nullptr;
            L.first->prev = P;
            L.first = P;
        }
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    /* I.S. L tidak kosong, P sudah dialokasikan, Prec elemen L
       F.S. P ditempatkan sesudah Prec pada list induk L */
    if (P != nullptr && Prec != nullptr) {
        if (Prec == L.last) {
            insertLast(L, P);
        } else {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLast(listinduk &L, address P) {
    /* I.S. L mungkin kosong, P sudah dialokasikan
       F.S. P ditempatkan pada akhir list induk L */
    if (P != nullptr) {
        if (ListEmpty(L)) {
            L.first = P;
            L.last = P;
            P->next = nullptr;
            P->prev = nullptr;
        } else {
            P->prev = L.last;
            P->next = nullptr;
            L.last->next = P;
            L.last = P;
        }
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    /* I.S. L mungkin kosong, P sudah dialokasikan
       F.S. P ditempatkan pada awal list anak L */
    if (P != nullptr) {
        if (ListEmptyAnak(L)) {
            L.first = P;
            L.last = P;
            P->next = nullptr;
            P->prev = nullptr;
        } else {
            P->next = L.first;
            P->prev = nullptr;
            L.first->prev = P;
            L.first = P;
        }
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    /* I.S. L tidak kosong, P sudah dialokasikan, Prec elemen L
       F.S. P ditempatkan sesudah Prec pada list anak L */
    if (P != nullptr && Prec != nullptr) {
        if (Prec == L.last) {
            insertLastAnak(L, P);
        } else {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    /* I.S. L mungkin kosong, P sudah dialokasikan
       F.S. P ditempatkan pada akhir list anak L */
    if (P != nullptr) {
        if (ListEmptyAnak(L)) {
            L.first = P;
            L.last = P;
            P->next = nullptr;
            P->prev = nullptr;
        } else {
            P->prev = L.last;
            P->next = nullptr;
            L.last->next = P;
            L.last = P;
        }
    }
}

// Penghapusan elemen list dasar
void delFirst(listinduk &L, address &P) {
    /* I.S. L tidak kosong
       F.S. elemen pertama dilepas dari list induk L dan disimpan di P */
    if (!ListEmpty(L)) {
        P = L.first;
        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.first = L.first->next;
            L.first->prev = nullptr;
            P->next = nullptr;
        }
        P->prev = nullptr;
    } else {
        P = nullptr;
    }
}

void delLast(listinduk &L, address &P) {
    /* I.S. L tidak kosong
       F.S. elemen terakhir dilepas dari list induk L dan disimpan di P */
    if (!ListEmpty(L)) {
        P = L.last;
        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.last = L.last->prev;
            L.last->next = nullptr;
            P->prev = nullptr;
        }
        P->next = nullptr;
    } else {
        P = nullptr;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    /* I.S. L tidak kosong, Prec elemen list yang memiliki elemen sesudahnya
       F.S. Prec->next dilepas dari list induk L dan disimpan di P */
    if (!ListEmpty(L) && Prec != nullptr && Prec->next != nullptr) {
        if (Prec->next == L.last) {
            delLast(L, P);
        } else {
            P = Prec->next;
            Prec->next = P->next;
            P->next->prev = Prec;
            P->next = nullptr;
            P->prev = nullptr;
        }
    } else {
        P = nullptr;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    /* I.S. L terdefinisi, X.id adalah kunci kurir yang akan dihapus
       F.S. jika ditemukan, seluruh elemen anak dan elemen induk dihapus dan didealokasi */
    address P = findElm(L, X);
    if (P != nullptr) {
        address hapus = nullptr;
        address_anak C = nullptr;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, C);
            dealokasiAnak(C);
        }
        if (P == L.first) {
            delFirst(L, hapus);
        } else if (P == L.last) {
            delLast(L, hapus);
        } else {
            delAfter(L, hapus, P->prev);
        }
        if (hapus != nullptr) {
            dealokasi(hapus);
        }
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    /* I.S. L tidak kosong
       F.S. elemen pertama dilepas dari list anak L dan disimpan di P */
    if (!ListEmptyAnak(L)) {
        P = L.first;
        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.first = L.first->next;
            L.first->prev = nullptr;
            P->next = nullptr;
        }
        P->prev = nullptr;
    } else {
        P = nullptr;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    /* I.S. L tidak kosong
       F.S. elemen terakhir dilepas dari list anak L dan disimpan di P */
    if (!ListEmptyAnak(L)) {
        P = L.last;
        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.last = L.last->prev;
            L.last->next = nullptr;
            P->prev = nullptr;
        }
        P->next = nullptr;
    } else {
        P = nullptr;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    /* I.S. L tidak kosong, Prec elemen list anak yang memiliki elemen sesudahnya
       F.S. Prec->next dilepas dari list anak L dan disimpan di P */
    if (!ListEmptyAnak(L) && Prec != nullptr && Prec->next != nullptr) {
        if (Prec->next == L.last) {
            delLastAnak(L, P);
        } else {
            P = Prec->next;
            Prec->next = P->next;
            P->next->prev = Prec;
            P->next = nullptr;
            P->prev = nullptr;
        }
    } else {
        P = nullptr;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    /* I.S. L terdefinisi, X.noResi adalah kunci paket yang akan dihapus
       F.S. jika ditemukan, elemen anak dihapus dan didealokasi */
    address_anak P = findElm(L, X);
    if (P != nullptr) {
        address_anak hapus = nullptr;
        if (P == L.first) {
            delFirstAnak(L, hapus);
        } else if (P == L.last) {
            delLastAnak(L, hapus);
        } else {
            delAfterAnak(L, hapus, P->prev);
        }
        if (hapus != nullptr) {
            dealokasiAnak(hapus);
        }
    }
}

// Proses semua elemen list dasar
void printInfo(listinduk L) {
    /* I.S. L mungkin kosong
       F.S. menampilkan seluruh data parent (kurir) beserta child (paket) miliknya */
    if (ListEmpty(L)) {
        cout << "Daftar kurir masih kosong." << endl;
    } else {
        address P = L.first;
        int nomor = 1;
        while (P != nullptr) {
            cout << nomor << ". [Kurir] ID: " << P->info.id
                 << " | Nama: " << P->info.nama
                 << " | Wilayah: " << P->info.wilayah << endl;
            printInfoAnak(P->lanak);
            P = P->next;
            nomor++;
        }
    }
}

int nbList(listinduk L) {
    /* I.S. L terdefinisi
       F.S. mengembalikan jumlah elemen induk pada L */
    int jumlah = 0;
    address P = L.first;
    while (P != nullptr) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printInfoAnak(listanak Lanak) {
    /* I.S. Lanak mungkin kosong
       F.S. menampilkan seluruh data child (paket) pada list anak Lanak */
    if (ListEmptyAnak(Lanak)) {
        cout << "   (Belum ada paket yang ditugaskan)" << endl;
    } else {
        address_anak C = Lanak.first;
        while (C != nullptr) {
            cout << "   -> [Paket] Resi: " << C->info.noResi
                 << " | Penerima: " << C->info.penerima
                 << " | Alamat: " << C->info.alamat
                 << " | Berat: " << C->info.berat << " kg"
                 << " | Status: " << C->info.status << endl;
            C = C->next;
        }
    }
}

int nbListAnak(listanak Lanak) {
    /* I.S. Lanak terdefinisi
       F.S. mengembalikan jumlah elemen anak pada Lanak */
    int jumlah = 0;
    address_anak C = Lanak.first;
    while (C != nullptr) {
        jumlah++;
        C = C->next;
    }
    return jumlah;
}

// Proses terhadap keseluruhan list
void delAll(listinduk &L) {
    /* I.S. L terdefinisi
       F.S. seluruh elemen induk dan seluruh elemen anaknya dihapus dan didealokasi */
    address P = nullptr;
    address_anak C = nullptr;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, C);
            dealokasiAnak(C);
        }
        dealokasi(P);
    }
}
