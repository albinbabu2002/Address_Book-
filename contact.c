#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>

void initialize(AddressBook *addressBook);
void swapcontact(Contact *c1, Contact *c2);

int validate_name(char *name);
int validate_phone(char *phone);
int validate_email(char *email);
int validate_phone(char *phone);

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    if (sortCriteria >= 1 && sortCriteria <= 3)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                int count = 0;

                if (sortCriteria == 1) // Sort by Name
                {
                    count = strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
                }

                else if (sortCriteria == 2) // Sort by Phone
                {
                    count = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
                }

                else if (sortCriteria == 3) // Sort by Email
                {
                    count = strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);
                }

                if (count > 0)
                {
                    swapcontact(&addressBook->contacts[j], &addressBook->contacts[j + 1]);
                }
            }
        }
        printf("\nContact List\n");
        printf("------------------------------\n");
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            // printf("Contact %d:\n", i + 1);
            printf("Name : %s\n", addressBook->contacts[i].name);
            printf("Phone: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
            printf("------------------------------\n");
        }
    }
    else
    {
        printf("Invalid Data... Try again \n");
    }
}
void swapcontact(Contact *c1, Contact *c2)
{
    Contact temp = *c1;
    *c1 = *c2;
    *c2 = temp;
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
   //populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    Contact temp_c;
    int unique;
    {
        do
        {
            printf("Enter the Name: \n");
            scanf(" %[^\n]", temp_c.name);

            if (validate_name(temp_c.name))
            {
                printf("Entered name is Invalid %s\n", temp_c.name);
            }
        } while (validate_name(temp_c.name));
        strcpy(addressBook->contacts[addressBook->contactCount].name, temp_c.name);

        // phone number
        do
        {
            unique = 1;

            printf("Enter phone number:\n");
            scanf(" %[^\n]", temp_c.phone);

            if (validate_phone(temp_c.phone))
            {
                printf("Entered Phone number is Invalid\n");
            }
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(temp_c.phone, addressBook->contacts[i].phone) == 0)
                {
                    unique = 0;
                    break;
                }
            }
            if (!unique)
            {
                printf("This Phone number already exists.Try another\n");
            }

        } while (validate_phone(temp_c.phone) || !unique);

        strcpy(addressBook->contacts[addressBook->contactCount].phone, temp_c.phone);

        // for Email
        do
        {
            unique = 1;

            printf("Enter the Email:\n");
            scanf("%s", temp_c.email);

            if (validate_email(temp_c.email))
            {
                printf("Invalid Email. Enter again\n");
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(temp_c.email, addressBook->contacts[i].email) == 0)
                {
                    unique = 0;
                    break;
                }
            }
            if (!unique)
            {
                printf("This Email number already exists. Try another\n");
            }

        } while (validate_email(temp_c.email) || !unique);

        strcpy(addressBook->contacts[addressBook->contactCount].email, temp_c.email);
        addressBook->contactCount++;

        printf("<---Contact saved successfully--->");
    }
}

void searchContact(AddressBook *addressBook)
{
    /* Define the logic for search */
    int opt, found = 0;
    char name[50], phone[50], email[50];

    printf("\nSearch By-\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. email\n");
    scanf("%d", &opt);

    switch (opt)
    {
    case 1: // Search by name
    {
        int count;
        printf("Enter the name: ");
        scanf(" %[^\n]", name);

        count = validate_name(name);

        if (count)
        {
            printf("Invalid name format.Try again.\n");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, name) == 0)
            {
                printf("Contact Found.\n");
                printf("Name: %s\n", addressBook->contacts[i].name);
                printf("Phone: %s\n", addressBook->contacts[i].phone);
                printf("Email: %s\n", addressBook->contacts[i].email);
                found = 1;
            }
        }

        if (!found)
        {
            printf("No contact found with the given name.\n");
        }

        break;
    }

    case 2: // Search by phone
    {
        int count;
        printf("Enter phone number to search:");
        scanf("%s", phone);

        count = validate_phone(phone);

        if (count)
        {
            printf("Invalid Phone number\n");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                printf("Contact Found.\n");
                printf("Name: %s\n", addressBook->contacts[i].name);
                printf("Name: %s\n", addressBook->contacts[i].phone);
                printf("Name: %s\n", addressBook->contacts[i].email);

                found = 1;
                break;
            }
        }

        if (!found)
        {
            printf("NO contact found with the given phone number.\n");
        }

        break;
    }

    case 3: // Search by email

    {
        int count;
        printf("Enter the email ID to search:");
        scanf("%s", email);

        count = validate_email(email);

        if (count)
        {
            printf("Invalid mail formate.\n");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, email) == 0)
            {
                printf("Contact Found.\n");
                printf("Name:%s\n", addressBook->contacts[i].name);
                printf("Name:%s\n", addressBook->contacts[i].phone);
                printf("Name:%s\n", addressBook->contacts[i].email);
                found = 1;
                break;
            }
        }

        if (!found)
        {
            printf("N0 contacts found with the given email id.\n");
        }
        break;
    }

    default:
        printf("Invalid choice.\n");
        break;
    }
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    if (addressBook->contactCount == 0)
    {
        printf("No contacts to edit.\n");
        return;
    }
    char name[30];
    char phone[20];
    char email[30];

    int choose;
    printf("Edit by: \n");
    printf("1.Name\n");
    printf("2.phone\n");
    printf("3.mail\n");
    printf("Enter your choice: ");
    scanf("%d", &choose);

    switch (choose)
    {
    case 1:
    {

        int count = 0;
        printf("Enter the name:");
        scanf(" %[^\n]", name);

        count = validate_name(name);

        if (count)
        {
            printf("Invalid name .Enter the name correctly");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, name) == 0)
            {
                int choice;
                printf("Contact found. What do you want to edit?\n");
                printf("1.Name\n");
                printf("2.Phone\n");
                printf("3.Email\n");
                printf("4.Edit Whole Contact\n");
                printf("Edit by :");
                scanf("%d", &choice);

                switch (choice)
                {
                case 1:
                    printf("Enter new name: ");
                    scanf(" %[^\n]", addressBook->contacts[i].name);
                    printf("Name updated.\n");
                    break;
                case 2:
                    printf("Enter new phone: ");
                    scanf(" %[^\n]", addressBook->contacts[i].phone);
                    printf("Phone updated.\n");
                    break;
                case 3:
                    printf("Enter new email: ");
                    scanf(" %[^\n]", addressBook->contacts[i].email);
                    printf("Email updated.\n");
                    break;
                case 4:
                {
                    printf("Edit the name:");
                    scanf(" %[^\n]", addressBook->contacts[i].name);
                    getchar();
                    printf("Edit the phone number:");
                    scanf("%s", addressBook->contacts[i].phone);
                    getchar();
                    printf("Edit the mail:");
                    scanf("%s", addressBook->contacts[i].email);

                    break;
                }

                default:
                    printf("Invalid Choice.choose correct one");
                    break;
                }
            }
        }

        break;
    }

    case 2:
    {

        int count = 0;
        printf("Enter the phone number:");
        scanf("%s", phone);

        count = validate_phone(phone);

        if (count)
        {
            printf("Invalid mail.Enter the name correctly");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                int choose;
                printf("1.Edit Name\n");
                printf("2.Edit Phone\n");
                printf("3.Edit Mail\n");
                printf("4.Edit Whole contact\n");
                printf("Edit:");
                scanf("%d", &choose);

                switch (choose)
                {
                case 1:
                {
                    printf("Edit the name:");
                    scanf(" %[^\n]", addressBook->contacts[i].name);
                    break;
                }

                case 2:
                {
                    printf("Edit the phone number:");
                    scanf("%s", addressBook->contacts[i].phone);
                    break;
                }

                case 3:
                {
                    printf("Edit the mail:");
                    scanf("%s", addressBook->contacts[i].email);
                    break;
                }

                case 4:
                {
                    printf("Edit the name:");
                    scanf(" %[^\n]", addressBook->contacts[i].name);
                    getchar();
                    printf("Edit the phone number:");
                    scanf("%s", addressBook->contacts[i].phone);
                    getchar();
                    printf("Edit the mail:");
                    scanf("%s", addressBook->contacts[i].email);

                    break;
                }

                default:
                    printf("Invalid Choice.choose correct one");
                    break;
                }
            }
        }
        break;
    }

    case 3:
    {

        int count = 0;
        printf("Enter the mail_id:");
        scanf("%s", email);

        count = validate_email(email);

        if (count)
        {
            printf("Invalid mail .Enter the name correctly");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, email) == 0)
            {
                int choose;
                printf("1.Edit Name\n");
                printf("2.Edit Phone\n");
                printf("3.Edit Mail\n");
                printf("4.Edit whole Contact\n");
                printf("Edit:");
                scanf("%d", &choose);

                switch (choose)
                {
                case 1:
                {
                    printf("Edit Name:");
                    scanf(" %[^\n]", addressBook->contacts[i].name);
                    break;
                }

                case 2:
                {
                    printf("Edit Phone_number:");
                    scanf("%s", addressBook->contacts[i].phone);
                    break;
                }

                case 3:
                {
                    printf("Edit Email:");
                    scanf("%s", addressBook->contacts[i].email);
                    break;
                }

                case 4:
                {
                    printf("Edit the nName:");
                    scanf(" %[^\n]", addressBook->contacts[i].name);
                    getchar();
                    printf("Edit the Phone_number:");
                    scanf("%s", addressBook->contacts[i].phone);
                    getchar();
                    printf("Edit the Email:");
                    scanf("%s", addressBook->contacts[i].email);

                    break;
                }

                default:
                    printf("Invalid Choice.choose correct one");
                    break;
                }
            }
        }
        break;
    }

    default:
        printf("Invalid Choice.choose correct one");
        break;
    }
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    char name[30];
    char phone[20];
    char email[30];
    int choice;

    printf("Delete by: \n");
    printf("1.Name\n");
    printf("2.phone\n");
    printf("3.mail\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1: // Delete by searching name
    {

        int count = 0, flag = 0;
        printf("Enter the name:");
        scanf(" %[^\n]", name);

        count = validate_name(name);

        if (count)
        {
            printf("Invalid name Enter the name correctly");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name, name) == 0)
            {
                flag = 1;
                for (int j = i; j < addressBook->contactCount - 1; j++)
                {
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                }
                printf("<---Contact deleted--->");
                addressBook->contactCount--;

                i--;
                printf("<--Contact deleted sucessfully-->\n");
            }
        }

        if (flag == 0)
        {
            printf("Contact not found with this name.\n<--Contact not deleted-->");
        }
        break;
    }

    case 2: // Delete by searching phone number
    {

        int count = 0, flag = 0;
        printf("Enter the phone number:");
        scanf("%s", phone);

        count = validate_phone(phone);

        if (count)
        {
            printf("Invalid phone number Enter the number correctly");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                flag = 1;
                for (int j = i; j < addressBook->contactCount - 1; j++)
                {

                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                }
                printf("<---Contact deleted--->");
                addressBook->contactCount--;

                i--;
            }
        }

        if (flag == 0)
        {
            printf("Contact not found with this number\n<--Contact not deleted-->");
        }
        break;
    }

    case 3: // Delete by searching email
    {

        int count = 0, flag = 0;
        ;
        printf("Enter the mail:");
        scanf("%s", email);

        count = validate_email(email);

        if (count)
        {
            printf("Invalid phone number .Enter the number correctly");
            return;
        }

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, email) == 0)
            {
                flag = 1;
                for (int j = i; j < addressBook->contactCount - 1; j++)
                {

                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                }
                printf("<---Contact deleted--->");
                addressBook->contactCount--;

                i--;
            }
        }
        if (flag == 0)
        {
            printf("Contact not found with this mail\n<--Contact not deleted-->\n");
        }
        break;
    }
    }
}
