#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"


//----------------------------TO CREAT CONTACT--------------------------//

int isvalid_name(char name[])
{
    int i=0;

    while(name[i]!='\0')
    {
        if(!isalpha(name[i]) && name[i]!=' ')
        {
           return 0;
        }
        
        i++;
    }
    return 1;
}

int isvalid_phone(char phone[])
{
    int length = strlen(phone);

    if (length == 10)
    {
        // First digit must be 6, 7, 8, or 9
        if (phone[0] != '6' && phone[0] != '7' &&
            phone[0] != '8' && phone[0] != '9')
        {
            return 0;
        }

        // Remaining digits must be 0-9
        for (int i = 1; i < length; i++)
        {
            if (phone[i] < '0' || phone[i] > '9')
            {
                return 0;
            }
        }

        return 1;
    }

    return 0;
}

int isvalid_mail(char email[])
{
    int index=-1;
    int i;

    //to find @
    for(int i=0;email[i]!='\0';i++)
    {
        if(email[i]=='@')
        {
            index=i;
            break;
        }
    }
    //@ is missing -> wrong mail
    if(index<=0)
    return 0;
    for(i=0;i<index;i++)
        {
            if(!((email[i]>='a' && email[i]<='z') || (email[i]>='0' && email[i]<='9')))
            {
                return 0;
            }
        }

        //start for domail
       // i=index+1;
       for(i=index+1;email[i]!='\0' && email[i]!='.';i++)
        {
            if(!((email[i]>='a' && email[i]<='z') || (email[i]>='A' && email[i]<='Z')))
            {
            return 0;
            }
        }
        //if domain is empaty
        if(i==index+1)
        return 0;

        //to check for .com at end
        if(email[i]=='.'&& email[i+1]=='c' && email[i+2]=='o' && email[i+3]=='m' && email[i+4]=='\0')
        {
            return 1;
        }
    return 0;
}
//-----Duplicate contctas------//
int isduplicate_name(AddressBook *addressBook, char name[])
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,name)==0)
        {
            return 1;
        }
    }
    return 0;
}
int isduplicate_phone(AddressBook *addressBook, char phone[])
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)

        {
            return 1;
        }
    }
    return 0;
}
int isduplicate_email(AddressBook *addressBook, char email[])
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            return 1;
        }
    }
    return 0;
}

void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount==MAX_CONTACTS)
    {
        printf("THE ADDRESSBOOK IS FILLED");
        return;
    }
    
    int index= addressBook->contactCount;

    read_name:
    printf("Enter the Name:-");
    scanf(" %[^\n]",addressBook->contacts[index].name);

    if(!isvalid_name(addressBook->contacts[index].name))
    {
        printf("Invalid name please nter again");
        goto read_name;
    }
    if(isduplicate_name(addressBook,addressBook->contacts[index].name))
    {
        printf("Name Already exits, So please enter another name\n");
        goto read_name;
    }

    read_phone:
    printf("Enter the Phone Number:-");
    scanf(" %s",addressBook->contacts[index].phone);

    if(!isvalid_phone(addressBook->contacts[index].phone))
    {
        printf("Invalid Phone Number please enter again");
        goto read_phone;
    }
    if(isduplicate_phone(addressBook,addressBook->contacts[index].phone))
    {
        printf("Phone Number  Already exits, So please enter another Phone Number\n");
        goto read_phone;
    }

    read_mail:
    printf("Enter the Mail:-");
    scanf(" %[^\n]",addressBook->contacts[index].email);

    if(!isvalid_mail(addressBook->contacts[index].email))
    {
        printf("Invalid Mail address please enter again");
        goto read_mail;
    }
    if(isduplicate_email(addressBook,addressBook->contacts[index].email))
    {
        printf("Email Already exits, So please enter another Email\n");
        goto read_mail;
    }

    addressBook->contactCount++;

	/* Define the logic to create a Contacts */   

}

//----------------------TO LIST ALL THE CONTCATS IN ADDRESSBOOK---------------//

void listContacts(AddressBook *addressBook) 
{
    if(addressBook->contactCount == 0)
    {
        printf("NO Contacts Exits in AddressBook!");
        return;
    }

    int choice;
    char input[20];
 /* while (scanf(" %d", &choice) != 1 || choice < 1 || choice > 3) {
        // Clear invalid input
        while (getchar() != '\n');  
        printf("Invalid input! Please enter 1, 2, or 3: ");
    }*/

    do
    {
        printf("Select opption In which to display/list:-\n");
        printf("1.In User Entered Order\n2.Sort By Name\n3.Sort By Contact\n4.Sort By Email\n");
        printf("Enter your choice: ");
        scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1||input[0]<'1'||input[0]>'3') // checking length and 0 index value 
    {
        printf("Invalid Selection...\n");
        return ;
    }
    // converting string to int // because in switch string cannot used
    choice=input[0]-'0';
    
        switch(choice)
        {
            case 1:

                printf("Displaying User Entered way\n");

                break;
            

            case 2:

                printf("Sorting By Name\n");

                for(int i = 0; i < addressBook->contactCount - 1; i++)
                {
                    for(int j = 0; j < addressBook->contactCount - 1 - i; j++)
                    {
                        if(strcmp(addressBook->contacts[j].name,
                                  addressBook->contacts[j + 1].name) > 0)
                        {
                            Contact temp = addressBook->contacts[j];

                            addressBook->contacts[j] =
                            addressBook->contacts[j + 1];

                            addressBook->contacts[j + 1] = temp;
                        }
                    }
                }

                break;


            case 3:

                printf("Sorting By Contact\n");

                for(int i = 0; i < addressBook->contactCount - 1; i++)
                {
                    for(int j = 0; j < addressBook->contactCount - 1 - i; j++)
                    {
                        if(strcmp(addressBook->contacts[j].phone,
                                  addressBook->contacts[j + 1].phone) > 0)
                        {
                            Contact temp = addressBook->contacts[j];

                            addressBook->contacts[j] =
                            addressBook->contacts[j + 1];

                            addressBook->contacts[j + 1] = temp;
                        }
                    }
                }

                break;


            case 4:

                printf("Sorting By Email\n");

                for(int i = 0; i < addressBook->contactCount - 1; i++)
                {
                    for(int j = 0; j < addressBook->contactCount - 1 - i; j++)
                    {
                        if(strcmp(addressBook->contacts[j].email,
                                  addressBook->contacts[j + 1].email) > 0)
                        {
                            Contact temp = addressBook->contacts[j];

                            addressBook->contacts[j] =
                            addressBook->contacts[j + 1];

                            addressBook->contacts[j + 1] = temp;
                        }
                    }
                }

                break;


            default:

                printf("Invalid choice! Please enter again.\n");

                break;
        }


        if(choice >= 1 && choice <= 4)
        {
            printf("\nsl.No\tName\tPhone\tEmail\n");

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                printf("%d\t%s\t%s\t%s\n",
                       i + 1,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }
        }

    } while(choice < 1 || choice > 4);
}

//----------------------TO SEARCH FOR A CONTACT----------------------------//

int searchby_name(AddressBook *addressBook)
    {
        char search_name[50];
        printf("Enter the name to search:\n");
        scanf(" %[^\n]",search_name);

        for(int i=0;i<addressBook->contactCount;i++)
        {
                if(strstr(addressBook->contacts[i].name,search_name)!=NULL)
            {
                return i;
            }
        }
        return -1;
    }

int searchby_phone(AddressBook *addressBook)
    {
         char search_phone[50];
        printf("Enter the phone to search:\n");
        scanf(" %[^\n]",search_phone);

        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strstr(addressBook->contacts[i].phone,search_phone)!=NULL)
            {
                return i;
            }
        }

        return -1;
    }

int searchby_email(AddressBook *addressBook)
{
    char search_email[50];
    printf("Enter the mail to search:\n");
    scanf(" %[^\n]",search_email);
    
    for(int i=0;i<addressBook->contactCount;i++)
    {
      if(strstr(addressBook->contacts[i].email,search_email)!=NULL)
      {
        return i;
      }
   }
   return -1;


}


void searchContact(AddressBook *addressBook) 
{
    if(addressBook->contactCount==0)
    {
        printf("NO Countacts Exits In Address-Book\n");
        return;
    }

    int choice;
    int index;
    char input[20];
    search:
    {
    do{
    printf("1.Search by Name\n2.Search by Contanct\n3.Search by Mail\n");
    printf("Enter your choice: ");
    scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1||input[0]<'1'||input[0]>'3') // checking length and 0 index value 
    {
        printf("Invalid Selection...\n");
        return ;
    }
    // converting string to int // because in switch string cannot used
    choice=input[0]-'0';
    switch(choice)
    {
        case 1: index = searchby_name(addressBook);
                break;

        case 2: index= searchby_phone(addressBook);
                break;

        case 3: index = searchby_email(addressBook);
                break;
        default :
                printf("Enter a valid Search option\n");
                goto search;

    }

    if(index==-1)
    printf("Contact is Not Found\n");
    else
    {
        printf("Countact found\n");

        printf("Name\t:%s\nphone\t:%s\nmail\t:%s\n",
            addressBook->contacts[index].name,
            addressBook->contacts[index].phone,
            addressBook->contacts[index].email);
    }

    }  while(choice<1 || choice >3);
    }

    /* Define the logic for search */
} 

//-------------------------TO EDIT A CONTACT--------------------------//

int isduplicateedit_name(AddressBook *addressBook,char name[],int current_index)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(i==current_index)
        {
            continue;
        }

        if(strcmp(addressBook->contacts[i].name,name)==0)
        {
            return 1;
        }
    }
    return 0;
}

int isduplicateedit_phone(AddressBook *addressBook,char phone[],int current_index)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(i==current_index)
        {
            continue;
        }

        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            return 1;
        }
    }
    return 0;
}

int isduplicateedit_email(AddressBook *addressBook,char email[],int current_index)

{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(i==current_index)
        {
            continue;
        }

        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            return 1;
        }
    }
    return 0;
}

void editContact(AddressBook *addressBook)
{
    if(addressBook->contactCount == 0)
    {
        printf("NO Contacts Found in AddressBook!\n");
        return;
    }

    int search_choice;
    int index;
    char input[20];
 
    search:
    {
    do
    {
        printf("Search For Contact:\n");
        printf("1.Search By Name\n2.Search By Phone\n3.Search By Email\n");
         printf("Enter your choice: ");
    scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1||input[0]<'1'||input[0]>'3') // checking length and 0 index value 
    {
        printf("Invalid Selection...\n");
        return ;
    }
    // converting string to int // because in switch string cannot used
    search_choice=input[0]-'0';
        switch(search_choice)
        {
            case 1 :
                index = searchby_name(addressBook);
                break;

            case 2 :
                index = searchby_phone(addressBook);
                break;

            case 3 :
                index = searchby_email(addressBook);
                break;

            default :
                printf("Enter a Valid Search!\n");
                goto search;
        }

    }while(search_choice < 1 || search_choice > 3);
}


    if(index == -1)
    {
        printf("Contact Not Found!\n");
        return;
    }
    else
    {
        printf("Contact Found\n");

        printf("Name:\t%s\nPhone:\t%s\nEmail:\t%s\n",
               addressBook->contacts[index].name,
               addressBook->contacts[index].phone,
               addressBook->contacts[index].email);
    }


//------------------ACTUAL EDIT----------------------//


    int edit_choice;

    do
    {
        printf("Select Edit Option :- What to Edit ?\n");
        printf("1.Edit Name\n2.Edit Phone\n3.Edit Email\n4.Edit All Detailes\n");
        printf("Enter your choice: ");
        scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1||input[0]<'1'||input[0]>'3') // checking length and 0 index value 
    {
        printf("Invalid Selection...\n");
        return ;
    }
    // converting string to int // because in switch string cannot used
    edit_choice=input[0]-'0';
        Edit:
        {
        switch(edit_choice)
        {
            case 1 :
            {
                char new_name[50];

                read_name:

                printf("Enter The New Name:\n");
                scanf(" %[^\n]",new_name);

                if(!isvalid_name(new_name))
                {
                    printf("Invalid Name , So Enter again\n");
                    goto read_name;
                }

                if(isduplicateedit_name(addressBook,new_name,index))
                {
                    printf("Name already exists, So please Enter another name\n");
                    goto read_name;
                }

                strcpy(addressBook->contacts[index].name,new_name);

                printf("Contact Name Updated Successfully\n");

                break;
            }


            case 2 :
            {
                char new_phone[20];

                read_phone:

                printf("Enter the new Phone Number:\n");
                scanf("%s",new_phone);

                if(!isvalid_phone(new_phone))
                {
                    printf("Invalid Phone Number. Enter again.\n");
                    goto read_phone;
                }

                if(isduplicateedit_phone(addressBook,new_phone,index))
                {
                    printf("Phone Number already exists. Enter another number.\n");
                    goto read_phone;
                }

                strcpy(addressBook->contacts[index].phone,new_phone);

                printf("Contact Phone Updated Successfully\n");

                break;
            }


            case 3 :
            {
                char new_email[50];

                read_email:

                printf("Enter the new Email: ");
                scanf(" %[^\n]",new_email);

                if(!isvalid_mail(new_email))
                {
                    printf("Invalid Email Address. Enter again.\n");
                    goto read_email;
                }

                if(isduplicateedit_email(addressBook,new_email,index))
                {
                    printf("Email already exists. Enter another email.\n");
                    goto read_email;
                }

                strcpy(addressBook->contacts[index].email,new_email);

                printf("Contact Email Updated Successfully\n");

                break;
            }


            case 4 :
            {
                char new_name[50];
                char new_phone[20];
                char new_email[50];


                read_all_name:

                printf("Enter The New Name:\n");
                scanf(" %[^\n]",new_name);

                if(!isvalid_name(new_name))
                {
                    printf("Invalid Name , So Enter again\n");
                    goto read_all_name;
                }

                if(isduplicateedit_name(addressBook,new_name,index))
                {
                    printf("Name already exists, So please Enter another name\n");
                    goto read_all_name;
                }


                read_all_phone:

                printf("Enter the new Phone Number:\n");
                scanf("%s",new_phone);

                if(!isvalid_phone(new_phone))
                {
                    printf("Invalid Phone Number. Enter again.\n");
                    goto read_all_phone;
                }

                if(isduplicateedit_phone(addressBook,new_phone,index))
                {
                    printf("Phone Number already exists. Enter another number.\n");
                    goto read_all_phone;
                }


                read_all_email:

                printf("Enter the new Email: ");
                scanf(" %[^\n]",new_email);

                if(!isvalid_mail(new_email))
                {
                    printf("Invalid Email Address. Enter again.\n");
                    goto read_all_email;
                }

                if(isduplicateedit_email(addressBook,new_email,index))
                {
                    printf("Email already exists. Enter another email.\n");
                    goto read_all_email;
                }


                strcpy(addressBook->contacts[index].name,new_name);

                strcpy(addressBook->contacts[index].phone,new_phone);

                strcpy(addressBook->contacts[index].email,new_email);

                printf("COntact is Updated Successfully\n");

                break;
            }


            default :

                printf("Enter a Valid Edit Option!\n");
                goto Edit;
        }
    }

    }while(edit_choice < 1 || edit_choice > 4);

    /* Define the logic for Editcontact */
}

//--------------------TO DELECT A CONTACT------------------------------//

void deleteContact(AddressBook *addressBook)
{
    if(addressBook->contactCount==0)
    {
        printf("Contact Not Found");
        return;
    }
    int search_choice;
    int index;
    char input[20];

    do
    {
    printf("Enter Search option:-\n");
    printf("1.Search By Name\n2.Search By Phone\n3.Search By Email\n");
    printf("Enter your choice: ");
    scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1||input[0]<'1'||input[0]>'3') // checking length and 0 index value 
    {
        printf("Invalid Selection...\n");
        return ;
    }
    // converting string to int // because in switch string cannot used
    search_choice=input[0]-'0';
    switch(search_choice)
    {
        case 1: index = searchby_name(addressBook);
                break;
        case 2: index = searchby_phone(addressBook);
                break;
        case 3: index = searchby_email(addressBook);
                break;
        default :
                printf("Enter a valid search option");
    }
   }while(search_choice<1 || search_choice>3);

  if(index==-1)
  {
  printf("Contact not Found!\n");
  return;
  }
  else 
  {
    printf("Contact Found\n");
    printf("Name:\t%s\nPhone:\t%s\nEmail:\t%s\n",
    addressBook->contacts[index].name,addressBook->contacts[index].phone,
    addressBook->contacts[index].email);

  }
  //---------Actual delection of Cantact(by left shifting)--------//
  int conform_delect;


  do{
    printf("Do you Really want to delect this Contact?\n");
    printf("1.Yes\n2.No\n");
   printf("Enter your choice: ");
    scanf(" %19[^\n]", input);
    // reading the input in string, if we need in int form and given any strings then it run infinity loop
    if(strlen(input)!=1||input[0]<'1'||input[0]>'3') // checking length and 0 index value 
    {
        printf("Invalid Selection...\n");
        return ;
    }
    // converting string to int // because in switch string cannot used
    conform_delect=input[0]-'0';
    switch(conform_delect)
    {
        case 1: for(int i=index;i<addressBook->contactCount-1;i++)
                {
                    addressBook->contacts[i]=addressBook->contacts[i+1];
                }
                addressBook->contactCount--;
                printf("The Contact hab been Delected Sucessfully\n");
                break;
        case 2 :
               printf("contact deletion has been canceled\n");
               break;
               return;
        default :
        printf("Enter a valid choice Yes?/No");
    }
  }while(conform_delect<1 || conform_delect>2);


	// Define the logic for deletecontact 
}

//-----------TO SAVE CONTACTS TO ROM MEMORY(SAVE & EXIT)-------------//

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//-----------TO INITIALIZE THE CONTACTS-------------------//

void initialize(AddressBook *addressBook)

 {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook); // to load contacts from file

    
    // Load contacts from file during initialization (After files)
}
