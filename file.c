#include <stdio.h>
#include <stdlib.h>
#include "file.h"

#define FILE_NAME "contacts.dat"

void saveContactsToFile(AddressBook *addressBook) {
   FILE *fp = fopen(FILE_NAME, "wb");  // write binary
    
   if (!fp) {
        printf("Error: Unable to save contacts!\n");
        return;
    }

    fwrite(addressBook, sizeof(AddressBook), 1, fp);

    fclose(fp);
    printf("Contacts saved successfully!\n");
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp = fopen(FILE_NAME, "rb");  // read binary
    
    if (!fp) {
        return;
    }

    fread(addressBook, sizeof(AddressBook), 1, fp);

    fclose(fp);
}
