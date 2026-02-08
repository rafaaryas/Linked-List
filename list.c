#include "list.h"

// ========== IMPLEMENTASI STATIC ARRAY ==========

/*
 * Fungsi: initStaticArray
 * Deskripsi: Menginisialisasi static array dengan mengatur count menjadi 0
 * Parameter: arr - pointer ke struktur StaticArray
 * Catatan: Kapasitas array sudah ditetapkan di MAX_SIZE (100 elemen)
 */
void initStaticArray(StaticArray *arr) {
    printf("[PROSES] StaticArr: Inisialisasi array statis (kapasitas tetap: %d).\n", MAX_SIZE);
    arr->count = 0;  // Jumlah elemen awal adalah 0
}

/*
 * Fungsi: staticArrayLength
 * Deskripsi: Mengembalikan jumlah elemen yang terisi dalam array
 * Parameter: arr - struktur StaticArray
 * Return: Jumlah elemen (count)
 */
int staticArrayLength(StaticArray arr) {
    return arr.count;
}

/*
 * Fungsi: printStaticArray
 * Deskripsi: Menampilkan semua elemen dalam static array beserta informasinya
 * Parameter: arr - struktur StaticArray
 * Output: Mencetak elemen array, total elemen, dan kapasitas maksimum
 */
void printStaticArray(StaticArray arr) {
    printf(BIRU "   Keluaran Static Array: [ " RESET);
    for (int i = 0; i < arr.count; i++) {
        printf("%d", arr.data[i]);
        if (i < arr.count - 1) printf(", ");
    }
    printf(BIRU " ] (Total: %d, Kapasitas Maksimum: %d)\n" RESET, arr.count, MAX_SIZE);
}

// ========== IMPLEMENTASI DYNAMIC ARRAY ==========

/*
 * Fungsi: initDynamicArray
 * Deskripsi: Menginisialisasi dynamic array dengan alokasi memori awal
 * Parameter: arr - pointer ke struktur DynamicArray
 * Catatan: Kapasitas awal 2, akan diperbesar otomatis saat penuh
 */
 void initDynamicArray(DynamicArray *arr) {
    printf("[PROSES] DynamicArr: Alokasi awal (kapasitas 2).\n");
    arr->capacity = 2;  // Kapasitas awal
    arr->count = 0;     // Belum ada elemen
    // Alokasi memori dinamis untuk menyimpan data
    arr->data = (infotype*) malloc(arr->capacity * sizeof(infotype));
}

/*
 * Fungsi: dynamicArrayLength
 * Deskripsi: Mengembalikan jumlah elemen yang terisi dalam dynamic array
 * Parameter: arr - struktur DynamicArray
 * Return: Jumlah elemen (count)
 */
int dynamicArrayLength(DynamicArray arr) {
    return arr.count;
}

/*
 * Fungsi: insertDynamic
 * Deskripsi: Menambahkan elemen baru ke dynamic array
 * Parameter: arr - pointer ke struktur DynamicArray
 *            X - nilai yang akan ditambahkan
 * Catatan: Jika array penuh, kapasitas akan diperbesar 2x lipat
 */
void insertDynamic(DynamicArray *arr, infotype X) {
    // Cek apakah array sudah penuh
    if (arr->count == arr->capacity) {
        arr->capacity *= 2;  // Gandakan kapasitas
        printf("[PROSES] Penuh! Resize kapasitas menjadi %d.\n", arr->capacity);
        // Realokasi memori dengan ukuran baru
        arr->data = (infotype*) realloc(arr->data, arr->capacity * sizeof(infotype));
    }
    
    printf("[PROSES] Menambahkan %d di indeks %d.\n", X, arr->count);
    arr->data[arr->count] = X;  // Masukkan nilai di akhir array
    arr->count++;               // Increment jumlah elemen
}

/*
 * Fungsi: deleteDynamic
 * Deskripsi: Menghapus elemen tertentu dari dynamic array
 * Parameter: arr - pointer ke struktur DynamicArray
 *            X - nilai yang akan dihapus
 * Catatan: Mencari nilai X dan menggeser elemen-elemen setelahnya
 */
void deleteDynamic(DynamicArray *arr, infotype X) {
    printf("[PROSES] Mencari nilai %d untuk dihapus...\n", X);
    int i, j, found = 0;

    // Cari posisi elemen yang akan dihapus
    for (i = 0; i < arr->count; i++) {
        if (arr->data[i] == X) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("[PROSES] Menghapus nilai di dalam Array: %d.\n", X);
        // Geser semua elemen setelah posisi i ke kiri
        for (j = i; j < arr->count - 1; j++) {
            arr->data[j] = arr->data[j + 1];
        }
        arr->count--;  // Kurangi jumlah elemen
    } else {
        printf(MERAH "[PROSES] Nilai %d tidak ditemukan.\n" RESET, X);
    }
}

/*
 * Fungsi: printDynamicArray
 * Deskripsi: Menampilkan semua elemen dalam dynamic array beserta informasinya
 * Parameter: arr - struktur DynamicArray
 * Output: Mencetak elemen array, total elemen, dan kapasitas saat ini
 */
void printDynamicArray(DynamicArray arr) {
    printf(BIRU "   Keluaran Dynamic Array: [ " RESET);
    for (int i = 0; i < arr.count; i++) {
        printf("%d", arr.data[i]);
        if (i < arr.count - 1) printf(", ");
    }
    printf(BIRU " ] (Total: %d, Kapasitas: %d)\n" RESET, arr.count, arr.capacity);
}

/*
 * Fungsi: freeDynamicArray
 * Deskripsi: Membebaskan semua memori yang dialokasikan untuk dynamic array
 * Parameter: arr - pointer ke struktur DynamicArray
 * Catatan: Sangat penting untuk mencegah memory leak
 */
void freeDynamicArray(DynamicArray *arr) {
    printf(MERAH "[PROSES] DynamicArr: Membebaskan seluruh memori array.\n" RESET);
    free(arr->data);      // Bebaskan memori data
    arr->data = NULL;     // Set pointer ke NULL untuk keamanan
    arr->count = 0;       // Reset count
    arr->capacity = 0;    // Reset capacity
}

// ========== IMPLEMENTASI LINKED LIST ==========

/*
 * Fungsi: createList
 * Deskripsi: Membuat linked list kosong dengan mengatur head menjadi NULL
 * Parameter: L - pointer ke head list
 */
void createList(address *L) {
    printf("[PROSES] Inisialisasi List menjadi NULL...\n");
    *L = Nil;  // Set head list ke NULL (list kosong)
}

/*
 * Fungsi: isEmpty
 * Deskripsi: Mengecek apakah linked list kosong
 * Parameter: L - head list
 * Return: 1 jika kosong, 0 jika tidak kosong
 */
int isEmpty(address L) {
    return (L == Nil);
}

/*
 * Fungsi: allocate
 * Deskripsi: Mengalokasikan memori untuk node baru
 * Parameter: X - nilai yang akan disimpan di node
 * Return: Pointer ke node baru, atau Nil jika gagal
 */
address allocate(infotype X) {
    printf("[PROSES] Mengalokasikan memori untuk nilai: %d\n", X);
    address P = (address) malloc(sizeof(ElmtList));
    if (P != Nil) {
        P->info = X;      // Isi node dengan nilai X
        P->next = Nil;    // Next pointer diset NULL
    } else {
        printf("[PROSES] Alokasi Gagal!\n");
    }
    return P;
}

/*
 * Fungsi: deallocate
 * Deskripsi: Membebaskan memori yang digunakan oleh sebuah node
 * Parameter: P - pointer ke node yang akan dibebaskan
 */
void deallocate(address P) {
    printf("[PROSES] Membebaskan memori (Menghapus node)...\n");
    free(P);
}

/*
 * Fungsi: insertFirst
 * Deskripsi: Menambahkan node baru di awal list (head)
 * Parameter: L - pointer ke head list
 *            P - pointer ke node yang akan ditambahkan
 */
void insertFirst(address *L, address P) {
    printf("[PROSES] InsertFirst: Menghubungkan node %d ke Head.\n", P->info);
    if (P != Nil) {
        P->next = *L;  // Node baru menunjuk ke head lama
        *L = P;        // Head sekarang adalah node baru
    }
}

/*
 * Fungsi: insertLast
 * Deskripsi: Menambahkan node baru di akhir list (tail)
 * Parameter: L - pointer ke head list
 *            P - pointer ke node yang akan ditambahkan
 */
void insertLast(address *L, address P) {
    printf("[PROSES] InsertLast: Menghubungkan node %d ke Tail.\n", P->info);
    if (P == Nil) return;
    
    if (isEmpty(*L)) {
        // Jika list kosong, node baru menjadi head
        insertFirst(L, P);
    } else {
        // Traverse ke node terakhir
        address last = *L;
        while (last->next != Nil) {
            last = last->next;
        }
        last->next = P;  // Hubungkan node terakhir ke node baru
    }
}

/*
 * Fungsi: search
 * Deskripsi: Mencari node dengan nilai tertentu dalam list
 * Parameter: L - head list
 *            X - nilai yang dicari
 * Return: Pointer ke node jika ditemukan, Nil jika tidak
 */
address search(address L, infotype X) {
    printf("[PROSES] Mencari nilai %d...\n", X);
    address P = L;
    int index = 0;
    
    // Traverse list dari awal sampai akhir
    while (P != Nil) {
        if (P->info == X) {
            printf("[PROSES] Nilai %d DITEMUKAN di indeks %d.\n", X, index);
            return P; 
        }
        P = P->next;
        index++;
    }
    printf("[PROSES] Nilai %d TIDAK ditemukan.\n", X);
    return Nil;
}

/*
 * Fungsi: deleteFirst
 * Deskripsi: Menghapus node pertama (head) dari list
 * Parameter: L - pointer ke head list
 *            P - pointer untuk menyimpan node yang dihapus
 */
void deleteFirst(address *L, address *P) {
    printf("[PROSES] DeleteFirst: Menghapus node head.\n");
    if (!isEmpty(*L)) {
        *P = *L;           // Simpan node head
        *L = (*L)->next;   // Head baru adalah node berikutnya
        (*P)->next = Nil;  // Putuskan hubungan node yang dihapus
    } else {
        *P = Nil;
        printf("[PROSES] DeleteFirst Gagal: List kosong.\n");
    }
}

/*
 * Fungsi: deleteNode
 * Deskripsi: Menghapus node dengan nilai tertentu dari list
 * Parameter: L - pointer ke head list
 *            X - nilai node yang akan dihapus
 *            P - pointer untuk menyimpan node yang dihapus
 */
void deleteNode(address *L, infotype X, address *P) {
    printf("[PROSES] DeleteNode: Mencari node %d untuk dihapus.\n", X);
    address prec = Nil;  // Node sebelumnya
    address curr = *L;   // Node saat ini
    int found = 0;

    // Cari node dengan nilai X
    while (curr != Nil && !found) {
        if (curr->info == X) {
            found = 1;
        } else {
            prec = curr;
            curr = curr->next;
        }
    }

    if (found) {
        printf("[PROSES] Node %d ditemukan. Menghubungkan kembali pointer.\n", X);
        *P = curr;
        if (prec == Nil) {
            // Node yang dihapus adalah node pertama
            *L = curr->next;
        } else {
            // Node yang dihapus di tengah/akhir
            prec->next = curr->next;
        }
        (*P)->next = Nil;  // Putuskan hubungan node yang dihapus
    } else {
        printf("[PROSES] Node %d tidak ditemukan. Tidak ada yang dihapus.\n", X);
        *P = Nil;
    }
}

/*
 * Fungsi: length
 * Deskripsi: Menghitung jumlah node dalam list
 * Parameter: L - head list
 * Return: Jumlah node dalam list
 */
int length(address L) {
    int count = 0;
    address P = L;
    // Traverse dan hitung setiap node
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}

/*
 * Fungsi: destroyList
 * Deskripsi: Menghapus semua node dalam list dan membebaskan memorinya
 * Parameter: L - pointer ke head list
 */
void destroyList(address *L) {
    printf("[PROSES] DestroyList: Menghapus semua node.\n");
    address P;
    // Hapus node satu per satu sampai list kosong
    while (!isEmpty(*L)) {
        deleteFirst(L, &P);
        deallocate(P);
    }
    printf("[PROSES] List berhasil dihancurkan.\n");
}

/*
 * Fungsi: printList
 * Deskripsi: Menampilkan semua elemen dalam linked list
 * Parameter: L - head list
 * Output: Mencetak nilai setiap node dari head sampai tail
 */
void printList(address L) {
    address P = L;
    printf("List Saat Ini: [ ");
    while (P != Nil) {
        printf("%d -> ", P->info);
        P = P->next;
    }
    printf("NULL ]\n");  // Akhir list ditandai dengan NULL
}