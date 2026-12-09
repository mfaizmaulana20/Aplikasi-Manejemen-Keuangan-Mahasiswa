#ifndef ALOKASI_DANA_H
#define ALOKASI_DANA_H

#include "data.h"

// ================================================================
// FITUR 2: ALOKASI DANA
// Mengelola pembagian saldo utama menggunakan Stack (LIFO).
// ================================================================

void inisialisasiStackAlokasiDana(StackAlokasiDana& stackAlokasiDana);
bool stackAlokasiDanaKosong(const StackAlokasiDana& stackAlokasiDana);
bool pushAlokasiDana(StackAlokasiDana& stackAlokasiDana, const AlokasiDana& dataAlokasi);
bool popAlokasiDana(StackAlokasiDana& stackAlokasiDana, AlokasiDana& dataAlokasi);
double hitungTotalPersentaseAlokasi(const StackAlokasiDana& stackAlokasiDana);
void tampilkanAlokasiDana(const StackAlokasiDana& stackAlokasiDana);
void hapusSemuaStackAlokasiDana(StackAlokasiDana& stackAlokasiDana);

// Saldo utama hanya dibaca; Fitur Alokasi Dana tidak memotong saldo.
void menuAlokasiDana(int idPenggunaAktif, long long saldoUtama);

#endif
