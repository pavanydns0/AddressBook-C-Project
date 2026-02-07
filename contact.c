#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include<ctype.h>
#include "file.h"
// #include "populate.h"

// function definition for listing contacts
void listContacts(AddressBook *addressBook)
{
    printf("\n============================================================\n");
    printf("                  ADDRESS BOOK : CONTACT LIST               \n");
    printf("============================================================\n");

    // checking whether contacts exist or not
    if (addressBook->contactCount == 0)
    {
        printf("\n  [!] No contacts available.\n");
        printf("============================================================\n");
        return;
    }

    printf("\n------------------------------------------------------------\n");
    printf("%-5s %-20s %-15s %-30s\n",
           "No.", "Name", "Phone Number", "Email Address");
    printf("------------------------------------------------------------\n");

    // listing all available contacts
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-20s %-15s %-30s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("------------------------------------------------------------\n");
    printf(" Total Contacts : %d\n", addressBook->contactCount);
    printf("============================================================\n");
}

//function definition for initializing
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    
    //function call to load contacts from file
     loadContactsFromFile(addressBook);

}

//function definition for saving and exiting!
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// validating name 
int validname(char* name)
{
    //check entered name atleast having 3 characters
    int len = strlen(name);
    if(len<3)
    {
        printf(" Minimum 3 alphabets allowed. ");
        return 0;
    }

    int i = 0;
    while(name[i]!='\0')
    {
        // checking alphabets are present in it or not 
        if(isalpha(name[i]) || name[i] == ' ' || name[i] == '.' )
        {
            i++;
        }
        else
        {
            printf("No digits or symbols allowed.");
            return 0; // Invalid Name!
        }  
    }
    //valid name
    return 1;
    
}

// validating phone number
int validphone(char* phone,AddressBook *addressBook)
{
    int i=0;

    //checking 10 digits or not
    if(strlen(phone)!=10 )
    {
        printf(" Must be 10 digits. ");
        return 0;
    }

    //first digit should be digit from 6 to 9
    if(phone[0]<'6' || phone[0]>'9')
    {
        printf(" Start with 6-9.");
        return 0;
    }

    // invalid phone number
    while(phone[i]!='\0')
    {
        if(!isdigit(phone[i]))
        return 0;
        i++;
    }

    // Check for uniqueness (prevents duplicate phone numbers)
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(phone, addressBook->contacts[i].phone) == 0)
        {
          printf("This number already exists! Please enter another number.\n");
          return 0; // duplicate found
        }
    }

    return 1; // valid and unique
}

//function definition for Validating email 
int validemail(char *email,AddressBook *addressBook)
{
    //length of the string
    int len = strlen(email);

    // First character must be an alphabet 
    if (!isalpha(email[0]))
        return 0;

    //all aphabets are in lower in case only
    int i = 0;
    while (email[i] != '\0')
    {
        if (!( islower(email[i]) || email[i]=='@' || email[i]=='.'))
        {
            printf(" Only lowercase letters allowed ");
            return 0;
        }
        i++;  
    }

    int at = 0 , dot = 0 ;
    while( email[i] )
    {
        if( email[i] == '@')
        {
            at++;
        }
        else if( email[i] =='.')
        {
            dot++;
        }
        i++;
    }
    if( at >1 || dot >1 )
    {
        printf("Exactly one '@' and Exactly one '.' ");
        return 0;
    }
    
    // '@' should not be the first character 
    if (strchr(email, '@') == email)
    {
        printf("ERROR: Email must have at least one character before '@'.\n");
        return 0;
    }
    
    //  Email must contain '@' and end with ".com" 
    if (!strchr(email, '@') || strcmp(email + len - 4, ".com") != 0)
    {
        printf("ERROR: Email must contain '@' and end with '.com'.\n");
        return 0;
    }

    //  At least one character must exist between '@' and ".com" 
    if ((strchr(email, '@') + 1) >= (email + len - 4))
    {
        printf("ERROR: Email must have at least one character after '@'.\n");
        return 0;
    }

    // checking for uniqueness
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcasecmp(email, addressBook->contacts[i].email) == 0)
        {
            printf("This email already exists! Please enter another email.\n");
            return 0; //duplicate found
        }
    }
    //valid email
    return 1; 

}

// function definition for creating contact
void createContact(AddressBook *addressBook)
{
    int valid;
    int attempts = 0;

    printf("\n============================================================\n");
    printf("                  CREATE NEW CONTACT                        \n");
    printf("============================================================\n");

    // checking contact list is full or not
    if (addressBook->contactCount >= 100)
    {
        printf("\n  [!] Address Book is full. Cannot add more contacts.\n");
        printf("============================================================\n");
        return;
    }

    /* -------- Read & Validate Name -------- */
    do
    {
        printf("\nEnter Name   : ");
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);

        // function call for validating name
        valid = validname(addressBook->contacts[addressBook->contactCount].name);
        if (!valid)
        {
            attempts++;
            printf("  [✗] Invalid name. Attempts left: %d\n", 3 - attempts);
        }
    } while (!valid && attempts < 3);   // max 3 attempts

    if (!valid)
    {
        printf("\n  [!] Contact creation cancelled.\n");
        return;
    }

    /* -------- Read & Validate Phone -------- */
    do
    {
        printf("Enter Phone  : ");
        scanf(" %11s", addressBook->contacts[addressBook->contactCount].phone);

        // function call for validating phone
        valid = validphone(
                    addressBook->contacts[addressBook->contactCount].phone,
                    addressBook);

        if (!valid)
        {
            attempts++;
            printf("  [✗] Invalid phone number. Attempts left: %d\n",
                   3 - attempts);
        }

    } while (!valid && attempts < 3);   // max 3 attempts

    if (!valid)
    {
        printf("\n  [!] Contact creation cancelled.\n");
        return;
    }

    /* -------- Read & Validate Email -------- */
    do
    {
        printf("Enter Email  : ");
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].email);

        // function call for validating email
        valid = validemail(
                    addressBook->contacts[addressBook->contactCount].email,
                    addressBook);

        if (!valid)
        {
            attempts++;
            printf("  [✗] Invalid email ID. Attempts left: %d\n",
                   3 - attempts);
        }

    } while (!valid && attempts < 3);   // max 3 attempts

    if (!valid)
    {
        printf("\n  [!] Contact creation cancelled.\n");
        return;
    }

    // increment contact count after successful creation
    addressBook->contactCount++;

    printf("\n  Contact created successfully!\n");
    printf("============================================================\n");
}


// function definition for searching by name
int searchByName(AddressBook *addressBook, char *name)
{
    int index[100];
    int contactfound = 0;

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        // comparing entered name with contact list
        if (strcasecmp(addressBook->contacts[i].name, name) == 0)
        {
            index[contactfound] = i;
            contactfound++;
        }
    }

    // no contacts found
    if (!contactfound)
    {
        return 0;
    }

    if (contactfound > 1)
    {
        printf("\n------------------------------------------------------------\n");
        printf("  Multiple contacts found with the same name\n");
        printf("------------------------------------------------------------\n");
    }

    // display all matching contacts
    for (int i = 0; i < contactfound; i++)
    {
        printf("\n==================== CONTACT FOUND ====================\n");
        printf("  %d.\n", i + 1);
        printf("  Name  : %s\n", addressBook->contacts[index[i]].name);
        printf("  Phone : %s\n", addressBook->contacts[index[i]].phone);
        printf("  Email : %s\n", addressBook->contacts[index[i]].email);
        printf("======================================================\n");
    }

    return 1;
}


// function definition for searching by phone number
int searchByPhone(AddressBook *addressBook, char *phone)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        // comparing phone number with contact list
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            printf("\n==================== CONTACT FOUND ====================\n");
            printf("  Name  : %s\n", addressBook->contacts[i].name);
            printf("  Phone : %s\n", addressBook->contacts[i].phone);
            printf("  Email : %s\n", addressBook->contacts[i].email);
            printf("======================================================\n");
            return 1;
        }
    }
    return 0;
}

// function definition for searching by email
int searchByEmail(AddressBook *addressBook, char *email)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("\n==================== CONTACT FOUND ====================\n");
            printf("  Name  : %s\n", addressBook->contacts[i].name);
            printf("  Phone : %s\n", addressBook->contacts[i].phone);
            printf("  Email : %s\n", addressBook->contacts[i].email);
            printf("======================================================\n");
            return 1;
        }
    }
    return 0;
}

// function definition for searching contact
void searchContact(AddressBook *addressBook)
{
    char option;
    char name[100];
    char phone[11];
    char email[100];
    int found = 0;

    printf("\n============================================================\n");
    printf("                   SEARCH CONTACT MENU                      \n");
    printf("============================================================\n");

    if (addressBook->contactCount == 0)
    {
        printf("\n  [!] No contacts available to search.\n");
        printf("============================================================\n");
        return;
    }

    do
    {
        printf("\nSearch contact by:\n");
        printf("  1. Name\n");
        printf("  2. Phone\n");
        printf("  3. Email\n");
        printf("  4. Exit\n");
        printf("------------------------------------------------------------\n");
        printf("Enter your choice (1-4): ");
        scanf(" %c", &option);

        switch (option)
        {
            case '1':
                printf("\nEnter Name  : ");
                scanf(" %[^\n]", name);
                found = searchByName(addressBook, name);
                break;

            case '2':
                printf("\nEnter Phone : ");
                scanf(" %10s", phone);
                found = searchByPhone(addressBook, phone);
                break;

            case '3':
                printf("\nEnter Email : ");
                scanf(" %[^\n]", email);
                found = searchByEmail(addressBook, email);
                break;

            case '4':
                printf("\n  Exiting search menu.\n");
                printf("============================================================\n");
                return;

            default:
                printf("\n  [✗] Invalid option. Please try again.\n");
                continue;
        }

        if (!found)
        {
            printf("\n  [!] Contact not found.\n");
        }

    } while (option != '4' && found == 0);
}

//prototype for search by Name (Index)
int searchbynameIndex( AddressBook* , char* );
//prototype for search by Phone number (Index)
int searchbyphoneIndex( AddressBook* , char* );
//prototype for search by Email (Index)
int searchbyemailIndex( AddressBook* , char* );

//function definition for editing contact
void editContact(AddressBook *addressBook)
{
    char name[100];
    char phone[11];
    char email[100];
    int index = -1, valid;
    char option,choose;

    printf("\n           EDIT CONTACT MENU         \n");


    if (addressBook->contactCount == 0)
    {
        printf("  No contacts available to edit.\n");
        return;
    }

    //Menu to choose: 
    printf("\nSearch contact by:\n");
    printf("  1. Name\n");
    printf("  2. Phone\n");
    printf("  3. Email\n");
    printf("  4. Exit\n");
    printf("Enter your choice (1-4): ");
    scanf(" %c", &option);

    switch (option)
    {
        case '1':
            printf("\nEnter Name  : ");
            scanf(" %[^\n]", name);
            //function call for search by Name (Index)
            index = searchbynameIndex(addressBook, name);
            break;

        case '2':
            printf("\nEnter Phone : ");
            scanf(" %10s", phone);
            //function call for search by Phone (Index)
            index = searchbyphoneIndex(addressBook, phone);
            break;

        case '3':
            printf("\nEnter Email : ");
            scanf(" %[^\n]", email);
            //function call for search by Email (Index)
            index = searchbyemailIndex(addressBook, email);
            break;
        case '4':
            printf("\n  Edit cancelled.\n");
            return;
        default:
            printf("\n Invalid search option!\n");
            return;
    }

    //contact not found
    if (index == -1)
    {
        printf("\n Contact not found.\n");
        return;
    }

    printf("\n          CONTACT FOUND              \n");
    //if contact found print contact
    printf("\nName  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);
    
    //Menu to choose: 
    printf("\nEdit options:\n");
    printf("  1. Edit All\n");
    printf("  2. Edit Name\n");
    printf("  3. Edit Phone\n");
    printf("  4. Edit Email\n");
    printf("  5. Exit\n");
    printf("Choose an option (1-5): ");
    scanf(" %c", &choose);

    switch (choose)
    {
        case '1':
            do
            {
                printf("Enter New Name : ");
                scanf(" %[^\n]", name);
                //function call for validating Name!
                valid = validname(name);
                if (!valid)
                {
                    printf(" Invalid name. Try again.\n");
                    continue;
                }
                
                printf("Enter New Phone : ");
                scanf(" %10s", phone);
                //function call for validating Phone!
                valid = validphone(phone,addressBook);
                if(!valid)
                {
                     printf(" Invalid phone number. Try again.\n");
                     continue;
                }

                printf("Enter New Email : ");
                scanf(" %[^\n]", email);
                //function call for validating Email!
                valid = validemail(email,addressBook);
                if (!valid)
                {
                    printf(" Invalid email. Try again.\n");
                    continue;
                }
                
            } while (!valid);

            //Editing name , phone ,email by strcpy function
            strcpy(addressBook->contacts[index].name, name);
            strcpy(addressBook->contacts[index].phone, phone);
            strcpy(addressBook->contacts[index].email, email);

            break;

        case '2':
            do
            {
                printf("Enter New Name : ");
                scanf(" %[^\n]", name);
                //function call for validating Name!
                valid = validname(name);
                if (!valid)
                    printf(" Invalid name. Try again.\n");
            } while (!valid);

            //Editing name by strcpy function
            strcpy(addressBook->contacts[index].name, name);
            break;

        case '3':
            do
            {
                printf("Enter New Phone : ");
                scanf(" %10s", phone);
                //function call for validating Phone!
                valid = validphone(phone,addressBook);
                if (!valid)
                    printf(" Invalid phone number. Try again.\n");
            } while (!valid);

            //Editing phone number by strcpy function
            strcpy(addressBook->contacts[index].phone, phone);
            break;

        case '4':
            do
            {
                printf("Enter New Email : ");
                scanf(" %[^\n]", email);
                //function call for validating Email!
                valid = validemail(email,addressBook);
                if (!valid)
                    printf(" Invalid email. Try again.\n");
            } while (!valid);

            //Editing email by strcpy function
            strcpy(addressBook->contacts[index].email, email);
            break;

        case '5':
            printf("\n  Edit cancelled.\n");
            return;

        default:
            printf("\n Invalid edit option.\n");
            return;
    }

    printf("\n Contact updated successfully!\n");
}

//function definition to search a contact by email and return index
int searchbyemailIndex(AddressBook *addressBook, char *email)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(email, addressBook->contacts[i].email) == 0)
        {
            return i;
        }
    }
    return -1;
}

//function definition to search a contact by phone and return index
int searchbyphoneIndex(AddressBook *addressBook, char *phone)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(phone, addressBook->contacts[i].phone) == 0)
        {
            return i;
        }
    }
    return -1;
}


//function definition to search contact by name 
int searchbynameIndex(AddressBook *addressBook, char *name)
{
    int contactfound = 0;
    int index[100];

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(name, addressBook->contacts[i].name) == 0)
        {
            index[contactfound++] = i;
        }
    }

    if (!contactfound)
        return -1;

    if (contactfound == 1)
        return index[0];

    printf("\nMultiple contacts found with the same name:\n");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < contactfound; i++)
    {
        printf("%d.\n", i + 1);
        printf("  Name  : %s\n", addressBook->contacts[index[i]].name);
        printf("  Phone : %s\n", addressBook->contacts[index[i]].phone);
        printf("  Email : %s\n\n", addressBook->contacts[index[i]].email);
    }

    char choice;
    int c = 0;
    printf("Select contact (1-%d): ", contactfound);
    scanf(" %c", &choice);

    do
    {
        if (choice > (contactfound + '0'))
        {
            printf("  [✗] Invalid choice. Enter again: ");
            scanf(" %c", &choice);
            c++;
        }
    } while (choice > (contactfound + '0') && c < 2);

    if (c == 2)
        return -1;

    return index[choice - '1'];
}

//function defintion for deleting contact
void deleteContact(AddressBook *addressBook)
{
    int index = -1;
    char name[100];
    char phone[15];
    char email[100];
    char option;
    char confirm;

    printf("\n============================================================\n");
    printf("                   DELETE CONTACT MENU                      \n");
    printf("============================================================\n");

    // Check if address book is empty
    if (addressBook->contactCount == 0)
    {
        printf("\n  [!] No contacts available to delete.\n");
        printf("============================================================\n");
        return;
    }

    // Menu to choose delete option
    printf("\nDelete contact by:\n");
    printf("  1. Name\n");
    printf("  2. Phone\n");
    printf("  3. Email\n");
    printf("  4. Exit\n");
    printf("------------------------------------------------------------\n");
    printf("Enter your choice (1-4): ");
    scanf(" %c", &option);

    switch (option)
    {
        case '1':
            printf("\nEnter Name  : ");
            scanf(" %[^\n]", name);
            index = searchbynameIndex(addressBook, name);
            break;

        case '2':
            printf("\nEnter Phone : ");
            scanf(" %s", phone);
            index = searchbyphoneIndex(addressBook, phone);
            break;

        case '3':
            printf("\nEnter Email : ");
            scanf(" %[^\n]", email);
            index = searchbyemailIndex(addressBook, email);
            break;

        case '4':
            printf("\n  Delete operation cancelled.\n");
            return;

        default:
            printf("\n  [✗] Invalid option selected!\n");
            return;
    }

    // Contact not found
    if (index == -1)
    {
        printf("\n  [!] Contact not found.\n");
        return;
    }

    printf("\n==================== CONTACT FOUND ====================\n");
    printf("  Name  : %s\n", addressBook->contacts[index].name);
    printf("  Phone : %s\n", addressBook->contacts[index].phone);
    printf("  Email : %s\n", addressBook->contacts[index].email);
    printf("======================================================\n");

    printf("\nConfirm deletion (y/n): ");
    scanf(" %c", &confirm);

    if (confirm == 'y' || confirm == 'Y')
    {
        // Shift contacts to remove selected contact
        for (int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        // Decrease contact count
        addressBook->contactCount--;

        printf("\n  [✓] Contact deleted successfully!\n");
    }
    else
    {
        printf("\n  [!] Deletion cancelled by user.\n");
    }

    printf("============================================================\n");
}
