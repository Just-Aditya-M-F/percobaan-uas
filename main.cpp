#include <iostream>
#include <string>

using namespace std;

// Struktur Data Utama
struct Buku {
    string idBuku;
    string judul;
    string pengarang;
    bool tersedia;
};

// Global Variable Koleksi Data
const int MAX_BUKU = 100;
Buku daftarBuku[MAX_BUKU];
int jumlahBuku = 0;

string riwayatPeminjaman[MAX_BUKU];
int jumlahRiwayat = 0;


// --- TUGAS ANGGOTA 3: Data Awal, Tampil, & Cari ---
void loadDatabaseBuku() {
    daftarBuku[0] = {"B01", "Struktur Data C++", "sasa", true};
    daftarBuku[1] = {"B02", "Dasar Pemrograman", "martin ", true};
    daftarBuku[2] = {"B03", "Logika Informatika", "chou ", true};
    jumlahBuku = 3;
}

void tampilBuku() {
    cout << "\n========================================\n";
    cout << "        DAFTAR BUKU PERPUSTAKAAN        \n";
    cout << "========================================\n";
    if (jumlahBuku == 0) {
        cout << "Perpustakaan kosong.\n";
        return;
    }
    for (int i = 0; i < jumlahBuku; i++) {
        cout << "ID: " << daftarBuku[i].idBuku 
             << " | Judul: " << daftarBuku[i].judul 
             << " | Pengarang: " << daftarBuku[i].pengarang 
             << " | Status: " << (daftarBuku[i].tersedia ? "Tersedia" : "Dipinjam") << endl;
    }
}

void cariBuku() {
    string kataKunci;
    cout << "\nMasukkan Judul atau ID Buku yang dicari: ";
    getline(cin, kataKunci);
    
    bool ketemu = false;
    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].judul == kataKunci || daftarBuku[i].idBuku == kataKunci) {
            cout << "\n[Buku Ditemukan]\n";
            cout << "ID: " << daftarBuku[i].idBuku << " | Judul: " << daftarBuku[i].judul << endl;
            ketemu = true;
        }
    }
    if (!ketemu) cout << "Buku tidak ditemukan.\n";
}


// --- TUGAS ANGGOTA 2: Tambah & Hapus ---
void tambahBuku() {
    if (jumlahBuku >= MAX_BUKU) {
        cout << "\nKapasitas perpustakaan penuh!\n";
        return;
    }
    cout << "\nMasukkan ID Buku baru: "; 
    getline(cin, daftarBuku[jumlahBuku].idBuku);
    cout << "Masukkan Judul Buku  : "; 
    getline(cin, daftarBuku[jumlahBuku].judul);
    cout << "Masukkan Pengarang   : "; 
    getline(cin, daftarBuku[jumlahBuku].pengarang);
    
    daftarBuku[jumlahBuku].tersedia = true;
    jumlahBuku++;
    cout << "\n>> Buku berhasil ditambahkan!\n";
}

void hapusBuku() {
    string id;
    cout << "\nMasukkan ID Buku yang ingin dihapus: "; 
    getline(cin, id);
    
    int indeks = -1;
    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].idBuku == id) {
            indeks = i;
            break;
        }
    }
    if (indeks == -1) {
        cout << "Buku dengan ID tersebut tidak ditemukan.\n";
    } else {
        for (int i = indeks; i < jumlahBuku - 1; i++) {
            daftarBuku[i] = daftarBuku[i + 1];
        }
        jumlahBuku--;
        cout << "\n>> Buku berhasil dihapus!\n";
    }
}


// --- TUGAS ANGGOTA 4: Pinjam & Kembali ---
void pinjamBuku() {
    string id;
    cout << "\nMasukkan ID Buku yang ingin dipinjam: "; 
    getline(cin, id);
    
    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].idBuku == id) {
            if (daftarBuku[i].tersedia) {
                daftarBuku[i].tersedia = false;
                riwayatPeminjaman[jumlahRiwayat] = "Meminjam buku: " + daftarBuku[i].judul;
                jumlahRiwayat++;
                cout << "\n>> Berhasil meminjam buku: " << daftarBuku[i].judul << endl;
            } else {
                cout << "\n[Peringatan] Maaf, buku sedang dipinjam orang lain.\n";
            }
            return;
        }
    }
    cout << "ID Buku tidak terdaftar.\n";
}

void kembalikanBuku() {
    string id;
    cout << "\nMasukkan ID Buku yang ingin dikembalikan: "; 
    getline(cin, id);
    
    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].idBuku == id) {
            if (!daftarBuku[i].tersedia) {
                daftarBuku[i].tersedia = true;
                riwayatPeminjaman[jumlahRiwayat] = "Mengembalikan buku: " + daftarBuku[i].judul;
                jumlahRiwayat++;
                cout << "\n>> Terima kasih, buku \"" << daftarBuku[i].judul << "\" telah dikembalikan.\n";
            } else {
                cout << "\n[Peringatan] Buku ini sudah ada di perpustakaan (tidak sedang dipinjam).\n";
            }
            return;
        }
    }
    cout << "ID Buku tidak terdaftar.\n";
}


// --- TUGAS ANGGOTA 5: Sorting, Rekomendasi, & Riwayat ---
void sortingBuku() {
    for (int i = 0; i < jumlahBuku - 1; i++) {
        for (int j = 0; j < jumlahBuku - i - 1; j++) {
            if (daftarBuku[j].judul > daftarBuku[j + 1].judul) {
                Buku temp = daftarBuku[j];
                daftarBuku[j] = daftarBuku[j + 1];
                daftarBuku[j + 1] = temp;
            }
        }
    }
    cout << "\n>> Daftar buku berhasil diurutkan berdasarkan judul (A-Z)!\n";
    tampilBuku();
}

// Fitur Rekomendasi (Terpisah)
void rekomendasiBuku() {
    cout << "\n========================================\n";
    cout << "       REKOMENDASI BUKU MINGGU INI      \n";
    cout << "========================================\n";
    if (jumlahBuku > 0) {
        cout << " -> " << daftarBuku[0].judul << " (Paling banyak dicari)\n";
    } else {
        cout << " Belum ada rekomendasi.\n";
    }
}

// Fitur Riwayat (Terpisah)
void riwayatBuku() {
    cout << "\n========================================\n";
    cout << "      RIWAYAT TRANSAKSI PERPUSTAKAAN    \n";
    cout << "========================================\n";
    if (jumlahRiwayat == 0) {
        cout << " Belum ada riwayat transaksi.\n";
        return;
    }
    for (int i = 0; i < jumlahRiwayat; i++) {
        cout << " " << i + 1 << ". " << riwayatPeminjaman[i] << endl;
    }
}


// --- MENU UTAMA ---
int main() {
    loadDatabaseBuku(); 
    int pilihan;
    
    do {
        cout << "\n========================================\n";
        cout << "     SISTEM MANAJEMEN PERPUSTAKAAN      \n";
        cout << "========================================\n";
        cout << " [1] Tampilkan Semua Buku\n";
        cout << " [2] Cari Buku\n";
        cout << " [3] Tambah Buku Baru\n";
        cout << " [4] Hapus Buku\n";
        cout << " [5] Pinjam Buku\n";
        cout << " [6] Kembalikan Buku\n";
        cout << " [7] Urutkan Buku (A-Z)\n";
        cout << " [8] Rekomendasi \n";
        cout << " [9] Riwayat\n";
        cout << " [10] Keluar Sistem\n";
        cout << "========================================\n";
        cout << " Pilih menu (1-10): "; cin >> pilihan;
        
        cin.ignore();
        
        switch (pilihan) {
            case 1:
                tampilBuku();
                break;
                
            case 2:
                cariBuku();
                break;
                
            case 3:
                tambahBuku();
                break;
                
            case 4:
                hapusBuku();
                break;
                
            case 5:
                pinjamBuku();
                break;
                
            case 6:
                kembalikanBuku();
                break;
                
            case 7:
                sortingBuku();
                break;
                
            case 8:
                rekomendasiBuku();
                break;
                
            case 9:
                riwayatBuku();
                break;
                
            case 10:
                cout << "\n>> Keluar dari sistem. Terima kasih!\n";
                break;
                
            default:
                cout << "\n[Peringatan] Pilihan tidak valid! Masukkan angka 1-10.\n";
                break;
        }
    } while (pilihan != 10);
    
    return 0;
}
