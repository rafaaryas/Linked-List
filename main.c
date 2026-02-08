#include "list.h"

int main() {

    // ========== DEMO 1: STATIC ARRAY ==========
    printf("=======DEMO 1: STATIC ARRAY (ARRAY STATIS)=======\n");
    
    StaticArray sArr;
    initStaticArray(&sArr);
    
    // Menambahkan elemen secara manual (static array tidak bisa auto-resize)
    sArr.data[0] = 10;
    sArr.data[1] = 20;
    sArr.data[2] = 30;
    sArr.data[3] = 40;
    sArr.count = 4;
    
    printStaticArray(sArr);
    printf(BIRU "   Panjang Static Array: %d\n" RESET, staticArrayLength(sArr));
    printf("\n");

    // ========== DEMO 2: DYNAMIC ARRAY ==========
    printf("=======DEMO 2: DYNAMIC ARRAY (ARRAY DINAMIS)=======\n");

    DynamicArray dArr;
    initDynamicArray(&dArr);

    // Insert (Memicu Resize)
    insertDynamic(&dArr, 5);
    insertDynamic(&dArr, 15);
    insertDynamic(&dArr, 25); // Akan memicu resize karena kapasitas awal cuma 2
    insertDynamic(&dArr, 35);
    printDynamicArray(dArr);
    printf("Panjang Array: %d\n", dynamicArrayLength(dArr));

    // Delete
    deleteDynamic(&dArr, 5); // Hapus elemen '5' (elemen pertama)
    printDynamicArray(dArr);
    printf("Panjang Array Sekarang: %d\n", dynamicArrayLength(dArr));

    // Cleanup
    freeDynamicArray(&dArr);

    // ========== DEMO 3: LINKED LIST ==========
    printf("\n=======DEMO 3: LINKED LIST (SINGLY LINKED LIST)=======\n");
    
    address List1;
    address P, DeletedP;

    printf("\n--- LANGKAH 1: INISIALISASI ---\n");
    createList(&List1);
    printList(List1);

    printf("\n--- LANGKAH 2: PENYISIPAN ---\n");
    // Tambah 10
    P = allocate(10);
    insertFirst(&List1, P);
    printList(List1);

    // Tambah 20 di awal
    P = allocate(20);
    insertFirst(&List1, P);
    printList(List1);

    // Tambah 30 di akhir
    P = allocate(30);
    insertLast(&List1, P);
    printList(List1);

    printf("\n--- LANGKAH 3: INFORMASI ---\n");
    printf("Total Node: %d\n", length(List1));
    
    // Pencarian
    search(List1, 10);
    search(List1, 99);

    printf("\n--- LANGKAH 4: PENGHAPUSAN ---\n");
    // Hapus node pertama (Seharusnya menghapus 20)
    deleteFirst(&List1, &DeletedP);
    if (DeletedP) deallocate(DeletedP);
    printList(List1);

    // Hapus node tertentu (Seharusnya menghapus 30)
    deleteNode(&List1, 30, &DeletedP);
    if (DeletedP) deallocate(DeletedP);
    printList(List1);

    printf("\n--- LANGKAH 5: PEMBERSIHAN ---\n");
    destroyList(&List1);
    printList(List1);

    
    return 0;
}