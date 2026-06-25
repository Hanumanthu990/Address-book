#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
  FILE *fp;
  if((fp=fopen("contacts.csv","w"))==NULL);    //open file in write mode and check for error
  {
    fprintf(stderr,"Error opening file!\n");
  }
  fprintf(fp,"%d\n",addressBook->contactCount);    //write contact count as first line
  for(int i=0;i<addressBook->contactCount;i++)    //write each contact details
  {
    fprintf(fp,"%s,",addressBook->contacts[i].name);  //write name
    fprintf (fp,"%s,",addressBook->contacts[i].phone); //write phone number
    fprintf(fp,"%s\n",addressBook->contacts[i].email);  //write email address
  }
  printf("Contacts saved to file successfully.\n"); 
  fclose(fp); //close file
}

void loadContactsFromFile(AddressBook *addressBook) //load contacts from file
{
    FILE *fp; //open file pointer
   if((fp=fopen("contacts.csv", "r"))==NULL)  //open file in read mode and check for error
    {
        fprintf(stderr,"Error opening file!\n");  
        return; 
    }
    fscanf(fp,"%d\n",&addressBook->contactCount);   //read contact count from first line
    for(int i=0; i<=addressBook->contactCount;i++)   //read each contact details
    {
        fscanf(fp," %[^,],",addressBook->contacts[i].name); //read name
        fscanf (fp,"%[^,],",addressBook->contacts[i].phone); //read phone number
        fscanf(fp,"%[^\n]",addressBook->contacts[i].email); //read email address
    }
    printf("Contacts saved to file successfully.\n");
    fclose(fp); //close file
}
