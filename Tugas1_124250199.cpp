#include <iostream>   // untuk input output (cout, cin)
#include <cstdio>     // untuk FILE* (fscanf, fopen, fprintf)
#include <cstring>    // untuk strcmp
#include <iomanip>    // untuk tampilan rapi (setw)
using namespace std;

// ngedata produk yg mau di masukin
struct Produk {
    char nama[50];     
    float harga;       
    char kategori[30]; 
    int stok;          
};

// array buat nyimpen data produk
Produk arr[100];
int p = 0; // jumlah data

// baca data dr file csv ke array
void rData() {
    FILE *file = fopen("lelele.csv", "r"); // buka file mode read
    p = 0; // reset jumlah data

    if (file != NULL) {
        char header[100];
        fgets(header, sizeof(header), file); // skip baris header

        // baca data per baris sampai EOF
        while (fscanf(file, " %[^,],%f,%[^,],%d",
            arr[p].nama,
            &arr[p].harga,
            arr[p].kategori,
            &arr[p].stok) != EOF) {
            p++; // tambah jumlah data
        }
        fclose(file); // nutup file
    }
}

// nyimpenn array ke file csv
void sData() {
    FILE *file = fopen("lelele.csv", "w"); // buka file mode write (overwrite)

    if (file == NULL) {
        cout << "Gagal membuka file!\n";
        return;
    }

    fprintf(file, "Nama,Harga,Kategori,Stok\n"); // header csv

    // simpan semua data ke file
    for (int d = 0; d < p; d++) {
        fprintf(file, "%s,%.1f,%s,%d\n",
            arr[d].nama,
            arr[d].harga,
            arr[d].kategori,
            arr[d].stok);
    }

    fclose(file); // tutup file
}


// nampilin data (tabel)
void tampilArray() {
    if (p == 0) {
        cout << "Data kosong!\n";
        return;
    }

    cout << "=================================================================\n";
    cout << left << setw(5) << "No"
         << setw(20) << "Nama"
         << setw(10) << "Harga"
         << setw(15) << "Kategori"
         << setw(10) << "Stok" << endl;
    cout << "=================================================================\n";

    // tampilkan setiap data
    for (int d = 0; d < p; d++) {
        cout << left << setw(5) << d+1
             << setw(20) << arr[d].nama
             << setw(10) << arr[d].harga
             << setw(15) << arr[d].kategori
             << setw(10) << arr[d].stok << endl;
    }

    cout << "=================================================================\n";
}

// nambah data produk baru
void addProduk() {
    rData(); // ambil data lama dulu

    if (p >= 100) { // cek kapasitas
        cout << "Data penuh!\n";
        return;
    }

    cout << "Nama produk: ";
    cin.ignore(1000, '\n'); // buang newline
    cin.getline(arr[p].nama, 50); // input nama

    cout << "Harga: ";
    cin >> arr[p].harga; // input harga

    // ngecek kategori
    do {
        cout << "Kategori (makanan/minuman): ";
        cin >> arr[p].kategori;
    } while (strcmp(arr[p].kategori, "makanan") != 0 &&
             strcmp(arr[p].kategori, "minuman") != 0);

    cout << "Stok: ";
    cin >> arr[p].stok; // input stok

    p++; // tambah jumlah data
    sData(); // simpan ke file

    cout << "Produk berhasil ditambahkan!\n";
}

// nampilin all data
void tampilkan() {
    rData(); // ambil data terbaru
    tampilArray(); // tampilkan
}

// mengurutkan berdasarkan nama (ascending)
void bubbleSort() {
    rData();

    for (int d = 0; d < p-1; d++) {
        for (int b = 0; b < p-d-1; b++) {
            if (strcmp(arr[b].nama, arr[b+1].nama) > 0) {
                swap(arr[b], arr[b+1]); // tukar data
            }
        }
    }

    cout << "\nData setelah sorting (Nama ASC):\n";
    tampilArray();
}

// partisi untk quick sort (berdasarkan harga)
int partition(int low, int high) {
    float pivot = arr[high].harga;
    int d = low - 1;

    for (int b = low; b < high; b++) {
        if (arr[b].harga > pivot) { // descending
            d++;
            swap(arr[d], arr[b]);
        }
    }

    swap(arr[d+1], arr[high]);
    return d+1;
}

// fungsi rekursif quick sort
void quickSort(int low, int high) {
    if (low < high) {
        int pi = partition(low, high);
        quickSort(low, pi-1);
        quickSort(pi+1, high);
    }
}

// call quick sort
void sortHarga() {
    rData();
    quickSort(0, p-1);

    cout << "\nData setelah sorting (Harga DESC):\n";
    tampilArray();
}

// nyari produl secara linear
void sequentialSearch(char cari[]) {
    rData();
    bool found = false;

    for (int d = 0; d < p; d++) {
        if (strcmp(arr[d].nama, cari) == 0) {
            cout << "\nDitemukan:\n";
            cout << arr[d].nama << " | "
                 << arr[d].harga << " | "
                 << arr[d].kategori << " | "
                 << arr[d].stok << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Produk tidak ditemukan!\n";
}

// nyari produk dengan binary search
void binarySearch(char cari[]) {
    rData();

    // harus urut dulu
    for (int d = 0; d < p-1; d++) {
        for (int b = 0; b < p-d-1; b++) {
            if (strcmp(arr[b].nama, arr[b+1].nama) > 0) {
                swap(arr[b], arr[b+1]);
            }
        }
    }

    int l = 0, r = p - 1;
    bool found = false;

    while (l <= r) {
        int center = (l + r) / 2;
        int cmp = strcmp(arr[center].nama, cari);

        if (cmp == 0) {
            cout << "\nDitemukan:\n";
            cout << arr[center].nama << " | "
                 << arr[center].harga << " | "
                 << arr[center].kategori << " | "
                 << arr[center].stok << endl;
            found = true;
            break;
        } else if (cmp < 0) {
            l = center + 1;
        } else {
            r = center - 1;
        }
    }

    if (!found)
        cout << "Produk tidak ditemukan!\n";
}

// menu utama program
int main() {
    int pilih, sub;
    char cari[50];

    do {
        cout << "\n======= MENU =======\n";
        cout << "1. Tambah Produk\n";
        cout << "2. Urutkan Produk\n";
        cout << "3. Cari Produk\n";
        cout << "4. Tampilkan Data\n";
        cout << "5. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                addProduk();
                break;

            case 2:
                cout << "\n=== URUTKAN PRODUK ===\n";
                cout << "1. Berdasarkan Nama (Bubble Sort)\n";
                cout << "2. Berdasarkan Harga (Quick Sort)\n";
                cout << "Pilih: ";
                cin >> sub;

                if (sub == 1)
                    bubbleSort();
                else if (sub == 2)
                    sortHarga();
                else
                    cout << "Pilihan tidak valid!\n";
                break;

            case 3:
                cout << "\n=== CARI PRODUK ===\n";
                cout << "1. Sequential Search\n";
                cout << "2. Binary Search\n";
                cout << "Pilih: ";
                cin >> sub;

                cout << "Nama produk: ";
                cin.ignore(1000, '\n');
                cin.getline(cari, 50);

                if (sub == 1)
                    sequentialSearch(cari);
                else if (sub == 2)
                    binarySearch(cari);
                else
                    cout << "Pilihan tidak valid!\n";
                break;

            case 4:
                tampilkan();
                break;

            case 5:
                cout << "Terima kasih!\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilih != 5);

    return 0;
}
