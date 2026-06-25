/* 
 * Project Name: Address Book
 * Author: DEMA HANUMANTHU NAGARAJU
 * Date: 12/12/2025
 * 
 * Description:
 * The Address Book Project is a C-based console application designed to manage contacts with details such as name, phone number, and email.
 * It provides users with functionalities to add, edit, delete, search, and display contacts, ensuring proper validation for name, phone, and email.
 * 
 * Key Features:
 * - Create Contact: Allows adding new contacts with name, phone number, and email, supporting multiple contacts in one session.
 * - List Contacts: Displays all contacts in a formatted table, sorted alphabetically by name.
 * - Search Contacts: Enables searching for contacts by name, phone number, or email, displaying all matching results.
 * - Edit Contact: Modifies name, phone number, email, or all fields of a contact, supporting precise selection of contacts with multiple matches.
 * - Delete Contact: Removes a contact by name, phone number, or email, automatically shifting remaining contacts and updating the list.
 * - Save Contacts: Writes all contacts to a file (content.txt) for persistent storage, including contact count for tracking total entries.
 * - Load Contacts: Reads saved contacts from the file at program start, restoring the contact list for immediate use.
*/

#include <stdio.h>
#include "contact.h"
#include "validate.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do { // Menu loop
        printf("\nAddress Book Menu:\n");
        printf(".........................................................\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if(choice<1 || choice>7) // Input validation
        {
            printf("Invalid choice. Please try again.\n");
            return 0;
        }
        //using switch case to take action based on user choice
        switch (choice) {   
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);  // Exit on choice 7
    
       return 0;
}
