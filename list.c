#include <stdio.h>
#include <stdlib.h>

#include "list.h"

void createList(address *L) {
    *L = Nil;
}

int isEmpty(address L){
    return L == Nil;
}

address allocate(infotype X){
    address P = (address) malloc(sizeof(ElmtList));
    if (P !=  Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void deallocate(address P){
    free(P);
}

void insertFirst(address *L, address P){
    if (P != Nil){
        P->next = *L;
        *L = P;
    }
}

void insertLast(address *L, address P){
    if (P == Nil) return;
    
    if (isEmpty(*L)) {
        insertFirst(L, P);
    }else{
        address last = *L;
        while (last->next !=Nil){
            last = last->next;   
        }
        last -> next = P;
    }
}

address search(address L, infotype X){
    address P = L;
    while (P != Nil){
        if (P->info == X){
            return P;
        }
        P = P->next;
    }
    return Nil;
}

void deleteFirst(address *L, address *P){
    if (!isEmpty(*L)){
        *P = *L;
        *L = (*L)->next;
        (*P)->next = Nil;
    }else{
        *P = Nil;
    }
}

void deleteNode(address *L, infotype X, address *P) {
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
        *P = curr;
        if (prec == Nil) {
            *L = curr->next;
        } else {
            prec->next = curr->next;
        }
        (*P)->next = Nil;
    } else {
        *P = Nil;
    }
}

int length(address L) {
    int count = 0;
    address P = L;
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}

void destroyList(address *L) {
    address P;
    while (!isEmpty(*L)) {
        deleteFirst(L, &P);
        deallocate(P);
    }
}

void printList(address L) {
    address P = L;
    printf("[");
    while (P != Nil) {
        printf("%d", P->info);
        if (P->next != Nil) printf(" -> ");
        P = P->next;
    }
    printf("]\n");
}