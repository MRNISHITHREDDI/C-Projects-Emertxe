#include "addressbook.h"

int validation_name(char name[]){
    for(int i=0;name[i];i++){
        if(!(name[i] >= 'A' && name[i] <='Z' || name[i] >= 'a' && name[i] <= 'z' || name[i] == ' ')){
            printf("⚠️ Please enter only alphabetic characters.\n");
            return 1;
        }
    }
    return 0;
}

int validation_phone(struct AddressBook *addressBook,char phone[]){
    int phone_digits = strlen(phone);
    if(phone_digits == 10){
        for(int i=0;phone[i];i++){
            if(!((phone[0] >= '6' && phone[0] <= '9') && phone[i] >= '0' && phone[i] <= '9')){
                printf("⚠️ Please enter a valid phone number.\n");
                return 1;  
            }
            
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].phone,phone) == 0){
                    printf("⚠️ This phone number already exists in the address book.\n");
                    return 1;
                }
            }
        }
        return 0;
    }else{
        printf("⚠️ Please enter a valid phone number.\n");
        return 1;
    }
}

int validation_email(char email[]){
    char *email_res = strchr(email,'@');
    char *email_com = strstr(email,".com");
    if(email_res != 0){
        int email_res1 = isalnum(*(email_res-1))!=0 && isalpha(*(email_res+1))!=0;
        for(int i=0;email[i];i++){
            if(isalpha(email[i]) && !islower(email[i])){
                printf("⚠️ Please enter a valid email address.\n");
                return 1;
            }
        }
        if(email[0] != '@' && email_res1 != 0 && email_com != NULL){
            if(strcmp(email_com,".com") == 0){
                return 0;
            }
        }
        printf("⚠️ Please enter a valid email address.\n");
        return 1;
    }else{
        printf("⚠️ Please enter a valid email address.\n");
        return 1;
    }
}

int display(struct AddressBook *addressBook,int i){
    printf("+-------+--------------------+----------------+--------------------------------+\n");     
    printf("| %-5s | %-18s | %-14s | %-30s |\n","Index", "Name", "Phone Number", "Email");
    printf("+-------+--------------------+----------------+--------------------------------+\n");
    printf("| %-5d | %-18s | %-14s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    //printf("| %-5s | %-18s | %-14s | %-30s |\n", "", "", "", "");
    printf("+-------+--------------------+----------------+--------------------------------+\n");
}

void add_contact(struct AddressBook *addressBook)
{
    char name[50];
    int name_result;
    do{
        printf("\nEnter contact name : ");
        scanf(" %[^\n]",name);   
        name_result = validation_name(name);
    }while(name_result != 0);
    
    
    char phone[15];
    int phone_result;
    do{
        printf("Enter Phone Number : ");
        scanf(" %[^\n]",phone);
        phone_result = validation_phone(addressBook,phone);
    }while(phone_result != 0);
    
    
    char email[50];
    int email_result;
    do{
        printf("Enter email address : ");
        scanf(" %[^\n]",email);
        email_result = validation_email(email);
    }while(email_result != 0);


    // Inserting Contact to Contacts Book
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);

    printf("\nContact has been added successfully.\n");

    // Incrementing Contact Count after adding
    addressBook->contactCount += 1;
}

void search_contact(struct AddressBook *addressBook)
{
    printf("\nSearch Contact Menu :\n");
    printf("1. Search by name\n");
    printf("2. Search by phone\n");
    printf("3. Search by email\n");
    printf("Enter your choice : ");

    int choice;
    scanf("%d",&choice);
    switch (choice)
    {
    case 1:
        char search_name[50];
        int search_name_res;
        do{
            printf("Enter Contact name : ");
            scanf(" %[^\n]",search_name);
            search_name_res = validation_name(search_name);
        }while(search_name_res !=0);
        
        if(search_name_res == 0){
            int flag =0;
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].name,search_name) == 0){
                    flag = 1;
                    display(addressBook,i);
                }
            }
            if(flag == 0){
                printf("Contact Not Found.\n");
            }
        }
        break;
    case 2:
        char search_phone[15];
        int search_phone_res;
        do{
            printf("Enter Contact phone : ");
            scanf(" %[^\n]",search_phone);
            search_phone_res = validation_name(search_name);
        }while(search_phone_res != 0);

        if(search_phone_res == 0){
            int flag =0;
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].phone,search_phone) == 0){
                    flag = 1;
                    display(addressBook,i);
                    break;
                }
            }
            if(flag == 0){
                printf("Contact Not Found.\n");
            }
        }
        break;
    case 3:
        char search_email[50];
        int search_email_res;
        do{
            printf("Enter Contact email : ");
            scanf(" %[^\n]",search_email);
            search_email_res = validation_email(search_email);
        }while(search_email_res != 0);
        
        if(search_email_res == 0){
            int flag =0;
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].email,search_email) == 0){
                    flag = 1;
                    display(addressBook,i);
                    break;
                }
            }
            if(flag == 0){
                printf("Contact Not Found.\n");
            }
        }
        break;
    default:
        break;
    }
}
void edit_contact(struct AddressBook *addressBook)
{
    printf("\nContact Modification Menu\n");
    printf("1. Search by name\n");
    printf("2. Search by phone\n");
    printf("3. Search by email\n");
    printf("Enter your choice : ");

    int choice;
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
            break;
        default:
            printf("no");
    }
}
void delete_contact(struct AddressBook *addressBook)
{

}
void list_contacts(struct AddressBook *addressBook)
{
    printf("\nList of all address book contacts:\n\n");
    printf("+-------+--------------------+----------------+--------------------------------+\n");     
    printf("| %-5s | %-18s | %-14s | %-30s |\n","Index", "Name", "Phone Number", "Email");
    printf("+-------+--------------------+----------------+--------------------------------+\n");
    for(int i=0;i<addressBook->contactCount;i++){
        printf("| %-5d | %-18s | %-14s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        printf("| %-5s | %-18s | %-14s | %-30s |\n", "", "", "", "");
    }
    printf("+-------+--------------------+----------------+--------------------------------+\n");
}

