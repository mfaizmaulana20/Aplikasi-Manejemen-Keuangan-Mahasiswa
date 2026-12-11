#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <exception>
#include "data.h"
#include "atur_uang_saku.h"
#include "alokasi_dana.h"
#include "target_tabungan.h"

using namespace std;


// ================================================================
// DATA SLL PENGGUNA
// ================================================================
NodePengguna* headPengguna = nullptr;
int jumlahPengguna = 0;

// ================================================================
// INPUT ANGKA
// Mengulang permintaan input jika pengguna memasukkan selain angka.
// Mengembalikan false jika input ditutup (EOF).
// ================================================================
bool bacaInputAngka(const string& pesan, int& nilai)
{
    while (true)
    {
        cout << pesan;

        if (cin >> nilai)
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

// ================================================================
// MENAMBAHKAN PENGGUNA KE SLL (INSERT LAST)
// ================================================================
void tambahPenggunaSLL(const Pengguna& penggunaBaru)
{
    NodePengguna* nodePenggunaBaru = new NodePengguna;
    nodePenggunaBaru->data = penggunaBaru;
    nodePenggunaBaru->next = nullptr;

    if (headPengguna == nullptr)
    {
        headPengguna = nodePenggunaBaru;
    }
    else
    {
        NodePengguna* bantuPengguna = headPengguna;

        while (bantuPengguna->next != nullptr)
        {
            bantuPengguna = bantuPengguna->next;
        }

        bantuPengguna->next = nodePenggunaBaru;
    }

    jumlahPengguna++;
}

// ================================================================
// MEMERIKSA USERNAME DUPLIKAT DALAM SLL
// ================================================================
bool usernameSudahTerdaftar(const string& username)
{
    NodePengguna* bantuPengguna = headPengguna;

    while (bantuPengguna != nullptr)
    {
        if (bantuPengguna->data.username == username)
        {
            return true;
        }

        bantuPengguna = bantuPengguna->next;
    }

    return false;
}

// ================================================================
// MEMERIKSA ID PENGGUNA DUPLIKAT DALAM SLL
// ================================================================
bool idPenggunaSudahTerdaftar(int idPengguna)
{
    NodePengguna* bantuPengguna = headPengguna;

    while (bantuPengguna != nullptr)
    {
        if (bantuPengguna->data.idPengguna == idPengguna)
        {
            return true;
        }

        bantuPengguna = bantuPengguna->next;
    }

    return false;
}

// ================================================================
// MEMBACA DATA PENGGUNA DARI FILE KE SLL
// Format file: idPengguna|username|password
// ================================================================
void bacaDataPengguna()
{
    ifstream filePengguna("pengguna.txt");

    if (!filePengguna.is_open())
    {
        return; // File dibuat otomatis ketika registrasi pertama.
    }

    string barisDataPengguna;

    while (getline(filePengguna, barisDataPengguna))
    {
        if (barisDataPengguna.empty())
        {
            continue;
        }

        stringstream streamPengguna(barisDataPengguna);
        string teksIdPengguna;
        string username;
        string password;

        if (getline(streamPengguna, teksIdPengguna, '|') &&
            getline(streamPengguna, username, '|') &&
            getline(streamPengguna, password))
        {
            try
            {
                Pengguna penggunaBaru{};
                size_t posisiAkhir = 0;

                penggunaBaru.idPengguna = stoi(teksIdPengguna, &posisiAkhir);

                // Pastikan seluruh isi kolom ID berupa angka.
                if (posisiAkhir != teksIdPengguna.size())
                {
                    continue;
                }

                penggunaBaru.username = username;
                penggunaBaru.password = password;

                if (penggunaBaru.idPengguna > 0 &&
                    !penggunaBaru.username.empty() &&
                    !penggunaBaru.password.empty() &&
                    !usernameSudahTerdaftar(penggunaBaru.username) &&
                    !idPenggunaSudahTerdaftar(penggunaBaru.idPengguna))
                {
                    tambahPenggunaSLL(penggunaBaru);
                }
            }
            catch (const exception&)
            {
                cerr << "Peringatan: data pengguna tidak valid dan dilewati.\n";
            }
        }
    }

    filePengguna.close();
}

// ================================================================
// MENYIMPAN PENGGUNA KE FILE
// ================================================================
bool simpanPengguna(const Pengguna& penggunaBaru)
{
    ofstream filePengguna("pengguna.txt", ios::app);

    if (!filePengguna.is_open())
    {
        return false;
    }

    filePengguna << penggunaBaru.idPengguna << '|'
                 << penggunaBaru.username << '|'
                 << penggunaBaru.password << '\n';

    bool berhasilDisimpan = filePengguna.good();
    filePengguna.close();

    return berhasilDisimpan;
}

// ================================================================
// MEMBUAT ID PENGGUNA OTOMATIS
// ================================================================
int buatIdPengguna()
{
    int idPenggunaTerbesar = 0;
    NodePengguna* bantuPengguna = headPengguna;

    while (bantuPengguna != nullptr)
    {
        if (bantuPengguna->data.idPengguna > idPenggunaTerbesar)
        {
            idPenggunaTerbesar = bantuPengguna->data.idPengguna;
        }

        bantuPengguna = bantuPengguna->next;
    }

    return idPenggunaTerbesar + 1;
}

// ================================================================
// REGISTRASI PENGGUNA
// ================================================================
bool registrasiAkun()
{
    Pengguna penggunaBaru{};

    cout << "\n==============================\n";
    cout << "       REGISTRASI MONETIX\n";
    cout << "==============================\n";

    cout << "Buat Username : ";
    if (!(cin >> penggunaBaru.username))
    {
        return false;
    }

    if (usernameSudahTerdaftar(penggunaBaru.username))
    {
        cout << "Username sudah digunakan. Silakan gunakan username lain.\n";
        return false;
    }

    cout << "Buat Password : ";
    if (!(cin >> penggunaBaru.password))
    {
        return false;
    }

    // Karakter | digunakan sebagai pemisah kolom pada file.
    if (penggunaBaru.username.find('|') != string::npos ||
        penggunaBaru.password.find('|') != string::npos)
    {
        cout << "Username dan password tidak boleh mengandung karakter |.\n";
        return false;
    }

    penggunaBaru.idPengguna = buatIdPengguna();

    // Simpan file lebih dahulu agar SLL tidak berisi data yang gagal disimpan.
    if (!simpanPengguna(penggunaBaru))
    {
        cout << "Gagal menyimpan data pengguna.\n";
        return false;
    }

    tambahPenggunaSLL(penggunaBaru);

    cout << "\nAkun berhasil dibuat!\n";
    cout << "ID Pengguna: " << penggunaBaru.idPengguna << '\n';
    cout << "Silakan login menggunakan akun yang baru dibuat.\n";

    return true;
}

// ================================================================
// LOGIN PENGGUNA DENGAN MENELUSURI SLL
// Mengembalikan idPengguna jika berhasil, -1 jika gagal.
// ================================================================
int loginAkun()
{
    if (headPengguna == nullptr)
    {
        cout << "\nBelum ada akun terdaftar. Silakan daftar terlebih dahulu.\n";
        return -1;
    }

    string usernameInput;
    string passwordInput;

    cout << "\n==============================\n";
    cout << "          LOGIN MONETIX\n";
    cout << "==============================\n";

    cout << "Username : ";
    if (!(cin >> usernameInput))
    {
        return -1;
    }

    cout << "Password : ";
    if (!(cin >> passwordInput))
    {
        return -1;
    }

    NodePengguna* bantuPengguna = headPengguna;

    while (bantuPengguna != nullptr)
    {
        if (bantuPengguna->data.username == usernameInput &&
            bantuPengguna->data.password == passwordInput)
        {
            cout << "\nLogin berhasil!\n";
            cout << "Selamat datang, " << bantuPengguna->data.username << "!\n";
            cout << "ID Pengguna: " << bantuPengguna->data.idPengguna << '\n';

            return bantuPengguna->data.idPengguna;
        }

        bantuPengguna = bantuPengguna->next;
    }

    cout << "\nUsername atau password salah. Silakan coba login kembali.\n";
    return -1;
}

// ================================================================
// DASHBOARD MONETIX
// Fitur 1-8 masih berupa placeholder sampai modul selesai dibuat.
// Return 1 = Logout, Return 0 = Keluar dari program.
// ================================================================
int dashboard(int idPenggunaAktif)
{
    int pilihanMenuDashboard;
    string usernameAktif = "Pengguna";

    // Mencari data pengguna aktif melalui SLL.
    NodePengguna* bantuPengguna = headPengguna;

    while (bantuPengguna != nullptr)
    {
        if (bantuPengguna->data.idPengguna == idPenggunaAktif)
        {
            usernameAktif = bantuPengguna->data.username;
            break;
        }

        bantuPengguna = bantuPengguna->next;
    }

    long long saldoUtama = muatSaldoUtama(idPenggunaAktif);

    while (true)
    {
        cout << "\n========================================\n";
        cout << "             DASHBOARD MONETIX\n";
        cout << "========================================\n";
        cout << "Selamat datang, " << usernameAktif << '\n';
        cout << "ID Pengguna: " << idPenggunaAktif << '\n';
        cout << "----------------------------------------\n";
        cout << "1. Atur Uang Saku\n";
        cout << "2. Alokasi Dana\n";
        cout << "3. Target Tabungan\n";
        cout << "4. Catatan Pengeluaran Tugas Kuliah\n";
        cout << "5. Rencana Kebutuhan Bulanan\n";
        cout << "6. Catatan Belanja\n";
        cout << "7. Pengeluaran Rutin\n";
        cout << "8. Laporan Keuangan\n";
        cout << "9. Logout\n";
        cout << "10. Keluar dari Program\n";
        cout << "========================================\n";

        if (!bacaInputAngka("Pilih menu: ", pilihanMenuDashboard))
        {
            return 0;
        }

        switch (pilihanMenuDashboard)
        {
            case 1:
                menuAturUangSaku(idPenggunaAktif, saldoUtama);
                break;

            case 2:
                menuAlokasiDana(idPenggunaAktif, saldoUtama);
                break;

            case 3:
                menuTargetTabungan(idPenggunaAktif, saldoUtama);
                break;

            case 4:
                cout << "\nFitur Catatan Pengeluaran Tugas Kuliah belum diimplementasikan.\n";
                break;

            case 5:
                cout << "\nFitur Rencana Kebutuhan Bulanan belum diimplementasikan.\n";
                break;

            case 6:
                cout << "\nFitur Catatan Belanja belum diimplementasikan.\n";
                break;

            case 7:
                cout << "\nFitur Pengeluaran Rutin belum diimplementasikan.\n";
                break;

            case 8:
                cout << "\nFitur Laporan Keuangan belum diimplementasikan.\n";
                break;

            case 9:
                cout << "\nBerhasil logout!\n";
                return 1;

            case 10:
                cout << "\nTerima kasih telah menggunakan MONETIX!\n";
                return 0;

            default:
                cout << "\nPilihan tidak tersedia. Masukkan angka 1 sampai 10.\n";
                break;
        }
    }
}

// ================================================================
// MENGHAPUS SEMUA NODE SLL DARI MEMORI
// ================================================================
void hapusSemuaPengguna()
{
    while (headPengguna != nullptr)
    {
        NodePengguna* nodePenggunaDihapus = headPengguna;
        headPengguna = headPengguna->next;
        delete nodePenggunaDihapus;
    }

    jumlahPengguna = 0;
}

// ================================================================
// PROGRAM UTAMA
// ================================================================
int main()
{
    bacaDataPengguna();

    bool programBerjalan = true;

    while (programBerjalan)
    {
        int pilihanMenuAwal;

        cout << "\n================================\n";
        cout << "        SELAMAT DATANG DI MONETIX\n";
        cout << "================================\n";
        cout << "Jumlah pengguna terdaftar: " << jumlahPengguna << '\n';
        cout << "1. Login\n";
        cout << "2. Daftar\n";
        cout << "3. Exit\n";
        cout << "================================\n";

        if (!bacaInputAngka("Pilih menu: ", pilihanMenuAwal))
        {
            break;
        }

        switch (pilihanMenuAwal)
        {
            case 1:
            {
                int idPenggunaAktif = loginAkun();

                if (idPenggunaAktif != -1)
                {
                    int statusDashboard = dashboard(idPenggunaAktif);

                    if (statusDashboard == 0)
                    {
                        programBerjalan = false;
                    }
                }
                break;
            }

            case 2:
                registrasiAkun();
                break;

            case 3:
                cout << "\nTerima kasih telah menggunakan MONETIX!\n";
                programBerjalan = false;
                break;

            default:
                cout << "\nPilihan tidak tersedia. Masukkan angka 1 sampai 3.\n";
                break;
        }
    }

    hapusSemuaPengguna();
    return 0;
}
