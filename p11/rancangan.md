# Rancangan Top-Down: Perpustakaan Mini

Rancangan program Perpustakaan Mini dibuat sebelum program C++ dikerjakan. Program ini menggunakan metode Top-Down, yaitu membagi masalah utama menjadi beberapa fungsi yang lebih kecil agar program lebih mudah dibuat, dipahami, dan diperbaiki.

## 1. Masalah dan pengguna

Petugas perpustakaan membutuhkan program sederhana untuk mengelola buku. Program dapat menampilkan daftar buku, melayani peminjaman, menerima pengembalian buku, dan mencari judul buku.

Pengguna program adalah satu orang petugas perpustakaan yang menggunakan komputer melalui terminal. Program membantu petugas mengetahui buku yang tersedia dan buku yang sedang dipinjam.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu buku)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `judul[MAKS_BUKU]` | `string` | Nama atau judul buku | Tidak |
| `pengarang[MAKS_BUKU]` | `string` | Nama pengarang buku | Tidak |
| `tersedia[MAKS_BUKU]` | `bool` | Status ketersediaan buku | Ya, saat dipinjam atau dikembalikan |
| `jumlah_buku` | `int` | Banyaknya buku yang digunakan (5 dari daya tampung 10) | Tidak |

Keterangan:
- `true` berarti buku tersedia.
- `false` berarti buku sedang dipinjam.
- Indeks yang sama pada ketiga larik menunjukkan data dari satu buku yang sama.
- Kapasitas maksimum buku adalah 10.
- Data judul dan pengarang tidak berubah selama program berjalan, sedangkan status ketersediaan dapat berubah.

## 3. Bagan hierarki dan tabel fungsi

Bagan hierarki menunjukkan hubungan antara fungsi utama dan fungsi pembantu dalam program Perpustakaan Mini.

### A. Bagan hierarki

```text
main
|
|-- bacaBulat
|
|-- tampilkanBuku
|
|-- pinjamBuku
|   |
|   |-- tampilkanBuku
|   |-- bacaBulat
|
|-- kembalikanBuku
|   |
|   |-- tampilkanBuku
|   |-- bacaBulat
|
|-- cariJudul
    |
    |-- hurufKecil
```

### B. Tabel fungsi

| Nama Fungsi | Tingkat | Kegunaan |
|---|---|---|
| `main()` | Utama | Mengatur jalannya program dan menu utama |
| `tampilkanBuku()` | 1 | Menampilkan seluruh daftar buku |
| `pinjamBuku()` | 1 | Memproses peminjaman buku |
| `kembalikanBuku()` | 1 | Memproses pengembalian buku |
| `cariJudul()` | 1 | Mencari buku berdasarkan judul |
| `bacaBulat()` | 2 | Membaca input angka dengan batas tertentu |
| `hurufKecil()` | 2 | Mengubah teks menjadi huruf kecil agar pencarian tidak membedakan huruf besar dan kecil |

### C. Keterangan fungsi

- `main` mengatur menu utama program dan memanggil fungsi sesuai pilihan pengguna.
- `tampilkanBuku` menampilkan seluruh daftar buku beserta pengarang dan statusnya.
- `pinjamBuku` memproses peminjaman buku berdasarkan nomor buku.
- `kembalikanBuku` memproses pengembalian buku berdasarkan nomor buku.
- `cariJudul` mencari buku berdasarkan judul yang dimasukkan pengguna.
- `bacaBulat` membaca input angka dan memastikan angka berada dalam batas yang ditentukan.
- `hurufKecil` mengubah teks menjadi huruf kecil agar pencarian tidak membedakan huruf besar dan kecil.

## 4. Algoritma setiap fungsi

### A. Fungsi main

1. Menyiapkan data judul, pengarang, dan status ketersediaan buku.
2. Menentukan jumlah buku awal sebanyak 5 buku.
3. Menampilkan menu utama.
4. Meminta pengguna memasukkan pilihan menggunakan fungsi `bacaBulat`.
5. Menjalankan fungsi sesuai pilihan pengguna.
6. Mengulangi menu selama pengguna belum memilih 0.
7. Mengakhiri program setelah pengguna memilih 0.

### B. Fungsi tampilkanBuku

1. Menampilkan judul kolom daftar buku.
2. Melakukan perulangan sebanyak jumlah buku.
3. Menampilkan nomor, judul, dan pengarang buku.
4. Memeriksa status ketersediaan setiap buku.
5. Menampilkan status Tersedia atau Dipinjam.

### C. Fungsi pinjamBuku

1. Menampilkan seluruh daftar buku menggunakan fungsi `tampilkanBuku`.
2. Meminta nomor buku yang ingin dipinjam menggunakan fungsi `bacaBulat`.
3. Jika pengguna memilih 0, peminjaman dibatalkan.
4. Mengubah nomor buku menjadi indeks larik.
5. Memeriksa status ketersediaan buku.
6. Jika buku tersedia, status diubah menjadi `false`.
7. Jika buku sedang dipinjam, menampilkan pesan bahwa buku tidak tersedia.

### D. Fungsi kembalikanBuku

1. Menampilkan seluruh daftar buku menggunakan fungsi `tampilkanBuku`.
2. Meminta nomor buku yang ingin dikembalikan menggunakan fungsi `bacaBulat`.
3. Jika pengguna memilih 0, pengembalian dibatalkan.
4. Mengubah nomor buku menjadi indeks larik.
5. Memeriksa status ketersediaan buku.
6. Jika buku sedang dipinjam, status diubah menjadi `true`.
7. Jika buku sudah tersedia, menampilkan pesan bahwa buku belum dipinjam.

### E. Fungsi cariJudul

1. Meminta pengguna memasukkan judul buku yang ingin dicari.
2. Mengubah kata pencarian menjadi huruf kecil menggunakan fungsi `hurufKecil`.
3. Memeriksa apakah kata pencarian kosong.
4. Jika kosong, menampilkan pesan bahwa kata pencarian tidak boleh kosong dan mengakhiri fungsi.
5. Melakukan perulangan untuk memeriksa setiap judul buku.
6. Mengubah setiap judul buku menjadi huruf kecil.
7. Membandingkan judul menggunakan pencarian sebagian teks.
8. Jika ditemukan, menampilkan judul, pengarang, dan status buku.
9. Jika tidak ditemukan, menampilkan pesan buku tidak ditemukan.

### F. Fungsi bacaBulat

1. Menerima label input serta batas angka bawah dan atas.
2. Meminta pengguna memasukkan angka.
3. Membaca input menggunakan `getline`.
4. Memeriksa apakah input merupakan bilangan bulat yang valid.
5. Memeriksa apakah angka berada dalam batas yang ditentukan.
6. Jika input salah atau di luar batas, menampilkan pesan kesalahan dan meminta input ulang.
7. Mengembalikan angka yang valid.

### G. Fungsi hurufKecil

1. Menerima teks yang akan diubah.
2. Melakukan perulangan pada setiap karakter teks.
3. Mengubah setiap karakter menjadi huruf kecil menggunakan `tolower`.
4. Mengembalikan teks yang sudah diubah.

## 5. Batasan program

1. Program hanya menyediakan maksimal 10 data buku.
2. Data awal buku berjumlah 5 buku.
3. Judul dan pengarang buku sudah ditentukan di dalam program.
4. Program hanya menggunakan satu status ketersediaan untuk setiap buku.
5. Program berjalan melalui terminal atau command prompt.
6. Data peminjaman tidak disimpan secara permanen setelah program ditutup.
7. Program hanya digunakan untuk mengelola daftar buku sederhana dan belum menggunakan database.
8. Program hanya digunakan oleh satu petugas perpustakaan.

## 6. Pengujian program dan kesimpulan

### A. Pengujian program

Pengujian dilakukan untuk memastikan semua fitur program Perpustakaan Mini berjalan sesuai dengan fungsinya.

| No. | Pengujian | Hasil yang diharapkan |
|---|---|---|
| 1 | Memilih menu 1 (daftar buku) | Semua buku ditampilkan beserta judul, pengarang, dan statusnya |
| 2 | Memilih menu 2, kemudian meminjam buku nomor 1 | Buku Laskar Pelangi berhasil dipinjam dan status berubah menjadi Dipinjam |
| 3 | Memilih menu 3, kemudian mengembalikan buku nomor 1 | Buku Laskar Pelangi berhasil dikembalikan dan status berubah menjadi Tersedia |
| 4 | Memilih menu 4, kemudian mencari judul dengan kata `bumi` | Buku Bumi ditemukan meskipun menggunakan huruf kecil |
| 5 | Memasukkan nomor pilihan menu di luar batas | Program menampilkan pesan kesalahan dan meminta input ulang |
| 6 | Mencari judul buku yang tidak tersedia | Program menampilkan pesan Buku tidak ditemukan |
| 7 | Memilih menu 0 | Program menampilkan pesan terima kasih dan berhenti |

### B. Kesimpulan

Program Perpustakaan Mini dibuat untuk membantu petugas mengelola data buku secara sederhana. Dengan menggunakan larik sejajar dan fungsi, program dapat menampilkan daftar buku, melakukan peminjaman, pengembalian, serta pencarian judul buku.

Metode Top-Down digunakan agar program lebih terstruktur dan mudah dipahami. Setiap fungsi memiliki tugas masing-masing sehingga program lebih mudah dikembangkan dan diperbaiki.

Program ini juga menggunakan pembacaan input yang aman untuk mengurangi kesalahan saat pengguna memasukkan data. Dengan demikian, program Perpustakaan Mini dapat membantu proses pengelolaan buku secara sederhana melalui terminal.