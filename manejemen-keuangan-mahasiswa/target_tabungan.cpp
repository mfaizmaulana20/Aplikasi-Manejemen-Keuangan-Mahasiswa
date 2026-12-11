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

namespace
{
    // Setiap pengguna menyimpan target tabungannya di file berbeda.
    std::string namaFileTargetTabungan(int idPengguna)
    {
        return "target_tabungan_" + std::to_string(idPengguna) + ".txt";
    }

    bool bacaPilihanMenuTarget(int& pilihan)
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

    bool bacaAngkaTarget(int& nilai, const std::string& pesan)
    {
        while (true)
        {
            std::cout << pesan;

            if (std::cin >> nilai)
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

    bool bacaNominalTarget(long long& nominal, const std::string& pesan)
    {
        while (true)
        {
            std::cout << pesan;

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

    bool teksTargetValid(const std::string& teks)
    {
        return !teks.empty() && teks.find('|') == std::string::npos;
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
    void tulisTargetDariBawah(std::ofstream& fileTarget, const NodeStackTarget* nodeTarget)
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
        std::ofstream fileTarget(namaFileTargetTabungan(idPengguna), std::ios::trunc);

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
        std::ifstream fileTarget(namaFileTargetTabungan(idPengguna));

        if (!fileTarget.is_open())
        {
            return;
        }

        std::string barisTarget;
        while (std::getline(fileTarget, barisTarget))
        {
            if (barisTarget.empty())
            {
                continue;
            }

            std::stringstream dataBaris(barisTarget);
            std::string idTargetText;
            std::string idPenggunaText;
            std::string namaTarget;
            std::string nominalTargetText;
            std::string nominalTerkumpulText;
            std::string tanggalTarget;

            if (!(std::getline(dataBaris, idTargetText, '|') &&
                  std::getline(dataBaris, idPenggunaText, '|') &&
                  std::getline(dataBaris, namaTarget, '|') &&
                  std::getline(dataBaris, nominalTargetText, '|') &&
                  std::getline(dataBaris, nominalTerkumpulText, '|') &&
                  std::getline(dataBaris, tanggalTarget)))
            {
                continue;
            }

            try
            {
                TargetTabungan dataTarget{};
                dataTarget.idTarget = std::stoi(idTargetText);
                dataTarget.idPengguna = std::stoi(idPenggunaText);
                dataTarget.namaTarget = namaTarget;
                dataTarget.nominalTarget = std::stoll(nominalTargetText);
                dataTarget.nominalTerkumpul = std::stoll(nominalTerkumpulText);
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
            catch (const std::exception&)
            {
                std::cout << "Peringatan: satu data target tidak valid dan dilewati.\n";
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
    NodeStackTarget* nodeTargetBaru = new (std::nothrow) NodeStackTarget;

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
        std::cout << "Belum ada target tabungan.\n";
        return;
    }

    std::cout << "\nDAFTAR TARGET TABUNGAN (TERBARU DI ATAS)\n";
    std::cout << std::string(55, '-') << '\n';

    NodeStackTarget* bantuTarget = stackTarget.top;
    while (bantuTarget != nullptr)
    {
        const TargetTabungan& dataTarget = bantuTarget->data;

        std::cout << "ID target        : " << dataTarget.idTarget << '\n';
        std::cout << "Nama target      : " << dataTarget.namaTarget << '\n';
        std::cout << "Nominal target   : Rp" << dataTarget.nominalTarget << '\n';
        std::cout << "Dana terkumpul   : Rp" << dataTarget.nominalTerkumpul << '\n';
        std::cout << "Tanggal target   : " << dataTarget.tanggalTarget << '\n';
        std::cout << "Progress         : " << std::fixed << std::setprecision(2)
                  << hitungPersentaseTargetTabungan(dataTarget) << "%\n";

        if (dataTarget.nominalTerkumpul >= dataTarget.nominalTarget)
        {
            std::cout << "Status           : TARGET TERCAPAI\n";
        }
        else
        {
            std::cout << "Status           : Dalam proses\n";
        }

        std::cout << std::string(55, '-') << '\n';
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
        std::cout << "ID pengguna tidak valid.\n";
        return;
    }

    if (saldoUtama < 0)
    {
        std::cout << "Saldo utama tidak valid.\n";
        return;
    }

    StackTargetTabungan stackTarget;
    inisialisasiStackTargetTabungan(stackTarget);
    muatDataTargetTabungan(idPenggunaAktif, stackTarget);

    int pilihanMenu = 0;
    bool menuBerjalan = true;

    while (menuBerjalan)
    {
        std::cout << "\n========================================\n";
        std::cout << "             TARGET TABUNGAN\n";
        std::cout << "========================================\n";
        std::cout << "Saldo utama: Rp" << saldoUtama << '\n';
        std::cout << "Jumlah target: " << stackTarget.jumlah << '\n';
        std::cout << "1. Tambah target tabungan\n";
        std::cout << "2. Lihat target tabungan\n";
        std::cout << "3. Setor uang ke target\n";
        std::cout << "4. Hapus target terbaru (POP)\n";
        std::cout << "5. Kembali ke dashboard\n";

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

                std::cout << "Nama target tabungan: ";
                std::getline(std::cin, dataTarget.namaTarget);

                if (!teksTargetValid(dataTarget.namaTarget))
                {
                    std::cout << "Nama target wajib diisi dan tidak boleh mengandung karakter |.\n";
                    break;
                }

                if (!bacaNominalTarget(dataTarget.nominalTarget, "Nominal target (Rp): "))
                {
                    menuBerjalan = false;
                    break;
                }

                if (dataTarget.nominalTarget <= 0)
                {
                    std::cout << "Nominal target harus lebih dari 0.\n";
                    break;
                }

                std::cout << "Tanggal target (DD-MM-YYYY): ";
                std::getline(std::cin, dataTarget.tanggalTarget);

                if (!teksTargetValid(dataTarget.tanggalTarget))
                {
                    std::cout << "Tanggal target wajib diisi dan tidak boleh mengandung karakter |.\n";
                    break;
                }

                if (!pushTargetTabungan(stackTarget, dataTarget))
                {
                    std::cout << "Memori tidak cukup untuk menambahkan target.\n";
                    break;
                }

                if (!simpanDataTargetTabungan(idPenggunaAktif, stackTarget))
                {
                    TargetTabungan dataRollback{};
                    popTargetTabungan(stackTarget, dataRollback);
                    std::cout << "Gagal menyimpan target. Penambahan dibatalkan.\n";
                    break;
                }

                std::cout << "Target tabungan berhasil ditambahkan.\n";
                std::cout << "ID target: " << dataTarget.idTarget << '\n';
                break;
            }

            case 2:
                tampilkanTargetTabungan(stackTarget);
                break;

            case 3:
            {
                if (stackTargetTabunganKosong(stackTarget))
                {
                    std::cout << "Belum ada target tabungan. Tambahkan target terlebih dahulu.\n";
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
                    std::cout << "Target dengan ID tersebut tidak ditemukan.\n";
                    break;
                }

                if (targetDituju->data.nominalTerkumpul >= targetDituju->data.nominalTarget)
                {
                    std::cout << "Target tersebut sudah tercapai.\n";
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
                    std::cout << "Nominal setoran harus lebih dari 0.\n";
                    break;
                }

                if (nominalSetoran > saldoUtama)
                {
                    std::cout << "Saldo utama tidak mencukupi.\n";
                    break;
                }

                const long long sisaTarget =
                    targetDituju->data.nominalTarget - targetDituju->data.nominalTerkumpul;
                if (nominalSetoran > sisaTarget)
                {
                    std::cout << "Setoran melebihi sisa target. Sisa target: Rp"
                              << sisaTarget << '\n';
                    break;
                }

                std::string tanggalSetoran;
                std::cout << "Tanggal setoran (DD-MM-YYYY): ";
                std::getline(std::cin, tanggalSetoran);
                if (!teksTargetValid(tanggalSetoran))
                {
                    std::cout << "Tanggal setoran wajib diisi dan tidak boleh mengandung karakter |.\n";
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
                    std::cout << "Gagal menyimpan setoran. Perubahan dibatalkan.\n";
                    break;
                }

                const std::string keterangan = "Setoran target tabungan: " + targetDituju->data.namaTarget;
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
                    std::cout << "Gagal menyimpan riwayat setoran. Perubahan dibatalkan.\n";
                    break;
                }

                std::cout << "Setoran berhasil dicatat.\n";
                std::cout << "Saldo utama sekarang: Rp" << saldoUtama << '\n';
                std::cout << "Dana terkumpul: Rp" << targetDituju->data.nominalTerkumpul << '\n';
                break;
            }

            case 4:
            {
                if (stackTargetTabunganKosong(stackTarget))
                {
                    std::cout << "Stack target tabungan masih kosong.\n";
                    break;
                }

                // Jangan menghapus target yang sudah berisi uang agar dana tidak hilang.
                if (stackTarget.top->data.nominalTerkumpul > 0)
                {
                    std::cout << "Target terbaru sudah memiliki dana. Setoran tidak dihapus agar uang tidak hilang.\n";
                    break;
                }

                TargetTabungan targetDihapus{};
                popTargetTabungan(stackTarget, targetDihapus);

                if (!simpanDataTargetTabungan(idPenggunaAktif, stackTarget))
                {
                    pushTargetTabungan(stackTarget, targetDihapus);
                    simpanDataTargetTabungan(idPenggunaAktif, stackTarget);
                    std::cout << "Gagal menyimpan perubahan. Target dikembalikan.\n";
                    break;
                }

                std::cout << "Target terbaru berhasil dihapus (POP).\n";
                std::cout << "Target dihapus: " << targetDihapus.namaTarget << '\n';
                break;
            }

            case 5:
                menuBerjalan = false;
                break;

            default:
                std::cout << "Pilihan tidak tersedia. Masukkan angka 1 sampai 5.\n";
                break;
        }
    }

    hapusSemuaStackTargetTabungan(stackTarget);
}
