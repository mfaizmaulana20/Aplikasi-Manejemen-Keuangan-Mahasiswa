
#ifndef DATA_H
#define DATA_H

#include <string>

// ================================================================
// DATA PENGGUNA DAN LOGIN
// SLL Pengguna
// Anggota: Semua
// ================================================================

struct Pengguna {
    int idPengguna;
    std::string nim;
    std::string namaMahasiswa;
    std::string username;
    std::string password;
};

struct NodePengguna {
    Pengguna data;
    NodePengguna* next;
};


// ================================================================
// FITUR 1: ATUR UANG SAKU
// Anggota: Agung
// ================================================================

struct DataKeuangan {
    int idPengguna;
    long long saldoUtama;
};


// ================================================================
// DATA TRANSAKSI KEUANGAN
// SLL Transaksi
// Anggota: Semua modul transaksi
// ================================================================

enum class JenisTransaksi {
    UANG_SAKU,
    TABUNGAN,
    PENGELUARAN_KULIAH,
    BELANJA,
    PENGELUARAN_RUTIN
};

struct Transaksi {
    int idTransaksi;
    int idPengguna;
    std::string tanggal;
    long long nominal;
    std::string keterangan;
    JenisTransaksi jenisTransaksi;
};

struct NodeTransaksi {
    Transaksi data;
    NodeTransaksi* next;
};


// ================================================================
// FITUR 2: ALOKASI DANA
// STACK
// Anggota: Faiz
// ================================================================

struct AlokasiDana {
    int idAlokasi;
    int idPengguna;
    std::string namaKategori;
    double persentaseAlokasi;
    long long nominalAlokasi;
    long long nominalTerpakai;
};

struct NodeStackAlokasiDana {
    AlokasiDana data;
    NodeStackAlokasiDana* next;
};

struct StackAlokasiDana {
    NodeStackAlokasiDana* topAlokasi;
    int jumlahAlokasi;
};


// ================================================================
// FITUR 3: TARGET TABUNGAN
// STACK
// Anggota: Faiz
// ================================================================

struct TargetTabungan {
    int idTarget;
    int idPengguna;
    std::string namaTarget;
    long long nominalTarget;
    long long nominalTerkumpul;
    std::string tanggalTarget;
};

// Data setiap setoran tabungan
struct SetoranTabungan {
    int idSetoran;
    int idPengguna;
    int idTarget;
    long long nominalSetoran;
    std::string tanggalSetoran;
};

// Stack untuk menyimpan riwayat setoran
struct NodeStackTarget {
    TargetTabungan data;
    NodeStackTarget* next;
};

struct StackTargetTabungan {
    NodeStackTarget* top;
    int jumlah;
};


// ================================================================
// FITUR 4: CATATAN PENGELUARAN TUGAS KULIAH
// SLL
// Anggota: Jimi
// ================================================================

struct CatatanPengeluaranKuliah {
    int idPengeluaranKuliah;
    int idPengguna;
    int idTransaksi;
    std::string namaTugas;
    std::string tanggalPengeluaran;
    long long nominalPengeluaran;
    bool sudahDibayar;
};


// ================================================================
// FITUR 5: RENCANA KEBUTUHAN BULANAN
// MULTI LINKED LIST
// Anggota: Jimi
// ================================================================

struct RencanaKebutuhanBulanan {
    int idKebutuhan;
    int idPengguna;
    int idAlokasi;
    std::string namaKebutuhan;
    std::string namaBulan;
    long long perkiraanBiaya;
    bool sudahDirealisasikan;
};

struct NodeKebutuhan {
    RencanaKebutuhanBulanan data;
    NodeKebutuhan* next;
};

// Parent: Alokasi Dana
// Child : Rencana Kebutuhan Bulanan

struct NodeAlokasi {
    AlokasiDana data;
    NodeKebutuhan* firstKebutuhan;
    NodeAlokasi* nextAlokasi;
};

struct MultiLinkedListKebutuhanBulanan {
    NodeAlokasi* firstAlokasi;
    int jumlahAlokasi;
};


// ================================================================
// FITUR 6: CATATAN BELANJA
// BINARY SEARCH TREE
// Anggota: Hakim
// ================================================================

struct CatatanBelanja {
    int idBelanja;
    int idPengguna;
    int idTransaksi;
    std::string namaBarang;
    std::string namaKategori;
    std::string tanggalBelanja;
    long long nominalBelanja;
};

struct NodeBSTBelanja {
    CatatanBelanja data;
    NodeBSTBelanja* left;
    NodeBSTBelanja* right;
};


// ================================================================
// FITUR 7: PENGELUARAN RUTIN
// QUEUE
// Anggota: Hakim
// ================================================================

struct PengeluaranRutin {
    int idPengeluaranRutin;
    int idPengguna;
    std::string namaPengeluaran;
    long long nominalPengeluaran;
    std::string periode;
    std::string tanggalBerikutnya;
    bool aktif;
};

struct NodeQueuePengeluaranRutin {
    PengeluaranRutin data;
    NodeQueuePengeluaranRutin* next;
};

struct QueuePengeluaranRutin {
    NodeQueuePengeluaranRutin* frontPengeluaran;
    NodeQueuePengeluaranRutin* rearPengeluaran;
    int jumlahPengeluaran;
};


// ================================================================
// FITUR 8: LAPORAN KEUANGAN
// DOUBLY LINKED LIST
// Anggota: Agung
// ================================================================

// Data ringkasan laporan
struct LaporanKeuangan {
    int idPengguna;
    long long totalUangSaku;
    long long totalTabungan;
    long long totalPengeluaranKuliah;
    long long totalBelanja;
    long long totalPengeluaranRutin;
    long long saldoAkhir;
};

// Node DLL untuk riwayat transaksi
struct NodeLaporanKeuangan {
    Transaksi data;
    NodeLaporanKeuangan* prev;
    NodeLaporanKeuangan* next;
};

struct DoublyLinkedListLaporan {
    NodeLaporanKeuangan* headLaporan;
    NodeLaporanKeuangan* tailLaporan;
    int jumlahLaporan;
};

#endif
