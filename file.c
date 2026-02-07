#include <stdio.h>
#include "file.h"

//function definition for save contacts to file
void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fptr = fopen("contacts.csv","w");
    //checking if file is opened or not!
    if (fptr == NULL)
    {
        printf("File open failed");
        return;
    }

    //printing how many times contacts will counting
    fprintf(fptr,"#%d\n",addressBook->contactCount);

    // printing contacts to file
    for(int i=0 ; i < addressBook->contactCount ; i++)
    {
         fprintf(fptr, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    //closing the file after printing!
    fclose(fptr);
}

// function definition for loading contacts from file
void loadContactsFromFile(AddressBook *addressBook) 
{
    //checking file is opened or not
    FILE *fptr = fopen("contacts.csv","r");

    if (fptr == NULL)
    {
         printf("File open failed");
         return;
    }

    // counting how many contacts (reading)
    fscanf(fptr,"#%d\n",&addressBook->contactCount);

    //reading contacts from the file 
    for(int i=0 ; i < addressBook->contactCount ; i++)
    {
         fscanf(fptr," %99[^,],%10[^,],%99[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    //closing the file
    fclose(fptr);
}
