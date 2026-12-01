#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cstdlib>

using namespace std;


// KONSTANTA
const string FILE_PELANGGAN = "pelanggan.txt";
const string FILE_TIKET = "tiket.txt";
const string FILE_PEMESANAN = "pemesanan.txt";

const int MAX_PELANGGAN = 100;    // kapasitas array pelanggan (minimal 10)
const int MAX_TIKET = 10;     // kapasitas array tiket (minimal 10)
const int MAX_PEMESANAN = 1000;   // kapasitas array pemesanan hasil baca file
const int MAKS_BELI = 5;      // maksimal tiket per transaksi

// kategori tiket
const string KODE_REGULER = "REG";
const string KODE_VIP = "VIP";
const int    HARGA_REGULER = 5000;
const int    HARGA_VIP = 10000;
const int    STOK_REGULER = 100;
const int    STOK_VIP = 50;


// STRUCT
// Data pelanggan
struct Pelanggan {
    string id;          // PLGxxx
    string nama;
    string telepon;
};

// Data tiket
struct Tiket {
    string kode;        // REG atau VIP
    string jenis;       // Reguler / VIP
    int    harga;
    int    tersedia;    // jumlah tiket yang masih ada
};

// Data pemesanan (yang disimpan ke file)
struct Pemesanan {
    int    id;
    string idPelanggan;
    string kodeTiket;
    int    jumlah;
    int    hargaSatuan;
    int    subtotal;
    int    persenDiskon;
    int    diskon;
    int    totalBayar;
    int    uangBayar;
    int    kembalian;
};


// ARRAY PENAMPUNG DATA (mahasiswa 1 sama 2)

static Pelanggan dataPelanggan[MAX_PELANGGAN];
static int       jumlahPelanggan = 0;

static Tiket     dataTiket[MAX_TIKET];
static int       jumlahTiket = 0;

static Pemesanan daftar[MAX_PEMESANAN];   // dari file


// FUNGSI BANTU UNTUK INPUT
// Baca satu baris teks
string bacaTeks(const string& prompt, size_t maksPanjang = 49)
{
    string hasil;
    cout << prompt;
    if (!getline(cin, hasil)) exit(0);

    if (hasil.size() > maksPanjang) hasil.resize(maksPanjang);

    replace(hasil.begin(), hasil.end(), '|', '-');
    return hasil;
}

// Baca satu angka
int bacaAngka(const string& prompt)
{
    string buf;
    while (true) {
        cout << prompt;
        if (!getline(cin, buf)) exit(0);

        stringstream ss(buf);
        int x;
        if (ss >> x) return x;
        cout << "Input harus berupa angka!\n";
    }
}


// MAHASISWA 1: FUNGSI STRING (nama, ID pelanggan, kode tiket)

// Huruf pertama setiap kata pada nama dijadikan huruf besar
void kapitalAwalKata(string& s)
{
    bool awalKata = true;
    for (char& c : s) {
        if (isspace(static_cast<unsigned char>(c))) {
            awalKata = true;
        }
        else if (awalKata) {
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
            awalKata = false;
        }
    }
}

// Ubah seluruh teks menjadi huruf besar
void ubahKeKapital(string& s)
{
    for (char& c : s)
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
}

// Salinan teks dalam huruf kecil
string keHurufKecil(string s)
{
    for (char& c : s)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

bool samaTanpaKapital(const string& a, const string& b)
{
    return keHurufKecil(a) == keHurufKecil(b);
}

// Cek teks mengandung cari
bool mengandungTeks(const string& teks, const string& cari)
{
    return keHurufKecil(teks).find(keHurufKecil(cari)) != string::npos;
}

// Nomor telepon
bool teleponValid(const string& s)
{
    if (s.size() < 10 || s.size() > 13) return false;
    if (s.compare(0, 2, "08") != 0) return false;
    for (char c : s)
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}

string buatIdPelanggan(int nomor)
{
    ostringstream oss;
    oss << "PLG" << setw(3) << setfill('0') << nomor;
    return oss.str();
}


// MAHASISWA 1: AKSES & UBAH DATA MEMAKAI POINTER


void isiTiket(Tiket* t, const string& kode, const string& jenis, int harga, int stok)
{
    t->kode = kode;
    t->jenis = jenis;
    t->harga = harga;
    t->tersedia = stok;
}


void isiTiketAwal()
{
    jumlahTiket = 0;
    isiTiket(&dataTiket[jumlahTiket++], KODE_REGULER, "Reguler", HARGA_REGULER, STOK_REGULER);
    isiTiket(&dataTiket[jumlahTiket++], KODE_VIP, "VIP", HARGA_VIP, STOK_VIP);
}

// Cari pelanggan berdasarkan ID hasilnya pointer ke data asli
Pelanggan* cariPelangganById(const string& id)
{
    for (Pelanggan* p = dataPelanggan; p < dataPelanggan + jumlahPelanggan; p++)
        if (p->id == id) return p;
    return nullptr;
}

// Ubah nama dan telepon pelanggan lewat pointer
void ubahDataPelanggan(Pelanggan* p)
{
    cout << "Nama sekarang    : " << p->nama << '\n';
    string nama = bacaTeks("Nama baru (kosongkan jika tidak diubah): ", 49);
    if (!nama.empty()) {
        kapitalAwalKata(nama);
        p->nama = nama;
    }

    cout << "Telepon sekarang : " << p->telepon << '\n';
    while (true) {
        string telepon = bacaTeks("Telepon baru (kosongkan jika tidak diubah): ", 19);
        if (telepon.empty()) break;
        if (teleponValid(telepon)) {
            p->telepon = telepon;
            break;
        }
        cout << "Nomor telepon tidak valid (10-13 digit, diawali 08)!\n";
    }
}

// Tambah stok tiket lewat pointer
void tambahStokTiket(Tiket* t, int tambah)
{
    t->tersedia += tambah;
}


// MAHASISWA 2: PENCARIAN TIKET (kode atau jenis)

// berdasarkan kode
Tiket* cariTiketByKode(const string& kode)
{
    for (Tiket* t = dataTiket; t < dataTiket + jumlahTiket; t++)
        if (t->kode == kode) return t;
    return nullptr;
}

// berdasarkan jenis
int cariTiketByJenis(const string& jenis, Tiket* hasil[], int maks)
{
    int n = 0;
    for (Tiket* t = dataTiket; t < dataTiket + jumlahTiket && n < maks; t++)
        if (mengandungTeks(t->jenis, jenis)) hasil[n++] = t;
    return n;
}


// MAHASISWA 2: PERHITUNGAN PEMBAYARAN & UPDATE STOK
// subtotal, diskon, dan total bayar
void hitungPembayaran(Pemesanan* p)
{
    if (p->jumlah >= 5)      p->persenDiskon = 15;
    else if (p->jumlah >= 3) p->persenDiskon = 10;
    else if (p->jumlah >= 2) p->persenDiskon = 5;
    else                     p->persenDiskon = 0;

    p->subtotal = p->hargaSatuan * p->jumlah;
    p->diskon = p->subtotal * p->persenDiskon / 100;
    p->totalBayar = p->subtotal - p->diskon;
}

// kembalian pembayaran
void hitungKembalian(Pemesanan* p)
{
    p->kembalian = p->uangBayar - p->totalBayar;
}

// perbarui jumlah tiket tersedia setelah pemesanan
void kurangiStokTiket(Tiket* t, int jumlah)
{
    t->tersedia -= jumlah;
}

// MAHASISWA 3: PENYIMPANAN KE FILE & PEMBACAAN DARI FILE


// Pecah satu baris file jadi kolom
vector<string> pisahKolom(const string& baris)
{
    vector<string> kolom;
    stringstream ss(baris);
    string item;
    while (getline(ss, item, '|'))
        kolom.push_back(item);
    return kolom;
}

void simpanSemuaPelanggan()
{
    ofstream f(FILE_PELANGGAN);
    if (!f) {
        cout << "Gagal membuka file " << FILE_PELANGGAN << " untuk menyimpan data!\n";
        return;
    }
    for (const Pelanggan* p = dataPelanggan; p < dataPelanggan + jumlahPelanggan; p++)
        f << p->id << '|' << p->nama << '|' << p->telepon << '\n';
}

int muatPelanggan()
{
    ifstream f(FILE_PELANGGAN);
	if (!f) return 0;   // file belum ada bearti masih belum ada data

    int n = 0;
    string baris;
    while (n < MAX_PELANGGAN && getline(f, baris)) {
        vector<string> k = pisahKolom(baris);
        if (k.size() != 3) continue;

        dataPelanggan[n].id = k[0];
        dataPelanggan[n].nama = k[1];
        dataPelanggan[n].telepon = k[2];
        n++;
    }
    return n;
}


void simpanSemuaTiket()
{
    ofstream f(FILE_TIKET);
    if (!f) {
        cout << "Gagal membuka file " << FILE_TIKET << " untuk menyimpan data!\n";
        return;
    }
    for (const Tiket* t = dataTiket; t < dataTiket + jumlahTiket; t++)
        f << t->kode << '|' << t->jenis << '|' << t->harga << '|' << t->tersedia << '\n';
}

int muatTiket()
{
    ifstream f(FILE_TIKET);
    if (!f) return 0;

    int n = 0;
    string baris;
    while (n < MAX_TIKET && getline(f, baris)) {
        vector<string> k = pisahKolom(baris);
        if (k.size() != 4) continue;

        try {
            dataTiket[n].kode = k[0];
            dataTiket[n].jenis = k[1];
            dataTiket[n].harga = stoi(k[2]);
            dataTiket[n].tersedia = stoi(k[3]);
            n++;
        }
        catch (const exception&) {
            continue;   // baris rusak dilewati
        }
    }
    return n;
}

void simpanPemesanan(const Pemesanan& p)
{
    ofstream f(FILE_PEMESANAN, ios::app);
    if (!f) {
        cout << "Gagal membuka file " << FILE_PEMESANAN << " untuk menyimpan data!\n";
        return;
    }
    f << p.id << '|' << p.idPelanggan << '|' << p.kodeTiket << '|'
        << p.jumlah << '|' << p.hargaSatuan << '|' << p.subtotal << '|'
        << p.persenDiskon << '|' << p.diskon << '|' << p.totalBayar << '|'
        << p.uangBayar << '|' << p.kembalian << '\n';
}


int muatPemesanan(Pemesanan arr[], int maks)
{
    ifstream f(FILE_PEMESANAN);
    if (!f) return 0; 

    int n = 0;
    string baris;
    while (n < maks && getline(f, baris)) {
        vector<string> k = pisahKolom(baris);
        if (k.size() != 11) continue;

        try {
            arr[n].id = stoi(k[0]);
            arr[n].idPelanggan = k[1];
            arr[n].kodeTiket = k[2];
            arr[n].jumlah = stoi(k[3]);
            arr[n].hargaSatuan = stoi(k[4]);
            arr[n].subtotal = stoi(k[5]);
            arr[n].persenDiskon = stoi(k[6]);
            arr[n].diskon = stoi(k[7]);
            arr[n].totalBayar = stoi(k[8]);
            arr[n].uangBayar = stoi(k[9]);
            arr[n].kembalian = stoi(k[10]);
            n++;
        }
        catch (const exception&) {
            continue;   // baris rusak dilewati
        }
    }
    return n;
}

// ID pemesanan berikutnya dilanjutkan dari data terakhir di file
int idBerikutnya()
{
    int n = muatPemesanan(daftar, MAX_PEMESANAN);
    return (n > 0) ? daftar[n - 1].id + 1 : 1;
}

// Dipanggil saat program mulai
void muatSemuaData()
{
    jumlahPelanggan = muatPelanggan();
    jumlahTiket = muatTiket();

    if (jumlahTiket == 0) { 
        isiTiketAwal();
        simpanSemuaTiket();
    }
}


// MAHASISWA 3: DAFTAR TIKET, PELANGGAN, RIWAYAT, REKAP

void cetakHeaderTiket()
{
    cout << setw(4) << "No" << ' '
        << setw(8) << "Kode" << ' '
        << setw(10) << "Jenis" << ' '
        << setw(10) << "Harga" << ' '
        << setw(10) << "Tersedia" << '\n';
}

void cetakBarisTiket(int no, const Tiket* t)
{
    cout << setw(4) << no << ' '
        << setw(8) << t->kode << ' '
        << setw(10) << t->jenis << " Rp "
        << setw(7) << t->harga << ' '
        << setw(10) << t->tersedia << '\n';
}

void tampilDaftarTiket()
{
    int n = muatPemesanan(daftar, MAX_PEMESANAN);

    cout << "\n======================= DAFTAR TIKET =======================\n";
    cout << setw(4) << "No" << ' '
        << setw(8) << "Kode" << ' '
        << setw(10) << "Jenis" << ' '
        << setw(10) << "Harga" << ' '
        << setw(10) << "Tersedia" << ' '
        << setw(8) << "Terjual" << '\n';

    int no = 1;
    for (const Tiket* t = dataTiket; t < dataTiket + jumlahTiket; t++, no++) {
        int terjual = 0;
        for (int j = 0; j < n; j++)
            if (daftar[j].kodeTiket == t->kode) terjual += daftar[j].jumlah;

        cout << setw(4) << no << ' '
            << setw(8) << t->kode << ' '
            << setw(10) << t->jenis << " Rp "
            << setw(7) << t->harga << ' '
            << setw(10) << t->tersedia << ' '
            << setw(8) << terjual << '\n';
    }
}

void tampilDataPelanggan()
{
    cout << "\n============== DATA PELANGGAN ==============\n";
    if (jumlahPelanggan == 0) {
        cout << "Belum ada data pelanggan.\n";
        return;
    }
    cout << setw(8) << "ID" << ' ' << setw(25) << "Nama" << ' ' << setw(15) << "Telepon" << '\n';
    for (const Pelanggan* p = dataPelanggan; p < dataPelanggan + jumlahPelanggan; p++)
        cout << setw(8) << p->id << ' ' << setw(25) << p->nama << ' ' << setw(15) << p->telepon << '\n';
}

//Riwayat pemesanan: ID, ID pelanggan, nama pelanggan, kode tiket, jumlah, subtotal, diskon, total bayar
void tampilRiwayat()
{
    int n = muatPemesanan(daftar, MAX_PEMESANAN);

    cout << "\n================================= RIWAYAT PEMESANAN =================================\n";
    if (n == 0) {
        cout << "Belum ada data pemesanan.\n";
        return;
    }
    cout << setw(4) << "ID" << ' '
        << setw(8) << "ID Plg" << ' '
        << setw(20) << "Nama" << ' '
        << setw(8) << "Kode" << ' '
        << setw(7) << "Jumlah" << ' '
        << setw(12) << "Subtotal" << ' '
        << setw(8) << "Diskon" << ' '
        << setw(12) << "Total" << '\n';

    for (int i = 0; i < n; i++) {
        Pelanggan* p = cariPelangganById(daftar[i].idPelanggan);
        string nama = (p != nullptr) ? p->nama : string("-");

        cout << setw(4) << daftar[i].id << ' '
            << setw(8) << daftar[i].idPelanggan << ' '
            << setw(20) << nama << ' '
            << setw(8) << daftar[i].kodeTiket << ' '
            << setw(7) << daftar[i].jumlah << " Rp "
            << setw(9) << daftar[i].subtotal << ' '
            << setw(3) << daftar[i].persenDiskon << "%     Rp "
            << setw(9) << daftar[i].totalBayar << '\n';
    }
}

//Rekap penjualan: jumlah pelanggan, jumlah transaksi, total tiket terjual, sisa tiket tersedia, total diskon diberikan, total pendapatan
void tampilRekap()
{
    int n = muatPemesanan(daftar, MAX_PEMESANAN);
    int totalTiket = 0, totalPendapatan = 0, totalDiskon = 0, sisaTiket = 0;

    for (int i = 0; i < n; i++) {
        totalTiket += daftar[i].jumlah;
        totalPendapatan += daftar[i].totalBayar;
        totalDiskon += daftar[i].diskon;
    }
    for (const Tiket* t = dataTiket; t < dataTiket + jumlahTiket; t++)
        sisaTiket += t->tersedia;

    cout << "\n================== REKAP PENJUALAN ==================\n";
    cout << "Jumlah pelanggan      : " << jumlahPelanggan << '\n';
    cout << "Jumlah transaksi      : " << n << '\n';
    cout << "Total tiket terjual   : " << totalTiket << '\n';
    cout << "Sisa tiket tersedia   : " << sisaTiket << '\n';
    cout << "Total diskon diberikan: Rp " << totalDiskon << '\n';
    cout << "Total pendapatan      : Rp " << totalPendapatan << '\n';
}


// MENU TAMBAHAN: PELANGGAN & TIKET (MAHASISWA 1 & 2)

void menuCariTiket()
{
    cout << "\n========== CARI TIKET ==========\n";
    cout << "1. Berdasarkan kode\n";
    cout << "2. Berdasarkan jenis\n";
    int pil = bacaAngka("Pilih (1 / 2): ");

    if (pil == 1) {
        string kode = bacaTeks("Kode tiket : ");
        ubahKeKapital(kode);

        Tiket* t = cariTiketByKode(kode);
        if (t == nullptr) {
            cout << "Tiket dengan kode " << kode << " tidak ditemukan.\n";
        }
        else {
            cout << '\n';
            cetakHeaderTiket();
            cetakBarisTiket(1, t);
        }
    }
    else if (pil == 2) {
        string jenis = bacaTeks("Jenis tiket (Reguler / VIP): ");

        Tiket* hasil[MAX_TIKET];
        int n = cariTiketByJenis(jenis, hasil, MAX_TIKET);
        if (n == 0) {
            cout << "Tidak ada tiket dengan jenis \"" << jenis << "\".\n";
        }
        else {
            cout << '\n';
            cetakHeaderTiket();
            for (int i = 0; i < n; i++) cetakBarisTiket(i + 1, hasil[i]);
        }
    }
    else {
        cout << "Pilihan tidak valid!\n";
    }
}

void menuUbahPelanggan()
{
    tampilDataPelanggan();
    if (jumlahPelanggan == 0) return;

    string id = bacaTeks("\nID pelanggan yang diubah: ");
    ubahKeKapital(id);

    Pelanggan* p = cariPelangganById(id);
    if (p == nullptr) {
        cout << "ID pelanggan tidak ditemukan!\n";
        return;
    }
    ubahDataPelanggan(p);
    simpanSemuaPelanggan();
    cout << "Data pelanggan " << p->id << " berhasil diperbarui.\n";
}

void menuTambahStok()
{
    cout << '\n';
    cetakHeaderTiket();
    for (int i = 0; i < jumlahTiket; i++) cetakBarisTiket(i + 1, &dataTiket[i]);

    string kode = bacaTeks("\nKode tiket yang ditambah stoknya: ");
    ubahKeKapital(kode);

    Tiket* t = cariTiketByKode(kode);
    if (t == nullptr) {
        cout << "Kode tiket tidak ditemukan!\n";
        return;
    }

    int tambah;
    while (true) {
        tambah = bacaAngka("Jumlah stok tambahan (1-1000): ");
        if (tambah >= 1 && tambah <= 1000) break;
        cout << "Jumlah tidak valid!\n";
    }
    tambahStokTiket(t, tambah);
    simpanSemuaTiket();
    cout << "Stok tiket " << t->kode << " sekarang: " << t->tersedia << '\n';
}


// TRANSAKSI BARU (MAHASISWA 1 + 2, hasilnya disimpan ke file)


// daftarkan pelanggan baru
Pelanggan* daftarkanPelangganBaru()
{
    if (jumlahPelanggan >= MAX_PELANGGAN) {
        cout << "Kapasitas data pelanggan penuh!\n";
        return nullptr;
    }

    Pelanggan* p = &dataPelanggan[jumlahPelanggan];
    *p = Pelanggan();
    p->id = buatIdPelanggan(jumlahPelanggan + 1);

    do {
        p->nama = bacaTeks("Nama pelanggan : ", 49);
        if (p->nama.empty()) cout << "Nama tidak boleh kosong!\n";
    } while (p->nama.empty());
    kapitalAwalKata(p->nama);

    do {
        p->telepon = bacaTeks("No. telepon    : ", 19);
        if (!teleponValid(p->telepon))
            cout << "Nomor telepon tidak valid (10-13 digit, diawali 08)!\n";
    } while (!teleponValid(p->telepon));

    jumlahPelanggan++;
    simpanSemuaPelanggan();
    cout << "Pelanggan terdaftar dengan ID " << p->id << '\n';
    return p;
}

// pelanggan baru atau yang terdaftar
Pelanggan* pilihPelanggan()
{
    while (true) {
        cout << "\nPelanggan:\n";
        cout << "1. Pelanggan baru\n";
        cout << "2. Pelanggan terdaftar\n";
        int pil = bacaAngka("Pilih (1 / 2): ");

        if (pil == 1) {
            return daftarkanPelangganBaru();
        }
        else if (pil == 2) {
            string id = bacaTeks("ID pelanggan : ");
            ubahKeKapital(id);

            Pelanggan* p = cariPelangganById(id);
            if (p != nullptr) return p;
            cout << "ID pelanggan tidak ditemukan!\n";
        }
        else {
            cout << "Pilihan tidak valid!\n";
        }
    }
}

void transaksiBaru()
{
    Pemesanan p = {};
    p.id = idBerikutnya();

    cout << "\n========================================\n";
    cout << "           TRANSAKSI TIKET #" << p.id << "          \n";
    cout << "========================================\n";

    // Data pelanggan
    Pelanggan* pel = pilihPelanggan();
    if (pel == nullptr) return;
    p.idPelanggan = pel->id;

    // Pilih tiket berdasarkan kode
    tampilDaftarTiket();
    Tiket* t = nullptr;
    while (true) {
        string kode = bacaTeks("\nKode tiket (" + KODE_REGULER + " / " + KODE_VIP + ", 0 = batal): ");
        ubahKeKapital(kode);

        if (kode == "0") {
            cout << "Transaksi dibatalkan.\n";
            return;
        }
        t = cariTiketByKode(kode);
        if (t == nullptr)          cout << "Kode tiket tidak ditemukan!\n";
        else if (t->tersedia <= 0) cout << "Tiket " << t->kode << " sudah habis!\n";
        else break;
    }
    p.kodeTiket = t->kode;
    p.hargaSatuan = t->harga;

    // Jumlah tiket (maks 5)
    int maks = (t->tersedia < MAKS_BELI) ? t->tersedia : MAKS_BELI;
    string prompt = "Jumlah tiket (1-" + to_string(maks) + "): ";
    while (true) {
        p.jumlah = bacaAngka(prompt);
        if (p.jumlah >= 1 && p.jumlah <= maks) break;
        cout << "Jumlah tiket tidak valid!\n";
    }

    // subtotal, diskon, dan total
    hitungPembayaran(&p);

    // Output
    cout << "\n===== DETAIL TIKET =====\n";
    cout << "Nama             : " << pel->nama << '\n';
    cout << "ID Pelanggan     : " << pel->id << '\n';
    cout << "Telepon          : " << pel->telepon << '\n';
    cout << "No. Pemesanan    : " << p.id << '\n';
    cout << "Kode Tiket       : " << t->kode << " (" << t->jenis << ")\n";
    cout << "Jumlah           : " << p.jumlah << '\n';
    cout << "Harga 1 Tiket    : Rp " << p.hargaSatuan << '\n';
    cout << "Subtotal         : Rp " << p.subtotal << '\n';
    cout << "Diskon           : Rp " << p.diskon << " (" << p.persenDiskon << "%)\n";
    cout << "Total            : Rp " << p.totalBayar << '\n';

    // Pembayaran
    while (true) {
        p.uangBayar = bacaAngka("\nUang bayar: Rp ");
        if (p.uangBayar >= p.totalBayar) break;
        cout << "Uang bayar kurang!\n";
    }
    hitungKembalian(&p);
    cout << "Kembalian: Rp " << p.kembalian << '\n';

    // Perbarui stok tiket
    kurangiStokTiket(t, p.jumlah);
    simpanPemesanan(p);
    simpanSemuaTiket();
    cout << "\nData pemesanan berhasil disimpan ke file " << FILE_PEMESANAN << '\n';
    cout << "Sisa tiket " << t->kode << ": " << t->tersedia << '\n';
}

void menuHapusPelanggan()
{
    tampilDataPelanggan();

    if (jumlahPelanggan == 0) return;

    string id = bacaTeks("\nID pelanggan yang dihapus: ");
    ubahKeKapital(id);

    Pelanggan* p = cariPelangganById(id);

    if (p == nullptr) {
        cout << "ID pelanggan tidak ditemukan!\n";
        return;
    }

    cout << "\nData pelanggan yang akan dihapus:\n";
    cout << "ID      : " << p->id << '\n';
    cout << "Nama    : " << p->nama << '\n';
    cout << "Telepon : " << p->telepon << '\n';

    string konfirmasi = bacaTeks(
        "\nYakin ingin menghapus pelanggan ini? (Y/N): "
    );
    ubahKeKapital(konfirmasi);

    if (konfirmasi != "Y") {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }

    int indeks = static_cast<int>(p - dataPelanggan);

    for (int i = indeks; i < jumlahPelanggan - 1; i++) {
        dataPelanggan[i] = dataPelanggan[i + 1];
    }

    jumlahPelanggan--;

    simpanSemuaPelanggan();

    cout << "Data pelanggan berhasil dihapus!\n";
}


// MENU

int main()
{
    cout << left;   // rata kiri

    muatSemuaData();

    int pilihan;
    do {
        cout << "\n========== SISTEM PEMESANAN TIKET ==========\n";
        cout << "1. Pesan tiket baru\n";
		cout << "2. Cari Tiket\n";
        cout << "3. Lihat daftar tiket\n";
        cout << "4. Lihat data pelanggan\n";
        cout << "5. Ubah data pelanggan\n";
		cout << "6. Hapus data pelanggan\n";
        cout << "7. Tambah stok tiket\n";
        cout << "8. Lihat riwayat pemesanan\n";
        cout << "9. Rekap penjualan\n";
        cout << "10. Keluar\n";
        pilihan = bacaAngka("Pilih menu (1-10): ");

        switch (pilihan) {
        case 1: transaksiBaru();       break;
		case 2: menuCariTiket();       break;
        case 3: tampilDaftarTiket();   break;
        case 4: tampilDataPelanggan(); break;
        case 5: menuUbahPelanggan();   break;
        case 6: menuHapusPelanggan();  break;
        case 7: menuTambahStok();      break;
        case 8: tampilRiwayat();       break;
        case 9: tampilRekap();         break;
        case 10: cout << "\nTerima kasih telah menggunakan program pembelian tiket!\n"; break;
        default: cout << "Menu tidak valid!\n";
        }
    } while (pilihan != 10);

    return 0;
}