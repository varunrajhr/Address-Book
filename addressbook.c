#include "addressbook.h"

void create_contact(AddressBook *p)
{
    if(p->contact_count == MAX_CONTACTS)
    {
        printf("\nAddress Book Full, Cannot create a new contact!\n");
        sleep(3);
        space();
        return;
    }

    printf("\n==============================\n");
    printf("Creating Contact at Index: %d\n", p->contact_count + 1);
    printf("==============================\n");

    int ret = 0;
    char name[25];
    char phone[11];
    char mail[50];

    do{
    printf("\nEnter Name: ");
    scanf(" %24[^\n]", name);

    ret = validate_name(name);
    if(ret == 1)
        printf("\n\nInvalid name!\n");
    else if(ret == 2)
        printf("\n\nInput Exceeds Maximum Length!\n");

    }while(ret);
    strcpy(p->contacts[p->contact_count].name, name);

    do{
        printf("\nEnter Phone Number: ");
        scanf(" %10[^\n]", phone);

        ret = validate_phone(phone);

        if(ret == 1)
            printf("\n\nInvalid Phone Number!\n"); 
        else if(ret == 2)
            printf("\n\nEntered Phone Number is Incomplete\n");
        else if(ret == 3)
            printf("\n\nInput Exceeds Maximum allowed lenght\n");
            
        if(check_phone_duplicates(phone, p))
        {
            printf("\n\nPhone Number already Present!\n");
            return;
        }

    }while(ret);
    strcpy(p->contacts[p->contact_count].phone, phone);

    do{
        printf("\nEnter Email ID: ");
        scanf(" %49[^\n]", mail);

        ret = validate_mail(mail);
        
        if(ret == 2)
            printf("\n\nInput Exceeds Maximum Length\n");
        else if(ret == 1 || ret == 3)
            printf("\n\nInvalid Email ID! Try again.\n");            
        
        if(check_mail_duplicates(mail, p))
        {
            printf("\n\nEmail ID already exists!\n");
            return;
        }

    }while(ret);
    strcpy(p->contacts[p->contact_count].mail, mail);
    p->contact_count++;

    space();
    printf("\nContact Created at Index: %d\n", p->contact_count);
    heading();
    display(&p->contacts[p->contact_count-1], p->contact_count);
    line();
    wait();
    space();
}

void display_all(AddressBook *p)
{
    if(p->contact_count == 0)
    {
        space();
        printf("Address Book Empty\n");
        sleep(2);
        space();
    }

    int choice = 0;
    printf("============================\n");
    printf("Contact List Sort:\n");
    printf("============================\n");
    printf("1 -> Newest First\n");
    printf("2 -> Oldest First\n");
    printf("3 -> Name Ascending\n");
    printf("4 -> Name Descending\n");
    printf("5 -> Phone Number Ascending\n");
    printf("6 -> Phone Number Descending\n");
    printf("7 -> Email ID Ascending\n");
    printf("8 -> Email ID Descending\n");
    printf("============================\n");
    printf("Enter Choice: ");
    int ret = scanf("%d", &choice);
    if(!ret || getchar() != '\n')
    {
        printf("\n\nInvalid Choice!\n");
        while(getchar() != '\n');
        sleep(2);
        space();
        return;
    }
    space();

    ContactInfo *display_order[p->contact_count];

    if(choice < 1 || choice > 8)
    {
        printf("\n\nInvalid Choice!\n");
        sleep(2);
        space();
        return;  
    }

    if(choice == 1)
        for(int i = 0; i < p->contact_count; i++)
            display_order[p->contact_count - 1 - i] = &p->contacts[i];
    else
        for(int i = 0; i < p->contact_count; i++)
            display_order[i] = &p->contacts[i];

    switch(choice)
    {
        case 3:
        case 4:
            for(int i = 0; i < p->contact_count - 1; i++)
            {
                for(int j = 0; j < p->contact_count - 1 - i; j++)
                {
                    if(strcasecmp(display_order[j]->name , display_order[j+1]->name) > 0)
                    {
                        ContactInfo *temp = display_order[j];
                        display_order[j] = display_order[j+1];
                        display_order[j+1] = temp;
                    }
                }
            }
            if(choice == 4)
                for(int i = 0; i < p->contact_count / 2; i++)
                {
                    ContactInfo *temp = display_order[i];
                    display_order[i] = display_order[p->contact_count - 1 - i];
                    display_order[p->contact_count - 1 - i] = temp;
                }
            break;

        case 5:
        case 6:
            for(int i = 0; i < p->contact_count - 1; i++)
            {
                for(int j = 0; j < p->contact_count - 1 - i; j++)
                {
                    if(strcmp(display_order[j]->phone, display_order[j+1]->phone) > 0)
                    {
                        ContactInfo *temp = display_order[j];
                        display_order[j] = display_order[j+1];
                        display_order[j+1] = temp;
                    }
                }
            }
            if(choice == 6)
            for(int i = 0; i < p->contact_count / 2; i++)
                {
                    ContactInfo *temp = display_order[i];
                    display_order[i] = display_order[p->contact_count - 1 - i];
                    display_order[p->contact_count - 1 - i] = temp;
                }
            break;

        case 7:
        case 8:
            for(int i = 0; i < p->contact_count - 1; i++)
            {
                for(int j = 0; j < p->contact_count - 1 - i; j++)
                {
                    if(strcmp(display_order[j]->mail, display_order[j+1]->mail) > 0)
                    {
                        ContactInfo *temp = display_order[j];
                        display_order[j] = display_order[j+1];
                        display_order[j+1] = temp;
                    }
                }
            }
            if(choice == 8)
            for(int i = 0; i < p->contact_count / 2; i++)
                {
                    ContactInfo *temp = display_order[i];
                    display_order[i] = display_order[p->contact_count - 1 - i];
                    display_order[p->contact_count - 1 - i] = temp;
                }
            break;
    }

    printf("\n\n==============\n");
    printf("Contact List: \n");
    printf("==============\n");
    heading();
    for(int i = 0; i < p->contact_count; i++)
    {
        display(display_order[i], i+1);
        usleep(33333); 
        if(!((i+1)%5) || i == p->contact_count - 1)
        {
            line();
            wait();
            //space();
            if(i != p->contact_count-1)
            {
                heading();
            }
        }
    }
    space();
}

int search_contact(AddressBook *p)
{
    int choice;
    printf("\n=================\n");
    printf("Search by:\n");
    printf("=================\n");
    printf("1 -> Name\n");
    printf("2 -> Phone Number\n");
    printf("3 -> Mail ID\n");
    printf("=================\n");
    printf("\nEnter Choice: ");
    int ret = scanf("%d", &choice);
    printf("\n");
    if(!ret || getchar() != '\n')
    {
        printf("\n\nEnter a valid choice\n");
        while(getchar() != '\n');
        sleep(2);
        space();
        return -1;
    }
    char str[50];
    space();
    switch (choice)
    {
    case 1:
        printf("\nEnter Name: ");
        scanf(" %24[^\n]", str);
        ret = validate_name(str);

        if(ret == 2)
        {
            printf("\n\nInput Exceeds Maximum allowed lenght.\n");
            sleep(2);
            space();
            return -1;
        }
        else if(ret == 1)
        {
            printf("\n\nInvalid Name!\n");
            sleep(2);
            space();
            return -1;
        }
        break;

    case 2:
        printf("\nEnter Phone Number: ");
        scanf(" %10[^\n]", str);
        ret = validate_phone(str);
        if(ret == 2)
        {
            printf("\n\nInput Exceeds Maximum allowed lenght.\n");
            sleep(2);
            space();
            return -1;
        }
        else if(ret == 1)
        {
            printf("\n\nInvalid Phone Number!\n");
            sleep(2);
            space();
            return -1;
        }
        break;
    
    case 3:
        char mail[50];
        printf("\nEnter Email ID: ");
        scanf(" %49[^\n]", str);

        ret = validate_mail(str);

        if(ret == 2)
        {
            printf("\n\nInput Exceeds Maximum allowed lenght\n");
            sleep(2);
            space();
            return -1;
        }
        else if(ret == 3)
        {
            printf("\n\nInvalid Email ID!\n");
            sleep(2);
            space();
            return -1;
        }
        break;
    
    default:
        printf("\n\nEnter a valid choice\n");
        sleep(2);
        space();
        return -1;
    }

    int count = 0;
    int prevCount = 0;
    int i;
    for(i = 0; i < p->contact_count; i++)
    {        switch(choice)
        {
            case 1:
                if(strcasestr(p->contacts[i].name, str) != NULL)
                    count++;
                break;
            case 2:
                if(strcasestr(p->contacts[i].phone, str) != NULL)
                    count++;
                break;
            case 3:
                if(strcasestr(p->contacts[i].mail, str) != NULL)
                    count++;
                break;
            default:
                printf("Invalid Choice\n");
        }
        if(count > prevCount)
        {
            prevCount = count;
            if(count == 1)            
                heading();
            display(&p->contacts[i], i+1);
            usleep(100000);
        }
    }
    if(!count)
    {
        printf("\nNo Contacts Found\n");
        sleep(2);
        return -1;
    }

    line();
    wait();

    if(count > 1)
        return -2;

    return i;
}

void delete_contact(AddressBook *p)
{
    printf("==============\n");
    printf("Delete Contact\n");
    printf("==============\n");
    int ret = search_contact(p);
    if(ret == -2)
    {
        int ind;
        printf("Multiple Contacts Found!\n");
        printf("Enter the Index of the Contact to delete (0 to cancel): ");
        int ret = scanf("%d", &ind);
        if(ind == 0)
        {
            space();
            return;
        }
        if(!ret || getchar() != '\n' || ind < 1 || ind > p->contact_count)
        {
            printf("\nEnter a valid index!\n");
            while(getchar() != '\n');
            wait();
            return;
        }
        for(int i = ind; i < p->contact_count; i++)
            p->contacts[i - 1] = p->contacts[i];
        p->contact_count--;
        space();
        printf("\nContact Deleted\n");
        sleep(2);
    }
    else if(ret != -1)
    {
        char choice;
        printf("Do you want to delete this contact? (y/n): ");
        scanf(" %c", &choice);
        if(choice == 'y' || choice == 'Y')
        {
            for(int i = ret + 1; i < p->contact_count; i++)
                p->contacts[i-1] = p->contacts[i];
            p->contact_count--;
            space();
            printf("Contact Deleted\n");
            sleep(2);
        }
    }
    space();
}

void edit_contact_search(AddressBook *p)
{
    printf("============\n");
    printf("Edit Contact\n");
    printf("============\n");
    int ret = search_contact(p);
    if(ret == -2)
    {
        printf("Multiple Contacts Found!\n");
        printf("Enter the Index of the Contact to Edit (0 to cancel): ");
        int ind;
        int ret = scanf("%d", &ind);
        if(ind == 0)
        {
            space();
            return;
        }
        if(!ret || getchar() != '\n' || ind < 1 || ind > p->contact_count)
        {
            printf("Enter a valid index!\n");
            while(getchar() != '\n');
            sleep(2);
            space();
            return;
        }
        if(ind == 0)
        {
            space();
            return;
        }
        edit_contact(p, ind-1);
    }
    else if(ret != -1)
        edit_contact(p, ret);
}

void edit_contact(AddressBook *p, int ind)
{
    int choice;
    do{
        space();
        printf("=================\n");
        printf("Edit Contact %d:\n", ind+1);
        printf("=================\n");
        printf("1 -> Name\n");
        printf("2 -> Phone Number\n");
        printf("3 -> Email ID\n");
        printf("=================\n");
        printf("\nEnter Choice: ");
        int ret = scanf("%d", &choice);
        space();
        if(!ret || getchar() != '\n')
        {
            printf("Enter a valid choice!\n");
            while(getchar() != '\n');
            sleep(2);
            space();
            return;
        }

        char str[50];
        switch (choice)
        {
        case 1:
            printf("\nEnter new Name: ");
            scanf(" %24[^\n]", str);
            
            ret = validate_name(str);
            if(ret == 2)
                printf("\nInput Exceeds Maximum Length!\n");
            else if(ret == 1)
                printf("\n\nInvalid name!\n");
            else
            {
                printf("\nContact Name Changed!\n");
                strcpy(p->contacts[ind].name, str);
            }
            break;

        case 2:
            printf("\nEnter new Phone Number: ");
            scanf(" %11[^\n]", str);

            ret = validate_phone(str);

            if(ret == 3)
                printf("\nEntered Phone Number is Incomplete\n");
            else if(ret == 2)
                printf("\nInput Exceeds Maximum allowed lenght\n");
            else if(ret == 1)
                printf("\nInvalid Phone Number!\n");

            if(check_phone_duplicates(str, p))
                printf("\n\nPhone Number already Present!\n");
            else if(!ret)
            {
                printf("\nContact Phone Number Changed!\n");
                strcpy(p->contacts[ind].phone, str);
            }

            break;

        case 3:
            printf("\nEnter new Email ID: ");
            scanf(" %49[^\n]", str);

            ret = validate_mail(str);
            
            if(ret == 2)
                printf("\nInput Exceeds Maximum Length\n");
            else if(ret == 1 || ret == 3)
                printf("\nInvalid Email ID! Try again.\n");            
            
            if(check_mail_duplicates(str, p))
                printf("\nEmail ID already exists!\n");
            else if(!ret)
            {
                printf("\nContact Email ID Changed!\n");
                strcpy(p->contacts[ind].mail, str);
            }
            
            break;
        
        default:
            printf("Enter a valid choice!\n");
            sleep(2);
            space();
            return;
        }
        sleep(2);
        space();
        printf("Edit other information/Edit again? (y/n): ");
        scanf(" %c", (char *)&choice);
        if(!(choice == 'y' || choice == 'Y'))
        {
            space();
            break;
        }
    }while(choice);
}

int Load_AddressBook(AddressBook *p)
{
    FILE *fptr = fopen("AddressBook_Save_File.csv", "r");

    if(fptr == NULL)
    {
        printf("\nSave File Not Found\n");
        printf("\nDo you want to create new save file? (y/n): ");
        char choice;
        scanf(" %c", &choice);
        if(choice == 'y' || choice == 'Y')
        {
            fptr = fopen("AddressBook_Save_File.csv", "w");
            if(fptr == NULL)
            {
                printf("Error in opening file!\n");
                return 0;
            }
            fclose(fptr);
            printf("\nNew Save File Created!\n");
        }
        else
            return 0;
        return 1;
    }
    else
    {
        space();
        fscanf(fptr, "%d\n", &p->contact_count);
        int dot = 0;
        for(int i = 0; i < p->contact_count; i++)
        {
            fscanf(fptr, "%[^,],%[^,],%[^\n]\n", p->contacts[i].name, p->contacts[i].phone, p->contacts[i].mail);

            char temp[100];
            sprintf(temp,"%s,%s,%s", p->contacts[i].name, p->contacts[i].phone, p->contacts[i].mail);

            if(dot > 3)
                dot = 0;
            dot++;

            printf("Loading");
            printf("%-4.*s", dot, "....");
            printf(" %d%%: ", (int)(((i+1)/(float)p->contact_count)*100));

            printf("%s\r", temp);
            fflush(stdout);

            usleep(200000);

            for(int k = 0; k < 100; k++)
                putchar(' ');
            putchar('\r');
            fflush(stdout);
        }   
    }
}

void Save_AddressBook(AddressBook *p)
{
    FILE *fptr = fopen("AddressBook_Save_File.csv", "w");
    if(fptr == NULL)
    {
        printf("Error in opening file!\n");
        return;
    }

    fprintf(fptr, "%d\n", p->contact_count);
    for(int i = 0; i < p->contact_count; i++)
        fprintf(fptr, "%s,%s,%s\n", p->contacts[i].name, p->contacts[i].phone, p->contacts[i].mail);

    fclose(fptr);

    printf("File Saved Successfully\n");
    sleep(2);
    space();
}