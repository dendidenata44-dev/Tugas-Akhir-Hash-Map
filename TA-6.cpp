#include <iostream>
#include <string>
using namespace std;

const int SIZE = 5;

struct Kontak {
    string nama;
    string noTelepon;
    Kontak* next;
};

void initKontak(Kontak* buku[]) {
    for (int i = 0; i < SIZE; i++) {
        buku[i] = nullptr;
    }
}

int hashFunction(string nama) {
    return nama[0] % SIZE;
}

void tambahKontak(Kontak* buku[], string nama, string noTelepon) {
    int index = hashFunction(nama);
    
    Kontak* baru = new Kontak;
    baru->nama = nama;
    baru->noTelepon = noTelepon;
    baru->next = buku[index];
    buku[index] = baru;
    
    cout << "Kontak " << nama << " berhasil ditambahkan!\n";
}

void hapusKontak(Kontak* buku[], string nama) {
    int index = hashFunction(nama);
    Kontak* cur = buku[index];
    Kontak* prev = nullptr;
    
    while (cur != nullptr) {
        if (cur->nama == nama) {
            if (prev == nullptr) {
                buku[index] = cur->next;
            } else {
                prev->next = cur->next;
            }
            delete cur;
            cout << "Kontak " << nama << " berhasil dihapus!\n";
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void tampilkanSemua(Kontak* buku[]) {
    cout << "\n=== DAFTAR KONTAK ===\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "Grup " << i << ": ";
        Kontak* tmp = buku[i];
        
        if (tmp == nullptr) {
            cout << "Kosong\n";
        } else {
            while (tmp != nullptr) {
                cout << tmp->nama << "(" << tmp->noTelepon << ")";
                if (tmp->next != nullptr) cout << " -> ";
                tmp = tmp->next;
            }
            cout << "\n";
        }
    }
}

int main() {
    Kontak* bukuTelepon[SIZE];
    initKontak(bukuTelepon);
    
    cout << "=== BUKU TELEPON ===\n\n";
    
    // Tambah kontak
    tambahKontak(bukuTelepon, "Rahman", "081234567890");
    tambahKontak(bukuTelepon, "Denata", "082345678901");
    tambahKontak(bukuTelepon, "Rayhan", "085678901234");
    
    cout << "\n";
    tampilkanSemua(bukuTelepon);
    
    // Hapus kontak di indeks yang sama dengan Andi dan Ani
    hapusKontak(bukuTelepon, "Rayhan");
    
    cout << "\nSetelah menghapus kontak:\n";
    tampilkanSemua(bukuTelepon);
    
    return 0;
}