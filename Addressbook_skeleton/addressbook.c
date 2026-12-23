#include "addressbook.h"

int validation_name(char name[]){
    for(int i=0;name[i];i++){
        if(!(name[i] >= 'A' && name[i] <='Z' || name[i] >= 'a' && name[i] <= 'z' || name[i] == ' ')){
            printf("Use only charecters");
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
              return 1;  
            }
            
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].phone,phone) == 0){
                    printf("phone number is already present");
                    return 1;
                }
            }
        }
        return 0;
    }else{
        return 1;
    }
}

int validation_email(char email[]){
    // int email_length = strlen(email);
    // char *email_res = strchr(email,"@");
    // if(email_res == 0){
    //     email_res1 = isalpha(email_res-1)!=0 && isalpha()!=0;
    //     if(email_res1 == 0 ){

    //     }
    // }else{
    //     return 1;
    // }
    return 0;
}

void add_contact(struct AddressBook *addressBook)
{
    char name[50];
    int name_result;
    do{
        printf("Enter name : ");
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
        printf("Enter Email : ");
        scanf(" %[^\n]",email);
        email_result = validation_email(email);
    }while(email_result != 0);

    // Inserting Contact to Contacts Book
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);

    // Incrementing Contact Count after adding
    addressBook->contactCount += 1;
}

void search_contact(struct AddressBook *addressBook)
{

}
void edit_contact(struct AddressBook *addressBook)
{

}
void delete_contact(struct AddressBook *addressBook)
{

}
void list_contacts(struct AddressBook *addressBook)
{

}

