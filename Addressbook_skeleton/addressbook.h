#ifndef CONTACT_H
#define CONTACT_H
#define SUCCESS_TEXT "\033[1;32m" // Bold Green
#define DANGER_TEXT  "\033[1;31m" // Bold Red
#define RESET        "\033[0m" // REST
#include<stdio.h>
#include<string.h>
#include<ctype.h>


struct Contact{
    char name[50];
    char phone[15];
    char email[50];
};

struct AddressBook {
    struct Contact contacts[100];
    int contactCount;
    int index_record[100];
    int ir_size;
};

int validation_name(char *name);
int validation_phone(struct AddressBook *addressBook,char *phone);
int validation_email(struct AddressBook *addressBook,char *email);
int display(struct AddressBook *addressBook,int i);
int search_validation_phone(struct AddressBook *addressBook,char *search_phone);
int search_validation_email(struct AddressBook *addressBook,char *search_email);
void add_contact(struct AddressBook *addressBook);
void search_contact(struct AddressBook *addressBook);
void edit_contact(struct AddressBook *addressBook);
void delete_contact(struct AddressBook *addressBook);
void list_contacts(struct AddressBook *addressBook);
void save_contacts(struct AddressBook *addressBook);
void fetch_contacts(struct AddressBook *addressBook);

#endif
