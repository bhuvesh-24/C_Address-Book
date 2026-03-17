/***************************************************************
 *  PROGRAM NAME : Address Book Management System
 *  AUTHOR       : Bhuvesh Bhagwanani
 *  DATE         : 2023-10-05
 *
 *  DESCRIPTION  :
 *      This program implements a complete Address Book system with the following features:
 *          • Create a new contact
 *          • Search for an existing contact
 *          • Edit an existing contact
 *          • Delete a contact
 *          • List all saved contacts
 *          • Save all contacts to a file
 *          • Load previously saved contacts on startup
 *
 *      Contact fields:
 *          - Name
 *          - Phone number
 *          - Email ID
 *
 *   All data is stored using FILE pointers so that contacts remain saved even after closing the program.
 *
 *  SAMPLE INPUT :
 *      Address Book Menu:
 *      1. Create contact
 *      2. Search contact
 *      3. Edit contact
 *      4. Delete contact
 *      5. List all contacts
 *      6. Save contacts
 *      7. Exit
 *      Enter your choice: 1
 *
 *      Enter Contact Name: John Doe
 *      Enter Phone Number: 9876543210
 *      Enter Email ID: john@example.com
 *
 *  SAMPLE OUTPUT :
 *      Contact added successfully!
 *
 *      ----- CONTACT LIST -----
 *      Name : John Doe
 *      Phone: 9876543210
 *      Email: john@example.com
 *      -------------------------
 *
 ***************************************************************
 */

#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
    int sortChoice = 0;
    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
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
                listContacts(&addressBook,sortChoice);
                break;
            case 6:
                //printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            case 7:
                saveContactsToFile(&addressBook);
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
       return 0;
}
