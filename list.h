#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdio.h>
#include <stdlib.h>

#define RESET   "\033[0m"
#define MERAH   "\033[1;31m"  // Untuk Hapus/Error
#define HIJAU   "\033[1;32m"  // Untuk Tambah/Sukses
#define KUNING  "\033[1;33m"  // Untuk Proses Berjalan
#define BIRU    "\033[1;36m"  // Untuk Informasi/Header

#define MAX_SIZE 100  // Kapasitas maksimum untuk static array

typedef int infotype;

/* ========== STRUKTUR DATA STATIC ARRAY ==========
 * Static Array: Array dengan ukuran tetap yang ditentukan saat compile time
 * Keuntungan: Akses cepat, sederhana
 * Kekurangan: Ukuran tidak bisa berubah, boros memori jika tidak terpakai penuh
 */
typedef struct {
    infotype data[MAX_SIZE];  // Array statis dengan ukuran tetap
    int count;                // Jumlah elemen yang terisi saat ini
} StaticArray;

// Prototipe Fungsi Static Array
void initStaticArray(StaticArray *arr);        // Inisialisasi static array
int staticArrayLength(StaticArray arr);        // Mendapatkan panjang/jumlah elemen
void printStaticArray(StaticArray arr);        // Menampilkan isi array

/* ========== STRUKTUR DATA DYNAMIC ARRAY ==========
 * Dynamic Array: Array yang ukurannya dapat berubah secara otomatis
 * Keuntungan: Efisien memori, ukuran fleksibel
 * Kekurangan: Overhead untuk resize, pointer tambahan
 */

typedef struct {
    infotype *data;    // Pointer ke array dinamis (dialokasikan dengan malloc)
    int count;         // Jumlah elemen yang terisi saat ini
    int capacity;      // Kapasitas memori yang dialokasikan saat ini
} DynamicArray;

// Prototipe Fungsi Dynamic Array
void initDynamicArray(DynamicArray *arr);      // Inisialisasi dengan kapasitas awal
int dynamicArrayLength(DynamicArray arr);      // Mendapatkan jumlah elemen
void insertDynamic(DynamicArray *arr, infotype X);  // Menambah elemen (auto-resize jika penuh)
void deleteDynamic(DynamicArray *arr, infotype X);  // Menghapus elemen tertentu
void printDynamicArray(DynamicArray arr);      // Menampilkan isi array
void freeDynamicArray(DynamicArray *arr);      // Membebaskan memori yang dialokasikan


/* ========== STRUKTUR DATA LINKED LIST ==========
 * Linked List: Kumpulan node yang saling terhubung melalui pointer
 * Keuntungan: Insert/delete cepat, ukuran dinamis
 * Kekurangan: Akses random lambat, memerlukan memori ekstra untuk pointer
 */

/* Definisi pointer ke node */
typedef struct tElmtList *address;

/* Definisi struktur node linked list */
typedef struct tElmtList {
    infotype info;  // Data yang disimpan di node
    address next;   // Pointer ke node berikutnya
} ElmtList;

/* Definisi NULL sebagai Nil untuk kejelasan */
#define Nil NULL

/* ========== PROTOTIPE FUNGSI LINKED LIST ========== */

/* Inisialisasi: Membuat list kosong */
void createList(address *L);

/* Pengecekan: Mengecek apakah list kosong */
int isEmpty(address L);

/* Alokasi: Membuat node baru dengan nilai X */
address allocate(infotype X);

/* Dealokasi: Membebaskan memori node */
void deallocate(address P);

/* Penyisipan: Menambahkan node di awal atau akhir list */
void insertFirst(address *L, address P);  // Tambah di awal (head)
void insertLast(address *L, address P);   // Tambah di akhir (tail)

/* Pencarian: Mencari node dengan nilai X */
address search(address L, infotype X);

/* Penghapusan: Menghapus node dari list */
void deleteFirst(address *L, address *P);           // Hapus node pertama
void deleteNode(address *L, infotype X, address *P); // Hapus node dengan nilai X

/* Informasi: Mendapatkan jumlah node dalam list */
int length(address L);

/* Destruksi: Menghapus semua node dan membebaskan memori */
void destroyList(address *L);

/* Utilitas: Menampilkan isi list */
void printList(address L);


#endif