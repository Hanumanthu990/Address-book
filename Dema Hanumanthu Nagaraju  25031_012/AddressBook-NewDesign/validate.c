#include <stdio.h>
#include <string.h>
#include "validate.h"
int validate_name(char *name)
{
    int flag;
    for(int i=0;name[i]!='\0';i++)
    {   
        flag=0; //reset flag for each character
        if(name[i]>='A' && name[i]<='Z' || 
            name[i]>='a' && name[i]<='z' ||
            name[i]==' ') //allow space in name
        {
            flag =1; //valid character
        }
        else
        {
            printf("Enter a valid name without numeric values or symbols\n");
            return 0; //invalid character found
        }
    }
    if(flag==1) //all characters valid
    {
        return 1; //valid name
    }
}
int validate_phone(char *phone)
{
    int len=0; //length of phone number
    for (int i = 0;phone[i]!='\0';i++)  //calculate length
    { 
        len++;  //increment length
    }
   // printf("%d",len);
    if(len!=10)  //check for 10 digits
    {
        printf("Enter a Valid 10 digits Phone Number\n");
        return 0; 
    }
    int count=0;
    for(int i=0;phone[i]!='\0';i++)  //check for numeric values
    {
        count++;
        if(phone[i]<'0' || phone[i]>'9')  //non-numeric character found
        {
            printf("Enter Only Valid Numeric Values \n\n");
            return 0;
        }
    }
    if(count==10)
    {
        return 1;
    }
}
int validate_mail(char *mail)   //validate email address
{
    int len=0;
    for (int i = 0;mail[i]!= '\0';i++)  //calculate length
    { 
        len++;
    }
    int space=0;       //check for spaces
    int at_point=-1;    //position of at symbol
    int dot_point=-1;    //position of last dot symbol

    for(int i=0;mail[i]!='\0';i++)      //check for valid characters
    {
        if(mail[i]>='A' && mail[i]<='Z')   //uppercase letters not allowed
        {
            printf("Enter Only Lower Case Alphanumeric Characters\n");
            return 0;
        }
        if(mail[i]==' ')   //spaces not allowed in email
        {
            printf("Spaces are not allowed");
            return 0;
        }
        if(mail[i]=='@')    //check for at symbol in email
        {
            if(at_point!=-1)
            {
                printf("Multiple @ Symbols Character Found");
                return 0;
            }
            at_point=i;  //position of at symbol
        }
        if(mail[i]=='.')  //check for dot symbol in email
        {
            dot_point=i; //position of last dot
        }
    }
    if(at_point==-1 || dot_point==-1)     //check if at and dot symbols are present
    {
        printf("no @ or . symbol are present\n");
        return 0;
    }
    if(at_point==0 || at_point==len-1)   //check at symbol position
    {
         printf("@ symbol cannot be at the end or starting\n");
        return 0;
    }
    if(dot_point==len-1)  
    {
        printf("Dot symbol cannot be at the end\n");
        return 0;
       
    }
    if(dot_point<at_point)  
    {
        printf("last dot must come after at symbol\n");
        return 0; 
    }
    if(dot_point-at_point<=1)
    {
        printf("must be characters between @ and last dot\n");
        return 0;  
    }
   const char gmail[] = "gmail.com";
    int i=at_point+1;    // index in input mail
    int j=0;               // index in gmail_domain
    while (gmail[j])
    {
        if (mail[i]!=gmail[j])
        {
            printf("Only gmail.com addresses are allowed\n");
            return 0;
        }
        i++;
        j++;
    }
    if (mail[i]!='\0')
    {
        printf("Only gmail.com addresses are allowed\n");
        return 0;
    }
    return 1;
}