/******************************************************************************
 * Project Name : Address Book Management System
 * Author       : Ann Maria Simon
 * Year         : 25/11/2025
 * File Name    : contact.h
 *
 * Description  :
 * This header file defines the structures and function prototypes for
 * managing an Address Book in C. It includes:
 * - Contact structure: stores Name, Phone Number, and Email ID.
 * - AddressBook structure: stores an array of contacts and the total count.
 * - Function prototypes for creating, searching, editing, deleting,
 *   listing, initializing contacts, and saving to a file.
 *****************************************************************************/
#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

#endif