#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"



// ======================================================
// LIST CONTACTS
// ======================================================
void listContacts(AddressBook *addressBook, int sortChoice) 
{
    if (addressBook->contactCount == 0) {
        printf("\nNo contacts available.\n");
        return;
    }

    printf("\n----- CONTACT LIST -----\n");
    for(int i = 0; i < addressBook->contactCount; i++){
        printf("\nContact %d:\n", i + 1);
        printf("Name : %s\n", addressBook->contacts[i].name);
        printf("Phone: %s\n", addressBook->contacts[i].phone);
        printf("Email: %s\n", addressBook->contacts[i].email);
    }
    printf("-------------------------\n");
}



// ======================================================
// INITIALIZE
// ======================================================
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);  
}



// ======================================================
// SAVE AND EXIT
// ======================================================
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); 
    exit(EXIT_SUCCESS); 
}



// ======================================================
// CREATE CONTACT
// ======================================================
void createContact(AddressBook *addressBook)
{
    int i;


    // --------------------- NAME VALIDATION ---------------------

    char name[50];
    while(1) {
        int valid = 1;

        printf("\nEnter Contact Name: ");
        scanf(" %[^\n]", name);

        if (name[0] == ' ') {
            printf("Name cannot start with space!\n");
            continue;
        }

        for (i = 0; name[i] != '\0'; i++) {

            if ((name[i] >= 'A' && name[i] <= 'Z') || 
                (name[i] >= 'a' && name[i] <= 'z'))
                continue;

            if (name[i] >= '0' && name[i] <= '9') {
                printf("Digits not allowed in name!\n");
                valid = 0;
                break;
            }

            if (name[i] == ' ') {
                if (name[i+1] == ' ') {
                    printf("Only single spaces allowed!\n");
                    valid = 0;
                }
                continue;
            }

            if (name[i] == '.') {
                if (!((name[i+1] >= 'A' && name[i+1] <= 'Z') ||
                      (name[i+1] >= 'a' && name[i+1] <= 'z')))
                {
                    printf("Dot must be followed by alphabet!\n");
                    valid = 0;
                }
                continue;
            }

            printf("Invalid special character in name!\n");
            valid = 0;
            break;
        }

        if (valid) break;
    }



    // --------------------- PHONE VALIDATION ---------------------

    char phone[20];
    while (1) {
        int valid = 1;
        int len;

        printf("Enter Phone Number: ");
        scanf(" %s", phone);

        for (len = 0; phone[len] != '\0'; len++);

        if (len != 10) {
            printf("Phone number must be 10 digits!\n");
            continue;
        }

        if (phone[0] != '6' && phone[0] != '7' &&
            phone[0] != '8' && phone[0] != '9') {
            printf("Phone must start with 6,7,8,9!\n");
            continue;
        }

        for (i = 0; phone[i] != '\0'; i++) {
            if (phone[i] < '0' || phone[i] > '9') {
                valid = 0;
                printf("Phone must contain digits only!\n");
                break;
            }
        }
        if (!valid) continue;

        int dup = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0) {
                dup = 1;
                break;
            }
        }
        if (dup) {
            printf("Phone number already exists!\n");
            continue;
        }

        break;
    }



    // --------------------- EMAIL VALIDATION ---------------------

    char email[50];
    while (1) {
        int valid = 1;
        int at = -1, dot = 0;

        printf("Enter Email ID: ");
        scanf(" %s", email);

        if (email[0] == '.' || email[0] == '@') {
            printf("Email cannot start with '.' or '@'!\n");
            continue;
        }

        for (i = 0; email[i] != '\0'; i++) {

            if ((email[i] >= 'A' && email[i] <= 'Z') ||
                (email[i] >= 'a' && email[i] <= 'z') ||
                (email[i] >= '0' && email[i] <= '9'))
                continue;

            if (email[i] == '_') continue;

            if (email[i] == '.') {
                if (email[i+1] == '.') {
                    printf("Double dots not allowed!\n");
                    valid = 0;
                }
                continue;
            }

            if (email[i] == '@') {
                if (at != -1) {
                    printf("Multiple '@' not allowed!\n");
                    valid = 0;
                }
                at = i;
                continue;
            }

            valid = 0;
            printf("Invalid character in email!\n");
            break;
        }

        if (!valid) continue;

        if (at == -1) {
            printf("Email must contain '@'!\n");
            continue;
        }

        for (i = at + 1; email[i] != '\0'; i++)
            if (email[i] == '.')
                dot = 1;

        if (!dot) {
            printf("Email must contain '.' after '@'!\n");
            continue;
        }

        int dup = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].email, email) == 0) {
                dup = 1;
                break;
            }
        }
        if (dup) {
            printf("Email already exists!\n");
            continue;
        }

        break;
    }



    // --------------------- STORE CONTACT ---------------------

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;

    printf("\nContact added successfully!\n");
}



// ======================================================
// SEARCH CONTACT
// ======================================================
void searchContact(AddressBook *addressBook) 
{
    int choice;

    printf("\nSearch by:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("4. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 4) {
        printf("Invalid choice! Try again.\n");
        return searchContact(addressBook);
    }

    if (choice == 4) return;

    char input[50];
    printf("Enter search value: ");
    scanf(" %[^\n]", input);

    int found = 0;

    for (int i = 0; i < addressBook->contactCount; i++) {

        if ((choice == 1 && strcmp(addressBook->contacts[i].name, input) == 0) ||
            (choice == 2 && strcmp(addressBook->contacts[i].phone, input) == 0) ||
            (choice == 3 && strcmp(addressBook->contacts[i].email, input) == 0))
        {
            printf("\nFOUND CONTACT:\n");
            printf("Name : %s\n", addressBook->contacts[i].name);
            printf("Phone: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo matching contact found.\n");
}



// ======================================================
// EDIT CONTACT
// ======================================================
void editContact(AddressBook *addressBook)
{
    int option;
    char input[50];

    printf("\nSearch contact to EDIT by:\n");
    printf("1. Name\n2. Phone Number\n3. Email\n4. Exit\nEnter choice: ");
    scanf("%d", &option);

    if (option == 4) {
        printf("Exited edit menu.\n");
        return;
    }

    if (option < 1 || option > 4) {
        printf("Invalid choice!\n");
        return;
    }

    printf("Enter search value: ");
    scanf(" %[^\n]", input);

    int index = -1;

    // ------------ DIRECT SEARCH --------------
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (option == 1 && strcmp(addressBook->contacts[i].name, input) == 0)
            index = i;

        else if (option == 2 && strcmp(addressBook->contacts[i].phone, input) == 0)
            index = i;

        else if (option == 3 && strcmp(addressBook->contacts[i].email, input) == 0)
            index = i;

        if (index != -1)
            break; // Stop at first match
    }

    // ---------------------------------------------------------

    if (index == -1) {
        printf("No contact found!\n");
        return;
    }

    // Editing the found contact
    printf("\nEditing Contact - '%s'\n", addressBook->contacts[index].name);
    printf("1. Edit Name\n2. Edit Phone\n3. Edit Email\n4. Cancel\nEnter choice: ");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter new name: ");
        scanf(" %[^\n]", addressBook->contacts[index].name);
    }
    else if (choice == 2) {
        printf("Enter new phone: ");
        scanf(" %s", addressBook->contacts[index].phone);
    }
    else if (choice == 3) {
        printf("Enter new email: ");
        scanf(" %s", addressBook->contacts[index].email);
    }
    else {
        printf("Cancelled.\n");
        return;
    }

    printf("Contact updated successfully!\n");
}


// ======================================================
// DELETE CONTACT
// ======================================================
void deleteContact(AddressBook *addressBook)
{
    int option;
    char input[50];

    printf("\nSearch contact to DELETE by:\n");
    printf("1. Name\n2. Phone Number\n3. Email\n4. Exit\nEnter choice: ");
    scanf("%d", &option);

    if (option == 4) {
        printf("Exited delete menu.\n");
        return;
    }

    if (option < 1 || option > 4) {
        printf("Invalid choice!\n");
        return;
    }

    printf("Enter search value: ");
    scanf(" %[^\n]", input);

    int index = -1;

    // ------------ DIRECT SEARCH --------------
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (option == 1 && strcmp(addressBook->contacts[i].name, input) == 0)
            index = i;

        else if (option == 2 && strcmp(addressBook->contacts[i].phone, input) == 0)
            index = i;

        else if (option == 3 && strcmp(addressBook->contacts[i].email, input) == 0)
            index = i;

        if (index != -1) break;
    }
    // -----------------------------------------

    if (index == -1) {
        printf("No contact found!\n");
        return;
    }

    printf("\nContact found: %s\n", addressBook->contacts[index].name);
    printf("Are you sure you want to delete? (y/n): ");

    char confirm;
    scanf(" %c", &confirm);

    if (confirm != 'y' && confirm != 'Y') {
        printf("Deletion cancelled.\n");
        return;
    }

    // SHIFT contacts left to fill the gap
    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully!\n");
}