#include "target_tabungan.h"
#include "atur_uang_saku.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <string>
#include <new>
#include <exception>

using namespace std;

namespace
{
    // Setiap pengguna menyimpan target tabungannya di file berbeda.
    string namaFileTargetTabungan(int idPengguna)
    {
        return "target_tabungan_" + to_string(idPengguna) + ".txt";
    }

    bool bacaPilihanMenuTarget(int& pilihan)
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

    bool bacaAngkaTarget(int& nilai, const string& pesan)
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

    bool bacaNominalTarget(long long& nominal, const string& pesan)
    {
        while (true)
        {
            cout << pesan;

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

    bool teksTargetValid(const string& teks)
    {
        return !teks.empty() && teks.find('|') == string::npos;
    }

    int buatIdTargetBerikutnya(const StackTargetTabungan& stackTarget)
    {
        int idTerbesar = 0;
        NodeStackTarget* bantuTarget = stackTarget.top;

        while (bantuTarget != nullptr)
        {
            if (bantuTarget->data.idTarget > idTerbesar)
            {
                idTerbesar = bantuTarget->data.idTarget;
            }
            bantuTarget = bantuTarget->next;
        }

        return idTerbesar + 1;
    }

    NodeStackTarget* cariTargetTabungan(StackTargetTabungan& stackTarget, int idTarget)
    {
        NodeStackTarget* bantuTarget = stackTarget.top;

        while (bantuTarget != nullptr)
        {
            if (bantuTarget->data.idTarget == idTarget)
            {
                return bantuTarget;
            }
            bantuTarget = bantuTarget->next;
        }

        return nullptr;
    }

    // Menulis dari node terbawah ke TOP agar urutan Stack pulih saat dibaca.
    void tulisTargetDariBawah(ofstream& fileTarget, const NodeStackTarget* nodeTarget)
    {
        if (nodeTarget == nullptr)
        {
            return;
        }

        tulisTargetDariBawah(fileTarget, nodeTarget->next);

        const TargetTabungan& dataTarget = nodeTarget->data;
        fileTarget << dataTarget.idTarget << '|'
                   << dataTarget.idPengguna << '|'
                   << dataTarget.namaTarget << '|'
                   << dataTarget.nominalTarget << '|'
                   << dataTarget.nominalTerkumpul << '|'
                   << dataTarget.tanggalTarget << '\n';
    }

    bool simpanDataTargetTabungan(int idPengguna,
                                  const StackTargetTabungan& stackTarget)
    {
        ofstream fileTarget(namaFileTargetTabungan(idPengguna), ios::trunc);

        if (!fileTarget.is_open())
        {
            return false;
        }

        tulisTargetDariBawah(fileTarget, stackTarget.top);
        const bool berhasilDisimpan = fileTarget.good();
        fileTarget.close();
        return berhasilDisimpan;
    }

    void muatDataTargetTabungan(int idPengguna, StackTargetTabungan& stackTarget)
    {
        ifstream fileTarget(namaFileTargetTabungan(idPengguna));

        if (!fileTarget.is_open())
        {
            return;
        }

        string barisTarget;
        while (getline(fileTarget, barisTarget))
        {
            if (barisTarget.empty())
            {
                continue;
            }

            stringstream dataBaris(barisTarget);
            string idTargetText;
            string idPenggunaText;
            string namaTarget;
            string nominalTargetText;
            string nominalTerkumpulText;
            string tanggalTarget;

            if (!(getline(dataBaris, idTargetText, '|') &&
                  getline(dataBaris, idPenggunaText, '|') &&
                  getline(dataBaris, namaTarget, '|') &&
                  getline(dataBaris, nominalTargetText, '|') &&
                  getline(dataBaris, nominalTerkumpulText, '|') &&
                  getline(dataBaris, tanggalTarget)))
            {
                continue;
            }

            try
            {
                TargetTabungan dataTarget{};
                dataTarget.idTarget = stoi(idTargetText);
                dataTarget.idPengguna = stoi(idPenggunaText);
                dataTarget.namaTarget = namaTarget;
                dataTarget.nominalTarget = stoll(nominalTargetText);
                dataTarget.nominalTerkumpul = stoll(nominalTerkumpulText);
                dataTarget.tanggalTarget = tanggalTarget;

                if (dataTarget.idTarget > 0 &&
                    dataTarget.idPengguna == idPengguna &&
                    teksTargetValid(dataTarget.namaTarget) &&
                    dataTarget.nominalTarget > 0 &&
                    dataTarget.nominalTerkumpul >= 0 &&
                    dataTarget.nominalTerkumpul <= dataTarget.nominalTarget &&
                    teksTargetValid(dataTarget.tanggalTarget))
                {
                    pushTargetTabungan(stackTarget, dataTarget);
                }
            }
            catch (const exception&)
            {
                cout << "Peringatan: satu data target tidak valid dan dilewati.\n";
            }
        }

        fileTarget.close();
    }
}

void inisialisasiStackTargetTabungan(StackTargetTabungan& stackTarget)
{
    stackTarget.top = nullptr;
    stackTarget.jumlah = 0;
}

bool stackTargetTabunganKosong(const StackTargetTabungan& stackTarget)
{
    return stackTarget.top == nullptr;
}

bool pushTargetTabungan(StackTargetTabungan& stackTarget, const TargetTabungan& dataTarget)
{
    NodeStackTarget* nodeTargetBaru = new (nothrow) NodeStackTarget;

    if (nodeTargetBaru == nullptr)
    {
        return false;
    }

    nodeTargetBaru->data = dataTarget;
    nodeTargetBaru->next = stackTarget.top;
    stackTarget.top = nodeTargetBaru;
    stackTarget.jumlah++;
    return true;
}

bool popTargetTabungan(StackTargetTabungan& stackTarget, TargetTabungan& dataTarget)
{
    if (stackTargetTabunganKosong(stackTarget))
    {
        return false;
    }

    NodeStackTarget* nodeTargetDihapus = stackTarget.top;
    dataTarget = nodeTargetDihapus->data;
    stackTarget.top = nodeTargetDihapus->next;
    delete nodeTargetDihapus;
    stackTarget.jumlah--;
    return true;
}

double hitungPersentaseTargetTabungan(const TargetTabungan& dataTarget)
{
    if (dataTarget.nominalTarget <= 0)
    {
        return 0.0;
    }

    return static_cast<double>(dataTarget.nominalTerkumpul) * 100.0 /
           static_cast<double>(dataTarget.nominalTarget);
}

void tampilkanTargetTabungan(const StackTargetTabungan& stackTarget)
{
    if (stackTargetTabunganKosong(stackTarget))
    {
        cout << "Belum ada target tabungan.\n";
        return;
    }

    cout << "\nDAFTAR TARGET TABUNGAN (TERBARU DI ATAS)\n";
    cout << string(55, '-') << '\n';

    NodeStackTarget* bantuTarget = stackTarget.top;
    while (bantuTarget != nullptr)
    {
        const TargetTabungan& dataTarget = bantuTarget->data;

        cout << "ID target        : " << dataTarget.idTarget << '\n';
        cout << "Nama target      : " << dataTarget.namaTarget << '\n';
        cout << "Nominal target   : Rp" << dataTarget.nominalTarget << '\n';
        cout << "Dana terkumpul   : Rp" << dataTarget.nominalTerkumpul << '\n';
        cout << "Tanggal target   : " << dataTarget.tanggalTarget << '\n';
        cout << "Progress         : " << fixed << setprecision(2)
                  << hitungPersentaseTargetTabungan(dataTarget) << "%\n";

        if (dataTarget.nominalTerkumpul >= dataTarget.nominalTarget)
        {
            cout << "Status           : TARGET TERCAPAI\n";
        }
        else
        {
            cout << "Status           : Dalam proses\n";
        }

        cout << string(55, '-') << '\n';
        bantuTarget = bantuTarget->next;
    }
}

void hapusSemuaStackTargetTabungan(StackTargetTabungan& stackTarget)
{
    TargetTabungan dataTarget{};
    while (popTargetTabungan(stackTarget, dataTarget))
    {
        // Node dibebaskan di dalam popTargetTabungan.
    }
}

void menuTargetTabungan(int idPenggunaAktif, long long& saldoUtama)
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

    StackTargetTabungan stackTarget;
    inisialisasiStackTargetTabungan(stackTarget);
    muatDataTargetTabungan(idPenggunaAktif, stackTarget);

    int pilihanMenu = 0;
    bool menuBerjalan = true;

    while (menuBerjalan)
    {
        cout << "\n========================================\n";
        cout << "             TARGET TABUNGAN\n";
        cout << "========================================\n";
        cout << "Saldo utama: Rp" << saldoUtama << '\n';
        cout << "Jumlah target: " << stackTarget.jumlah << '\n';
        cout << "1. Tambah target tabungan\n";
        cout << "2. Lihat target tabungan\n";
        cout << "3. Setor uang ke target\n";
        cout << "4. Hapus target terbaru (POP)\n";
        cout << "5. Kembali ke dashboard\n";

        if (!bacaPilihanMenuTarget(pilihanMenu))
        {
            break;
        }

        switch (pilihanMenu)
        {
            case 1:
            {
                TargetTabungan dataTarget{};
                dataTarget.idTarget = buatIdTargetBerikutnya(stackTarget);
                dataTarget.idPengguna = idPenggunaAktif;
                dataTarget.nominalTerkumpul = 0;

                cout << "Nama target tabungan: ";
                getline(cin, dataTarget.namaTarget);

                if (!teksTargetValid(dataTarget.namaTarget))
                {
                    cout << "Nama target wajib diisi dan tidak boleh mengandung karakter |.\n";
                    break;
                }

                if (!bacaNominalTarget(dataTarget.nominalTarget, "Nominal target (Rp): "))
                {
                    menuBerjalan = false;
                    break;
                }

                if (dataTarget.nominalTarget <= 0)
                {
                    cout << "Nominal target harus lebih dari 0.\n";
                    break;
                }

                cout << "Tanggal target (DD-MM-YYYY): ";
                getline(cin, dataTarget.tanggalTarget);

                if (!teksTargetValid(dataTarget.tanggalTarget))
                {
                    cout << "Tanggal target wajib diisi dan tidak boleh mengandung karakter |.\n";
                    break;
                }

                if (!pushTargetTabungan(stackTarget, dataTarget))
                {
                    cout << "Memori tidak cukup untuk menambahkan target.\n";
                    break;
                }

                if (!simpanDataTargetTabungan(idPenggunaAktif, stackTarget))
                {
                    TargetTabungan dataRollback{};
                    popTargetTabungan(stackTarget, dataRollback);
                    cout << "Gagal menyimpan target. Penambahan dibatalkan.\n";
                    break;
                }

                cout << "Target tabungan berhasil ditambahkan.\n";
                cout << "ID target: " << dataTarget.idTarget << '\n';
                break;
            }

            case 2:
                tampilkanTargetTabungan(stackTarget);
                break;

            case 3:
            {
                if (stackTargetTabunganKosong(stackTarget))
                {
                    cout << "Belum ada target tabungan. Tambahkan target terlebih dahulu.\n";
                    break;
                }

                int idTarget = 0;
                if (!bacaAngkaTarget(idTarget, "Masukkan ID target: "))
                {
                    menuBerjalan = false;
                    break;
                }

                NodeStackTarget* targetDituju = cariTargetTabungan(stackTarget, idTarget);
                if (targetDituju == nullptr)
                {
                    cout << "Target dengan ID tersebut tidak ditemukan.\n";
                    break;
                }

                if (targetDituju->data.nominalTerkumpul >= targetDituju->data.nominalTarget)
                {
                    cout << "Target tersebut sudah tercapai.\n";
                    break;
                }

                long long nominalSetoran = 0;
                if (!bacaNominalTarget(nominalSetoran, "Nominal setoran (Rp): "))
                {
                    menuBerjalan = false;
                    break;
                }

                if (nominalSetoran <= 0)
                {
                    cout << "Nominal setoran harus lebih dari 0.\n";
                    break;
                }

                if (nominalSetoran > saldoUtama)
                {
                    cout << "Saldo utama tidak mencukupi.\n";
                    break;
                }

                const long long sisaTarget =
                    targetDituju->data.nominalTarget - targetDituju->data.nominalTerkumpul;
                if (nominalSetoran > sisaTarget)
                {
                    cout << "Setoran melebihi sisa target. Sisa target: Rp"
                              << sisaTarget << '\n';
                    break;
                }

                string tanggalSetoran;
                cout << "Tanggal setoran (DD-MM-YYYY): ";
                getline(cin, tanggalSetoran);
                if (!teksTargetValid(tanggalSetoran))
                {
                    cout << "Tanggal setoran wajib diisi dan tidak boleh mengandung karakter |.\n";
                    break;
                }

                const long long saldoSebelumnya = saldoUtama;
                const long long danaTerkumpulSebelumnya = targetDituju->data.nominalTerkumpul;

                saldoUtama -= nominalSetoran;
                targetDituju->data.nominalTerkumpul += nominalSetoran;

                const bool saldoTersimpan = simpanSaldoUtama(idPenggunaAktif, saldoUtama);
                const bool targetTersimpan = simpanDataTargetTabungan(idPenggunaAktif, stackTarget);

                if (!saldoTersimpan || !targetTersimpan)
                {
                    saldoUtama = saldoSebelumnya;
                    targetDituju->data.nominalTerkumpul = danaTerkumpulSebelumnya;
                    simpanSaldoUtama(idPenggunaAktif, saldoUtama);
                    simpanDataTargetTabungan(idPenggunaAktif, stackTarget);
                    cout << "Gagal menyimpan setoran. Perubahan dibatalkan.\n";
                    break;
                }

                const string keterangan = "Setoran target tabungan: " + targetDituju->data.namaTarget;
                if (!catatRiwayatKeuangan(idPenggunaAktif,
                                          JenisTransaksi::TABUNGAN,
                                          nominalSetoran,
                                          tanggalSetoran,
                                          keterangan))
                {
                    saldoUtama = saldoSebelumnya;
                    targetDituju->data.nominalTerkumpul = danaTerkumpulSebelumnya;
                    simpanSaldoUtama(idPenggunaAktif, saldoUtama);
                    simpanDataTargetTabungan(idPenggunaAktif, stackTarget);
                    cout << "Gagal menyimpan riwayat setoran. Perubahan dibatalkan.\n";
                    break;
                }

                cout << "Setoran berhasil dicatat.\n";
                cout << "Saldo utama sekarang: Rp" << saldoUtama << '\n';
                cout << "Dana terkumpul: Rp" << targetDituju->data.nominalTerkumpul << '\n';
                break;
            }

            case 4:
            {
                if (stackTargetTabunganKosong(stackTarget))
                {
                    cout << "Stack target tabungan masih kosong.\n";
                    break;
                }

                // Jangan menghapus target yang sudah berisi uang agar dana tidak hilang.
                if (stackTarget.top->data.nominalTerkumpul > 0)
                {
                    cout << "Target terbaru sudah memiliki dana. Setoran tidak dihapus agar uang tidak hilang.\n";
                    break;
                }

                TargetTabungan targetDihapus{};
                popTargetTabungan(stackTarget, targetDihapus);

                if (!simpanDataTargetTabungan(idPenggunaAktif, stackTarget))
                {
                    pushTargetTabungan(stackTarget, targetDihapus);
                    simpanDataTargetTabungan(idPenggunaAktif, stackTarget);
                    cout << "Gagal menyimpan perubahan. Target dikembalikan.\n";
                    break;
                }

                cout << "Target terbaru berhasil dihapus (POP).\n";
                cout << "Target dihapus: " << targetDihapus.namaTarget << '\n';
                break;
            }

            case 5:
                menuBerjalan = false;
                break;

            default:
                cout << "Pilihan tidak tersedia. Masukkan angka 1 sampai 5.\n";
                break;
        }
    }

    hapusSemuaStackTargetTabungan(stackTarget);
}
