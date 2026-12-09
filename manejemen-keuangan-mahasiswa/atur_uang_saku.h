#ifndef ATUR_UANG_SAKU_H
#define ATUR_UANG_SAKU_H

#include "data.h"
#include <string>

// Membaca saldo utama milik pengguna dari file.
long long muatSaldoUtama(int idPengguna);

// Menyimpan saldo utama milik pengguna ke file.
bool simpanSaldoUtama(int idPengguna, long long saldoUtama);

// Menyimpan catatan transaksi agar dapat dipakai oleh Laporan Keuangan.
bool catatRiwayatKeuangan(int idPengguna,
                          JenisTransaksi jenis,
                          long long nominal,
                          const std::string& tanggal,
                          const std::string& keterangan);

// Menu Fitur 1. saldoUtama menggunakan referensi agar nilai di dashboard ikut berubah.
void menuAturUangSaku(int idPenggunaAktif, long long& saldoUtama);

#endif
