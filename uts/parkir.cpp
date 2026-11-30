// UTS Praktikum Paket A: Parkir Kampus.
// Lengkapi TODO 1 sampai TODO 6 sesuai lembar soal. Bagian yang sudah ada jangan diubah kecuali diminta.
// Bangun dengan baseline kelas; program harus bebas warning. Uji dengan: ./parkir < contoh_masukan.txt

#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
    const int TARIF_AWAL_MOTOR = 2000;
    const int TARIF_LANJUT_MOTOR = 1000;
    const int MAKS_MOTOR = 10000;
    const int TARIF_AWAL_MOBIL = 5000;
    const int TARIF_LANJUT_MOBIL = 3000;
    const int MAKS_MOBIL = 30000;

    int jumlah = 0;
    cout << "=== Parkir Kampus ===\n";
    cout << "Jumlah kendaraan: ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Jumlah kendaraan: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    int total = 0;
    int banyak_motor = 0;
    int banyak_mobil = 0;

    // TODO 5a
    int biaya_tertinggi = -1;
    string plat_tertinggi = "";

    for (int i = 1; i <= jumlah; i++) {
        string plat;
        char jenis = ' ';
        int durasi = 0;

        cout << "\n--- Kendaraan ke-" << i << " dari " << jumlah << " ---\n";

        // TODO 1: Validasi plat nomor
        bool plat_valid = false;

        while (!plat_valid) {
            cout << "Plat nomor : ";
            getline(cin, plat);

            bool ada_karakter = false;

            for (char karakter : plat) {
                if (!isspace(static_cast<unsigned char>(karakter))) {
                    ada_karakter = true;
                    break;
                }
            }

            if (!ada_karakter) {
                cout << "Plat tidak boleh kosong.\n";
            } else {
                plat_valid = true;

                for (char &karakter : plat) {
                    karakter = static_cast<char>(
                        toupper(static_cast<unsigned char>(karakter))
                    );
                }
            }
        }

        // TODO 2: Validasi jenis kendaraan
        cout << "Jenis (M/R): ";
        cin >> jenis;

        jenis = static_cast<char>(
            toupper(static_cast<unsigned char>(jenis))
        );

        while (jenis != 'M' && jenis != 'R') {
            cout << "Hanya M (motor) atau R (roda empat). Jenis (M/R): ";
            cin >> jenis;

            jenis = static_cast<char>(
                toupper(static_cast<unsigned char>(jenis))
            );
        }

        // TODO 3: Validasi durasi parkir
        cout << "Durasi (jam, 1-24): ";

        while (true) {
            if (cin >> durasi && durasi >= 1 && durasi <= 24) {
                break;
            }

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Harus bilangan bulat 1 sampai 24. Durasi (jam): ";
        }

        cin.ignore(1000, '\n');

        // TODO 4: Menghitung biaya parkir
        int biaya = 0;
        string nama_jenis;

        if (jenis == 'M') {
            nama_jenis = "Motor";
            biaya = TARIF_AWAL_MOTOR +
                    (durasi - 1) * TARIF_LANJUT_MOTOR;

            if (biaya > MAKS_MOTOR) {
                biaya = MAKS_MOTOR;
            }

            banyak_motor++;
        }
        else if (jenis == 'R') {
            nama_jenis = "Mobil";
            biaya = TARIF_AWAL_MOBIL +
                    (durasi - 1) * TARIF_LANJUT_MOBIL;

            if (biaya > MAKS_MOBIL) {
                biaya = MAKS_MOBIL;
            }

            banyak_mobil++;
        }

        cout << "  " << left << setw(12) << plat
             << setw(8) << nama_jenis
             << right << setw(4) << durasi << " jam"
             << setw(9) << biaya << "\n";

        total += biaya;

        // TODO 5b
        if (biaya > biaya_tertinggi) {
            biaya_tertinggi = biaya;
            plat_tertinggi = plat;
        }
    }

    cout << "\n=== Rekap Hari Ini ===\n";
    cout << "Jumlah kendaraan : " << jumlah << "\n";
    cout << "Motor            : " << banyak_motor << "\n";
    cout << "Mobil            : " << banyak_mobil << "\n";
    cout << "Total pendapatan : " << total << "\n";
    cout << "Rata-rata biaya  : "
         << static_cast<double>(total) / jumlah << "\n";

    // TODO 5c
    cout << "Tertinggi        : "
         << plat_tertinggi << " ("
         << biaya_tertinggi << ")" << endl;

    cout << "\nSebaran jenis:\n";

    // TODO 6: Perulangan bersarang
    string label[] = {"Motor", "Mobil"};
    int jumlah_jenis[] = {banyak_motor, banyak_mobil};

    for (int i = 0; i < 2; i++) {
        cout << left << setw(6) << label[i] << "| ";

        for (int j = 0; j < jumlah_jenis[i]; j++) {
            cout << "#";
        }

        cout << " " << jumlah_jenis[i] << "\n";
    }

    return 0;
}

