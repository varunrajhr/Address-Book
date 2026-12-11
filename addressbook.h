#ifndef ADDRESSBOOKLIB_H
#define ADDRESSBOOKLIB_H

#define MAX_CONTACTS 100

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>

typedef struct{
    char name[25];
    char phone[12];
    char mail[50];
}ContactInfo;

typedef struct{
    ContactInfo contacts[MAX_CONTACTS];
    int contact_count;
}AddressBook;

void space();
void heading();
void line();
void wait();

int validate_name(char *);
int validate_phone(char *);
int validate_mail(char *);
int check_phone_duplicates(char str[], AddressBook *p);
int check_mail_duplicates(char str[], AddressBook *p);

void create_contact(AddressBook *);
void display(ContactInfo *, int);
void display_all(AddressBook *);
int search_contact(AddressBook *);
void edit_contact_search(AddressBook *);
void edit_contact(AddressBook *, int);
void delete_contact(AddressBook *);

int Load_AddressBook(AddressBook *);
void Save_AddressBook(AddressBook *);

#endif