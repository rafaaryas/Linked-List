#include "list.h"

int main() {

    printf("=======DEMO 1: STATIC ARRAY (ARRAY STATIS)=======\n");
    
    StaticArray sArr;
    initStaticArray(&sArr);
    
    // Manually add some elements (static array doesn't auto-resize)
    sArr.data[0] = 10;
    sArr.data[1] = 20;
    sArr.data[2] = 30;
    sArr.data[3] = 40;
    sArr.count = 4;
    
    printStaticArray(sArr);
    printf(BIRU "   Panjang Static Array: %d\n" RESET, staticArrayLength(sArr));
    printf("\n");


    printf("=======DEMO 2: DYNAMIC ARRAY (ARRAY DINAMIS)=======\n");

    DynamicArray dArr;
    initDynamicArray(&dArr);

    // Insert (Trigger Resize)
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

    printf("=======DEMO 3: LINKED LIST (LIST BERANTAI)=======\n");
    address List1;
    address P, DeletedP;

    printf("\n--- STEP 1: INITIALIZATION ---\n");
    createList(&List1);
    printList(List1);

    printf("\n--- STEP 2: INSERTION ---\n");
    // Add 10
    P = allocate(10);
    insertFirst(&List1, P);
    printList(List1);

    // Add 20 at the beginning
    P = allocate(20);
    insertFirst(&List1, P);
    printList(List1);

    // Add 30 at the end
    P = allocate(30);
    insertLast(&List1, P);
    printList(List1);

    printf("\n--- STEP 3: INFORMATION ---\n");
    printf("Total Nodes: %d\n", length(List1));
    
    // Search
    search(List1, 10);
    search(List1, 99);

    printf("\n--- STEP 4: DELETION ---\n");
    // Delete First (Should remove 20)
    deleteFirst(&List1, &DeletedP);
    if (DeletedP) deallocate(DeletedP);
    printList(List1);

    // Delete Specific (Should remove 30)
    deleteNode(&List1, 30, &DeletedP);
    if (DeletedP) deallocate(DeletedP);
    printList(List1);

    printf("\n--- STEP 5: CLEANUP ---\n");
    destroyList(&List1);
    printList(List1);

    
    return 0;
}