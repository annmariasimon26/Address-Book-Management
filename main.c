/******************************************************************************
 * File Name    : main.c
 * Author       : Ann Maria Simon
 * Date         : 10/01/2025
 * Description  :
 * Main program for the Address Book Management System.
 * Provides a console-based menu to:
 * 1. Create a new contact
 * 2. Search for existing contacts
 * 3. Edit contact details
 * 4. Delete contacts
 * 5. List all contacts
 * 6. Save contacts to a file
 * 7. Exit the program
 *****************************************************************************/


#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\n*****************************");
        printf("\n Address Book Menu: \n");
        printf("\n*****************************");
        printf("1. Create contact \n");
        printf("2. Search contact\n"); 
        printf("3. Edit contact\n"); 
        printf("4. Delete contact\n");
        printf("5. List all contacts \n");  
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("\n*****************************");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
       return 0;
}