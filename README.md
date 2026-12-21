# Peminjaman Perpustakaan Digital (MLL-02)

Tugas Besar Struktur Data, Topik 11. Anggota disimpan di list parent dan buku di list child. Peminjaman punya list relasi sendiri yang isinya cuma pointer ke anggota dan buku, ditambah tanggal pinjam dan tanggal kembali. Katalog buku juga disimpan di BST dengan key `kodeBuku`, dan tiap node menyimpan alamat elemen bukunya di list child.

## Kompilasi

```
g++ mll_perpustakaan.cpp main.cpp -o app
./app
```

`mll_perpustakaan.h` berisi struct, konstanta dan prototipe. `mll_perpustakaan.cpp` berisi implementasinya, dan `main.cpp` berisi data awal dan menu. Semua fungsi di template masih kosong. Fungsi yang punya nilai balik untuk sementara mengembalikan `nullptr`, `0` atau `-1` supaya bisa dikompilasi, jadi ganti waktu diisi.

## Aturan yang dicek waktu COTS

- Anggota dan Relasi pakai insertFirst, Buku pakai insertLast.
- Tidak boleh `break` atau `return` di dalam loop. Pakai flag, misalnya `while (P != nullptr && !found)`, lalu `return` setelah loop selesai.
- Tidak boleh ada variabel global, semua lewat parameter.
- List cuma punya `first`. Jangan tambah `last`, jadi insertLast harus jalan dulu sampai elemen terakhir.
- Library yang boleh cuma untuk I/O, string, boolean dan random.
- Setiap subprogram wajib punya komentar I.S. dan F.S. Template ini sengaja dibuat tanpa komentar, jadi tulis I.S./F.S. sendiri di fungsi yang kalian kerjakan.

Lama pinjam 7 hari (`LAMA_PINJAM`) dan denda Rp1.000 per hari (`DENDA_PER_HARI`). Mahasiswa boleh pinjam 3 buku sekaligus, dosen 5. Tanggal disimpan sebagai nomor hari, jadi hari telat tinggal `tglDikembalikan - tglKembali`.

## Wina

Wina pegang list anggota, laporan anggota yang terlambat, dan perpanjangan pinjaman.

| Fungsi | Isinya |
|---|---|
| `createListAnggota` | `L.first = nullptr` |
| `alokasiAnggota` | `new ElmAnggota`, isi `info`, `next = nullptr`, kembalikan alamatnya |
| `insertFirstAnggota` | `P->next = L.first`, lalu `L.first = P` |
| `findAnggota` | telusuri list sampai `idAnggota` cocok, `nullptr` kalau tidak ketemu |
| `deleteAnggota` | hapus dulu semua pinjaman anggota itu di `LR` pakai `deleteRelasi`, baru lepas elemennya dari list dan simpan di `P`. Kalau id tidak ada, `P = nullptr` |
| `printAllAnggota` | tampilkan id, nama dan jenis semua anggota |
| `printAnggotaBesertaBuku` | tiap anggota ditampilkan bersama judul buku yang sedang dia pinjam (cari di `LR` relasi yang `toAnggota`-nya anggota itu) |
| `showAnggotaTerlambat` | fitur 3. Tampilkan anggota yang punya pinjaman dengan `tglKembali < tglHariIni`, lengkap dengan bukunya dan sudah telat berapa hari |
| `perpanjangPinjaman` | opsional. Cari pinjamannya dengan `findRelasi`. Kalau `sudahDiperpanjang` masih `false`, tambah `tglKembali` dengan `LAMA_PINJAM` lalu set jadi `true`. Kalau sudah pernah diperpanjang, tolak |

Pinjaman anggota yang dihapus lewat `deleteAnggota` harus ikut hilang. Kalau tidak, relasinya masih menunjuk ke memori yang sudah di-`delete`.

## Rafi

Rafi pegang list buku, semua fungsi BST, buku terpopuler, dan rekomendasi penulis. Bagian ini paling banyak fungsinya, tapi kebanyakan fungsi BST-nya pendek dan rekursif.

| Fungsi | Isinya |
|---|---|
| `createListBuku` | `L.first = nullptr` |
| `alokasiBuku` | `new ElmBuku`, isi `info`, `next = nullptr` |
| `insertLastBuku` | kalau list kosong `L.first = P`, kalau tidak jalan sampai elemen terakhir lalu sambung ke `P` |
| `deleteBuku` | hapus semua pinjaman buku itu di `LR`, hapus node-nya di BST dengan `deleteNodeBST`, baru lepas elemennya dari list dan simpan di `P` |
| `printAllBuku` | tampilkan kode, judul, penulis, jumlah eksemplar dan total dipinjam |
| `showBukuTerpopuler` | fitur 4. Cari `totalDipinjam` paling besar lalu tampilkan bukunya. Kalau ada yang nilainya sama, tampilkan semuanya |
| `rekomendasiPenulis` | opsional. Tampilkan buku lain dengan `penulis` yang sama dengan `B` |
| `alokasiNode` | `new NodeBST`, isi `kodeBuku` dan `buku` dari `B`, `left` dan `right` diisi `nullptr` |
| `insertBST` | kode lebih kecil masuk kiri, lebih besar masuk kanan. Kode yang sama tidak dimasukkan |
| `searchBST` | turun kiri atau kanan sampai kodenya ketemu atau sampai `nullptr` |
| `deleteNodeBST` | ada tiga kasus. Kalau daun, hapus langsung. Kalau anaknya satu, anak itu naik. Kalau anaknya dua, ambil node terkecil di subtree kanan (`minBST(root->right)`), salin isinya ke node yang dihapus, lalu hapus node terkecil itu |
| `inorderBST` | kiri, root, kanan. Hasilnya katalog urut kode buku |
| `preorderBST` | root, kiri, kanan |
| `postorderBST` | kiri, kanan, root |
| `minBST` / `maxBST` | turun terus ke kiri atau ke kanan |
| `tinggiBST` | 0 kalau kosong, kalau tidak `1 + max(tinggi kiri, tinggi kanan)` |
| `countNodeBST` | 0 kalau kosong, kalau tidak `1 + kiri + kanan` |

Di `deleteBuku`, node BST-nya wajib ikut dihapus, karena `pinjamBuku` mencari buku lewat BST. Kalau node itu ketinggalan, pencarian bisa mengembalikan alamat buku yang sudah tidak ada.

## Bintang

Bintang pegang list relasi, fitur pinjam dan kembalikan, dan `main.cpp`. Fungsi yang lain banyak dipanggil dari bagian ini, jadi merge ke main sebaiknya setelah bagian Wina dan Rafi jalan.

| Fungsi | Isinya |
|---|---|
| `createListRelasi` | `L.first = nullptr` |
| `alokasiRelasi` | isi `toAnggota`, `toBuku`, `tglPinjam`, `tglKembali = tglPinjam + LAMA_PINJAM`, `sudahDiperpanjang = false` |
| `insertFirstRelasi` | `P->next = L.first`, lalu `L.first = P` |
| `deleteRelasi` | lepas `P` dari list lalu `delete P`. Fungsi ini juga dipakai Wina dan Rafi |
| `findRelasi` | cari pinjaman dengan id anggota dan kode buku tertentu. Ini juga dipakai untuk mengecek apakah anggota dan buku saling berelasi |
| `countPinjamanAnggota` | jumlah buku yang sedang dipinjam seorang anggota |
| `countPeminjamBuku` | jumlah anggota yang sedang meminjam suatu buku. Sisa eksemplar = `jumlahEksemplar - countPeminjamBuku` |
| `printBukuBesertaAnggota` | tiap buku ditampilkan bersama nama anggota yang sedang meminjamnya |
| `pinjamBuku` | fitur 1. Cek berurutan, berhenti di cek pertama yang gagal dan tampilkan alasannya:<br>1. anggotanya ada<br>2. bukunya ketemu di BST<br>3. eksemplarnya masih ada<br>4. kuota belum penuh (mahasiswa 3, dosen 5)<br>5. anggota itu belum sedang meminjam judul yang sama<br><br>Kalau semua lolos, buat relasi baru dengan `insertFirstRelasi` dan tambah `totalDipinjam` buku itu satu |
| `kembalikanBuku` | fitur 2. Cari pinjamannya, kalau tidak ada kembalikan -1. Kalau ada, hitung denda `(tglDikembalikan - tglKembali) * DENDA_PER_HARI` (0 kalau tidak telat), hapus relasinya, lalu kembalikan dendanya |
| `printAllRelasi` | tampilkan semua pinjaman: anggota, buku, tanggal pinjam, tanggal kembali, dan status perpanjangan |
| `isiDataAwal` | masukkan beberapa anggota (mahasiswa dan dosen) serta beberapa buku, dan masukkan setiap buku ke BST juga. Tambahkan beberapa pinjaman, minimal satu yang sudah lewat tanggal kembali supaya fitur 3 dan denda bisa didemokan |
| `tampilMenu` | daftar pilihan menu. Di `main`, tiap pilihan dipanggil pakai `switch`, dan `0` untuk keluar |

`totalDipinjam` tidak dikurangi waktu buku dikembalikan, karena dipakai Rafi untuk buku terpopuler.

Menu di `main` harus bisa menjalankan semua fungsi di atas, termasuk hapus anggota, hapus buku, traversal BST, min/max, tinggi dan jumlah node. Semua itu termasuk fungsionalitas umum yang dinilai.

## Cara kerja tim

Masing-masing kerja di branch sendiri dan cuma mengisi fungsi miliknya di `mll_perpustakaan.cpp`. Header jangan diubah kecuali sudah disepakati bersama, karena semua orang memakainya.

## Flowchart program

Alur lengkap program dari `main`. Tiap kotak pilihan menyebut fungsi yang dipanggil, jadi bisa dipakai untuk mengecek apakah semua fungsi sudah terhubung ke menu.

```mermaid
flowchart LR
    S([mulai]) --> C["createListAnggota, createListBuku,<br/>createListRelasi, root = nullptr"]
    C --> D["isiDataAwal:<br/>anggota, buku, BST, beberapa pinjaman"]
    D --> L{"pilihan != 0?"}
    L -- tidak --> E([selesai])
    L -- ya --> T["tampilMenu, input pilihan"]
    T --> W{"pilihan"}

    W -- 1 --> M1["tambah anggota:<br/>alokasiAnggota, insertFirstAnggota"]
    W -- 2 --> M2["tambah buku:<br/>alokasiBuku, insertLastBuku,<br/>alokasiNode, insertBST"]
    W -- 3 --> M3["pinjam buku:<br/>pinjamBuku"]
    W -- 4 --> M4["kembalikan buku:<br/>kembalikanBuku, tampilkan denda"]
    W -- 5 --> M5["perpanjang pinjaman:<br/>perpanjangPinjaman"]
    W -- 6 --> M6["hapus anggota:<br/>deleteAnggota"]
    W -- 7 --> M7["hapus buku:<br/>deleteBuku, deleteNodeBST"]
    W -- 8 --> M8["tampil data:<br/>printAllAnggota, printAllBuku, printAllRelasi"]
    W -- 9 --> M9["anggota beserta bukunya:<br/>printAnggotaBesertaBuku"]
    W -- 10 --> M10["buku beserta peminjamnya:<br/>printBukuBesertaAnggota"]
    W -- 11 --> M11["anggota terlambat:<br/>showAnggotaTerlambat"]
    W -- 12 --> M12["buku terpopuler:<br/>showBukuTerpopuler"]
    W -- 13 --> M13["rekomendasi penulis:<br/>searchBST, rekomendasiPenulis"]
    W -- 14 --> M14["katalog BST:<br/>inorder, preorder, postorder,<br/>minBST, maxBST, tinggiBST, countNodeBST"]
    W -- lainnya --> X["cetak: pilihan tidak ada"]

    M1 & M2 & M3 & M4 & M5 & M6 & M7 & M8 & M9 & M10 & M11 & M12 & M13 & M14 & X --> K(["kembali ke cek pilihan"])
    K --> L
```

Nomor menu di atas cuma contoh urutan. Boleh diubah, asal semua fungsi tetap bisa dipanggil dari menu.
