#include <stdio.h>
#include "addressbook.h"
#include "populate.h"
#include <unistd.h>

int main()
{
    AddressBook addressbook;

    //addressbook.contact_count = 0;
    //populate_contacts(&addressbook);

    if(Load_AddressBook(&addressbook) == 0)
    {
        printf("\nExiting Program\n");
        sleep(2);
        return 1;
    }
    
    int choice = 0;
    space();
    do{
        printf("\n============\n");
        printf("Address Book\n");
        printf("============\n");
        printf("======================\n");
        printf("1 -> Create Contact\n");
        printf("2 -> List All Contacts\n");
        printf("3 -> Search Contact\n");
        printf("4 -> Edit Contact\n");
        printf("5 -> Delete Contact\n");
        printf("6 -> Save Address Book\n");
        printf("7 -> Exit\n");
        printf("======================\n");
        printf("\nEnter Choice: ");
        int ret = scanf("%d", &choice);
        printf("======================\n");
        space();

        if(!ret || getchar() != '\n')
        {
            while(getchar() != '\n');
            printf("\nEnter a valid choice\n");
            sleep(2);
            space();
            continue;
        }
        switch (choice)
        {
        case 1:
            create_contact(&addressbook);
            break;

        case 2:
            display_all(&addressbook);
            break;

        case 3:
            search_contact(&addressbook);
            space();
            break;

        case 4:
            edit_contact_search(&addressbook);
            break;

        case 5:
            delete_contact(&addressbook);
            break;

        case 6:
            Save_AddressBook(&addressbook);
            break;
        
        case 7:
            printf("Exiting\n");
            break;

        default:
            printf("\nEnter a valid choice\n");
            sleep(2);
            space();
            continue;
        }
    }while(choice != 7);

    return 0;
}