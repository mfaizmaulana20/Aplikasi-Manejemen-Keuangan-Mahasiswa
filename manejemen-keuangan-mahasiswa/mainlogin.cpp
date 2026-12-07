#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "data.h"

using namespace std;
//Hakim has joined XD
//agung has joinedxd

// ================================================================
//  DATA PENGGUNA SEMENTARA DI MEMORI
// ================================================================
const int MAKS_PENGGUNA = 55;
Pengguna dataPengguna[MAKS_PENGGUNA];
int jumlahPengguna = 0;

// ================================================================
//  MENYIMPAN DATA PENGGUNA KE FILE
//  Format: idPengguna|username|password
// ================================================================
bool simpanPengguna(const Pengguna& pengguna)
{
    ofstream file("pengguna.txt", ios::app);

    if (!file.is_open())
    {
        return false;
    }

    file << pengguna.idPengguna << "|"
         << pengguna.username << "|"
         << pengguna.password << '\n';

    bool berhasil = file.good();
    file.close();
    return berhasil;
}

// ================================================================
//  MEMBACA DATA PENGGUNA SAAT PROGRAM DIMULAI
// ================================================================
void bacaDataPengguna()
{
    ifstream file("pengguna.txt");
    string baris;

    if (!file.is_open())
    {
        return; // File belum ada; akan dibuat saat registrasi pertama.
    }

    while (jumlahPengguna < MAKS_PENGGUNA && getline(file, baris))
    {
        stringstream data(baris);
        string idText;
        string username;
        string password;

        if (getline(data, idText, '|') &&
            getline(data, username, '|') &&
            getline(data, password))
        {
            try
            {
                Pengguna penggunaBaru;
                penggunaBaru.idPengguna = stoi(idText);
                penggunaBaru.username = username;
                penggunaBaru.password = password;

                // Abaikan baris yang field-nya kosong.
                if (penggunaBaru.idPengguna > 0 &&
                    !penggunaBaru.username.empty() &&
                    !penggunaBaru.password.empty())
                {
                    dataPengguna[jumlahPengguna] = penggunaBaru;
                    jumlahPengguna++;
                }
            }
            catch (const exception&)
            {
                // Abaikan baris file yang format ID-nya tidak valid.
                continue;
            }
        }
    }

    file.close();
}

// ================================================================
//  MEMERIKSA USERNAME DUPLIKAT
// ================================================================
bool usernameSudahTerdaftar(const string& username)
{
    for (int i = 0; i < jumlahPengguna; i++)
    {
        if (dataPengguna[i].username == username)
        {
            return true;
        }
    }

    return false;
}

// ================================================================
//  MEMBUAT ID PENGGUNA OTOMATIS
// ================================================================
int buatIdPengguna()
{
    int idTerbesar = 0;

    for (int i = 0; i < jumlahPengguna; i++)
    {
        if (dataPengguna[i].idPengguna > idTerbesar)
        {
            idTerbesar = dataPengguna[i].idPengguna;
        }
    }

    return idTerbesar + 1;
}

// ================================================================
//  REGISTRASI PENGGUNA
// ================================================================
bool registrasiAkun()
{
    Pengguna penggunaBaru;

    cout << "\n==============================" << endl;
    cout << "       REGISTRASI MONETIX" << endl;
    cout << "==============================" << endl;

    if (jumlahPengguna >= MAKS_PENGGUNA)
    {
        cout << "Kapasitas pengguna sudah penuh!" << endl;
        return false;
    }

    cout << "Buat Username : ";
    cin >> penggunaBaru.username;

    if (usernameSudahTerdaftar(penggunaBaru.username))
    {
        cout << "\nUsername sudah digunakan!" << endl;
        cout << "Silakan gunakan username lain." << endl;
        return false;
    }

    cout << "Buat Password : ";
    cin >> penggunaBaru.password;

    penggunaBaru.idPengguna = buatIdPengguna();

    if (!simpanPengguna(penggunaBaru))
    {
        cout << "\nGagal menyimpan data pengguna!" << endl;
        return false;
    }

    dataPengguna[jumlahPengguna] = penggunaBaru;
    jumlahPengguna++;

    cout << "\nAkun berhasil dibuat!" << endl;
    cout << "ID Pengguna: " << penggunaBaru.idPengguna << endl;
    cout << "Silakan login menggunakan akun tersebut." << endl;

    return true;
}

// ================================================================
//  LOGIN PENGGUNA
//  Mengembalikan idPengguna jika berhasil, -1 jika gagal.
// ================================================================
int loginAkun()
{
    string username;
    string password;

    if (jumlahPengguna == 0)
    {
        cout << "\nBelum ada akun terdaftar." << endl;
        cout << "Silakan daftar terlebih dahulu." << endl;
        return -1;
    }

    cout << "\n==============================" << endl;
    cout << "          LOGIN MONETIX" << endl;
    cout << "==============================" << endl;
    cout << "Username : ";
    cin >> username;
    cout << "Password : ";
    cin >> password;

    for (int i = 0; i < jumlahPengguna; i++)
    {
        if (dataPengguna[i].username == username &&
            dataPengguna[i].password == password)
        {
            cout << "\nLogin berhasil!" << endl;
            cout << "Selamat datang, " << username << "!" << endl;
            cout << "ID Pengguna: " << dataPengguna[i].idPengguna << endl;
            return dataPengguna[i].idPengguna;
        }
    }

    cout << "\nUsername atau password salah!" << endl;
    return -1;
}

// ================================================================
//  DASHBOARD MONETIX
//  Return 1 = logout, Return 0 = keluar dari program.
// ================================================================
int dashboard(int idPenggunaAktif)
{
    int menuDashboard;
    string username = "Pengguna";

    for (int i = 0; i < jumlahPengguna; i++)
    {
        if (dataPengguna[i].idPengguna == idPenggunaAktif)
        {
            username = dataPengguna[i].username;
            break;
        }
    }

    do
    {
        cout << "\n========================================" << endl;
        cout << "             DASHBOARD MONETIX" << endl;
        cout << "========================================" << endl;
        cout << "Selamat datang, " << username << endl;
        cout << "ID Pengguna: " << idPenggunaAktif << endl;
        cout << "----------------------------------------" << endl;
        cout << "1. Profil dan Data Keuangan Mahasiswa" << endl;
        cout << "2. Simulasi Pembagian Uang Saku" << endl;
        cout << "3. Manajemen Biaya Akademik" << endl;
        cout << "4. Kalkulator Patungan Teman" << endl;
        cout << "5. Jadwal Kewajiban Pembayaran" << endl;
        cout << "6. Target Dana Darurat" << endl;
        cout << "7. Catatan Utang Piutang" << endl;
        cout << "8. Manajemen Penghasilan Tambahan" << endl;
        cout << "9. Evaluasi Alokasi Uang Saku" << endl;
        cout << "10. Logout" << endl;
        cout << "11. Exit / Keluar Program" << endl;
        cout << "========================================" << endl;
        cout << "Pilih menu: ";
        cin >> menuDashboard;

        switch (menuDashboard)
        {
            case 1:
                cout << "\nMenu Profil dan Data Keuangan Mahasiswa dipilih." << endl;
                break;
            case 2:
                cout << "\nMenu Simulasi Pembagian Uang Saku dipilih." << endl;
                break;
            case 3:
                cout << "\nMenu Manajemen Biaya Akademik dipilih." << endl;
                break;
            case 4:
                cout << "\nMenu Kalkulator Patungan Teman dipilih." << endl;
                break;
            case 5:
                cout << "\nMenu Jadwal Kewajiban Pembayaran dipilih." << endl;
                break;
            case 6:
                cout << "\nMenu Target Dana Darurat dipilih." << endl;
                break;
            case 7:
                cout << "\nMenu Catatan Utang Piutang dipilih." << endl;
                break;
            case 8:
                cout << "\nMenu Manajemen Penghasilan Tambahan dipilih." << endl;
                break;
            case 9:
                cout << "\nMenu Evaluasi Alokasi Uang Saku dipilih." << endl;
                break;
            case 10:
                cout << "\nBerhasil logout!" << endl;
                return 1;
            case 11:
                cout << "\nTerima kasih telah menggunakan MONETIX!" << endl;
                return 0;
            default:
                cout << "\nPilihan tidak valid!" << endl;
        }
    }
    while (true);
}

// ================================================================
//  PROGRAM UTAMA
// ================================================================
int main()
{
    int menu;
    bacaDataPengguna();

    do
    {
        cout << "\n================================" << endl;
        cout << "            MONETIX" << endl;
        cout << "================================" << endl;
        cout << "1. Login" << endl;
        cout << "2. Daftar" << endl;
        cout << "3. Exit" << endl;
        cout << "================================" << endl;
        cout << "Pilih Menu: ";
        cin >> menu;

        if (menu == 1)
        {
            int idPenggunaAktif = loginAkun();

            if (idPenggunaAktif != -1)
            {
                int hasilDashboard = dashboard(idPenggunaAktif);

                if (hasilDashboard == 0)
                {
                    return 0;
                }
            }
        }
        else if (menu == 2)
        {
            registrasiAkun();
        }
        else if (menu == 3)
        {
            cout << "\nTerima kasih telah menggunakan MONETIX!" << endl;
        }
        else
        {
            cout << "\nPilihan tidak valid!" << endl;
        }
    }
    while (menu != 3);

    return 0;
}
