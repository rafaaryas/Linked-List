/* main.c */
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

void displayMenu() {
    printf("\n=== LINKED LIST MENU ===\n");
    printf("1. Add Number (Insert First)\n");
    printf("2. Add Number (Insert Last)\n");
    printf("3. Delete First Number\n");
    printf("4. Delete Specific Number\n");
    printf("5. Search Number\n");
    printf("6. View List Length\n");
    printf("7. Show List\n");
    printf("8. Clear All (Destroy)\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    address List1;
    address P, DeletedP;
    int choice, value;
    
    /* Initialize the list */
    createList(&List1);

    do {
        displayMenu();
        scanf("%d", &choice);
        printf("\n");

        switch(choice) {
            case 1: /* Insert First */
                printf("Enter number to add at START: ");
                scanf("%d", &value);
                P = allocate(value);
                if (P != Nil) {
                    insertFirst(&List1, P);
                    printf("Success: %d added to front.\n", value);
                } else {
                    printf("Error: Memory allocation failed.\n");
                }
                break;

            case 2: /* Insert Last */
                printf("Enter number to add at END: ");
                scanf("%d", &value);
                P = allocate(value);
                if (P != Nil) {
                    insertLast(&List1, P);
                    printf("Success: %d added to end.\n", value);
                } else {
                    printf("Error: Memory allocation failed.\n");
                }
                break;

            case 3: /* Delete First */
                if (isEmpty(List1)) {
                    printf("List is already empty.\n");
                } else {
                    deleteFirst(&List1, &DeletedP);
                    printf("Deleted: %d\n", DeletedP->info);
                    deallocate(DeletedP); /* Free memory */
                }
                break;

            case 4: /* Delete Specific Node */
                if (isEmpty(List1)) {
                    printf("List is empty.\n");
                } else {
                    printf("Enter number to delete: ");
                    scanf("%d", &value);
                    deleteNode(&List1, value, &DeletedP);
                    if (DeletedP != Nil) {
                        printf("Success: %d deleted.\n", DeletedP->info);
                        deallocate(DeletedP);
                    } else {
                        printf("Value %d not found in list.\n", value);
                    }
                }
                break;

            case 5: /* Search */
                printf("Enter number to search: ");
                scanf("%d", &value);
                P = search(List1, value);
                if (P != Nil) {
                    printf("Found %d at address %p\n", P->info, (void*)P);
                } else {
                    printf("Value %d not found.\n", value);
                }
                break;

            case 6: /* Length */
                printf("Number of nodes: %d\n", length(List1));
                break;

            case 7: /* Show List */
                printf("Current List: ");
                printList(List1);
                break;

            case 8: /* Destroy */
                destroyList(&List1);
                printf("List destroyed (cleared).\n");
                break;

            case 0: /* Exit */
                printf("Exiting program...\n");
                destroyList(&List1); /* Clean up before exiting */
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}