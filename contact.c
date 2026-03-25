/******************************************************************************
 * Project Name : Address Book Management System
 * Author       : Ann Maria Simon
 * Date         : 25/11/2025
 * File Name    : contact.c
 *
 * Description  :
 * A console-based Address Book application in C that allows users to
 * create, edit, search, list, and delete contacts. Each contact includes
 * Name, Phone Number, and Email ID, with validation to prevent invalid
 * or duplicate entries. Contacts are saved to a file for persistence.
 * The program provides a menu-driven interface with clear prompts and
 * tabular display of contact details.
 *****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h> 

//***************************** VALIDATION PART *****************************************************************

// VALIDATE THE PHONE NUMBER
int validate_phone(AddressBook *addressBook, char phone[]) {
    for (int i = 0; phone[i]; i++) {
        if (phone[i] < '0' || phone[i] > '9') { // check if number other than 0 to 9 
            printf("Enter only valid digits\n");
            return 0;
        }
    }
    int len = strlen(phone);
    if (len != 10) { // phone number max 10
        printf("Phone Number should contain 10 digits only!!\n"); 
        return 0;
    }
    for (int i = 0; i < addressBook->contactCount; i++) { // check for duplicates if present error
        if (strcmp(addressBook->contacts[i].phone, phone) == 0) {
            printf("This phone number already exists!!\n");
            return 0; 
        }
    }
    return 1;
}

// VALIDATE THE EMAIL ID
int validate_Email(AddressBook *addressBook, char email[]) {
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].email, email) == 0) { // check for duplicate email
            printf("This email ID already exists !!\n");
            return 0; 
        }
    }
    for (int i = 0; email[i]; i++) {
        if (email[i] == ' ') { // check spaces
            printf("Invalid !! This email id contain space.\n");
            return 0;
        }
        if (email[i] >= 'A' && email[i] <= 'Z') { // check uppercase
            printf(" Invalid !! The email should have lowercase characters only .\n");
            return 0;
        }
    }
    int len = strlen(email);
    char *ret;
    ret = strchr(email, '@'); // check  if @ present or not if not error
    if (ret == NULL) {
        printf("Invalid email id !Enter again\n"); 
        return 0;
    }
    if (!(isalnum(*(ret + 1)))) { // check for char after @
        printf("Invalid email id !! Enter again...\n");
        return 0;
    }
    if (email[0] == '@') { // check weather the mail id starts with @ or not
        printf("Invalid email id !! Enter again...\n");
        return 0;
    }
    char *result = strstr(email, ".com"); // checkweather.com is present or not
    if (result != NULL) {
        if ((strlen(result)) != 4) { // check valid .com
            printf("Invalid email id !! Enter again...\n");
            return 0;
        } else {
            return 1;
        }   
    } else {
        printf("Invalid email id !! Enter again...\n");
        return 0;
    }
}

//****************************************************************************** SEARCHING PART **********************************************************************************

// SEARCH CONTACT BY NAME 
int searchContactbyname(AddressBook *addressBook, char *Searchname) {
    int i, flag = 0;
    printf("\nContact Found \n---------------------------------------------------------------------------\n");
    printf("%-13s %-17s %-17s %-17s","Sl No","NAME","Phone Number","E-mail");
    printf("\n---------------------------------------------------------------------------\n");
    for (int i = 0; i < addressBook->contactCount; i++) { // print all
        if (strcmp(addressBook->contacts[i].name, Searchname) == 0) { // name match
            printf("%-13d %-17s %-17s %-17s\n",++flag, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            printf("---------------------------------------------------------------------------\n");
        }
    }
    if (!flag) { // not found
        printf("\t\t\t%s name is not found \n", Searchname);
        printf("---------------------------------------------------------------------------\n\n");
    }
}

// SEARCH CONTACT BY PHONE NUMBER
int searchContactbyphone(AddressBook *addressBook, char *Searchphone) {
    int i, flag = 0;
    printf("\nContact Found \n---------------------------------------------------------------------------\n");
    printf("%-13s %-17s %-17s %-17s","Sl No","NAME","Phone Number","E-mail");
    printf("\n---------------------------------------------------------------------------\n");
    for (i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].phone, Searchphone) == 0) { // phone match
            printf("%-13d %-17s %-17s %-17s\n", ++flag, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            printf("---------------------------------------------------------------------------\n\n");
            return i;
        }
   
    }
    if (!flag) { // not found
        printf("\t\t%s This phone number is not found\n", Searchphone);
        printf("---------------------------------------------------------------------------\n\n");
        return -1;
    }
}

// SEARCHING CONTACT BY EMAIL
int searchContactbyemail(AddressBook *addressBook, char *Searchemail) {
    int i, flag = 0;
    printf("\nContact Found \n---------------------------------------------------------------------------\n");
    printf("%-13s %-17s %-17s %-17s","Sl No","NAME","Phone Number","E-mail");
    printf("\n---------------------------------------------------------------------------\n");
    for (i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].email, Searchemail) == 0) { // email match
            printf("%-13d %-17s %-17s %-17s\n", ++flag, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            printf("---------------------------------------------------------------------------\n\n");
            return i;
        }   
    }
    if (!flag) { // not found
        printf("\t\t%s This email id is not found\n", Searchemail);
        printf("---------------------------------------------------------------------------\n\n");
        return -1;
    }
}

//*********************************************************** EDIT CONTACT ***************************************************************************

// SEARCH EDIT CONTACT BY NAME
int searchEditContactbyname(AddressBook *addressBook, char *Searchname, int index[], int *contact) {
    int i, flag = 0;
    printf("\nContact Found\n---------------------------------------------------------------------------\n");
    printf("%-13s %-17s %-17s %-17s","Sl No","NAME","Phone Number","E-mail");
    printf("\n---------------------------------------------------------------------------\n");
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, Searchname) == 0) { // match
            printf("%-13d %-17s %-17s %-17s\n", *(contact) + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            flag = 1;
            index[(*contact)++] = i;
            printf("---------------------------------------------------------------------------\n");
        }   
    }
    if (!flag) { // not found
        printf("\t\t%s This name is not found\n", Searchname);
        printf("---------------------------------------------------------------------------\n\n");
        return 0;
    }
}

// EDIT CONTACT
void Edit_Contact(AddressBook *addressBook, int i) {
    int ch;
    do {
        printf("\n---------------------------\nEdit Contact Menu\n---------------------------\n1.Edit Name\n2.Edit Phone Number\n3.Edit Email\n4.Exit\n---------------------------\n");
        printf("Enter Your Choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: // edit by using name
                char edit_name[100];
                printf("Enter New Name :");
                scanf(" %[^\n]", edit_name);
                strcpy(addressBook->contacts[i].name, edit_name);
                printf("Name Saved Successfully ✅\n");
                break;
            case 2: // edit by using phone number
                char edit_phone[100];
                int ret;
                do {
                    printf("Enter New Phone Number :");
                    scanf(" %[^\n]", edit_phone);
                    ret = validate_phone(addressBook, edit_phone);
                    if(ret==1){
                        strcpy(addressBook->contacts[i].phone, edit_phone);
                        printf("Phone Number Saved Successfully ✅\n");
                    }
                } while (ret == 0);
                break;
            case 3: // edit email
                char edit_email[100];
                do{
                    printf("Enter New Email ID :");
                    scanf(" %[^\n]", edit_email);
                    ret = validate_Email(addressBook,edit_email);
                    if(ret==1){
                        strcpy(addressBook->contacts[i].email, edit_email);
                        printf("Email ID Saved Successfully ✅\n");
                    }
                } while (ret == 0);
                break;
            default:
                printf("Invalid Input ✖️\n");
                break;
        }
    } while (ch != 4); // exit condition
}

//********************************************************************* DELETE CONTACT *********************************************************************************************

void Delete_Contact(AddressBook *addressBook, int ret) {
    if (ret != -1) {
        char Y;
        printf("Do you want delete contact(Y/N): ");
        scanf(" %c", &Y);
        if (Y == 'Y' || Y == 'y') { // confirm delete
            for (int i = ret; i < addressBook->contactCount; i++) { // shift contacts since a contact is deleted
                strcpy(addressBook->contacts[i].name, addressBook->contacts[i + 1].name);
                strcpy(addressBook->contacts[i].phone, addressBook->contacts[i + 1].phone);
                strcpy(addressBook->contacts[i].email, addressBook->contacts[i + 1].email);
            }
            addressBook->contactCount--; // reduce count
            printf("Contact Deleted Successfully ✅\n");
        }
    }
}

//************************************************************************************************************************************************************************ 

// LIST THE CONTACTS
void listContacts(AddressBook *addressBook) {
    if(addressBook->contactCount==0){
        printf("\nNo contacts found.\n");
        return ;
    }
    printf("\nTotal Number of Contacts = %d ",addressBook->contactCount);
    printf("\n---------------------------------------------------------------------------\n");
    printf("%-13s %-17s %-17s %-17s\n","Sl No","NAME","Phone Number","E-mail");
    printf("---------------------------------------------------------------------------\n");
    for (int i = 0; i < addressBook->contactCount; i++) { 
        printf("%-13d %-17s %-17s %-17s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        printf("---------------------------------------------------------------------------\n"); 
    }
    printf("\n");
}

// INITIALIZE CONTACT BOOK
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);  

    /*
    void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    // First try to load from file
    loadContactsFromFile(addressBook);

    // If file is empty, then populate dummy contacts
    if (addressBook->contactCount == 0) {
        populateAddressBook(addressBook);
    }
}
    
    */
}

// SAVE AND EXIT
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // save to file
    exit(EXIT_SUCCESS); // exit
}

// CREATE CONTACT
void createContact(AddressBook *addressBook) {
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("\nAddress book is full. Cannot add more contacts.\n");
        return;
    }

    //name
    printf("\n---------------------------\nCreate Contact\n---------------------------\n");
    printf("Enter the Name: ");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);
    int ret;
    do {
        //  phone
        printf("Enter the phone number:");
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].phone);
        ret = validate_phone(addressBook, addressBook->contacts[addressBook->contactCount].phone);
    } while (ret == 0);
    do {  //email 
        printf("Enter the Email ID:");
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].email);
        ret = validate_Email(addressBook, addressBook->contacts[addressBook->contactCount].email);
    } while (ret == 0);
    printf("---------------------------\nContact Saved Successfully \n\n");
    addressBook->contactCount++;
}

// SEARCH CONATCT
void searchContact(AddressBook *addressBook) {
    int ch;
    printf("\n---------------------------\nSearch contact:\n---------------------------\n1.Search by Name \n2.Search by Phone Number \n3.Search by Email \n---------------------------\n");
    printf("Enter Your Choice: ");
    scanf("%d", &ch);
    switch (ch) {
        case 1: // search by using name
            char Searchname[50];
            printf("Enter the Name:");
            scanf(" %[^\n]", Searchname);
            searchContactbyname(addressBook, Searchname);
            break;
        case 2: // search by using phone number
            char Searchphone[20];
            printf("Enter the Phone Number:");
            scanf(" %[^\n]", Searchphone);
            searchContactbyphone(addressBook, Searchphone);
            break;
        case 3: // search by using email id
            char Searchemail[20];
            printf("Enter the Email ID:");
            scanf(" %[^\n]", Searchemail);
            searchContactbyemail(addressBook, Searchemail);
            break;
        default:
            printf("Invalid !! ");
    }
}

// EDIT CONTACT 
void editContact(AddressBook *addressBook) {
    int ch;
    int contact = 0, index[10];
    do {
        printf("\n---------------------------\nEdit contact :\n---------------------------\n1.Search by Name \n2.Search by Phone Number\n3.Search by Email\n4.Exit \n---------------------------\n");
        printf("Enter Your Choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: // edit using name
                char Searchname[50];
                printf("Enter the Name:");
                scanf(" %[^\n]", Searchname);
                int ret = searchEditContactbyname(addressBook, Searchname, index, &contact);
                if (ret != 0) {
                    if (contact > 1) { // more than 1 found in the same name
                        int ind;
                        printf("Enter Your Contact :");
                        scanf("%d", &ind);
                        Edit_Contact(addressBook, index[ind - 1]);
                    } else {
                        Edit_Contact(addressBook, index[0]);
                    }
                }
                break;
            case 2: // edit using phone number
                char Searchphone[20];
                printf("Enter the Phone Number:");
                scanf(" %[^\n]", Searchphone);
                int ret1 = searchContactbyphone(addressBook, Searchphone);
                if (ret1 != -1) {
                    Edit_Contact(addressBook, ret1);
                }
                break;
            case 3: // edit using email id
                char Searchemail[20];
                printf("Enter the Email ID :");
                scanf(" %[^\n]", Searchemail);
                int ret2 = searchContactbyemail(addressBook, Searchemail);
                if (ret2 != -1) {
                    Edit_Contact(addressBook, ret2);
                }
                break;
            default:
                printf("Invalid !!");
        }
    } while (ch != 4);
}

// DELETE CONTACT 
void deleteContact(AddressBook *addressBook) {
    int ch;
    int contact = 0, index[10];
    printf("---------------------------\nSearch contact Menu:\n---------------------------\n1.Search by Name \n2.Search by Phone Number \n3.Search by Email \n---------------------------\n");
    printf("Enter Your Choice: ");
    scanf("%d", &ch);
    switch (ch) {
        case 1: // delete the contact by using name
            char Searchname[50];
            printf("Enter the Name :");
            scanf(" %[^\n]", Searchname);
            searchEditContactbyname(addressBook, Searchname, index, &contact);
            if (contact > 1) {
                int ind;
                printf("Multiple contacts found. Enter your choice: ");
                scanf("%d", &ind);
                Delete_Contact(addressBook, index[ind - 1]);
            } else if (contact == 1) {
                Delete_Contact(addressBook, index[0]);
            }
            break;
        case 2: // delete the contact by using phone number
            char Searchphone[20];
            printf("Enter the Phone Number:");
            scanf(" %[^\n]", Searchphone);
            int ret = searchContactbyphone(addressBook, Searchphone);
            Delete_Contact(addressBook, ret); 
            break;
        case 3: // delete the contact by using email id
            char Searchemail[20];
            printf("Enter the Email ID:");
            scanf(" %[^\n]", Searchemail);
            int ret1 = searchContactbyemail(addressBook, Searchemail);
            Delete_Contact(addressBook, ret1);
            break;
        default:
            printf("Invalid !!");
    }
}