#include "atur_uang_saku.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <string>

namespace
{
    const std::string FILE_RIWAYAT_KEUANGAN = "riwayat_keuangan.txt";

    // Setiap pengguna memiliki file saldo sendiri.
    std::string namaFileSaldo(int idPengguna)
    {
        return "saldo_utama_" + std::to_string(idPengguna) + ".txt";
    }

    // Membaca angka menu dan meminta ulang jika input bukan angka.
    bool bacaPilihanMenu(int& pilihan)
    {
        while (true)
        {
            std::cout << "Pilih menu: ";

            if (std::cin >> pilihan)
            {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return true;
            }

            if (std::cin.eof())
            {
                return false;
            }

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Input harus berupa angka. Silakan coba lagi.\n";
        }
    }

    // Membaca nominal uang dan meminta ulang jika input bukan angka.
    bool bacaNominalUang(long long& nominal)
    {
        while (true)
        {
            std::cout << "Nominal uang saku (Rp): ";

            if (std::cin >> nominal)
            {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return true;
            }

            if (std::cin.eof())
            {
                return false;
            }

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Nominal harus berupa angka. Silakan coba lagi.\n";
        }
    }

    // Karakter | dipakai sebagai pemisah data di file.
    bool teksAman(const std::string& teks)
    {
        return teks.find('|') == std::string::npos;
    }

    // Mencari ID transaksi terbesar agar ID baru tidak memakai ID lama.
    int buatIdTransaksiBerikutnya()
    {
        std::ifstream fileRiwayat(FILE_RIWAYAT_KEUANGAN);
        std::string baris;
        int idTerbesar = 0;

        while (std::getline(fileRiwayat, baris))
        {
            std::stringstream dataBaris(baris);
            std::string idText;

            if (std::getline(dataBaris, idText, '|'))
            {
                try
                {
                    int idSekarang = std::stoi(idText);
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

    std::ifstream fileSaldo(namaFileSaldo(idPengguna));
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

    std::ofstream fileSaldo(namaFileSaldo(idPengguna), std::ios::trunc);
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
                          const std::string& tanggal,
                          const std::string& keterangan)
{
    if (idPengguna <= 0 || nominal <= 0 ||
        tanggal.empty() || keterangan.empty() ||
        !teksAman(tanggal) || !teksAman(keterangan))
    {
        return false;
    }

    std::ofstream fileRiwayat(FILE_RIWAYAT_KEUANGAN, std::ios::app);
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
        std::cout << "ID pengguna tidak valid.\n";
        return;
    }

    int pilihan = 0;

    while (true)
    {
        std::cout << "\n======================================\n";
        std::cout << "             ATUR UANG SAKU\n";
        std::cout << "======================================\n";
        std::cout << "Saldo utama saat ini: Rp" << saldoUtama << '\n';
        std::cout << "1. Tambahkan uang saku\n";
        std::cout << "2. Lihat saldo utama\n";
        std::cout << "3. Kembali ke dashboard\n";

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
                    std::cout << "Nominal harus lebih dari 0.\n";
                    break;
                }

                if (saldoUtama > std::numeric_limits<long long>::max() - tambahan)
                {
                    std::cout << "Nominal terlalu besar.\n";
                    break;
                }

                std::string tanggal;
                std::string keterangan;

                std::cout << "Tanggal (DD-MM-YYYY): ";
                std::getline(std::cin, tanggal);

                std::cout << "Keterangan: ";
                std::getline(std::cin, keterangan);

                if (tanggal.empty() || keterangan.empty() ||
                    !teksAman(tanggal) || !teksAman(keterangan))
                {
                    std::cout << "Tanggal dan keterangan wajib diisi serta tidak boleh mengandung |.\n";
                    break;
                }

                const long long saldoSebelumnya = saldoUtama;
                saldoUtama += tambahan;

                if (!simpanSaldoUtama(idPenggunaAktif, saldoUtama))
                {
                    saldoUtama = saldoSebelumnya;
                    std::cout << "Gagal menyimpan saldo. Perubahan dibatalkan.\n";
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
                    std::cout << "Gagal menyimpan riwayat. Saldo dikembalikan.\n";
                    break;
                }

                std::cout << "\nUang saku berhasil ditambahkan.\n";
                std::cout << "Saldo utama sekarang: Rp" << saldoUtama << '\n';
                break;
            }

            case 2:
                std::cout << "Saldo utama: Rp" << saldoUtama << '\n';
                break;

            case 3:
                return;

            default:
                std::cout << "Pilihan tidak tersedia. Masukkan angka 1 sampai 3.\n";
                break;
        }
    }
}
