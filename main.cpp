#include "mll_perpustakaan.h"

void tambahBuku(ListBuku &LB, adrNode &root, InfoBuku x) {
    adrBuku B = alokasiBuku(x);
    insertLastBuku(LB, B);
    insertBST(root, alokasiNode(B));
}

void isiDataAwal(ListAnggota &LA, ListBuku &LB, adrNode &root, ListRelasi &LR) {
    insertFirstAnggota(LA, alokasiAnggota({"A01", "Dimas_Pratama", "mahasiswa"}));
    insertFirstAnggota(LA, alokasiAnggota({"A02", "Salsa_Nabila", "mahasiswa"}));
    insertFirstAnggota(LA, alokasiAnggota({"A03", "Yoga_Saputra", "mahasiswa"}));
    insertFirstAnggota(LA, alokasiAnggota({"A04", "Ratna_Dewi", "dosen"}));
    insertFirstAnggota(LA, alokasiAnggota({"A05", "Hendra_Wijaya", "dosen"}));

    tambahBuku(LB, root, {"B04", "Bumi_Manusia", "Pramoedya_Ananta_Toer", 2, 0});
    tambahBuku(LB, root, {"B02", "Sang_Pemimpi", "Andrea_Hirata", 2, 0});
    tambahBuku(LB, root, {"B06", "Algoritma_dan_Pemrograman", "Rinaldi_Munir", 3, 0});
    tambahBuku(LB, root, {"B01", "Laskar_Pelangi", "Andrea_Hirata", 3, 0});
    tambahBuku(LB, root, {"B03", "Anak_Semua_Bangsa", "Pramoedya_Ananta_Toer", 1, 0});
    tambahBuku(LB, root, {"B05", "Matematika_Diskrit", "Rinaldi_Munir", 1, 0});
    tambahBuku(LB, root, {"B07", "Basis_Data", "Fathansyah", 2, 0});

    pinjamBuku(LA, root, LR, "A01", "B01", 1);
    pinjamBuku(LA, root, LR, "A04", "B05", 3);
    pinjamBuku(LA, root, LR, "A01", "B04", 10);
    pinjamBuku(LA, root, LR, "A01", "B06", 12);
    pinjamBuku(LA, root, LR, "A02", "B01", 13);
}

void tampilMenu() {
    cout << "\nPERPUSTAKAAN DIGITAL\n"
         << " 1. Tambah anggota\n"
         << " 2. Tambah buku\n"
         << " 3. Pinjam buku\n"
         << " 4. Kembalikan buku\n"
         << " 5. Perpanjang pinjaman\n"
         << " 6. Hapus anggota\n"
         << " 7. Hapus buku\n"
         << " 8. Tampilkan semua data\n"
         << " 9. Anggota beserta buku yang dipinjam\n"
         << "10. Buku beserta peminjamnya\n"
         << "11. Anggota yang terlambat\n"
         << "12. Buku terpopuler\n"
         << "13. Rekomendasi buku dari penulis yang sama\n"
         << "14. Katalog BST\n"
         << " 0. Keluar\n";
}

int main() {
    ListAnggota LA;
    ListBuku LB;
    ListRelasi LR;
    adrNode root = nullptr;

    createListAnggota(LA);
    createListBuku(LB);
    createListRelasi(LR);
    isiDataAwal(LA, LB, root, LR);

    int pilihan = -1;
    while (pilihan != 0) {
        string idAnggota, kodeBuku;
        int tgl;

        tampilMenu();
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
            InfoAnggota x;
            cout << "Id anggota: ";
            cin >> x.idAnggota;
            cout << "Nama: ";
            getline(cin >> ws, x.nama);
            cout << "Jenis (mahasiswa/dosen): ";
            cin >> x.jenisAnggota;
            if (findAnggota(LA, x.idAnggota) != nullptr) {
                cout << "Id " << x.idAnggota << " sudah dipakai.\n";
            } else if (x.jenisAnggota != "mahasiswa" && x.jenisAnggota != "dosen") {
                cout << "Jenis anggota harus mahasiswa atau dosen.\n";
            } else {
                insertFirstAnggota(LA, alokasiAnggota(x));
                cout << x.nama << " terdaftar sebagai " << x.jenisAnggota << ".\n";
            }
        } else if (pilihan == 2) {
            InfoBuku x;
            cout << "Kode buku: ";
            cin >> x.kodeBuku;
            cout << "Judul: ";
            getline(cin >> ws, x.judul);
            cout << "Penulis: ";
            getline(cin >> ws, x.penulis);
            cout << "Jumlah eksemplar: ";
            cin >> x.jumlahEksemplar;
            x.totalDipinjam = 0;
            if (searchBST(root, x.kodeBuku) != nullptr) {
                cout << "Kode " << x.kodeBuku << " sudah dipakai.\n";
            } else if (x.jumlahEksemplar < 1) {
                cout << "Jumlah eksemplar minimal 1.\n";
            } else {
                tambahBuku(LB, root, x);
                cout << x.judul << " masuk ke katalog.\n";
            }
        } else if (pilihan == 3) {
            cout << "Id anggota: ";
            cin >> idAnggota;
            cout << "Kode buku: ";
            cin >> kodeBuku;
            cout << "Tanggal pinjam (hari ke-): ";
            cin >> tgl;
            pinjamBuku(LA, root, LR, idAnggota, kodeBuku, tgl);
        } else if (pilihan == 4) {
            cout << "Id anggota: ";
            cin >> idAnggota;
            cout << "Kode buku: ";
            cin >> kodeBuku;
            cout << "Tanggal dikembalikan (hari ke-): ";
            cin >> tgl;
            int denda = kembalikanBuku(LR, idAnggota, kodeBuku, tgl);
            if (denda == -1) {
                cout << idAnggota << " tidak sedang meminjam " << kodeBuku << ".\n";
            } else {
                cout << "Buku dikembalikan. Denda: Rp" << denda << '\n';
            }
        } else if (pilihan == 5) {
            cout << "Id anggota: ";
            cin >> idAnggota;
            cout << "Kode buku: ";
            cin >> kodeBuku;
            perpanjangPinjaman(LR, idAnggota, kodeBuku);
        } else if (pilihan == 6) {
            adrAnggota A = nullptr;
            cout << "Id anggota: ";
            cin >> idAnggota;
            deleteAnggota(LA, LR, idAnggota, A);
            if (A == nullptr) {
                cout << "Anggota " << idAnggota << " tidak ditemukan.\n";
            } else {
                cout << A->info.nama << " dihapus beserta pinjamannya.\n";
                delete A;
            }
        } else if (pilihan == 7) {
            adrBuku B = nullptr;
            cout << "Kode buku: ";
            cin >> kodeBuku;
            deleteBuku(LB, LR, root, kodeBuku, B);
            if (B == nullptr) {
                cout << "Buku " << kodeBuku << " tidak ditemukan.\n";
            } else {
                cout << B->info.judul << " dihapus beserta pinjamannya.\n";
                delete B;
            }
        } else if (pilihan == 8) {
            cout << "\nAnggota\n";
            printAllAnggota(LA);
            cout << "\nBuku\n";
            printAllBuku(LB);
            cout << "\nPinjaman\n";
            printAllRelasi(LR);
        } else if (pilihan == 9) {
            printAnggotaBesertaBuku(LA, LR);
        } else if (pilihan == 10) {
            printBukuBesertaAnggota(LB, LR);
        } else if (pilihan == 11) {
            cout << "Hari ini hari ke-: ";
            cin >> tgl;
            showAnggotaTerlambat(LA, LR, tgl);
        } else if (pilihan == 12) {
            showBukuTerpopuler(LB);
        } else if (pilihan == 13) {
            cout << "Kode buku: ";
            cin >> kodeBuku;
            adrNode N = searchBST(root, kodeBuku);
            if (N == nullptr) {
                cout << "Buku " << kodeBuku << " tidak ditemukan.\n";
            } else {
                rekomendasiPenulis(LB, N->buku);
            }
        } else if (pilihan == 14) {
            if (root == nullptr) {
                cout << "Katalog masih kosong.\n";
            } else {
                cout << "Inorder:\n";
                inorderBST(root);
                cout << "\nPreorder:\n";
                preorderBST(root);
                cout << "\nPostorder:\n";
                postorderBST(root);
                cout << "\nKode terkecil: " << minBST(root)->kodeBuku
                     << "\nKode terbesar: " << maxBST(root)->kodeBuku
                     << "\nTinggi: " << tinggiBST(root)
                     << "\nJumlah node: " << countNodeBST(root) << '\n';
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak ada.\n";
        }
    }

    return 0;
}
