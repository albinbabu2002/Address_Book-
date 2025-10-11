#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *sptr = fopen("file.csv", "w");
    if (sptr == NULL)
    {
        perror("");
        return;
    }

    fprintf(sptr, "#%d\n", addressBook->contactCount);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(sptr, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(sptr);
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("file.csv", "r");

    if (fptr == NULL)
    {
        perror("");
        return;
    }

    fscanf(fptr, "#%d\n", &addressBook->contactCount);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fptr, "%[^,],%[^,],%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(fptr);
}
