#include <iostream>
#include <string>
using namespace std;

const int MAX_BARANG = 20; 
const int MAX_TRANSAKSI = 100;

// BAGIAN PATRICK Struct
struct Barang {
    int kode;
    string nama;
    int harga;
    int stok;
};

struct Transaksi {
    int kodeBarang;
    string namaBarang;
    int jumlah;
    int total;
};

// BAGIAN STRING Angga & INPUT-OUTPUT
// Mengubah huruf besar menjadi kecil (tanpa <cctype>)
string keHurufKecil(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] - 'A' + 'a';
        }
    }
    return teks;
}

// "Nasi_Ayam" menjadi "Nasi Ayam"
string rapikanNama(string nama) {
    for (size_t i = 0; i < nama.length(); i++) {
        if (nama[i] == '_') {
            nama[i] = ' ';
        }
    }
    return nama;
}

// Menambah spasi agar kolom tabel rata (tanpa <iomanip>)
string rataKiri(string teks, size_t lebar) {
    if (teks.length() < lebar) {
        teks += string(lebar - teks.length(), ' ');
    }
    return teks;
}

// 13000 menjadi "Rp13.000" (untuk angka tidak negatif)
string formatRupiah(int angka) {
    string hasil = to_string(angka);
    for (int i = (int)hasil.length() - 3; i > 0; i -= 3) {
        hasil.insert(i, ".");
    }
    return "Rp" + hasil;
}

bool jawabanYa(string jawab) {
    jawab = keHurufKecil(jawab);
    return jawab == "ya" || jawab == "y";
}

// BAGIAN AGENG Pointer
void tambahStok(int* stok, int tambahan) {
    if (stok != nullptr && tambahan > 0) {
        *stok = *stok + tambahan;
    }
}

void kurangiStok(int* stok, int jumlah) {
    if (stok != nullptr && jumlah > 0 && *stok >= jumlah) {
        *stok = *stok - jumlah;
    }
}

// BAGIAN ABYAN Fungsi input & diskon
int inputAngkaRentang(string pesan, int minV, int maxV) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai && nilai >= minV && nilai <= maxV) {
            return nilai;
        }
        cout << "Input tidak valid! Masukkan angka " << minV << " - " << maxV << "." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int hitungPersenDiskon(int total) {
    if (total >= 500000) {
        return 15;
    } else if (total >= 200000) {
        return 10;
    } else if (total >= 100000) {
        return 5;
    } else {
        return 0;
    }
}

// BAGIAN ABYAN Fungsi tampilan menu & barang
void tampilkanMenu() {
    cout << "\n===== KASIR & STOK KANTIN =====" << endl;
    cout << "1. Lihat daftar barang" << endl;
    cout << "2. Tambah stok barang" << endl;
    cout << "3. Transaksi baru" << endl;
    cout << "4. Lihat riwayat transaksi" << endl;
    cout << "5. Cari barang berdasarkan nama" << endl;
    cout << "6. Keluar" << endl;
}

void tampilkanHeader() {
    cout << "\nNo  Kode  Nama Barang     Harga       Stok" << endl;
}

void tampilkanBaris(int nomor, Barang b) {
    cout << rataKiri(to_string(nomor), 4)
         << rataKiri(to_string(b.kode), 6)
         << rataKiri(rapikanNama(b.nama), 16)
         << rataKiri(formatRupiah(b.harga), 12)
         << b.stok << endl;
}

void tampilkanBarang(Barang daftar[], int n) {
    tampilkanHeader();
    for (int i = 0; i < n; i++) {
        tampilkanBaris(i + 1, daftar[i]);
    }
}

// BAGIAN STRING: cari barang, tidak peduli huruf besar/kecil
void menuCariNama(Barang daftar[], int n) {
    string kata;
    cout << "\nMasukkan nama barang: ";
    getline(cin >> ws, kata);
    kata = keHurufKecil(rapikanNama(kata));

    bool ketemu = false;
    for (int i = 0; i < n; i++) {
        string nama = keHurufKecil(rapikanNama(daftar[i].nama));
        if (nama.find(kata) != string::npos) {
            if (!ketemu) {
                tampilkanHeader();
                ketemu = true;
            }
            tampilkanBaris(i + 1, daftar[i]);
        }
    }

    if (!ketemu) {
        cout << "Barang tidak ditemukan." << endl;
    }
}

// BAGIAN FARREL: Fungsi & Array
int cariIndeksBarang(Barang daftar[], int n, int kodeCari) {
    for (int i = 0; i < n; i++) {
        if (daftar[i].kode == kodeCari) {
            return i;
        }
    }
    return -1;
}

void tampilkanRiwayat(Transaksi riwayat[], int jumlahTrx) {
    cout << "\n=== CATATAN PENJUALAN ===" << endl;
    if (jumlahTrx == 0) {
        cout << "Belum ada transaksi." << endl;
        return;
    }
    for (int i = 0; i < jumlahTrx; i++) {
        cout << "Kode Barang : " << riwayat[i].kodeBarang << endl;
        cout << "Nama Barang : " << rapikanNama(riwayat[i].namaBarang) << endl;
        cout << "Jumlah      : " << riwayat[i].jumlah << endl;
        cout << "Total       : " << formatRupiah(riwayat[i].total) << endl;
        cout << "------------------------" << endl;
    }
}

void menuTambahStok(Barang daftar[], int n) {
    tampilkanBarang(daftar, n);
    int kode = inputAngkaRentang("\nMasukkan kode barang: ", 1, 9999);

    int idx = cariIndeksBarang(daftar, n, kode);
    if (idx == -1) {
        cout << "Kode barang tidak ditemukan!" << endl;
        return;
    }

    cout << "Stok awal " << rapikanNama(daftar[idx].nama) << ": " << daftar[idx].stok << endl;
    int tambahan = inputAngkaRentang("Masukkan tambahan stok: ", 1, 1000);
    tambahStok(&daftar[idx].stok, tambahan);
    cout << "Stok setelah ditambah: " << daftar[idx].stok << endl;
}

// BAGIAN ABYAN + FARREL: Proses transaksi & simpan ke array
void prosesTransaksi(
    Barang daftar[], int n,
    Transaksi riwayat[], int& jumlahTrx
) {
    int total = 0;
    string jawabLagi;

    do {
        // Riwayat penuh: hentikan agar tidak ada penjualan yang tak tercatat
        if (jumlahTrx >= MAX_TRANSAKSI) {
            cout << "Riwayat transaksi penuh!" << endl;
            break;
        }

        tampilkanBarang(daftar, n);
        int pilih = inputAngkaRentang("Pilih nomor barang: ", 1, n);
        int idx = pilih - 1;

        if (daftar[idx].stok == 0) {
            cout << "Maaf, stok " << rapikanNama(daftar[idx].nama) << " habis!" << endl;
        } else {
            int jumlah = inputAngkaRentang("Jumlah beli: ", 1, daftar[idx].stok);
            int subtotal = daftar[idx].harga * jumlah;
            kurangiStok(&daftar[idx].stok, jumlah);
            total += subtotal;

            riwayat[jumlahTrx] = {daftar[idx].kode, daftar[idx].nama, jumlah, subtotal};
            jumlahTrx++;

            cout << rapikanNama(daftar[idx].nama) << " x" << jumlah
                 << " = " << formatRupiah(subtotal) << endl;
        }

        cout << "Tambah barang lagi? (ya / tidak / y / t): ";
        cin >> jawabLagi;
    } while (jawabanYa(jawabLagi));

    if (total == 0) {
        cout << "Tidak ada barang dibeli. Transaksi dibatalkan." << endl;
        return;
    }

    int persen = hitungPersenDiskon(total);
    int potongan = total * persen / 100;
    int totalAkhir = total - potongan;

    cout << "\n----- RINGKASAN -----" << endl;
    cout << "Total belanja : " << formatRupiah(total) << endl;
    cout << "Diskon (" << persen << "%)  : " << formatRupiah(potongan) << endl;
    cout << "Total bayar   : " << formatRupiah(totalAkhir) << endl;

    int uang;
    do {
        uang = inputAngkaRentang("Uang dibayar  : ", 0, 1000000000);
        if (uang < totalAkhir) {
            cout << "Uang kurang " << formatRupiah(totalAkhir - uang)
                 << ". Silakan masukkan lagi." << endl;
        }
    } while (uang < totalAkhir);

    cout << "Kembalian     : " << formatRupiah(uang - totalAkhir) << endl;
    cout << "Terima kasih sudah berbelanja!" << endl;
}

int main() {
    // Bagian Farrel: Array barang & transaksi
    Barang daftarBarang[MAX_BARANG] = {
        {101, "Nasi_Ayam", 13000, 20},
        {102, "Mie_Goreng", 10000, 15},
        {103, "Es_Teh", 4000, 30},
        {104, "Kopi_Susu", 7000, 25},
        {105, "Gorengan", 5000, 20}
    };
    int jumlahBarang = 5;

    Transaksi riwayat[MAX_TRANSAKSI];
    int jumlahTrx = 0;

    // Bagian Abyan: Loop menu & kondisional
    int pilihan;
    do {
        tampilkanMenu();
        pilihan = inputAngkaRentang("Pilih menu (1-6): ", 1, 6);

        switch (pilihan) {
            case 1:
                tampilkanBarang(daftarBarang, jumlahBarang);
                break;
            case 2:
                menuTambahStok(daftarBarang, jumlahBarang);
                break;
            case 3:
                prosesTransaksi(daftarBarang, jumlahBarang, riwayat, jumlahTrx);
                break;
            case 4:
                tampilkanRiwayat(riwayat, jumlahTrx);
                break;
            case 5:
                menuCariNama(daftarBarang, jumlahBarang);
                break;
            case 6:
                cout << "Program selesai. Sampai jumpa!" << endl;
                break;
        }
    } while (pilihan != 6);

    return 0;
}
