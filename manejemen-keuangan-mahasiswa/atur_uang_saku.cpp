#include "atur_uang_saku.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <string>
#include <vector>
#include <cstdio>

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

    // Menyimpan ringkasan transaksi uang saku yang dapat dikoreksi.
    struct DataTransaksiUangSaku
    {
        int idTransaksi;
        long long nominal;
        string tanggal;
        string keterangan;
    };

    // Membaca transaksi uang saku milik pengguna yang sedang aktif.
    vector<DataTransaksiUangSaku> bacaTransaksiUangSaku(int idPengguna)
    {
        vector<DataTransaksiUangSaku> daftarTransaksi;
        ifstream fileRiwayat(FILE_RIWAYAT_KEUANGAN);
        string baris;

        while (getline(fileRiwayat, baris))
        {
            stringstream dataBaris(baris);
            string idText, idPenggunaText, jenisText, nominalText;
            string tanggal, keterangan;

            if (!(getline(dataBaris, idText, '|') &&
                  getline(dataBaris, idPenggunaText, '|') &&
                  getline(dataBaris, jenisText, '|') &&
                  getline(dataBaris, nominalText, '|') &&
                  getline(dataBaris, tanggal, '|') &&
                  getline(dataBaris, keterangan)))
            {
                continue;
            }

            try
            {
                int idTransaksi = stoi(idText);
                int idPemilik = stoi(idPenggunaText);
                int jenis = stoi(jenisText);
                long long nominal = stoll(nominalText);

                if (idPemilik == idPengguna &&
                    jenis == static_cast<int>(JenisTransaksi::UANG_SAKU) &&
                    idTransaksi > 0 && nominal > 0)
                {
                    DataTransaksiUangSaku transaksi{};
                    transaksi.idTransaksi = idTransaksi;
                    transaksi.nominal = nominal;
                    transaksi.tanggal = tanggal;
                    transaksi.keterangan = keterangan;
                    daftarTransaksi.push_back(transaksi);
                }
            }
            catch (const exception&)
            {
                // Baris yang format angkanya tidak valid dilewati.
            }
        }

        return daftarTransaksi;
    }

    // Menghapus satu catatan pemasukan yang dipilih dan mengurangi saldo.
    // Riwayat pengguna lain dan jenis transaksi lain tetap dipertahankan.
    bool prosesKoreksiTransaksiUangSaku(int idPengguna,
                                        int idTransaksi,
                                        long long nominalTransaksi,
                                        long long& saldoUtama)
    {
        if (saldoUtama < nominalTransaksi)
        {
            cout << "Saldo saat ini tidak mencukupi untuk membatalkan pemasukan tersebut.\n";
            cout << "Dana mungkin sudah digunakan pada transaksi lain.\n";
            return false;
        }

        const string namaFileSementara = "riwayat_keuangan_koreksi.tmp";
        const string namaFileCadangan = "riwayat_keuangan_" +
                                        to_string(idPengguna) + "_" +
                                        to_string(idTransaksi) + ".bak";

        // Jangan menimpa file cadangan yang mungkin berasal dari proses sebelumnya.
        ifstream cekCadangan(namaFileCadangan);
        if (cekCadangan.is_open())
        {
            cout << "File cadangan koreksi masih ada. Periksa file: "
                 << namaFileCadangan << '\n';
            return false;
        }

        ifstream fileAsli(FILE_RIWAYAT_KEUANGAN);
        if (!fileAsli.is_open())
        {
            cout << "File riwayat keuangan tidak dapat dibuka.\n";
            return false;
        }

        ofstream fileSementara(namaFileSementara, ios::trunc);
        if (!fileSementara.is_open())
        {
            cout << "File sementara koreksi tidak dapat dibuat.\n";
            return false;
        }

        string baris;
        int jumlahCocok = 0;
        bool nominalSesuai = false;

        while (getline(fileAsli, baris))
        {
            stringstream dataBaris(baris);
            string idText, idPenggunaText, jenisText, nominalText;

            bool formatDasarValid =
                getline(dataBaris, idText, '|') &&
                getline(dataBaris, idPenggunaText, '|') &&
                getline(dataBaris, jenisText, '|') &&
                getline(dataBaris, nominalText, '|');

            bool barisYangDihapus = false;

            if (formatDasarValid)
            {
                try
                {
                    int idSekarang = stoi(idText);
                    int pemilikSekarang = stoi(idPenggunaText);
                    int jenisSekarang = stoi(jenisText);
                    long long nominalSekarang = stoll(nominalText);

                    if (idSekarang == idTransaksi &&
                        pemilikSekarang == idPengguna &&
                        jenisSekarang == static_cast<int>(JenisTransaksi::UANG_SAKU))
                    {
                        jumlahCocok++;
                        nominalSesuai = (nominalSekarang == nominalTransaksi);
                        barisYangDihapus = true;
                    }
                }
                catch (const exception&)
                {
                    // Baris tidak valid tetap disalin agar tidak hilang.
                }
            }

            if (!barisYangDihapus)
            {
                fileSementara << baris << '\n';
            }
        }

        fileAsli.close();
        fileSementara.close();

        if (!fileSementara.good() || jumlahCocok != 1 || !nominalSesuai)
        {
            remove(namaFileSementara.c_str());
            cout << "Transaksi tidak ditemukan atau datanya berubah. Koreksi dibatalkan.\n";
            return false;
        }

        // Pindahkan riwayat asli ke cadangan terlebih dahulu.
        if (rename(FILE_RIWAYAT_KEUANGAN.c_str(), namaFileCadangan.c_str()) != 0)
        {
            remove(namaFileSementara.c_str());
            cout << "Gagal membuat cadangan riwayat. Koreksi dibatalkan.\n";
            return false;
        }

        // Pasang riwayat baru yang sudah tidak memuat transaksi salah.
        if (rename(namaFileSementara.c_str(), FILE_RIWAYAT_KEUANGAN.c_str()) != 0)
        {
            rename(namaFileCadangan.c_str(), FILE_RIWAYAT_KEUANGAN.c_str());
            remove(namaFileSementara.c_str());
            cout << "Gagal memperbarui riwayat. Data asli dikembalikan.\n";
            return false;
        }

        const long long saldoSebelumnya = saldoUtama;
        const long long saldoSesudahKoreksi = saldoSebelumnya - nominalTransaksi;

        if (!simpanSaldoUtama(idPengguna, saldoSesudahKoreksi))
        {
            // Jika saldo gagal disimpan, pulihkan riwayat asli dan saldo lama.
            remove(FILE_RIWAYAT_KEUANGAN.c_str());
            bool riwayatDipulihkan =
                rename(namaFileCadangan.c_str(), FILE_RIWAYAT_KEUANGAN.c_str()) == 0;
            bool saldoDipulihkan = simpanSaldoUtama(idPengguna, saldoSebelumnya);

            if (!riwayatDipulihkan || !saldoDipulihkan)
            {
                cout << "Peringatan: pemulihan otomatis tidak lengkap. Periksa file cadangan: "
                     << namaFileCadangan << '\n';
            }
            else
            {
                cout << "Gagal menyimpan saldo. Riwayat dan saldo lama telah dipulihkan.\n";
            }
            return false;
        }

        saldoUtama = saldoSesudahKoreksi;
        remove(namaFileCadangan.c_str());
        return true;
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

// Mengoreksi pemasukan uang saku yang salah dicatat.
void menuKoreksiKesalahanInput(int idPenggunaAktif, long long& saldoUtama)
{
    vector<DataTransaksiUangSaku> daftarTransaksi =
        bacaTransaksiUangSaku(idPenggunaAktif);

    if (daftarTransaksi.empty())
    {
        cout << "\nBelum ada riwayat pemasukan uang saku yang dapat dikoreksi.\n";
        return;
    }

    cout << "\nDAFTAR PEMASUKAN UANG SAKU\n";
    cout << "ID Transaksi | Tanggal     | Nominal (Rp) | Keterangan\n";
    cout << string(68, '-') << '\n';

    for (const DataTransaksiUangSaku& transaksi : daftarTransaksi)
    {
        cout << transaksi.idTransaksi << " | "
             << transaksi.tanggal << " | Rp"
             << transaksi.nominal << " | "
             << transaksi.keterangan << '\n';
    }

    int idTransaksiDipilih = 0;
    cout << "\nMasukkan ID transaksi yang salah: ";
    if (!(cin >> idTransaksiDipilih))
    {
        if (cin.eof())
        {
            return;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "ID transaksi harus berupa angka.\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    const DataTransaksiUangSaku* transaksiDipilih = nullptr;
    for (const DataTransaksiUangSaku& transaksi : daftarTransaksi)
    {
        if (transaksi.idTransaksi == idTransaksiDipilih)
        {
            transaksiDipilih = &transaksi;
            break;
        }
    }

    if (transaksiDipilih == nullptr)
    {
        cout << "ID transaksi tidak ditemukan pada riwayat uang saku akun ini.\n";
        return;
    }

    cout << "\nTransaksi yang akan dikoreksi:\n";
    cout << "Tanggal     : " << transaksiDipilih->tanggal << '\n';
    cout << "Nominal     : Rp" << transaksiDipilih->nominal << '\n';
    cout << "Keterangan  : " << transaksiDipilih->keterangan << '\n';

    if (saldoUtama < transaksiDipilih->nominal)
    {
        cout << "Saldo saat ini lebih kecil daripada nominal transaksi.\n";
        cout << "Koreksi tidak dapat dilakukan karena saldo mungkin sudah digunakan.\n";
        return;
    }

    char konfirmasi = 'N';
    cout << "Yakin membatalkan pemasukan ini? (Y/N): ";
    if (!(cin >> konfirmasi))
    {
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (konfirmasi != 'Y' && konfirmasi != 'y')
    {
        cout << "Koreksi dibatalkan.\n";
        return;
    }

    if (prosesKoreksiTransaksiUangSaku(idPenggunaAktif,
                                      idTransaksiDipilih,
                                      transaksiDipilih->nominal,
                                      saldoUtama))
    {
        cout << "\nKoreksi berhasil. Catatan pemasukan yang salah telah dihapus.\n";
        cout << "Saldo utama sekarang: Rp" << saldoUtama << '\n';
    }
    else
    {
        cout << "Koreksi gagal. Saldo utama tidak diubah.\n";
    }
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
        cout << "3. Koreksi kesalahan input\n";
        cout << "4. Kembali ke dashboard\n";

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
                menuKoreksiKesalahanInput(idPenggunaAktif, saldoUtama);
                break;

            case 4:
                return;

            default:
                cout << "Pilihan tidak tersedia. Masukkan angka 1 sampai 4.\n";
                break;
        }
    }
}
