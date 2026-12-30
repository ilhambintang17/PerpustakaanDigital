#include "mll_perpustakaan.h"

void createListAnggota(ListAnggota &L) {
}

adrAnggota alokasiAnggota(InfoAnggota x) {
    return nullptr;
}

void insertFirstAnggota(ListAnggota &L, adrAnggota P) {
}

adrAnggota findAnggota(ListAnggota L, string idAnggota) {
    return nullptr;
}

void deleteAnggota(ListAnggota &L, ListRelasi &LR, string idAnggota, adrAnggota &P) {
}

void printAllAnggota(ListAnggota L) {
}

void printAnggotaBesertaBuku(ListAnggota LA, ListRelasi LR) {
}

void showAnggotaTerlambat(ListAnggota LA, ListRelasi LR, int tglHariIni) {
}

void perpanjangPinjaman(ListRelasi &LR, string idAnggota, string kodeBuku) {
}

void createListBuku(ListBuku &L) {
}

adrBuku alokasiBuku(InfoBuku x) {
    return nullptr;
}

void insertLastBuku(ListBuku &L, adrBuku P) {
}

void deleteBuku(ListBuku &L, ListRelasi &LR, adrNode &root, string kodeBuku, adrBuku &P) {
}

void printAllBuku(ListBuku L) {
}

void showBukuTerpopuler(ListBuku L) {
}

void rekomendasiPenulis(ListBuku L, adrBuku B) {
}

adrNode alokasiNode(adrBuku B) {
    return nullptr;
}

void insertBST(adrNode &root, adrNode P) {
}

adrNode searchBST(adrNode root, string kodeBuku) {
    return nullptr;
}

void deleteNodeBST(adrNode &root, string kodeBuku) {
}

void inorderBST(adrNode root) {
}

void preorderBST(adrNode root) {
}

void postorderBST(adrNode root) {
}

adrNode minBST(adrNode root) {
    return nullptr;
}

adrNode maxBST(adrNode root) {
    return nullptr;
}

int tinggiBST(adrNode root) {
    return 0;
}

int countNodeBST(adrNode root) {
    return 0;
}

void createListRelasi(ListRelasi &L) {
    L.first = nullptr;
}

adrRelasi alokasiRelasi(adrAnggota A, adrBuku B, int tglPinjam) {
    adrRelasi P = new ElmRelasi;
    P->toAnggota = A;
    P->toBuku = B;
    P->tglPinjam = tglPinjam;
    P->tglKembali = tglPinjam + LAMA_PINJAM;
    P->sudahDiperpanjang = false;
    P->next = nullptr;
    return P;
}

void insertFirstRelasi(ListRelasi &L, adrRelasi P) {
    P->next = L.first;
    L.first = P;
}

void deleteRelasi(ListRelasi &L, adrRelasi P) {
    if (P == L.first) {
        L.first = P->next;
    } else {
        adrRelasi prec = L.first;
        while (prec->next != P) {
            prec = prec->next;
        }
        prec->next = P->next;
    }
    delete P;
}

adrRelasi findRelasi(ListRelasi L, string idAnggota, string kodeBuku) {
    adrRelasi P = L.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->toAnggota->info.idAnggota == idAnggota && P->toBuku->info.kodeBuku == kodeBuku) {
            found = true;
        } else {
            P = P->next;
        }
    }
    return P;
}

int countPinjamanAnggota(ListRelasi L, adrAnggota A) {
    int jumlah = 0;
    adrRelasi P = L.first;
    while (P != nullptr) {
        if (P->toAnggota == A) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

int countPeminjamBuku(ListRelasi L, adrBuku B) {
    int jumlah = 0;
    adrRelasi P = L.first;
    while (P != nullptr) {
        if (P->toBuku == B) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

void printBukuBesertaAnggota(ListBuku LB, ListRelasi LR) {
    if (LB.first == nullptr) {
        cout << "Belum ada buku.\n";
    }
    adrBuku B = LB.first;
    while (B != nullptr) {
        cout << B->info.kodeBuku << " - " << B->info.judul << '\n';
        if (countPeminjamBuku(LR, B) == 0) {
            cout << "    (tidak sedang dipinjam)\n";
        }
        adrRelasi P = LR.first;
        while (P != nullptr) {
            if (P->toBuku == B) {
                cout << "    " << P->toAnggota->info.nama << '\n';
            }
            P = P->next;
        }
        B = B->next;
    }
}

void pinjamBuku(ListAnggota LA, adrNode root, ListRelasi &LR,
                string idAnggota, string kodeBuku, int tglPinjam) {
    adrAnggota A = findAnggota(LA, idAnggota);
    adrNode N = searchBST(root, kodeBuku);

    int kuota = KUOTA_MAHASISWA;
    if (A != nullptr && A->info.jenisAnggota == "dosen") {
        kuota = KUOTA_DOSEN;
    }

    if (A == nullptr) {
        cout << "Anggota " << idAnggota << " tidak ditemukan.\n";
    } else if (N == nullptr) {
        cout << "Buku " << kodeBuku << " tidak ditemukan.\n";
    } else if (countPeminjamBuku(LR, N->buku) >= N->buku->info.jumlahEksemplar) {
        cout << "Eksemplar " << N->buku->info.judul << " sedang habis dipinjam.\n";
    } else if (countPinjamanAnggota(LR, A) >= kuota) {
        cout << A->info.nama << " sudah meminjam " << kuota << " buku, kuotanya penuh.\n";
    } else if (findRelasi(LR, idAnggota, kodeBuku) != nullptr) {
        cout << A->info.nama << " masih meminjam " << N->buku->info.judul << ".\n";
    } else {
        adrRelasi P = alokasiRelasi(A, N->buku, tglPinjam);
        insertFirstRelasi(LR, P);
        N->buku->info.totalDipinjam++;
        cout << A->info.nama << " meminjam " << N->buku->info.judul
             << ", kembali paling lambat hari ke-" << P->tglKembali << ".\n";
    }
}

int kembalikanBuku(ListRelasi &LR, string idAnggota, string kodeBuku, int tglDikembalikan) {
    int denda = -1;
    adrRelasi P = findRelasi(LR, idAnggota, kodeBuku);
    if (P != nullptr) {
        denda = 0;
        if (tglDikembalikan > P->tglKembali) {
            denda = (tglDikembalikan - P->tglKembali) * DENDA_PER_HARI;
        }
        deleteRelasi(LR, P);
    }
    return denda;
}

void printAllRelasi(ListRelasi L) {
    if (L.first == nullptr) {
        cout << "Belum ada pinjaman.\n";
    }
    adrRelasi P = L.first;
    while (P != nullptr) {
        cout << P->toAnggota->info.nama << " - " << P->toBuku->info.judul
             << " | pinjam hari ke-" << P->tglPinjam
             << " | kembali hari ke-" << P->tglKembali;
        if (P->sudahDiperpanjang) {
            cout << " | sudah diperpanjang\n";
        } else {
            cout << " | belum diperpanjang\n";
        }
        P = P->next;
    }
}
