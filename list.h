#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdio.h>
#include <stdlib.h>

/* Define the type of data the list holds */
typedef int infotype;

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