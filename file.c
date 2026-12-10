#include <stdio.h>
#include "file.h"

//------------------TO SAVE INTO .CSV FILE--------------------//
void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr;
    fptr=fopen("contacts.csv","w");

    if(fptr==NULL)
    {
        printf("Unable to open the file\n");
        return ;
    }
    fprintf(fptr,"Name,Phone,Email\n");

    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",
        addressBook->contacts[i].name,
        addressBook->contacts[i].phone,
        addressBook->contacts[i].email);
    }
    fclose(fptr);

    printf("Contacts are Saved into .CSV File Sucessfully\n");

 //----------------SAVE INTO TXT-FILE-------------------//
    /*
    FILE *fptr;
    fptr=fopen("contacts.txt","w");

    if(fptr==NULL)
    {
        printf("Unable to open the File\n");
        return ;
    }

    fprintf(fptr,"%d\n",addressBook->contactCount);

    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fptr,"%s\n",addressBook->contacts[i].name);
        fprintf(fptr,"%s\n",addressBook->contacts[i].phone);
        fprintf(fptr,"%s\n",addressBook->contacts[i].email);
    }

    fclose(fptr);

    printf("Contacts are Successfully Saved\n");
    */
  
}

//----------------TO LOAD INTO .CSV FILE--------------------//
void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr;
    fptr=fopen("contacts.csv","r");

    if(fptr==NULL)
    {
        printf("NO Such File Present\n");
        return ;
    }
     fscanf(fptr,"%*[^\n]\n");

     while(addressBook->contactCount < MAX_CONTACTS && 
            fscanf(fptr," %49[^,],%19[^,],%49[^\n]", 
        addressBook->contacts[addressBook->contactCount].name, 
        addressBook->contacts[addressBook->contactCount].phone, 
        addressBook->contacts[addressBook->contactCount].email) == 3)
        { 
            addressBook->contactCount++; 
        } 

        fclose(fptr);

    //------------------READ/LOAD FROM TXT-FILE-----------------------//
    /*
    FILE *fptr;
    fptr=fopen("contacts.txt","r");
    if(fptr==NULL)
    {
       printf("No Such file present\n");
       return;
    }

    fscanf(fptr,"%d",&addressBook->contactCount);

    for(int i=0;i<addressBook->contactCount;i++)
    {
       fscanf(fptr, " %50[^\n]",
           addressBook->contacts[i].name);

    fscanf(fptr, " %20[^\n]",
           addressBook->contacts[i].phone);

    fscanf(fptr, " %50[^\n]",
           addressBook->contacts[i].email);

    }

    fclose(fptr);
    */

}
