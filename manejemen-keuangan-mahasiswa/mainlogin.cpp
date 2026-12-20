#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <limits>
#include <exception>
#include <cstdio>
#include <filesystem>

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
// MEMERIKSA NIM DUPLIKAT DALAM SLL
// Akun lama tanpa NIM tidak menghalangi pendaftaran NIM baru.
// ================================================================
bool nimSudahTerdaftar(const string& nim)
{
    NodePengguna* bantuPengguna = headPengguna;

    while (bantuPengguna != nullptr)
    {
        if (!bantuPengguna->data.nim.empty() &&
            bantuPengguna->data.nim == nim)
        {
            return true;
        }

        bantuPengguna = bantuPengguna->next;
    }

    return false;
}

// NIM disimpan sebagai string agar format dan kemungkinan angka 0 di depan tetap terjaga.
bool nimBerisiAngka(const string& nim)
{
    return !nim.empty() && all_of(nim.begin(), nim.end(), [](unsigned char karakter)
    {
        return isdigit(karakter) != 0;
    });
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
// Format lama : idPengguna|username|password
// Format baru : idPengguna|nim|namaMahasiswa|username|password
// Vector digunakan untuk menampung kolom hasil pemisahan baris.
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
        vector<string> kolomPengguna;
        string nilaiKolom;

        while (getline(streamPengguna, nilaiKolom, '|'))
        {
            kolomPengguna.push_back(nilaiKolom);
        }

        try
        {
            Pengguna penggunaBaru{};
            size_t posisiAkhir = 0;

            if (kolomPengguna.size() == 3)
            {
                // Kompatibilitas dengan akun lama.
                penggunaBaru.idPengguna = stoi(kolomPengguna[0], &posisiAkhir);
                if (posisiAkhir != kolomPengguna[0].size())
                {
                    continue;
                }

                penggunaBaru.nim = "";
                penggunaBaru.namaMahasiswa = "";
                penggunaBaru.username = kolomPengguna[1];
                penggunaBaru.password = kolomPengguna[2];
            }
            else if (kolomPengguna.size() == 5)
            {
                // Format akun baru yang sudah memiliki NIM dan nama.
                penggunaBaru.idPengguna = stoi(kolomPengguna[0], &posisiAkhir);
                if (posisiAkhir != kolomPengguna[0].size())
                {
                    continue;
                }

                penggunaBaru.nim = kolomPengguna[1];
                penggunaBaru.namaMahasiswa = kolomPengguna[2];
                penggunaBaru.username = kolomPengguna[3];
                penggunaBaru.password = kolomPengguna[4];
            }
            else
            {
                // Lewati baris dengan jumlah kolom yang tidak sesuai.
                continue;
            }

            if (penggunaBaru.idPengguna > 0 &&
                !penggunaBaru.username.empty() &&
                !penggunaBaru.password.empty() &&
                !usernameSudahTerdaftar(penggunaBaru.username) &&
                !idPenggunaSudahTerdaftar(penggunaBaru.idPengguna) &&
                (penggunaBaru.nim.empty() || !nimSudahTerdaftar(penggunaBaru.nim)))
            {
                tambahPenggunaSLL(penggunaBaru);
            }
        }
        catch (const exception&)
        {
            cerr << "Peringatan: data pengguna tidak valid dan dilewati.\n";
        }
    }

    filePengguna.close();
}

// ================================================================
// MENYIMPAN PENGGUNA KE FILE
// Format baru: idPengguna|nim|namaMahasiswa|username|password
// ================================================================
bool simpanPengguna(const Pengguna& penggunaBaru)
{
    ofstream filePengguna("pengguna.txt", ios::app);

    if (!filePengguna.is_open())
    {
        return false;
    }

    filePengguna << penggunaBaru.idPengguna << '|'
                 << penggunaBaru.nim << '|'
                 << penggunaBaru.namaMahasiswa << '|'
                 << penggunaBaru.username << '|'
                 << penggunaBaru.password << '\n';

    bool berhasilDisimpan = filePengguna.good();
    filePengguna.close();

    return berhasilDisimpan && !filePengguna.fail();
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

    cout << "\n========================================\n";
    cout << "             REGISTRASI MONETIX\n";
    cout << "========================================\n";

    cout << "NIM             : ";
    if (!(cin >> penggunaBaru.nim))
    {
        return false;
    }

    if (!nimBerisiAngka(penggunaBaru.nim) ||
        nimSudahTerdaftar(penggunaBaru.nim))
    {
        cout << "NIM harus berisi angka dan belum pernah terdaftar.\n";
        return false;
    }

    cout << "Nama lengkap    : ";
    cin >> ws;
    if (!getline(cin, penggunaBaru.namaMahasiswa) ||
        penggunaBaru.namaMahasiswa.find_first_not_of(" \t") == string::npos ||
        penggunaBaru.namaMahasiswa.find('|') != string::npos)
    {
        cout << "Nama mahasiswa tidak valid.\n";
        return false;
    }

    cout << "Buat Username   : ";
    if (!(cin >> penggunaBaru.username))
    {
        return false;
    }

    if (penggunaBaru.username.find('|') != string::npos ||
        usernameSudahTerdaftar(penggunaBaru.username))
    {
        cout << "Username tidak valid atau sudah digunakan.\n";
        return false;
    }

    cout << "Buat Password   : ";
    if (!(cin >> penggunaBaru.password))
    {
        return false;
    }

    if (penggunaBaru.password.empty() ||
        penggunaBaru.password.find('|') != string::npos)
    {
        cout << "Password tidak valid.\n";
        return false;
    }

    penggunaBaru.idPengguna = buatIdPengguna();

    // Simpan ke file lebih dahulu agar SLL tidak berisi data yang gagal disimpan.
    if (!simpanPengguna(penggunaBaru))
    {
        cout << "Gagal menyimpan data pengguna.\n";
        return false;
    }

    tambahPenggunaSLL(penggunaBaru);

    cout << "\nRegistrasi berhasil!\n";
    cout << "ID Pengguna : " << penggunaBaru.idPengguna << '\n';
    cout << "NIM         : " << penggunaBaru.nim << '\n';
    cout << "Nama        : " << penggunaBaru.namaMahasiswa << '\n';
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

    cout << "\n========================================\n";
    cout << "                LOGIN MONETIX\n";
    cout << "========================================\n";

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
            if (!bantuPengguna->data.namaMahasiswa.empty())
            {
                cout << "Selamat datang, " << bantuPengguna->data.namaMahasiswa << "!\n";
            }
            else
            {
                cout << "Selamat datang, " << bantuPengguna->data.username << "!\n";
            }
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
// Return 1 = Logout, Return 0 = Keluar dari program.
// ================================================================
int dashboard(int idPenggunaAktif)
{
    int pilihanMenuDashboard;
    string namaMahasiswaAktif = "Belum diisi";
    string nimAktif = "Belum diisi";
    string usernameAktif = "Pengguna";

    // Mencari data pengguna aktif melalui SLL.
    NodePengguna* bantuPengguna = headPengguna;

    while (bantuPengguna != nullptr)
    {
        if (bantuPengguna->data.idPengguna == idPenggunaAktif)
        {
            if (!bantuPengguna->data.namaMahasiswa.empty())
            {
                namaMahasiswaAktif = bantuPengguna->data.namaMahasiswa;
            }
            if (!bantuPengguna->data.nim.empty())
            {
                nimAktif = bantuPengguna->data.nim;
            }
            usernameAktif = bantuPengguna->data.username;
            break;
        }

        bantuPengguna = bantuPengguna->next;
    }

    if (bantuPengguna == nullptr)
    {
        cout << "Data pengguna aktif tidak ditemukan.\n";
        return 1;
    }

    long long saldoUtama = muatSaldoUtama(idPenggunaAktif);

    while (true)
    {
        cout << "\n========================================\n";
        cout << "             DASHBOARD MONETIX\n";
        cout << "========================================\n";
        cout << "Nama Mahasiswa : " << namaMahasiswaAktif << '\n';
        cout << "NIM            : " << nimAktif << '\n';
        cout << "Username       : " << usernameAktif << '\n';
        cout << "ID Pengguna    : " << idPenggunaAktif << '\n';
        cout << "Saldo Utama    : Rp" << saldoUtama << '\n';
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
// MEMERIKSA APAKAH FILE ADA
// ================================================================
bool fileAda(const string& namaFile, bool& ada)
{
    error_code kesalahan;
    ada = filesystem::exists(namaFile, kesalahan);
    return !kesalahan;
}

// ================================================================
// MEMBACA ID PENGGUNA DARI BARIS FILE PENGGUNA
// ================================================================
bool ambilIdPenggunaDariBaris(const string& baris, int& idPengguna)
{
    stringstream dataBaris(baris);
    string idText;

    if (!getline(dataBaris, idText, '|'))
    {
        return false;
    }

    try
    {
        size_t posisiAkhir = 0;
        int idDibaca = stoi(idText, &posisiAkhir);

        if (posisiAkhir != idText.size())
        {
            return false;
        }

        idPengguna = idDibaca;
        return true;
    }
    catch (const exception&)
    {
        return false;
    }
}

// ================================================================
// MEMBUAT FILE PENGGUNA BARU TANPA AKUN YANG AKAN DIHAPUS
// Baris lama maupun baru dipertahankan sesuai format aslinya.
// ================================================================
bool buatFilePenggunaTanpaAkun(int idPengguna, const string& namaFileSementara)
{
    ifstream fileAsli("pengguna.txt");
    if (!fileAsli.is_open())
    {
        return false;
    }

    ofstream fileSementara(namaFileSementara, ios::trunc);
    if (!fileSementara.is_open())
    {
        return false;
    }

    string baris;
    int jumlahAkunCocok = 0;

    while (getline(fileAsli, baris))
    {
        int idDibaca = 0;
        if (ambilIdPenggunaDariBaris(baris, idDibaca) && idDibaca == idPengguna)
        {
            jumlahAkunCocok++;
            continue;
        }

        fileSementara << baris << '\n';
    }

    bool pembacaanBerhasil = !fileAsli.bad();
    fileAsli.close();
    fileSementara.close();

    return pembacaanBerhasil && !fileSementara.fail() && jumlahAkunCocok == 1;
}

// ================================================================
// MEMBUAT RIWAYAT BARU TANPA TRANSAKSI MILIK AKUN YANG DIHAPUS
// Format riwayat: idTransaksi|idPengguna|jenis|nominal|tanggal|keterangan
// ================================================================
bool buatFileRiwayatTanpaAkun(int idPengguna, const string& namaFileSementara)
{
    ifstream fileAsli("riwayat_keuangan.txt");
    if (!fileAsli.is_open())
    {
        return false;
    }

    ofstream fileSementara(namaFileSementara, ios::trunc);
    if (!fileSementara.is_open())
    {
        return false;
    }

    string baris;
    while (getline(fileAsli, baris))
    {
        stringstream dataBaris(baris);
        string idTransaksiText;
        string idPenggunaText;
        bool riwayatAkunIni = false;

        if (getline(dataBaris, idTransaksiText, '|') &&
            getline(dataBaris, idPenggunaText, '|'))
        {
            try
            {
                size_t posisiAkhir = 0;
                int idDibaca = stoi(idPenggunaText, &posisiAkhir);

                if (posisiAkhir == idPenggunaText.size() && idDibaca == idPengguna)
                {
                    riwayatAkunIni = true;
                }
            }
            catch (const exception&)
            {
                // Baris riwayat yang tidak valid tetap dipertahankan.
            }
        }

        if (!riwayatAkunIni)
        {
            fileSementara << baris << '\n';
        }
    }

    bool pembacaanBerhasil = !fileAsli.bad();
    fileAsli.close();
    fileSementara.close();

    return pembacaanBerhasil && !fileSementara.fail();
}

// ================================================================
// MEMINDAHKAN FILE ASLI KE FILE CADANGAN SEMENTARA
// ================================================================
bool pindahkanKeBackup(const string& namaFile,
                       const string& namaBackup,
                       bool& berhasilDipindah)
{
    berhasilDipindah = false;

    bool fileAsliAda = false;
    bool fileBackupAda = false;

    if (!fileAda(namaFile, fileAsliAda) || !fileAda(namaBackup, fileBackupAda))
    {
        return false;
    }

    if (fileBackupAda)
    {
        return false; // Jangan menimpa backup dari proses sebelumnya.
    }

    if (!fileAsliAda)
    {
        return true;
    }

    if (rename(namaFile.c_str(), namaBackup.c_str()) != 0)
    {
        return false;
    }

    berhasilDipindah = true;
    return true;
}

// ================================================================
// MEMULIHKAN FILE DARI CADANGAN JIKA PROSES PENGHAPUSAN GAGAL
// ================================================================
bool pulihkanBackup(const string& namaFile,
                    const string& namaBackup,
                    bool berhasilDipindah)
{
    if (!berhasilDipindah)
    {
        return true;
    }

    // Hapus file tujuan baru jika ada sebelum memulihkan file lama.
    if (remove(namaFile.c_str()) != 0)
    {
        bool fileTujuanAda = false;
        if (!fileAda(namaFile, fileTujuanAda) || fileTujuanAda)
        {
            return false;
        }
    }

    return rename(namaBackup.c_str(), namaFile.c_str()) == 0;
}

// ================================================================
// HAPUS AKUN DAN DATA KEUANGAN MILIK PENGGUNA
// ================================================================
bool hapusAkun()
{
    if (headPengguna == nullptr)
    {
        cout << "Belum ada akun yang dapat dihapus.\n";
        return false;
    }

    string usernameInput;
    string passwordInput;

    cout << "\n========== HAPUS AKUN MONETIX ==========\n";
    cout << "Masukkan username: ";
    if (!(cin >> usernameInput))
    {
        return false;
    }

    cout << "Masukkan password: ";
    if (!(cin >> passwordInput))
    {
        return false;
    }

    NodePengguna* akunDihapus = headPengguna;
    NodePengguna* nodeSebelumnya = nullptr;

    while (akunDihapus != nullptr)
    {
        if (akunDihapus->data.username == usernameInput &&
            akunDihapus->data.password == passwordInput)
        {
            break;
        }

        nodeSebelumnya = akunDihapus;
        akunDihapus = akunDihapus->next;
    }

    if (akunDihapus == nullptr)
    {
        cout << "Username atau password salah. Akun tidak dihapus.\n";
        return false;
    }

    const int idPenggunaDihapus = akunDihapus->data.idPengguna;
    const string namaPenggunaDihapus = akunDihapus->data.namaMahasiswa.empty()
        ? akunDihapus->data.username
        : akunDihapus->data.namaMahasiswa;

    char konfirmasi;
    cout << "Yakin menghapus akun '" << namaPenggunaDihapus
         << "' beserta data keuangannya? (Y/N): ";
    if (!(cin >> konfirmasi))
    {
        return false;
    }

    if (konfirmasi != 'Y' && konfirmasi != 'y')
    {
        cout << "Penghapusan akun dibatalkan.\n";
        return false;
    }

    const string filePenggunaSementara =
        "pengguna.txt.hapus_tmp_" + to_string(idPenggunaDihapus);
    const string fileRiwayatSementara =
        "riwayat_keuangan.txt.hapus_tmp_" + to_string(idPenggunaDihapus);

    const string fileAsli[5] = {
        "pengguna.txt",
        "riwayat_keuangan.txt",
        "saldo_utama_" + to_string(idPenggunaDihapus) + ".txt",
        "alokasi_dana_" + to_string(idPenggunaDihapus) + ".txt",
        "target_tabungan_" + to_string(idPenggunaDihapus) + ".txt"
    };

    string fileBackup[5];
    for (int i = 0; i < 5; i++)
    {
        fileBackup[i] = fileAsli[i] + ".hapus_backup_" + to_string(idPenggunaDihapus);
    }

    bool filePenggunaTmpAda = false;
    bool fileRiwayatAda = false;
    bool fileRiwayatTmpAda = false;

    if (!fileAda(filePenggunaSementara, filePenggunaTmpAda) ||
        !fileAda("riwayat_keuangan.txt", fileRiwayatAda))
    {
        cout << "Tidak dapat memeriksa file data. Penghapusan dibatalkan.\n";
        return false;
    }

    if (filePenggunaTmpAda)
    {
        cout << "File sementara penghapusan sudah ada. Periksa file tersebut terlebih dahulu.\n";
        return false;
    }

    if (fileRiwayatAda)
    {
        if (!fileAda(fileRiwayatSementara, fileRiwayatTmpAda))
        {
            cout << "Tidak dapat memeriksa file sementara riwayat.\n";
            return false;
        }

        if (fileRiwayatTmpAda)
        {
            cout << "File sementara riwayat sudah ada. Periksa file tersebut terlebih dahulu.\n";
            return false;
        }
    }

    if (!buatFilePenggunaTanpaAkun(idPenggunaDihapus, filePenggunaSementara))
    {
        remove(filePenggunaSementara.c_str());
        cout << "Gagal menyiapkan data akun. Penghapusan dibatalkan.\n";
        return false;
    }

    if (fileRiwayatAda &&
        !buatFileRiwayatTanpaAkun(idPenggunaDihapus, fileRiwayatSementara))
    {
        remove(filePenggunaSementara.c_str());
        remove(fileRiwayatSementara.c_str());
        cout << "Gagal menyiapkan riwayat keuangan. Penghapusan dibatalkan.\n";
        return false;
    }

    bool fileDipindah[5] = {false, false, false, false, false};
    bool prosesBackupBerhasil = true;

    for (int i = 0; i < 5 && prosesBackupBerhasil; i++)
    {
        prosesBackupBerhasil = pindahkanKeBackup(fileAsli[i], fileBackup[i], fileDipindah[i]);
    }

    if (!prosesBackupBerhasil)
    {
        bool pemulihanBerhasil = true;
        for (int i = 4; i >= 0; i--)
        {
            if (!pulihkanBackup(fileAsli[i], fileBackup[i], fileDipindah[i]))
            {
                pemulihanBerhasil = false;
            }
        }

        remove(filePenggunaSementara.c_str());
        remove(fileRiwayatSementara.c_str());
        cout << "Gagal mengamankan file data. Penghapusan dibatalkan.\n";
        if (!pemulihanBerhasil)
        {
            cout << "Peringatan: sebagian file cadangan perlu dipulihkan secara manual.\n";
        }
        return false;
    }

    bool penggunaBaruTerpasang = false;
    if (rename(filePenggunaSementara.c_str(), "pengguna.txt") == 0)
    {
        penggunaBaruTerpasang = true;
    }
    else
    {
        prosesBackupBerhasil = false;
    }

    bool riwayatBaruTerpasang = false;
    if (prosesBackupBerhasil && fileRiwayatAda)
    {
        if (rename(fileRiwayatSementara.c_str(), "riwayat_keuangan.txt") == 0)
        {
            riwayatBaruTerpasang = true;
        }
        else
        {
            prosesBackupBerhasil = false;
        }
    }

    if (!prosesBackupBerhasil)
    {
        if (riwayatBaruTerpasang)
        {
            remove("riwayat_keuangan.txt");
        }
        if (penggunaBaruTerpasang)
        {
            remove("pengguna.txt");
        }

        bool pemulihanBerhasil = true;
        for (int i = 4; i >= 0; i--)
        {
            if (!pulihkanBackup(fileAsli[i], fileBackup[i], fileDipindah[i]))
            {
                pemulihanBerhasil = false;
            }
        }

        remove(filePenggunaSementara.c_str());
        remove(fileRiwayatSementara.c_str());
        cout << "Gagal memperbarui file akun atau riwayat. Penghapusan dibatalkan.\n";
        if (!pemulihanBerhasil)
        {
            cout << "Peringatan: sebagian file cadangan perlu dipulihkan secara manual.\n";
        }
        return false;
    }

    // Penghapusan sudah tersimpan; hapus file backup, termasuk data keuangan akun.
    bool semuaBackupTerhapus = true;
    for (int i = 0; i < 5; i++)
    {
        if (fileDipindah[i] && remove(fileBackup[i].c_str()) != 0)
        {
            semuaBackupTerhapus = false;
        }
    }

    // Hapus node akun dari SLL agar akun tidak dapat login lagi.
    if (nodeSebelumnya == nullptr)
    {
        headPengguna = akunDihapus->next;
    }
    else
    {
        nodeSebelumnya->next = akunDihapus->next;
    }

    delete akunDihapus;
    jumlahPengguna--;

    cout << "\nAkun '" << namaPenggunaDihapus << "' berhasil dihapus.\n";
    cout << "Data saldo, alokasi, target tabungan, dan riwayat akun tersebut ikut dihapus.\n";

    if (!semuaBackupTerhapus)
    {
        cout << "Peringatan: ada file .hapus_backup yang belum terhapus. Periksa folder proyek.\n";
    }

    return true;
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

        cout << "\n========================================\n";
        cout << "        SELAMAT DATANG DI MONETIX\n";
        cout << "========================================\n";
        cout << "Jumlah pengguna terdaftar: " << jumlahPengguna << '\n';
        cout << "1. Login\n";
        cout << "2. Daftar\n";
        cout << "3. Hapus Akun\n";
        cout << "4. Exit\n";
        cout << "========================================\n";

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
                hapusAkun();
                break;

            case 4:
                cout << "\nTerima kasih telah menggunakan MONETIX!\n";
                programBerjalan = false;
                break;

            default:
                cout << "\nPilihan tidak tersedia. Masukkan angka 1 sampai 4.\n";
                break;
        }
    }

    hapusSemuaPengguna();
    return 0;
}
