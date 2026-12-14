#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{
    printf("\n%-5s %-20s %-15s %-30s\n","S.NO","NAME","PHONE","Email");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-5d %-20s %-15s %-30s\n", i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook) {  
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file

}


void createContact(AddressBook *addressBook)
{
    printf("Enter the name:");
    scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
    char temp[20];
    int valid,dupl;
    int count=addressBook->contactCount;
    do
    {
      valid=1;
      dupl=0;
      printf("Enter the phone number:");
      scanf("%s",temp);
      
    //checking the length
       if(strlen(temp)==10)
       {
         //check the first temp greater than 5
         if(temp[0] >= '6' && temp[0] <='9')
         {
            // 10 digit number present or not
        for(int i=0;temp[i]!='\0';i++)
        {
            if(temp[i]>='0' && temp[i]<='9')
            {
                valid=1;
            }
            else
            {
                valid=0;
                break;
            }
        }
     }
        else
        {
            valid=0;
        }
    }
    else
    {
        valid=0;
    }
    if(valid==0)
    {
        printf("invalid the phone number re-enter the number");
    }
    else
      {
        //check the duplicate
        for(int i=0;i<count;i++)
        {
            int res=strcmp(addressBook->contacts[i].phone,temp);
            if(res==0)
            {
                dupl=1;
                break;
            }
        }
        if(dupl==1)
        {
            printf("phone number already exists,re-enter the phone number");
        }
      }

    }
    while(valid==0 || dupl==1);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,temp);
	
    //scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].phone);
char email[50];
char *at;
int emailvalid;
int digitfound;
do
{
    emailvalid=0;
    digitfound=0;
    printf("enter the email id:");
    scanf("%s",email);
    char *at = strchr(email,'@');
    if(email[0]>='a'&& email[0]<='z'&&
       at!=NULL && at[1]!='\0' &&
       at[1]!='.'&&
       strstr(at,".com")!=NULL&&
       strstr(at,".com")[4]=='\0')
        {
            emailvalid=1;
        }
    
    if(emailvalid==0)
    {
        printf("Invalid email re-enter again\n");
    }
}
 while(emailvalid==0);
strcpy(addressBook->contacts[addressBook->contactCount].email,email);
    //scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].email);
    (addressBook->contactCount)++;  
}

void searchContact(AddressBook *addressBook) 
{
    printf("1.Name\n2.Phone\n3.Email");
    int choice;
    int flag;
    printf("\nEnter the choice");
    scanf("%d",&choice);
    char search[50];
    char *at;
    switch(choice)
    {
        case 1:
        printf("\nEnter the name");
        scanf(" %[^\n]",search);
       for(int i=0;search[i]!='\0';i++)
       {
        if(search[i]>='A'&& search[i]<='Z')
        {
            search[i]=search[i]+32;
        }
       }
        int namefound=0;
        for(int i=0;i<addressBook->contactCount;i++)
        { 
             if(strstr(addressBook->contacts[i].name,search)!=NULL)
             {
                namefound=1;
                printf("\n%-5s %-20s %-15s %-30s\n","S.NO","NAME","PHONE","Email");
               printf("%-5d %-20s %-15s %-30s\n", i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
             }
        }
             if(namefound==0)
             {
                printf("name is not found");
             }
            
        break;
        case 2:
        printf("\nEnter the phone number:");
        scanf(" %[^\n]",search);
        int flag=1;
        for(int i=0;search[i]!='\0';i++)
        {
            if(search[i]<'0'|| search[i]>'9')
            {
                flag=0;
                break;
            }
        }
        if(flag==0)
        {
            printf("Invalid phone number");
        }
        else
        {
            int found=0;
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strstr(addressBook->contacts[i].phone,search)!=NULL)
            {
                found=1;
                //printf("numberfound");
               printf("%-5d %-20s %-15s %-30s\n", i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
            }

        }
        if(found==0)
        {
            printf("phone number not found");
        }
    }
        break;
        case 3:
        printf("Enter the email ID:");
        scanf(" %[^\n]",search);
        char *at = strchr(search,'@');
        int valid=1;
        if(search[0]>='a'&& search[0]<='z'&&
        at!=NULL && 
        at[1]!='\0' &&
        at[1]!='.'&&
        strstr(at,".com")!=NULL&&
        strstr(at,".com")[4]=='\0')
        {
            valid=1;
        }
        else
        {
            valid=0;
        }
        if(valid==0)
        {
            printf("Invalid email id");
        }
        else
        {
            int found=0;
            for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strstr(addressBook->contacts[i].email,search)!=NULL)
            {
                found=1;
                //printf("numberfound");
               printf("%-5d %-20s %-15s %-30s\n", i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
            }
        }
        if(found==0)
        {
            printf("Email not found");
        }
    } 
    break;

    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook)
{
    printf("1.Name\n2.phone\n3.Email\n");
    int choice;
    char match[50];
    switch (choice)
    {
        case 1:
        printf("Enter the name");
        scanf("%[^\n]",match);
        
    }
    

}
