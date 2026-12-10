#include <stdio.h>
#include<string.h>
#include "contact.h"


int main() 
{
    int choice;
    char input[20];
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
    listContacts(&addressBook);
    
    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Display contact\n");
        printf("3. Searchcontact\n");
        printf("4. Edit contact\n");
        printf("5. Delect contacts\n");
    	printf("6. Save and Exit\n");		
    //  printf("7. Exit");
       printf("Enter your choice: ");
    scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1||input[0]<'1'||input[0]>'6') // checking length and 0 index value 
    {
        printf("Invalid Selection...\n");
        return 1;
    }
    // converting string to int // because in switch string cannot used
    choice=input[0]-'0';
        switch (choice) 
        {

            case 1:
                createContact(&addressBook);
                break;
            case 2:
                listContacts(&addressBook);
                break;
            case 3:
                searchContact(&addressBook);
                break;
            case 4:
                editContact(&addressBook);
                break;
            case 5: 
                deleteContact(&addressBook);
                break;         
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;  
            default:
                printf("Invalid choice. Please try again.\n"); 
        }
    } while (choice != 6);
    
    return 0;
}
