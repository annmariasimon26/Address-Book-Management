/******************************************************************************
 * File Name    : populate.c
 * Author       : Ann Maria Simon
 * Date         : 2025
 * Description  :
 * Provides a function to populate the Address Book with initial/dummy contacts.
 * - Defines an array of 10 sample contacts with Name, Phone Number, and Email ID.
 * - Function populateAddressBook(AddressBook *addressBook) copies dummy contacts
 *   into the AddressBook structure until MAX_CONTACTS is reached.
 * - Useful for demonstration or initializing an empty address book.
 *****************************************************************************/

#include "contact.h"
// Dummy contact data
static Contact dummyContacts[] = {
    {"Prafulla", "1234567890", "john@example.com"},
    {"Alice Smith", "0987654321", "alice@example.com"},
    {"Bob Johnson", "1112223333", "bob@company.com"},
    {"Carol White", "4445556666", "carol@company.com"},
    {"David Brown", "7778889999", "david@example.com"},
    {"Eve Davis", "6665554444", "eve@example.com"},
    {"Frank Miller", "3334445555", "frank@example.com"},
    {"Grace Wilson", "2223334444", "grace@example.com"},
    {"Hannah Clark", "5556667777", "hannah@example.com"},
    {"Ian Lewis", "8889990000", "ian@example.com"}
};

void populateAddressBook(AddressBook* addressBook)
{
    int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);
    for (int i = 0; i < numDummyContacts && addressBook->contactCount < MAX_CONTACTS; ++i) {
        addressBook->contacts[addressBook->contactCount++] = dummyContacts[i];
    }
}