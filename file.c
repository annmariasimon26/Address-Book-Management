/******************************************************************************
 * Project Name : Address Book Management System
 * Author       : Ann Maria Simon
 * Year         : 25/11/2025
 * File Name    : file.c
 *
 * Description  :
 * This source file contains functions to save and load contacts from a CSV file.
 * Functions included:
 * 1. saveContactsToFile(AddressBook *addressBook)
 *    - Saves all contacts to "contact.csv" in CSV format.
 *    - First line stores the total number of contacts.
 *    - Each subsequent line stores Name, Phone Number, and Email ID separated by commas.
 *
 * 2. loadContactsFromFile(AddressBook *addressBook)
 *    - Loads contacts from "contact.csv" if it exists.
 *    - Reads total number of contacts from the first line.
 *    - Populates the AddressBook structure with contact details.
 *    - Handles cases where file does not exist, initializing an empty address book.
 *****************************************************************************/
#include <stdio.h>
#include "file.h"
#include "contact.h"

// Function to save all contacts to a CSV file
void saveContactsToFile(AddressBook *addressBook)
{
    // Open file in write mode
    FILE *fptr = fopen("contact.csv", "w");
    if (fptr == NULL)
    {
        fprintf(stderr, "Cannot open the file for writing\n");
        return;
    }

    // Write total number of contacts at the top of the file
    fprintf(fptr, "%d\n", addressBook->contactCount);

    // Write each contact's details in CSV format
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    // Close the file
    fclose(fptr);
}

// Function to load all contacts from a CSV file
void loadContactsFromFile(AddressBook *addressBook)
{
    // Open file in read mode
    FILE *fptr = fopen("contact.csv", "r");
    if (fptr == NULL)
    {
        printf("No previous contacts found. Starting with an empty address book.\n");
        addressBook->contactCount = 0;
        return;
    }

    // Read total number of contacts from the file
    fscanf(fptr, "%d\n", &addressBook->contactCount);

    int i = 0;

    // Read each contact line until EOF or MAX_CONTACTS reached
    while (i < MAX_CONTACTS)
    {
        int ret = fscanf(fptr, "%99[^,],%19[^,],%99[^\n]\n",
                         addressBook->contacts[i].name,
                         addressBook->contacts[i].phone,
                         addressBook->contacts[i].email);

        // Stop if reading fails (not exactly 3 fields)
        if (ret != 3)
            break;

        i++;
    }

    // Update actual count of loaded contacts
    addressBook->contactCount = i;

    // Close the file
    fclose(fptr);
}