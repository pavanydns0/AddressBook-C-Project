/* 
   PROJECT DESCRIPTION: 
   
   The Address Book project is a menu-driven C application designed to store and manage contact information efficiently.
   It allows users to create, view, search, edit, and delete contacts, where each contact contains a name, phone number, and email ID.

   The project focuses on structured programming, data validation, and user-friendly interaction.
   It uses structures to store contact details and ensures data integrity by validating inputs and preventing duplicate entries.
   The application also handles error conditions gracefully by limiting invalid attempts and displaying meaningful messages.
   
*/

#include <stdio.h>
#include <stdlib.h>
#include "contact.h"

int main()
{
    char choice;
    AddressBook addressBook;   // structure variable for address book

    initialize(&addressBook);  // initialize address book (load from file)

    do
    {
        printf("\n============================================================\n");
        printf("             ADDRESS BOOK MANAGEMENT SYSTEM                 \n");
        printf("============================================================\n");

        printf("  1. Create Contact\n");
        printf("  2. Search Contact\n");
        printf("  3. Edit Contact\n");
        printf("  4. Delete Contact\n");
        printf("  5. List All Contacts\n");
        printf("  6. Save and Exit\n");

        printf("------------------------------------------------------------\n");
        printf("Enter your choice (1-6): ");
        scanf(" %c", &choice);

        switch (choice)
        {
            case '1':   // create contact
                createContact(&addressBook);
                break;

            case '2':   // search contact
                searchContact(&addressBook);
                break;

            case '3':   // edit contact
                editContact(&addressBook);
                break;

            case '4':   // delete contact
                deleteContact(&addressBook);
                break;

            case '5':   // list all contacts
                listContacts(&addressBook);
                break;

            case '6':   // save & exit
                printf("\n============================================================\n");
                printf(" Saving contacts and exiting application...\n");
                printf("============================================================\n");
                saveContactsToFile(&addressBook);
                break;

            default:
                printf("\n  [✗] Invalid choice. Please select between 1 and 6.\n");
        }

    } while (choice != '6');   // loop until user exits

    return 0;   // program termination
}
