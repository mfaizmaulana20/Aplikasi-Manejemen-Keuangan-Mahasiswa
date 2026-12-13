#include "atur_uang_saku.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <string>

using namespace std;

namespace
{
    const string FILE_RIWAYAT_KEUANGAN = "riwayat_keuangan.txt";

    // Setiap pengguna memiliki file saldo sendiri.
    string namaFileSaldo(int idPengguna)
    {
        return "saldo_utama_" + to_string(idPengguna) + ".txt";
    }

    // Membaca angka menu dan meminta ulang jika input bukan angka.
    bool bacaPilihanMenu(int& pilihan)
    {
        while (true)
        {
            cout << "Pilih menu: ";

            if (cin >> pilihan)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return true;
            }

            if (cin.eof())
            {
                return false;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka. Silakan coba lagi.\n";
        }
    }

    // Membaca nominal uang dan meminta ulang jika input bukan angka.
    bool bacaNominalUang(long long& nominal)
    {
        while (true)
        {
            cout << "Nominal uang saku (Rp): ";

            if (cin >> nominal)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return true;
            }

            if (cin.eof())
            {
                return false;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nominal harus berupa angka. Silakan coba lagi.\n";
        }
    }

    // Karakter | dipakai sebagai pemisah data di file.
    bool teksAman(const string& teks)
    {
        return teks.find('|') == string::npos;
    }

    // Mencari ID transaksi terbesar agar ID baru tidak memakai ID lama.
    int buatIdTransaksiBerikutnya()
    {
        ifstream fileRiwayat(FILE_RIWAYAT_KEUANGAN);
        string baris;
        int idTerbesar = 0;

        while (getline(fileRiwayat, baris))
        {
            stringstream dataBaris(baris);
            string idText;

            if (getline(dataBaris, idText, '|'))
            {
                try
                {
                    int idSekarang = stoi(idText);
                    if (idSekarang > idTerbesar)
                    {
                        idTerbesar = idSekarang;
                    }
                }
                catch (...)
                {
                    // Baris yang ID-nya tidak valid dilewati.
                }
            }
        }

        return idTerbesar + 1;
    }
}

// Membaca saldo pengguna. Jika file belum ada, saldo awal adalah 0.
long long muatSaldoUtama(int idPengguna)
{
    if (idPengguna <= 0)
    {
        return 0;
    }

    ifstream fileSaldo(namaFileSaldo(idPengguna));
    long long saldo = 0;

    if (fileSaldo.is_open())
    {
        if (!(fileSaldo >> saldo) || saldo < 0)
        {
            saldo = 0;
        }
    }

    return saldo;
}

// Menyimpan saldo terbaru dengan cara menimpa isi file sebelumnya.
bool simpanSaldoUtama(int idPengguna, long long saldoUtama)
{
    if (idPengguna <= 0 || saldoUtama < 0)
    {
        return false;
    }

    ofstream fileSaldo(namaFileSaldo(idPengguna), ios::trunc);
    if (!fileSaldo.is_open())
    {
        return false;
    }

    fileSaldo << saldoUtama << '\n';
    return fileSaldo.good();
}

// Format riwayat: ID|ID Pengguna|Jenis|Nominal|Tanggal|Keterangan
bool catatRiwayatKeuangan(int idPengguna,
                          JenisTransaksi jenis,
                          long long nominal,
                          const string& tanggal,
                          const string& keterangan)
{
    if (idPengguna <= 0 || nominal <= 0 ||
        tanggal.empty() || keterangan.empty() ||
        !teksAman(tanggal) || !teksAman(keterangan))
    {
        return false;
    }

    ofstream fileRiwayat(FILE_RIWAYAT_KEUANGAN, ios::app);
    if (!fileRiwayat.is_open())
    {
        return false;
    }

    const int idTransaksi = buatIdTransaksiBerikutnya();

    fileRiwayat << idTransaksi << '|'
                << idPengguna << '|'
                << static_cast<int>(jenis) << '|'
                << nominal << '|'
                << tanggal << '|'
                << keterangan << '\n';

    return fileRiwayat.good();
}

// Fitur 1: menambahkan uang saku dan memperbarui saldo utama.
void menuAturUangSaku(int idPenggunaAktif, long long& saldoUtama)
{
    if (idPenggunaAktif <= 0)
    {
        cout << "ID pengguna tidak valid.\n";
        return;
    }

    int pilihan = 0;

    while (true)
    {
        cout << "\n======================================\n";
        cout << "             ATUR UANG SAKU\n";
        cout << "======================================\n";
        cout << "Saldo utama saat ini: Rp" << saldoUtama << '\n';
        cout << "1. Tambahkan uang saku\n";
        cout << "2. Lihat saldo utama\n";
        cout << "3. Kembali ke dashboard\n";

        if (!bacaPilihanMenu(pilihan))
        {
            return;
        }

        switch (pilihan)
        {
            case 1:
            {
                long long tambahan = 0;
                if (!bacaNominalUang(tambahan))
                {
                    return;
                }

                if (tambahan <= 0)
                {
                    cout << "Nominal harus lebih dari 0.\n";
                    break;
                }

                if (saldoUtama > numeric_limits<long long>::max() - tambahan)
                {
                    cout << "Nominal terlalu besar.\n";
                    break;
                }

                string tanggal;
                string keterangan;

                cout << "Tanggal (DD-MM-YYYY): ";
                getline(cin, tanggal);

                cout << "Keterangan: ";
                getline(cin, keterangan);

                if (tanggal.empty() || keterangan.empty() ||
                    !teksAman(tanggal) || !teksAman(keterangan))
                {
                    cout << "Tanggal dan keterangan wajib diisi serta tidak boleh mengandung |.\n";
                    break;
                }

                const long long saldoSebelumnya = saldoUtama;
                saldoUtama += tambahan;

                if (!simpanSaldoUtama(idPenggunaAktif, saldoUtama))
                {
                    saldoUtama = saldoSebelumnya;
                    cout << "Gagal menyimpan saldo. Perubahan dibatalkan.\n";
                    break;
                }

                if (!catatRiwayatKeuangan(idPenggunaAktif,
                                         JenisTransaksi::UANG_SAKU,
                                         tambahan,
                                         tanggal,
                                         keterangan))
                {
                    saldoUtama = saldoSebelumnya;
                    simpanSaldoUtama(idPenggunaAktif, saldoUtama);
                    cout << "Gagal menyimpan riwayat. Saldo dikembalikan.\n";
                    break;
                }

                cout << "\nUang saku berhasil ditambahkan.\n";
                cout << "Saldo utama sekarang: Rp" << saldoUtama << '\n';
                break;
            }

            case 2:
                cout << "Saldo utama: Rp" << saldoUtama << '\n';
                break;

            case 3:
                return;

            default:
                cout << "Pilihan tidak tersedia. Masukkan angka 1 sampai 3.\n";
                break;
        }
    }
}
