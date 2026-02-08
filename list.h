#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdio.h>
#include <stdlib.h>

#define RESET   "\033[0m"
#define MERAH   "\033[1;31m"  // Untuk Hapus/Error
#define HIJAU   "\033[1;32m"  // Untuk Tambah/Sukses
#define KUNING  "\033[1;33m"  // Untuk Proses Berjalan
#define BIRU    "\033[1;36m"  // Untuk Informasi/Header

#define MAX_SIZE 100  // Maximum size for static array

// Define the type of data stored
typedef int infotype;

// Static Array Structure
typedef struct {
    infotype data[MAX_SIZE];
    int count;  // Number of elements currently in the array
} StaticArray;

// Static Array Function Prototypes
void initStaticArray(StaticArray *arr);
int staticArrayLength(StaticArray arr);
void printStaticArray(StaticArray arr);

// Dynamic Array Structure
typedef struct {
    infotype *data;
    int count;      // Jumlah elemen terisi
    int capacity;   // Kapasitas memori saat ini
} DynamicArray;

void initDynamicArray(DynamicArray *arr);
int dynamicArrayLength(DynamicArray arr);
void insertDynamic(DynamicArray *arr, infotype X);
void deleteDynamic(DynamicArray *arr, infotype X);
void printDynamicArray(DynamicArray arr);
void freeDynamicArray(DynamicArray *arr);


// Linked List Structures and Function Prototypes


/* Define pointer to a node */
typedef struct tElmtList *address;

/* Define the node structure */
typedef struct tElmtList {
    infotype info;
    address next;
} ElmtList;

/* Define NULL as Nil for clarity */
#define Nil NULL

/* --- Function Prototypes based on your image --- */

/* init/create: Initializes the list (sets head to NULL) */
void createList(address *L);

/* isEmpty: Checks if the list has no nodes */
int isEmpty(address L);

/* allocate: Reserves memory for a new node */
address allocate(infotype X);

/* deallocate: Frees memory of a node */
void deallocate(address P);

/* add/insert: We will implement InsertFirst and InsertLast */
void insertFirst(address *L, address P);
void insertLast(address *L, address P);

/* search: Looks for a value X and returns the node address */
address search(address L, infotype X);

/* del/remove: We will implement DeleteFirst and DeleteNode */
void deleteFirst(address *L, address *P);
void deleteNode(address *L, infotype X, address *P);

/* length: Returns the number of nodes in the list */
int length(address L);

/* destroy: Removes all nodes and frees memory */
void destroyList(address *L);

/* Helper function to display the list */
void printList(address L);


#endif