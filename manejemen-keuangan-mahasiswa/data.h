#ifndef DATA_H
#define DATA_H

#include <string>

// ================================================================
//  DATA.H - SATU-SATUNYA TEMPAT DEFINISI STRUCT MONETIX
//  Proyek: Aplikasi Manajemen Keuangan Mahasiswa
//
//  ATURAN:
//  1. Semua struct didefinisikan di file ini.
//  2. Tidak menggunakan "using namespace std" di dalam header.
//  3. File .cpp menggunakan #include "data.h".
//  4. Jangan mengganti nama struct/field tanpa koordinasi kelompok.
// ================================================================

// ================================================================
//  DATA PENGGUNA DAN LOGIN
//  Dipakai oleh: registrasi dan login
// ================================================================
struct Pengguna {
    int idPengguna;
    std::string username;
    std::string password;
};

// ================================================================
//  DATA PROFIL MAHASISWA
// ================================================================
struct ProfilMahasiswa {
    int idPengguna;
    std::string nama;
    std::string nim;
    std::string programStudi;
};

// ================================================================
//  DATA AKUN KEUANGAN
//  Satu pengguna dapat memiliki beberapa akun keuangan.
// ================================================================
struct Akun {
    int idAkun;
    int idPengguna;
    std::string namaAkun;
    long long saldo;
};

// ================================================================
//  DATA TRANSAKSI KEUANGAN
// ================================================================
enum class JenisTransaksi {
    PEMASUKAN,
    PENGELUARAN
};

struct Transaksi {
    int idTransaksi;
    int idAkun;
    std::string tanggal;
    long long nominal;
    std::string keterangan;
    JenisTransaksi jenis;
};

// ================================================================
//  SINGLY LINKED LIST (SLL) TRANSAKSI
// ================================================================
struct NodeTransaksi {
    Transaksi data;
    NodeTransaksi* next;
};

// ================================================================
//  MULTI LINKED LIST: AKUN -> DAFTAR TRANSAKSI
// ================================================================
struct NodeAkun {
    Akun data;
    NodeAkun* nextAkun;
    NodeTransaksi* firstTransaksi;
};

struct MultiLinkedList {
    NodeAkun* firstAkun;
    int jumlahAkun;
};

// ================================================================
//  BINARY SEARCH TREE (BST) AKUN BERDASARKAN ID
// ================================================================
struct NodeBST {
    int idAkun;
    NodeAkun* ptrAkun;
    NodeBST* left;
    NodeBST* right;
};

// ================================================================
//  STACK: RIWAYAT AKSI / RENCANA FITUR UNDO
// ================================================================
enum class JenisAksi {
    TAMBAH,
    EDIT,
    HAPUS
};

struct Aksi {
    JenisAksi jenis;
    Transaksi sebelum;
    Transaksi sesudah;
};

struct NodeStack {
    Aksi data;
    NodeStack* next;
};

struct Stack {
    NodeStack* top;
    int jumlah;
};

// ================================================================
//  DATA FITUR TAMBAHAN MONETIX
// ================================================================
struct AlokasiUangSaku {
    int idPengguna;
    std::string kategori;
    double persentase;
    long long nominalAlokasi;
    long long nominalTerpakai;
};

struct BiayaAkademik {
    int id;
    int idPengguna;
    std::string namaBiaya;
    std::string tanggal;
    long long nominal;
    bool sudahDibayar;
};

struct Patungan {
    int id;
    int idPengguna;
    std::string namaKegiatan;
    long long totalBiaya;
    int jumlahOrang;
    long long biayaPerOrang;
};

struct JadwalPembayaran {
    int id;
    int idPengguna;
    std::string keterangan;
    std::string tanggalJatuhTempo;
    long long nominal;
    bool sudahDibayar;
};

struct TargetDanaDarurat {
    int idPengguna;
    long long targetNominal;
    long long danaTerkumpul;
};

enum class JenisUtangPiutang {
    UTANG,
    PIUTANG
};

struct UtangPiutang {
    int id;
    int idPengguna;
    std::string namaPihak;
    JenisUtangPiutang jenis;
    long long nominal;
    std::string tanggal;
    bool sudahLunas;
};

struct PenghasilanTambahan {
    int id;
    int idPengguna;
    std::string sumberPenghasilan;
    std::string tanggal;
    long long nominal;
    std::string keterangan;
};

// ================================================================
//  QUEUE: ANTREAN JADWAL PEMBAYARAN (RENCANA IMPLEMENTASI FIFO)
// ================================================================
struct NodeQueue {
    JadwalPembayaran data;
    NodeQueue* next;
};

struct Queue {
    NodeQueue* front;
    NodeQueue* rear;
    int jumlah;
};

#endif // DATA_H
