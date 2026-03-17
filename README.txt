                                        ADDRESS BOOK MANAGEMENT SYSTEM


Author : Bhuvesh Bhagwanani
Language : C  
Files : main.c, contact.c, contact.h, file.c, file.h  

Description :
--------------
This project is a console-based Address Book system implemented using C. It allows users to 
create, search, edit, delete, list, save, and load contacts. Data is retained using FILE pointers so
contacts remain stored even after closing the program.

Each contact contains:
    - Name
    - Phone Number
    - Email ID

The program uses:
    - Structures
    - Arrays
    - Pointers
    - Strings
    - File handling (binary I/O)
    - Modular design (separate .c and .h files)
    - Input validation for names, phone numbers and emails

Features :
-----------
1. Create a new contact  
2. Search contact (by name, phone, or email)  
3. Edit contact details  
4. Delete contact  
5. List all saved contacts  
6. Save contacts to file  
7. Load saved contacts automatically at startup  

How it works :
----------------
• Contacts are stored in a structure array inside AddressBook  
• On startup → loadContactsFromFile() loads contacts from "contacts.dat", if it exists. 
• On saving → saveContactsToFile() writes the entire structure to the binary file. 
• User interacts through a simple menu-driven interface.

Sample Flow :
--------------
1 → Create contact  
5 → List contacts  
6 → Save  
7 → Exit (autosaves)  

Compilation :
--------------
gcc main.c contact.c file.c -o addressbook (OR) gcc *.c(one time compilation for all files)



Summary :
----------
A simple and efficient contact management system demonstrating structured programming, modular design, 
and preserved file storage in C.



                                        ===============================
                                                END OF README
                                        ===============================
