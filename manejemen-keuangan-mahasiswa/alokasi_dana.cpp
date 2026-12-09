#include "alokasi_dana.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <string>
#include <cmath>
#include <new>

using namespace std;

namespace
{
    // Setiap pengguna memiliki file alokasi masing-masing.
    string namaFileAlokasiDana(int idPengguna)
    {
        return "alokasi_dana_" + to_string(idPengguna) + ".txt";
    }

    // Membaca pilihan menu dengan aman.
    bool bacaPilihanMenuAlokasi(int& pilihanMenu)
{
    while (true)
    {
        cout << "Pilih menu: ";

        if (cin >> pilihanMenu)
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
    // Membaca persentase dengan aman.
    bool bacaPersentaseAlokasi(double& persentaseAlokasi)
    {
        cout << "Persentase (0-100): ";

        if (cin >> persentaseAlokasi)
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
        cout << "Persentase harus berupa angka.\n";
        return false;
    }

    // Membuat ID alokasi berikutnya dari ID terbesar yang masih tersimpan.
    int buatIdAlokasiBerikutnya(const StackAlokasiDana& stackAlokasiDana)
    {
        int idAlokasiTerbesar = 0;
        NodeStackAlokasiDana* bantuAlokasi = stackAlokasiDana.topAlokasi;

        while (bantuAlokasi != nullptr)
        {
            if (bantuAlokasi->data.idAlokasi > idAlokasiTerbesar)
            {
                idAlokasiTerbesar = bantuAlokasi->data.idAlokasi;
            }

            bantuAlokasi = bantuAlokasi->next;
        }

        return idAlokasiTerbesar + 1;
    }

    // Menulis data dari node terbawah ke node teratas secara rekursif.
    // Ini menjaga urutan Stack tanpa menggunakan vector atau array.
    void tulisStackAlokasiDariBawah(
        ofstream& fileAlokasi,
        const NodeStackAlokasiDana* nodeAlokasi)
    {
        if (nodeAlokasi == nullptr)
        {
            return;
        }

        tulisStackAlokasiDariBawah(fileAlokasi, nodeAlokasi->next);

        const AlokasiDana& dataAlokasi = nodeAlokasi->data;

        fileAlokasi << dataAlokasi.idAlokasi << '|'
                    << dataAlokasi.idPengguna << '|'
                    << dataAlokasi.namaKategori << '|'
                    << setprecision(12) << dataAlokasi.persentaseAlokasi << '|'
                    << dataAlokasi.nominalAlokasi << '|'
                    << dataAlokasi.nominalTerpakai << '\n';
    }

    // Menyimpan Stack dari node terbawah ke node teratas.
    // Saat file dibaca dan data di-PUSH berurutan, posisi TOP pulih.
    bool simpanDataAlokasiDana(
        int idPengguna,
        const StackAlokasiDana& stackAlokasiDana)
    {
        ofstream fileAlokasi(namaFileAlokasiDana(idPengguna), ios::trunc);

        if (!fileAlokasi.is_open())
        {
            return false;
        }

        tulisStackAlokasiDariBawah(
            fileAlokasi, stackAlokasiDana.topAlokasi);

        bool berhasilDisimpan = fileAlokasi.good();
        fileAlokasi.close();
        return berhasilDisimpan;
    }

    // Membaca file pengguna lalu memasukkan data ke Stack.
    void muatDataAlokasiDana(int idPengguna,
                             StackAlokasiDana& stackAlokasiDana)
    {
        ifstream fileAlokasi(namaFileAlokasiDana(idPengguna));

        if (!fileAlokasi.is_open())
        {
            return;
        }

        string barisAlokasi;

        while (getline(fileAlokasi, barisAlokasi))
        {
            if (barisAlokasi.empty())
            {
                continue;
            }

            stringstream dataBaris(barisAlokasi);
            string idAlokasiText;
            string idPenggunaText;
            string namaKategori;
            string persentaseText;
            string nominalAlokasiText;
            string nominalTerpakaiText;

            if (!(getline(dataBaris, idAlokasiText, '|') &&
                  getline(dataBaris, idPenggunaText, '|') &&
                  getline(dataBaris, namaKategori, '|') &&
                  getline(dataBaris, persentaseText, '|') &&
                  getline(dataBaris, nominalAlokasiText, '|') &&
                  getline(dataBaris, nominalTerpakaiText)))
            {
                continue;
            }

            try
            {
                AlokasiDana dataAlokasi{};
                dataAlokasi.idAlokasi = stoi(idAlokasiText);
                dataAlokasi.idPengguna = stoi(idPenggunaText);
                dataAlokasi.namaKategori = namaKategori;
                dataAlokasi.persentaseAlokasi = stod(persentaseText);
                dataAlokasi.nominalAlokasi = stoll(nominalAlokasiText);
                dataAlokasi.nominalTerpakai = stoll(nominalTerpakaiText);

                if (dataAlokasi.idAlokasi > 0 &&
                    dataAlokasi.idPengguna == idPengguna &&
                    !dataAlokasi.namaKategori.empty() &&
                    dataAlokasi.persentaseAlokasi > 0.0 &&
                    dataAlokasi.persentaseAlokasi <= 100.0 &&
                    dataAlokasi.nominalAlokasi >= 0 &&
                    dataAlokasi.nominalTerpakai >= 0)
                {
                    // File disimpan BOTTOM ke TOP; PUSH berurutan
                    // akan membentuk TOP yang benar kembali.
                    pushAlokasiDana(stackAlokasiDana, dataAlokasi);
                }
            }
            catch (const exception&)
            {
                cout << "Peringatan: satu data alokasi tidak valid dan dilewati.\n";
            }
        }

        fileAlokasi.close();
    }
}

// ================================================================
// INISIALISASI STACK ALOKASI DANA
// ================================================================
void inisialisasiStackAlokasiDana(StackAlokasiDana& stackAlokasiDana)
{
    stackAlokasiDana.topAlokasi = nullptr;
    stackAlokasiDana.jumlahAlokasi = 0;
}

// ================================================================
// MEMERIKSA STACK KOSONG
// ================================================================
bool stackAlokasiDanaKosong(const StackAlokasiDana& stackAlokasiDana)
{
    return stackAlokasiDana.topAlokasi == nullptr;
}

// ================================================================
// PUSH ALOKASI DANA
// Data baru dimasukkan ke posisi TOP.
// ================================================================
bool pushAlokasiDana(StackAlokasiDana& stackAlokasiDana,
                     const AlokasiDana& dataAlokasi)
{
    NodeStackAlokasiDana* nodeAlokasiBaru = new (nothrow) NodeStackAlokasiDana;

    if (nodeAlokasiBaru == nullptr)
    {
        return false;
    }

    nodeAlokasiBaru->data = dataAlokasi;
    nodeAlokasiBaru->next = stackAlokasiDana.topAlokasi;
    stackAlokasiDana.topAlokasi = nodeAlokasiBaru;
    stackAlokasiDana.jumlahAlokasi++;

    return true;
}

// ================================================================
// POP ALOKASI DANA
// Data paling terakhir dimasukkan akan dihapus lebih dahulu.
// ================================================================
bool popAlokasiDana(StackAlokasiDana& stackAlokasiDana,
                    AlokasiDana& dataAlokasi)
{
    if (stackAlokasiDanaKosong(stackAlokasiDana))
    {
        return false;
    }

    NodeStackAlokasiDana* nodeDihapus = stackAlokasiDana.topAlokasi;
    dataAlokasi = nodeDihapus->data;

    stackAlokasiDana.topAlokasi = nodeDihapus->next;
    delete nodeDihapus;

    stackAlokasiDana.jumlahAlokasi--;
    return true;
}

// ================================================================
// MENGHITUNG TOTAL PERSENTASE ALOKASI
// ================================================================
double hitungTotalPersentaseAlokasi(const StackAlokasiDana& stackAlokasiDana)
{
    double totalPersentase = 0.0;
    NodeStackAlokasiDana* bantuAlokasi = stackAlokasiDana.topAlokasi;

    while (bantuAlokasi != nullptr)
    {
        totalPersentase += bantuAlokasi->data.persentaseAlokasi;
        bantuAlokasi = bantuAlokasi->next;
    }

    return totalPersentase;
}

// ================================================================
// MENAMPILKAN SELURUH ALOKASI DANA
// ================================================================
void tampilkanAlokasiDana(const StackAlokasiDana& stackAlokasiDana)
{
    if (stackAlokasiDanaKosong(stackAlokasiDana))
    {
        cout << "Belum ada alokasi dana.\n";
        return;
    }

    cout << "\nDAFTAR ALOKASI DANA (TERBARU DI ATAS)\n";
    cout << left << setw(6) << "ID"
         << setw(22) << "Kategori"
         << setw(15) << "Persentase"
         << setw(18) << "Nominal (Rp)" << '\n';
    cout << string(61, '-') << '\n';

    NodeStackAlokasiDana* bantuAlokasi = stackAlokasiDana.topAlokasi;

    while (bantuAlokasi != nullptr)
    {
        const AlokasiDana& dataAlokasi = bantuAlokasi->data;

        cout << left << setw(6) << dataAlokasi.idAlokasi
             << setw(22) << dataAlokasi.namaKategori
             << setw(15) << fixed << setprecision(2)
             << dataAlokasi.persentaseAlokasi
             << setw(18) << dataAlokasi.nominalAlokasi << '\n';

        bantuAlokasi = bantuAlokasi->next;
    }
}

// ================================================================
// MENGHAPUS SELURUH NODE STACK DARI MEMORI
// ================================================================
void hapusSemuaStackAlokasiDana(StackAlokasiDana& stackAlokasiDana)
{
    AlokasiDana dataAlokasi{};

    while (popAlokasiDana(stackAlokasiDana, dataAlokasi))
    {
        // Node dihapus oleh popAlokasiDana.
    }
}

// ================================================================
// MENU FITUR 2: ALOKASI DANA
// Saldo utama hanya digunakan sebagai dasar perhitungan.
// Alokasi tidak mengurangi saldo utama.
// ================================================================
void menuAlokasiDana(int idPenggunaAktif, long long saldoUtama)
{
    if (idPenggunaAktif <= 0)
    {
        cout << "ID pengguna tidak valid.\n";
        return;
    }

    if (saldoUtama < 0)
    {
        cout << "Saldo utama tidak valid.\n";
        return;
    }

    StackAlokasiDana stackAlokasiDana;
    inisialisasiStackAlokasiDana(stackAlokasiDana);
    muatDataAlokasiDana(idPenggunaAktif, stackAlokasiDana);

    int pilihanMenu = 0;
    bool menuBerjalan = true;

    while (menuBerjalan)
    {
        cout << "\n========================================\n";
        cout << "             ALOKASI DANA\n";
        cout << "========================================\n";
        cout << "Saldo utama : Rp" << saldoUtama << '\n';
        cout << "Total alokasi: " << fixed << setprecision(2)
             << hitungTotalPersentaseAlokasi(stackAlokasiDana) << "%\n";
        cout << "1. Tambah alokasi\n";
        cout << "2. Lihat alokasi\n";
        cout << "3. Hapus alokasi terakhir (POP)\n";
        cout << "4. Kembali\n";

        if (!bacaPilihanMenuAlokasi(pilihanMenu))
        {
            break;
        }

        switch (pilihanMenu)
        {
            case 1:
            {
                AlokasiDana dataAlokasi{};
                dataAlokasi.idAlokasi = buatIdAlokasiBerikutnya(stackAlokasiDana);
                dataAlokasi.idPengguna = idPenggunaAktif;
                dataAlokasi.nominalTerpakai = 0;

                cout << "Nama kategori: ";
                getline(cin, dataAlokasi.namaKategori);

                if (dataAlokasi.namaKategori.empty() ||
                    dataAlokasi.namaKategori.find('|') != string::npos)
                {
                    cout << "Nama kategori tidak boleh kosong atau mengandung karakter |.\n";
                    break;
                }

                if (!bacaPersentaseAlokasi(dataAlokasi.persentaseAlokasi))
                {
                    if (cin.eof())
                    {
                        menuBerjalan = false;
                    }
                    break;
                }

                if (!isfinite(dataAlokasi.persentaseAlokasi) ||
                    dataAlokasi.persentaseAlokasi <= 0.0 ||
                    dataAlokasi.persentaseAlokasi > 100.0)
                {
                    cout << "Persentase harus lebih dari 0 dan maksimal 100.\n";
                    break;
                }

                double totalPersentaseBaru =
                    hitungTotalPersentaseAlokasi(stackAlokasiDana) +
                    dataAlokasi.persentaseAlokasi;

                if (totalPersentaseBaru > 100.000001)
                {
                    cout << "Total alokasi tidak boleh melebihi 100%.\n";
                    cout << "Sisa persentase yang tersedia: "
                         << fixed << setprecision(2)
                         << (100.0 - hitungTotalPersentaseAlokasi(stackAlokasiDana))
                         << "%\n";
                    break;
                }

                long double hasilNominal =
                    static_cast<long double>(saldoUtama) *
                    static_cast<long double>(dataAlokasi.persentaseAlokasi) / 100.0L;

                dataAlokasi.nominalAlokasi =
                    static_cast<long long>(hasilNominal + 0.5L);

                if (!pushAlokasiDana(stackAlokasiDana, dataAlokasi))
                {
                    cout << "Memori tidak cukup untuk menambahkan alokasi.\n";
                    break;
                }

                if (!simpanDataAlokasiDana(idPenggunaAktif, stackAlokasiDana))
                {
                    AlokasiDana dataRollback{};
                    popAlokasiDana(stackAlokasiDana, dataRollback);
                    cout << "Gagal menyimpan alokasi. Penambahan dibatalkan.\n";
                    break;
                }

                cout << "\nAlokasi berhasil ditambahkan!\n";
                cout << "ID alokasi      : " << dataAlokasi.idAlokasi << '\n';
                cout << "Kategori        : " << dataAlokasi.namaKategori << '\n';
                cout << "Persentase      : " << fixed << setprecision(2)
                     << dataAlokasi.persentaseAlokasi << "%\n";
                cout << "Nominal alokasi : Rp" << dataAlokasi.nominalAlokasi << '\n';
                cout << "Saldo utama tidak berubah karena alokasi hanya berupa rencana.\n";
                break;
            }

            case 2:
                tampilkanAlokasiDana(stackAlokasiDana);
                break;

            case 3:
            {
                AlokasiDana dataAlokasiTerakhir{};

                if (!popAlokasiDana(stackAlokasiDana, dataAlokasiTerakhir))
                {
                    cout << "Stack alokasi masih kosong. Tidak ada data untuk dihapus.\n";
                    break;
                }

                if (!simpanDataAlokasiDana(idPenggunaAktif, stackAlokasiDana))
                {
                    // Kembalikan data ke TOP jika penyimpanan gagal.
                    pushAlokasiDana(stackAlokasiDana, dataAlokasiTerakhir);
                    cout << "Gagal menyimpan perubahan. Data alokasi dikembalikan.\n";
                    break;
                }

                cout << "Alokasi terakhir berhasil dihapus (POP).\n";
                cout << "Kategori yang dihapus: "
                     << dataAlokasiTerakhir.namaKategori << '\n';
                break;
            }

            case 4:
                menuBerjalan = false;
                break;

            default:
                cout << "Pilihan tidak tersedia. Masukkan angka 1 sampai 4.\n";
                break;
        }
    }

    hapusSemuaStackAlokasiDana(stackAlokasiDana);
}
