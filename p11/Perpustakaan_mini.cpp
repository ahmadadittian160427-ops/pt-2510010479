// Perpustakaan Mini: bacaBulat, tampilkanBuku, cariJudul,
// hurufKecil, pinjamBuku, dan kembalikanBuku sudah dirinci.
// main tidak berubah sedikit pun dari tahap 1.

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

// Kapasitas maksimum buku
enum { MAKS_BUKU = 10 };

// Tingkat 1: fungsi utama
void tampilkanBuku(const string judul[], const string pengarang[],
                   const bool tersedia[], int jumlah);

void pinjamBuku(const string judul[], const string pengarang[],
                bool tersedia[], int jumlah);

void kembalikanBuku(const string judul[], const string pengarang[],
                    bool tersedia[], int jumlah);

void cariJudul(const string judul[], const string pengarang[],
               const bool tersedia[], int jumlah);

// Tingkat 2: fungsi pembantu
int bacaBulat(string label, int bawah, int atas);
string hurufKecil(string teks);

// Program utama
int main() {
    string judul[MAKS_BUKU] = {
        "Laskar Pelangi",
        "Bumi",
        "Negeri 5 Menara",
        "Dilan 1990",
        "Laut Bercerita"
    };

    string pengarang[MAKS_BUKU] = {
        "Andrea Hirata",
        "Tere Liye",
        "Ahmad Fuadi",
        "Pidi Baiq",
        "Leila S. Chudori"
    };

    bool tersedia[MAKS_BUKU] = {
        true, true, true, true, true
    };

    int jumlah_buku = 5;
    int pilihan = 0;

    do {
        cout << "\n=== PERPUSTAKAAN MINI ===\n";
        cout << "1. Daftar buku\n";
        cout << "2. Pinjam buku\n";
        cout << "3. Kembalikan buku\n";
        cout << "4. Cari judul buku\n";
        cout << "0. Keluar\n";

        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanBuku(judul, pengarang, tersedia, jumlah_buku);
                break;

            case 2:
                pinjamBuku(judul, pengarang, tersedia, jumlah_buku);
                break;

            case 3:
                kembalikanBuku(judul, pengarang, tersedia, jumlah_buku);
                break;

            case 4:
                cariJudul(judul, pengarang, tersedia, jumlah_buku);
                break;

            default:
                cout << "Terima kasih telah menggunakan perpustakaan.\n";
        }

    } while (pilihan != 0);

    return 0;
}

// Menampilkan seluruh daftar buku.
void tampilkanBuku(const string judul[], const string pengarang[],
                   const bool tersedia[], int jumlah) {

    cout << "\n--- DAFTAR BUKU ---\n";

    cout << left << setw(4) << "No"
         << setw(22) << "Judul"
         << setw(20) << "Pengarang"
         << "Status\n";

    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(4) << i + 1
             << setw(22) << judul[i]
             << setw(20) << pengarang[i];

        if (tersedia[i]) {
            cout << "Tersedia\n";
        } else {
            cout << "Dipinjam\n";
        }
    }
}

// Meminjam buku berdasarkan nomor buku.
void pinjamBuku(const string judul[], const string pengarang[],
                bool tersedia[], int jumlah) {

    tampilkanBuku(judul, pengarang, tersedia, jumlah);

    int nomor = bacaBulat(
        "\nNomor buku yang ingin dipinjam (0 batal)", 0, jumlah
    );

    if (nomor == 0) {
        cout << "Peminjaman dibatalkan.\n";
        return;
    }

    int i = nomor - 1;

    if (tersedia[i]) {
        tersedia[i] = false;

        cout << "Buku " << judul[i]
             << " berhasil dipinjam.\n";
    } else {
        cout << "Maaf, buku tersebut sedang dipinjam.\n";
    }
}

// Mengembalikan buku yang sedang dipinjam.
void kembalikanBuku(const string judul[], const string pengarang[],
                    bool tersedia[], int jumlah) {

    tampilkanBuku(judul, pengarang, tersedia, jumlah);

    int nomor = bacaBulat(
        "\nNomor buku yang ingin dikembalikan (0 batal)", 0, jumlah
    );

    if (nomor == 0) {
        cout << "Pengembalian dibatalkan.\n";
        return;
    }

    int i = nomor - 1;

    if (!tersedia[i]) {
        tersedia[i] = true;

        cout << "Buku " << judul[i]
             << " berhasil dikembalikan.\n";
    } else {
        cout << "Buku tersebut belum dipinjam.\n";
    }
}

// Mencari buku berdasarkan judul.
void cariJudul(const string judul[], const string pengarang[],
               const bool tersedia[], int jumlah) {

    string kata;

    cout << "\nMasukkan judul buku yang dicari: ";
    getline(cin, kata);

    string kataCari = hurufKecil(kata);
    bool ditemukan = false;

    if (kataCari.empty()) {
        cout << "Kata pencarian tidak boleh kosong.\n";
        return;
    }

    cout << "\n--- HASIL PENCARIAN ---\n";

    for (int i = 0; i < jumlah; i++) {

        if (hurufKecil(judul[i]).find(kataCari) != string::npos) {

            cout << "Judul     : " << judul[i] << "\n";
            cout << "Pengarang : " << pengarang[i] << "\n";

            if (tersedia[i]) {
                cout << "Status    : Tersedia\n";
            } else {
                cout << "Status    : Dipinjam\n";
            }

            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Buku tidak ditemukan.\n";
    }
}

// Membaca bilangan bulat dengan batas tertentu.
int bacaBulat(string label, int bawah, int atas) {

    int angka = 0;
    string masukan;
    bool valid = false;

    while (!valid) {
        cout << label << ": ";
        getline(cin, masukan);

        stringstream ss(masukan);

        if (ss >> angka) {
            ss >> ws;

            if (ss.eof() && angka >= bawah && angka <= atas) {
                valid = true;
            }
        }

        if (!valid) {
            cout << "Masukkan bilangan bulat "
                 << bawah << " sampai " << atas << ".\n";
        }
    }

    return angka;
}

// Mengubah teks menjadi huruf kecil.
string hurufKecil(string teks) {

    for (char &c : teks) {
        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );
    }

    return teks;
}
