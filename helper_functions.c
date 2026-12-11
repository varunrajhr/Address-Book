#include "addressbook.h"

void space()
{
    for(int i = 0; i < 50; i++)
        putchar('\n');
}

int validate_name(char str[])
{
    while(*str)
    {
        if(*str != ' ' && (!isalpha(*str)))
            return 1;
        str++;
    }
    if(getchar() != '\n')
    {
        while(getchar() != '\n');
        return 2;
    }
    return 0;
}

int validate_phone(char str[])
{
    char *temp = str;
    while(*temp)
        if(!isdigit(*temp++))
            return 1; // Invalid Phone

    if(strlen(str) < 10)
        return 2; // Phone Number incomplete

    if(getchar() != '\n')
    {
        while(getchar() != '\n');
        return 3; // Exceeds maximum length
    }

    return 0;
}

int check_phone_duplicates(char str[], AddressBook *p)
{
    for(int i = 0; i < p->contact_count; i++)
    {
        if(!strcmp(p->contacts[i].phone, str))
            return 1;
    }
    return 0;
}

int validate_mail(char str[])
{
    if(getchar() != '\n')
    {
        while(getchar() != '\n');
        return 2;
    }

    char *pAt = str;
    char *pDot = str;
    char *pNull = str;
    char *pLow = str;

    while(*pLow)
    {
        if(isupper(*pLow))
            *pLow += 32;
        pLow++;
    }

    while(*pAt && *++pAt != '@');
    while(*pDot && *++pDot != '.');
    while(*++pNull);

    if(pDot - pAt < 2 || pNull - pDot < 2)
        return 1;

    while(str < pAt)
        if(!isalnum(*str++))
            return 3;

    while(*++str)
        if(!islower(*str) && *str != '.')
            return 1;

    return 0;
}

int check_mail_duplicates(char str[], AddressBook *p)
{
    for(int i = 0; i < p->contact_count; i++)
        if(!strcmp(p->contacts[i].mail, str))
            return 1;
    return 0;
}

void display(ContactInfo *p, int ind)
{
    printf("%-5d%-25s%-15s%-50s\n", ind, p->name, p->phone, p->mail);
}

void heading()
{
    putchar('\n');
    for(int i = 0; i < 95; i++)
        putchar('-');
    putchar('\n');
    printf("%-5s%-25s%-15s%-50s\n","No.", "Name", "Phone No.", "EMail ID");
    for(int i = 0; i < 95; i++)
        putchar('-');
    putchar('\n');
}

void line()
{
    for(int i = 0; i < 95; i++)
        putchar('-');
    putchar('\n');
    putchar('\n');
}

void wait()
{
    printf("Press Enter to continue\n");
    while(getchar() != '\n');
}
