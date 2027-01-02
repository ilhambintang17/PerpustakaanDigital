#include "mll_perpustakaan.h"

void createListAnggota(ListAnggota &L) {
    L.first = nullptr;
}

adrAnggota alokasiAnggota(InfoAnggota x) {
    adrAnggota P = new ElmAnggota;
    P->info = x;
    P->next = nullptr;
    return P;
}

void insertFirstAnggota(ListAnggota &L, adrAnggota P) {
    if (P != nullptr){
        P->next = L.first;
        L.first = P;
    }
}

adrAnggota findAnggota(ListAnggota L, string idAnggota) {
    adrAnggota P = L.first;
    adrAnggota hasil = nullptr;
    bool ketemu = false;
    while ( P!=nullptr && !ketemu){
        if (P->info.idAnggota == idAnggota){
            hasil = P;
            ketemu = true;
        }else{
            P = P->next;
        }
    }
    return hasil;
}

void deleteAnggota(ListAnggota &L, ListRelasi &LR, string idAnggota, adrAnggota &P) {
    adrAnggota Q = L.first;
    adrAnggota prev = nullptr; 
    bool ketemu  = false;
    P = nullptr;

    while (Q != nullptr && !ketemu){
        if (Q->info.idAnggota == idAnggota){
        ketemu = true;
        }else{
            prev = Q;
            Q = Q->next;
        }
    }
    if (ketemu){
        adrRelasi R = LR.first;
        adrRelasi targetRelasi = nullptr;
        bool adaRelasi = true;

        while (adaRelasi){
            R = LR.first;
            targetRelasi = nullptr;
            bool ketemuRelasi = false; 

            while (R != nullptr && !ketemuRelasi){
                if (R->toAnggota == Q){
                    targetRelasi = R;
                    ketemuRelasi = true;
                }else{
                    R = R->next;
                }
            }
            if(ketemuRelasi){
                deleteRelasi(LR, targetRelasi);
            }else{
                adaRelasi = false;
            }
        }
        if (prev == nullptr){
            L.first = Q->next;
        }else{
            prev->next = Q->next;
        }    
        Q->next = nullptr;
        P = Q;
    }
}

void printAllAnggota(ListAnggota L) {
    adrAnggota P = L.first;

    if (P == nullptr) {
        cout << "Belum ada data anggota." << endl;
    } else {
        while (P != nullptr) {
            cout << " ID: " << P->info.idAnggota
                 << " Nama: " << P->info.nama
                 << " Jenis: " << P->info.jenisAnggota << endl;
            P = P->next;
        }
    }
}

void printAnggotaBesertaBuku(ListAnggota LA, ListRelasi LR) {
    adrAnggota P = LA.first;

    if (P == nullptr) {
        cout << "Belum ada data anggota." << endl;
    } else {
        while (P != nullptr) {
            cout << "Anggota: " << P->info.nama
                 << " (" << P->info.idAnggota << ", " << P->info.jenisAnggota << ")" << endl;

            adrRelasi R = LR.first;
            bool adaPinjaman = false;

            while (R != nullptr) {
                if (R->toAnggota == P) {
                    if (R->toBuku != nullptr) {
                        cout << "  - " << R->toBuku->info.judul
                             << " (" << R->toBuku->info.kodeBuku << ")" << endl;
                    }
                    adaPinjaman = true;
                }
                R = R->next;
            }

            if (!adaPinjaman) {
                cout << "  - Tidak sedang meminjam buku." << endl;
            }

            P = P->next;
        }
    }
}

void showAnggotaTerlambat(ListAnggota LA, ListRelasi LR, int tglHariIni) {
    adrAnggota P = LA.first;
    bool adaTerlambat = false;

    if (P == nullptr) {
        cout << "Belum ada data anggota." << endl;
    } else {
        while (P != nullptr) {
            adrRelasi R = LR.first;
            bool headerSudahTampil = false;

            while (R != nullptr) {
                if (R->toAnggota == P && R->tglKembali < tglHariIni) {
                    if (!headerSudahTampil) {
                        cout << "Anggota terlambat: " << P->info.nama
                             << " (" << P->info.idAnggota << ", " << P->info.jenisAnggota << ")" << endl;
                        headerSudahTampil = true;
                        adaTerlambat = true;
                    }

                    int hariTelat = tglHariIni - R->tglKembali;
                    if (R->toBuku != nullptr) {
                        cout << "  - " << R->toBuku->info.judul
                             << " | Telat: " << hariTelat << " hari" << endl;
                    }
                }
                R = R->next;
            }
            P = P->next;
        }
        if (!adaTerlambat) {
            cout << "Tidak ada anggota yang terlambat mengembalikan buku." << endl;
        }
    }
}

void perpanjangPinjaman(ListRelasi &LR, string idAnggota, string kodeBuku) {
adrRelasi R = findRelasi(LR, idAnggota, kodeBuku);

    if (R == nullptr){
        cout << "Data peminjaman tidak ditemukan." << endl;
    }else if (R ->sudahDiperpanjang){
        cout << "perpanjangan ditolak: Pinjaman sudah diperpanjang sebelumnya." << endl;
    }else{
        R->tglKembali += LAMA_PINJAM;
        R->sudahDiperpanjang = true;
        cout << "Perpanjangan pinjaman berhasil. Tanggal pengembalian baru: " << R->tglKembali << endl;
    }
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
