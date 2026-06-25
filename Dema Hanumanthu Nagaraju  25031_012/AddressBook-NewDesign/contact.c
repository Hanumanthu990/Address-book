#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include "validate.h"
void listContacts(AddressBook *addressBook)//, int sortCriteria) 
{
    getchar();   //clear input buffer
    printf("\n");
    printf(".................................................................................................\n");
    printf(" %-4s| %-26s  %-21s  %-24s \n"," S.No","  MEMBER NAME","MEMBER PHONENUMBER","MEMBER EMAIL ADDRESS");
    printf(".................................................................................................\n");
for(int i=0;i<addressBook->contactCount;i++)  //iterate through all contacts
    {
        printf("%4d .",i+1);  
        printf("|%-25s | ",addressBook->contacts[i].name);  //print name
        printf(" %-14s | ",addressBook->contacts[i].phone);  //print phone number
        printf(" %-25s |",addressBook->contacts[i].email);    //print email address
        printf("\n");
    }
    printf(".................................................................................................\n");
    // Sort contacts based on the chosen criteria
}
void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;   // Initialize contact count to zero
   // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);    // Load contacts from file
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    char name[40];
    char phone[15];
    char mail[40];
  int r;
  getchar();
    do //repeat until valid name is entered
    {
        //enter name
        printf("Enter your name: ");
        scanf("%[^\n]",name);    //read string with spaces
        getchar();
        //validate name
        r= validate_name(name);
    } while (r==0);   //keep repeating until valid name
    int r_phone;
    do  //repeat until valid phone number is entered
    {
        //enter phone number
        printf("Enter your Phone Number: ");
        scanf("%10[^\n]",phone);
        getchar();
        //validate phone number
        r_phone=validate_phone(phone);
        for(int i=0;i<addressBook->contactCount;i++)  //check for duplicate phone number
        {
            if(strcmp(phone,addressBook->contacts[i].phone)==0)
            {
                
                printf("\033[0;31m%sERROR: This Phone Number Already Exists in AddressBook\033[0m\n",phone);
                r_phone=0;   //invalidate if duplicate found
            }
        }
    } while (r_phone==0);  //repeat if invalid or duplicate phone number
    int r_mail;
    do  //repeat until valid email address is entered
    {
            //enter email address
        printf("Enter your Email Address: ");
         scanf("%[^\n]",mail);
         getchar();
         r_mail=validate_mail(mail);//make validation
         for(int i=0;i<addressBook->contactCount;i++)
         {
            if(strcmp(mail,addressBook->contacts[i].email)==0)
            {
                printf("\033[0;31m%s ERROR: This Email Address Already Exists in AddressBook\033[0m\n",mail);
                r_mail=0;  //invalidate if duplicate found
            }
         }
    } while (r_mail==0); //repeat if invalid or duplicate email address
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);  //copy name to contact
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);  //copy phone number to contact
    strcpy(addressBook->contacts[addressBook->contactCount].email,mail);   //copy email address to contact
    addressBook->contactCount++;   //increment contact count
    printf("\n");
    printf("\33[32mSUCCESS: Contact Created Successfully!\33[0m\n");
	/* Define the logic to create a Contacts */
}
void searchContact(AddressBook *addressBook) 
{
     int choice;
     //repeat until user exits to main menu
    do
    {
        printf("\n");
        printf("Search Contact By:\n");
        printf("\n");
        printf("1. Name\n2. Phone Number\n3. Email Address\n4. exit to main menu\n");
        printf("Search by[Enter Your Choice]:");
        scanf("%d",&choice);
        getchar();  //clear input buffer
        printf("\n");
        printf("\n");
        if(choice==4)   //exit to main menu
        {
            printf("Exiting to AddressBook Main Menu\n");
            printf("\n");
            return;
        }
        switch (choice)
        {
         case 1:           //search by name
            char val_name[30];
            int rtn_n;
            // valid name is entered
            do
            {
                printf("Enter Name to be searched:");
                scanf("%[^\n]",val_name);
                getchar();
                rtn_n=validate_name(val_name);
                if(rtn_n==1)   //if valid name
                {   int count=1;
                    for(int i=0;i<addressBook->contactCount;i++)   //iterate through all contacts
                    {
                        if(strcmp(val_name,addressBook->contacts[i].name)==0)   //compare input name with contact name
                        {
                            if(count==1)   //first match found
                            {
                                printf("\n");
                                printf("\33[32mAvailable Contacts using %s Name\33[0m\n",val_name);
                                printf("\n"); 
                            }
                            printf("%s |",addressBook->contacts[i].name);
                            printf("%s |",addressBook->contacts[i].phone);
                            printf("%s",addressBook->contacts[i].email);
                            printf("\n");
                            count=0;
                        }
                    }
                    if(count==1)   //no match found
                    {
                        printf("\033[0;31mERROR: Contact Not Found\033[0m\n");
                        break;
                    }
                }    
            }while(rtn_n==0);    //repeat if invalid name
            break;
            //enter phone number to be searched
         case 2:    
            char val_phone[15];
            int rtn_p;
            do
            {
                printf("Enter Phone Number to be searched:");
                scanf("%10[^\n]",val_phone);
                getchar();
                rtn_p=validate_phone(val_phone);  //validate phone number
                if(rtn_p==1)    //if valid phone number
                {   int count=1;
                    for(int i=0;i<addressBook->contactCount;i++)   //iterate through all contacts
                    {
                        if(strcmp(val_phone,addressBook->contacts[i].phone)==0)    //compare input phone number with contact phone number
                        {   
                            printf("\n\33[32mContact Found\33[0m\n");
                            printf("%s |",addressBook->contacts[i].name);
                            printf("%s |",addressBook->contacts[i].phone);
                            printf("%s",addressBook->contacts[i].email);
                            printf("\n");
                            count--;
                        }
                    }
                    if(count==1)    //no match found
                    {
                        printf("\033[0;31mERROR: Contact Not Found\033[0m\n");
                        break;
                    }
                }    
            }while(rtn_p==0);
            break;
         case 3:   //search by email address
            char val_mail[50];
            int rtn_m;
            do
            {
                printf("Enter Email to be searched:");
                scanf("%[^\n]",val_mail);
                getchar();
                rtn_m=validate_mail(val_mail);     //validate email address  
                if(rtn_m==1)       //if valid email address                       
                {  
                     int count=1;
                    for(int i=0;i<addressBook->contactCount;i++)    
                    {
                        if(strcmp(val_mail,addressBook->contacts[i].email)==0)   
                        {   
                            printf("\n\33[32mContact Found\33[0m\n");
                        
                            printf("%s |",addressBook->contacts[i].name);
                            printf("%s |",addressBook->contacts[i].phone);
                            printf("%s",addressBook->contacts[i].email);
                            printf("\n");
                            count--;
                        }
                    }
                    if(count==1)   //no match found
                    {
                        printf("\033[0;31mERROR: Contact Not Found\033[0m\n");
                        break;
                    }
                }    
            } while(rtn_m==0);
            break; 
           default:
            printf("\033[0;31mERROR: Invalid Choice\033[0m\n");
            break;
        }
    }while(choice!=4);

    /* Define the logic for search */
}

void editContact(AddressBook *addressBook)
{
    int ed_choice;
    do  //repeat until user exits to main menu
    {
        printf("\n");
        printf("Edit Contact By:\n");
        printf("................................................................\n");
        printf("1. Name\n2. Phone Number\n3. Email Address\n4. exit to main menu\n");
        printf("Edit by[Enter Your Choice]:");
        scanf("%d",&ed_choice);
        getchar();
        printf("\n");
       
            switch(ed_choice)    //switch case for edit choice
            {
                case 1:    //edit by name
                    char ed_name[30];
                    int ed_r_name;
                    do
                    {
                        printf("Enter Name to Edit: ");
                        scanf("%[^\n]",ed_name);
                        getchar();        //clear buffer
                        ed_r_name=validate_name(ed_name);  //validate name
                        if(ed_r_name)  //if valid name
                        {
                            int ed_count=0;
                            int e;  
                            int ed_arr[50];
                            //printf("Available Contacts using %s Name\n",e_name);
                            for(e=0;e<addressBook->contactCount;e++)  //iterate through all contacts
                            {
                                if(strcmp(ed_name,addressBook->contacts[e].name)==0)    //compare input name with contact name
                                {   
                                    if(ed_count==0)   //first match found
                                    {
                                        printf("\n");
                                        printf("Available Contacts using %s Name\n",ed_name);
                                        printf("\n"); 
                                    }
                                    printf("%d .",e+1);
                                    printf("%s |",addressBook->contacts[e].name);
                                    printf(" %s |",addressBook->contacts[e].phone);
                                    printf(" %s",addressBook->contacts[e].email);
                                    ed_count++;
                                    ed_arr[ed_count-1]=e;
                                    printf("\n");
                                }
                            } 
                         //   if(ed_count>0) 
                            {
                                printf("Please specify Index of Contact to edit.\n");
                                int index;
                                printf("Enter Index:");
                                scanf("%d",&index);
                                getchar();
                                for(int i=0;i<ed_count;i++)
                                {
                                    if(index-1==ed_arr[i])
                                    {
                                        break;
                                    }
                                    else
                                    {
                                        index=-1;
                                    }
                                }
                                if(index<0 || index>addressBook->contactCount)   //invalid index
                                {
                                    printf("\033[0;31mERROR: Invalid Index Selected\033[0m\n");
                                    break;
                                }
                                char n_ename[40];
                                printf("Enter New Name for Contact %s: ",ed_name);
                                scanf("%[^\n]",n_ename);
                                getchar();
                                int n_rtn_name=validate_name(n_ename);
                                if(n_rtn_name==1)  //if new name valid
                                {
                                    strcpy(addressBook->contacts[index-1].name,n_ename);  //update name
                        
                                    printf("\33[32mContact Updated Successfully! from %s to %s \33[0m\n",ed_name,n_ename);
                                    break;
                                }
                                else
                                {
                                    printf("\033[0;31mEDIT ABORTED.\033[0m\n");
                                  
                                    break;
                                }    
                                
                               
                            }
                            if(ed_count==0)  //no contact found for edit
                            {
                                printf("\033[0;31mERROR: Contact Not Found to Edit\033[0m\n");
                                break;
                            }
                        }
                    } while (ed_r_name==0);   //repeat if invalid name
                    break;
                case 2:    //edit by phone number
                char ed_phone[15];
                int ed_r_phone;
                    do
                    {
                        printf("Enter PhoneNumber to Edit: ");
                        scanf("%10[^\n]",ed_phone);
                        getchar();
                        ed_r_phone=validate_phone(ed_phone);
                        if(ed_r_phone)
                        {
                            
                            int temp=-1;
                            for(int i=0;i<addressBook->contactCount;i++)
                            {
                                if(strcmp(ed_phone,addressBook->contacts[i].phone)==0)
                                {  
                                    printf("\n");
                                    printf("\33[32mAvailable Contact using %s PhoneNumber\33[0m\n",ed_phone);
                                    printf("\n"); 
                                    printf("%d .",i+1);
                                    printf("%s |",addressBook->contacts[i].name);
                                    printf(" %s |",addressBook->contacts[i].phone);
                                    printf(" %s",addressBook->contacts[i].email);
                                    printf("\n");
                                    temp=i;
                                  
                                }
                                
                            }  
                            if(temp<0)   //phone not found
                            {
                                printf("\033[0;31mERROR: Contact Not Found to Edit\033[0m\n");
                                break;
                            }
                            if(temp>=0)   //found contact to edit
                            {
                                char n_ephone[15];
                                printf("Enter New PhoneNumber for Contact %s: ",ed_phone);
                                scanf("%10[^\n]",n_ephone);
                                getchar();
                                int n_r_phone=validate_phone(n_ephone);
                                for(int i=0;i<addressBook->contactCount;i++)
                                {
                                    if(strcmp(n_ephone,addressBook->contacts[i].phone)==0)
                                    {
                                        printf("\033[0;31m%s ERROR: This PhoneNumber Already Exists in AddressBook\033[0m\n",n_ephone);   
                                        n_r_phone=0;  //duplicate found
                                    }
                                }
                                if(n_r_phone==1)   //valid and unique new phone
                                {
                                    strcpy(addressBook->contacts[temp].phone,n_ephone);    //update phone
                                   
                                    printf("\33[32mContact Updated Successfully! from %s to %s \33[0m\n",ed_phone,n_ephone);
                                    break;
                                }
                                else
                                {
                                    printf("\033[0;31mEDIT ABORTED.\033[0m\n");
                                  
                                    break;
                                }    
                          
                            }

                        }
                    } while (ed_r_phone==0);   //repeat if invalid phone
                    break;
                case 3:    //edit by email
                char ed_mail[30];
                int ed_r_mail;
                do
                {
                    printf("Enter Email to Edit:");
                    scanf("%[^\n]",ed_mail);
                    getchar();
                    int ed_r_mail=validate_mail(ed_mail);

                    if(ed_r_mail)
                    {
                        int flag=0;
                        int temp=0;
                        for(int i=0;i<addressBook->contactCount;i++)
                        {
                            if(strcmp(ed_mail,addressBook->contacts[i].email)==0)
                            {
                                printf("%s",addressBook->contacts[i].name);
                                printf("%s",addressBook->contacts[i].phone);
                                printf("%s",addressBook->contacts[i].email);
                                printf("\n");
                                flag=1;
                                temp=i;
                            } 
                        }
                        if(flag==0)   //email not found
                        {
                        printf("\033[0;31mERROR: Contact Not Found to Edit\033[0m\n");
                        break;
                        }
                        if(flag)
                        {
                            char n_email[30];
                            printf("Enter New Email for Contact %s: ",ed_mail);
                            scanf("%[^\n]",n_email);
                            getchar();
                            int n_r_mail=validate_mail(n_email);
                            for(int i=0;i<addressBook->contactCount;i++)
                            {
                                if(strcmp(n_email,addressBook->contacts[i].email)==0)
                                {
                                    printf("\033[0;31m%s ERROR: This Email Already Exists in AddressBook\033[0m\n",n_email);   
                                    n_r_mail=0;
                                }
                            }
                            if(n_r_mail==1)   //valid and unique email
                            {
                                strcpy(addressBook->contacts[temp].email,n_email);
                              
                                printf("\33[32mContact Updated Successfully! from %s to %s\33[0m] \n",ed_mail,n_email);
                                break;
                            }
                            else
                            {
                                printf("\033[0;31mEDIT ABORTED.\033[0m\n");
                               
                                break;
                            }    
                            
                           
                        }
                    }    
                
                } while(ed_r_mail==0);
                    break;
                case 4:  //exit edit menu
                    printf("Exiting to AddressBook Main Menu\n");
                    printf("\n");
                    return;            
            }
    }while (ed_choice!=4);
}
void deleteContact(AddressBook *addressBook)
{
    char dt_name[30];
    char dt_phone[15];
    char dt_mail[30];
    int dt_choice;
    do
    {
        printf(".......................................................\n");
        printf("Delete Contact By:\n");
        printf("........................................................\n");
        printf("1.Name\n2.PhoneNumber\n3.Email Address\n4.Exit To Main Menu\n");
        printf("Enter YOur Choice: ");
        scanf("%d",&dt_choice);
        getchar();
        switch(dt_choice)
        {
            case 1:   //delete by name
            int rtn_dt_name;
            do
            {
                printf("Enter Name of the Contact to  Delete: \n");
                scanf("%[^\n]",dt_name);
                getchar();
                rtn_dt_name=validate_name(dt_name);
                if(rtn_dt_name)
                {
                    int dt_count=0;
                    for(int i=0;i<addressBook->contactCount;i++)
                    {  
                        if(strcmp(dt_name,addressBook->contacts[i].name)==0)
                        {
                            if(dt_count==0)
                            {
                                printf(".......................................................\n");
                                printf("\33[32mAvailable Contacts using %s Name\33[0m\n",dt_name);
                                printf("........................................................\n"); 
                            }
                            dt_count++;
                           
                            printf("%s |",addressBook->contacts[i].name);
                            printf("%s |",addressBook->contacts[i].phone);
                            printf("%s",addressBook->contacts[i].email);
                            printf("..............................................................\n");
                        }
                    }
                    if(dt_count==0)
                    {
                        printf("\033[0;31mERROR: Contact Not Found to Delete\033[0m\n");
                        break;
                    }
                    else if(dt_count==1)
                    {
                        //only one contact with this name, delete directly
                        for(int i=0;i<addressBook->contactCount;i++)
                        {
                            if(strcmp(dt_name,addressBook->contacts[i].name)==0)
                            {
                                for(int j=i;j<addressBook->contactCount-1;j++)
                                {
                                    addressBook->contacts[j]=addressBook->contacts[j+1];
                                }
                                addressBook->contactCount--;
                                printf("...................................................\n");
                                printf("\33[33m Deleting Contact from AddressBook\33[0m\n");
                            
                                printf("\033[32m SUCCESS: Contact Deleted Successfully!\033[0m\n");
                                
                                break;
                            
                            }
                        }
                    }
                    if(dt_count>1)   //multiple contacts with same  name
                    {
                     char temp_dt_phone_mail[30];
                                printf("Multiple Contacts Found with same Name, Please enter your PhoneNumber/Email of %s\n",dt_name);
                                scanf("%29[^\n]",temp_dt_phone_mail);
                                getchar();
                                int found=0;
                                int index;
                                for(int i=0;i<addressBook->contactCount;i++)
                                {
                                   
                                    if(strcmp(temp_dt_phone_mail,addressBook->contacts[i].phone)==0)
                                    {
                                        index=i;
                                        found=1;
                                        for(int j=index;j<addressBook->contactCount-1;j++)
                                        {
                                            addressBook->contacts[j]=addressBook->contacts[j+1];
                                        }
                                        printf("..................................................\n");
                                        printf("\33[33m Deleting Contact from AddressBook\33[0m\n");
                                       // sleep(2);
                                        printf("\033[32m SUCCESS: Contact Deleted Successfully!\033[0m\n");
                                        addressBook->contactCount--;
                                        break;
                                    }
                                    else if(strcmp(temp_dt_phone_mail,addressBook->contacts[i].email)==0)
                                    {
                                        index=i;
                                        found=1;
                                        for(int j=index;j<addressBook->contactCount-1;j++)
                                        {
                                            addressBook->contacts[j]=addressBook->contacts[j+1];
                                        }
                                        printf("........................................................\n");
                                        printf("\33[33m Deleting Contact from AddressBook\33[0m\n");
                                      
                                        printf("\033[32m SUCCESS: Contact Deleted Successfully!\033[0m\n");
                                        addressBook->contactCount--;
                                        break;
                                    }
                    
                                }
                                if(found==0)
                                {
                                    printf("\033[0;31mERROR: Contact Not Found to Edit\033[0m\n");
                                    break;
                                }
                    }            
                }
            } while (rtn_dt_name==0);
            break;
            case 2:   //delete by phone number
                int rtn_dt_phone;
                do
                {
                    printf("Enter PhoneNumber of the Contact to  Delete: \n");
                    scanf("%[^\n]",dt_phone);
                    getchar();
                    rtn_dt_phone=validate_phone(dt_phone);
                    if(rtn_dt_phone)
                    {
                        for(int i=0;i<addressBook->contactCount;i++)
                        {
                            if(strcmp(dt_phone,addressBook->contacts[i].phone)==0)
                            {
                                printf("\n");
                                printf("\33[32mAvailable Contact using %s PhoneNumber\33[0m\n",dt_phone);
                                printf("\n"); 
                                printf("%d .",i+1);
                                printf("%s |",addressBook->contacts[i].name);
                                printf("%s |",addressBook->contacts[i].phone);
                                printf("%s",addressBook->contacts[i].email);
                                printf("...........................................................\n");
                                for(int j=i;j<addressBook->contactCount-1;j++)   //shift contact up
                                {
                                    addressBook->contacts[j]=addressBook->contacts[j+1];
                                }
                                addressBook->contactCount--;
                                printf("...........................................................\n");
                                printf("\33[33m Deleting Contact from AddressBook\33[0m\n");
                               // sleep(2);
                                printf("\033[32m SUCCESS: Contact Deleted Successfully!\033[0m\n");
                                //printf("\n");
                            
                            }
                        }
                    }
                } while (rtn_dt_phone==0);
            break;
            case 3:    //delete by email
                int rtn_dt_mail;
                do
                {
                    printf("Enter EmailAddress of the Contact to  Delete: \n");
                    scanf("%[^\n]",dt_mail);
                    getchar();
                    rtn_dt_mail=validate_mail(dt_mail);
                    if(rtn_dt_mail)
                    {
                        int dt_count=0;
                        for(int i=0;i<addressBook->contactCount;i++)
                        {
                            if(strcmp(dt_mail,addressBook->contacts[i].email)==0)
                            {
                                dt_count=1;
                                printf("..............................................................\n");
                                printf("\33[32mAvailable Contact using %s EmailAddress[33[0m\n",dt_mail);
                                printf("...............................................................\n"); 
                                printf("%d .",i+1);
                                printf("%s |",addressBook->contacts[i].name);
                                printf("%s |",addressBook->contacts[i].phone);
                                printf("%s",addressBook->contacts[i].email);
                                printf(".................................................................\n");
                                for(int j=i;j<addressBook->contactCount-1;j++)  //shift contact up
                                {
                                    addressBook->contacts[j]=addressBook->contacts[j+1];
                                }
                                addressBook->contactCount--;
                                printf("................................................................\n");
                                printf("\33[33m Deleting Contact from AddressBook\33[0m\n");
                             
                                printf("\033[32m SUCCESS: Contact Deleted Successfully!\033[0m\n");
                                
                            }
                        }
                        if(dt_count==0)
                        {
                            printf("\033[0;31mERROR: Contact Not Found to Delete\033[0m\n");
                            break;
                        }    
                        
                    }
                } while (rtn_dt_mail==0);
            break;
            case 4:
            return;
            break;
            default:
            printf("Invalid Choice\n");
            break;
        }
        /* code */
    } while (dt_choice!=4); 
}