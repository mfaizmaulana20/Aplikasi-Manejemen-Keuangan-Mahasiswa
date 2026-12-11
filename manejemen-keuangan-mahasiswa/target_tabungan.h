#ifndef TARGET_TABUNGAN_H
#define TARGET_TABUNGAN_H

#include "data.h"

// Operasi Stack untuk Fitur 3: Target Tabungan.
void inisialisasiStackTargetTabungan(StackTargetTabungan& stackTarget);
bool stackTargetTabunganKosong(const StackTargetTabungan& stackTarget);
bool pushTargetTabungan(StackTargetTabungan& stackTarget, const TargetTabungan& dataTarget);
bool popTargetTabungan(StackTargetTabungan& stackTarget, TargetTabungan& dataTarget);
double hitungPersentaseTargetTabungan(const TargetTabungan& dataTarget);
void tampilkanTargetTabungan(const StackTargetTabungan& stackTarget);
void hapusSemuaStackTargetTabungan(StackTargetTabungan& stackTarget);

// Saldo utama menggunakan reference karena setoran mengurangi saldo utama.
void menuTargetTabungan(int idPenggunaAktif, long long& saldoUtama);

#endif
