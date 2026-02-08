#include "list.h"
// STATIC ARRAY IMPLEMENTATIONS

// Fungsi untuk inisialisasi StaticArray
void initStaticArray(StaticArray *arr) {
    printf("[PROSES] ArrStatis: Inisialisasi array statis (kapasitas tetap: %d).\n", MAX_SIZE);
    arr->count = 0;
}
// Fungsi untuk mendapatkan panjang StaticArray
int staticArrayLength(StaticArray arr) {
    return arr.count;
}

// Fungsi untuk menunjukkan elemen-elemen dalam StaticArray
void printStaticArray(StaticArray arr) {
    printf(BIRU "   Output Static Array: [ " RESET);
    for (int i = 0; i < arr.count; i++) {
        printf("%d", arr.data[i]);
        if (i < arr.count - 1) printf(", ");
    }
    printf(BIRU " ] (Total: %d, Kapasitas Maksimum: %d)\n" RESET, arr.count, MAX_SIZE);
}

// DYNAMIC ARRAY IMPLEMENTATIONS
 void initDynamicArray(DynamicArray *arr) {
    printf("[PROSES] DynamicArr: Alokasi awal (kapasitas 2).\n");
    arr->capacity = 2;
    arr->count = 0;
    arr->data = (infotype*) malloc(arr->capacity * sizeof(infotype));
}

// Fungsi untuk mendapatkan panjang DynamicArray
int dynamicArrayLength(DynamicArray arr) {
    return arr.count;
}
// Fungsi untuk memasukkan elemen ke dalam DynamicArray
void insertDynamic(DynamicArray *arr, infotype X) {
    // Cek apakah penuh, jika ya, resize (perbesar 2x lipat)
    if (arr->count == arr->capacity) {
        arr->capacity *= 2;
        printf( "[PROSES] Penuh! Resize kapasitas menjadi %d.\n" , arr->capacity);
        arr->data = (infotype*) realloc(arr->data, arr->capacity * sizeof(infotype));
    }
    
    printf("[PROSES] Menambahkan %d di indeks %d.\n", X, arr->count);
    arr->data[arr->count] = X;
    arr->count++;
}

// Fungsi untuk menghapus elemen dari DynamicArray
void deleteDynamic(DynamicArray *arr, infotype X) {
    printf( "[PROSES] Mencari nilai %d untuk dihapus...\n" , X);
    int i, j, found = 0;

    for (i = 0; i < arr->count; i++) {
        if (arr->data[i] == X) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("[PROSES] Menghapus nilai di dalam Array: %d.\n", X);
        for (j = i; j < arr->count - 1; j++) {
            arr->data[j] = arr->data[j + 1];
        }
        arr->count--;
    } else {
        printf(MERAH "[PROSES]Nilai %d tidak ditemukan.\n" RESET, X);
    }
}

// Fungsi untuk mencetak elemen-elemen dalam DynamicArray
void printDynamicArray(DynamicArray arr) {
    printf(BIRU "   Output Dynamic Array: [ " RESET);
    for (int i = 0; i < arr.count; i++) {
        printf("%d", arr.data[i]);
        if (i < arr.count - 1) printf(", ");
    }
    printf(BIRU " ] (Total: %d, Kapasitas: %d)\n" RESET, arr.count, arr.capacity);
}

// Fungsi untuk membebaskan memori DynamicArray
void freeDynamicArray(DynamicArray *arr) {
    printf(MERAH "[PROSES] DynamicArr: Membebaskan seluruh memori array.\n" RESET);
    free(arr->data);
    arr->data = NULL;
    arr->count = 0;
    arr->capacity = 0;
}
// LINKED LIST IMPLEMENTATIONS

// Fungsi untuk membuat list kosong
void createList(address *L) {
    printf("[PROCESS] Initializing List to NULL...\n");
    *L = Nil;
}
// Fungsi untuk memeriksa apakah list kosong
int isEmpty(address L) {
    return (L == Nil);
}

// Fungsi untuk mengalokasikan node baru
address allocate(infotype X) {
    printf("[PROCESS] Allocating memory for value: %d\n", X);
    address P = (address) malloc(sizeof(ElmtList));
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    } else {
        printf("[PROCESS] Allocation Failed!\n");
    }
    return P;
}
// Fungsi untuk menghapus node
void deallocate(address P) {
    printf("[PROCESS] Deallocating memory (Freeing node)...\n");
    free(P);
}

// Fungsi untuk menyisipkan node di awal list
void insertFirst(address *L, address P) {
    printf("[PROCESS] InsertFirst: Linking node %d to Head.\n", P->info);
    if (P != Nil) {
        P->next = *L;
        *L = P;
    }
}

// Fungsi untuk menyisipkan node di akhir list
void insertLast(address *L, address P) {
    printf("[PROCESS] InsertLast: Linking node %d to Tail.\n", P->info);
    if (P == Nil) return;
    
    if (isEmpty(*L)) {
        insertFirst(L, P);
    } else {
        address last = *L;
        // Traverse to find the last node
        while (last->next != Nil) {
            last = last->next;
        }
        last->next = P;
    }
}

// Fungsi untuk mencari node dengan nilai X
address search(address L, infotype X) {
    printf("[PROCESS] Searching for value %d...\n", X);
    address P = L;
    int index = 0;
    while (P != Nil) {
        if (P->info == X) {
            printf("[PROCESS] Value %d FOUND at index %d.\n", X, index);
            return P; 
        }
        P = P->next;
        index++;
    }
    printf("[PROCESS] Value %d NOT found.\n", X);
    return Nil;
}

// Fungsi untuk menghapus node pertama
void deleteFirst(address *L, address *P) {
    printf("[PROCESS] DeleteFirst: Removing the head node.\n");
    if (!isEmpty(*L)) {
        *P = *L;
        *L = (*L)->next;
        (*P)->next = Nil;
    } else {
        *P = Nil;
        printf("[PROCESS] DeleteFirst Failed: List is empty.\n");
    }
}

// Fungsi untuk menghapus node dengan nilai X
void deleteNode(address *L, infotype X, address *P) {
    printf("[PROCESS] DeleteNode: Looking for node %d to remove.\n", X);
    address prec = Nil;
    address curr = *L;
    int found = 0;

    while (curr != Nil && !found) {
        if (curr->info == X) {
            found = 1;
        } else {
            prec = curr;
            curr = curr->next;
        }
    }

    if (found) {
        printf("[PROCESS] Node %d found. Re-linking pointers.\n", X);
        *P = curr;
        if (prec == Nil) {
            *L = curr->next; // Removing first element
        } else {
            prec->next = curr->next; // Removing middle/last element
        }
        (*P)->next = Nil;
    } else {
        printf("[PROCESS] Node %d not found. Nothing deleted.\n", X);
        *P = Nil;
    }
}

// Fungsi untuk menghitung panjang list
int length(address L) {
    int count = 0;
    address P = L;
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}
// Fungsi untuk menghapus seluruh list
void destroyList(address *L) {
    printf("[PROCESS] DestroyList: Clearing all nodes.\n");
    address P;
    while (!isEmpty(*L)) {
        deleteFirst(L, &P);
        deallocate(P);
    }
    printf("[PROCESS] List completely destroyed.\n");
}

// Fungsi untuk menampilkan isi list
void printList(address L) {
    address P = L;
    printf("Current List: [ ");
    while (P != Nil) {
        printf("%d -> ", P->info);
        P = P->next;
    }
    printf("NULL ]\n"); // Explicitly print NULL

}
   