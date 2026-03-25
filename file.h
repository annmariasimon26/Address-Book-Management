/******************************************************************************
 * File Name    : file.h
 * Description  :
 * Header file declaring functions for file operations in the Address Book:
 * - saveContactsToFile(): Saves all contacts to a CSV file for persistence.
 * - loadContactsFromFile(): Loads contacts from a CSV file into the AddressBook.
 * Includes the contact.h header for access to AddressBook structure.
 *****************************************************************************/
#ifndef FILE_H
#define FILE_H

#include "contact.h"

void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif