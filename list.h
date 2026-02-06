#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdio.h>
#include <stdlib.h>

typedef int infotype;

typedef struct tElmtList *address;

typedef struct tElmtList {
    infotype info;
    address next;
} ElmtList;

#define Nil NULL

void createList(address *L);

int isEmpty(address L);

address allocate(infotype X);

void deallocate(address P);

void insertFirst(address *L, address P);
void insertLast(address *L, address P);

address search(address L, infotype X);

void deleteFirst(address *L, address *P);
void deleteNode(address *L, infotype X, address *P);

int length(address L);

void destroyList(address *L);

void printList(address L);

#endif
