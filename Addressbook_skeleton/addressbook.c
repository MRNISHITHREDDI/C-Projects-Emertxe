#include "addressbook.h"

int validation_name(char name[]){
    for(int i=0;name[i];i++){
        if(!(name[i] >= 'A' && name[i] <='Z' || name[i] >= 'a' && name[i] <= 'z' || name[i] == ' ')){
            printf(DANGER_TEXT"\n⚠️  Please enter only alphabetic characters.\n"RESET);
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
                printf(DANGER_TEXT"\n⚠️   Please enter a valid phone number.\n"RESET);
                return 1;
            }
        }
        for(int i=0;i<addressBook->contactCount;i++){
            if(strcmp(addressBook->contacts[i].phone,phone) == 0){
                printf(DANGER_TEXT"\n⚠️   This phone number already exists in the address book.\n"RESET);
                return 1;
            }
        }
        return 0;
    }else{
        printf(DANGER_TEXT"\n⚠️   Please enter a valid phone number.\n"RESET);
        return 1;
    }
}

int validation_email(struct AddressBook *addressBook,char email[]){
    char *email_res = strchr(email,'@');
    char *email_com = strstr(email,".com");
    if(email_res != 0){
        int email_res1 = isalnum(*(email_res-1))!=0 && isalpha(*(email_res+1))!=0;
        for(int i=0;i<email[i];i++){
            if(email[i] == '@'){
                break;
            }
            if(!islower(email[i])){
                printf(DANGER_TEXT"⚠️   Please enter a valid email address.\n"RESET);
                return 1;
            }
        }
        for(int i=0;i<addressBook->contactCount;i++){
            if(strcmp(addressBook->contacts[i].email,email) == 0){
                printf(DANGER_TEXT"\n⚠️   This Email address already exists in the address book.\n"RESET);
                return 1;
            }
        }
        if(email[0] != '@' && email_res1 != 0 && email_com != NULL){
            if(strcmp(email_com,".com") == 0){
                return 0;
            }
        }
        printf(DANGER_TEXT"⚠️  Please enter a valid email address.\n"RESET);
        return 1;
    }else{
        printf(DANGER_TEXT"⚠️  Please enter a valid email address.\n"RESET);
        return 1;
    }
}

int search_validation_phone(struct AddressBook *addressBook,char *search_phone){
    int i=0;
    if((search_phone[0] >= '6' && search_phone[0] <= '9')){
        for(i=0;search_phone[i];i++){
            if(!(search_phone[i] >= '0' && search_phone[i] <= '9')){
                printf(DANGER_TEXT"\n⚠️   Please enter a valid phone number.\n"RESET);
                return 1;
            }
        }
    }else{
        printf(DANGER_TEXT"\n⚠️   Please enter a valid phone number.\n"RESET);
        return 1;
    }
}

int search_validation_email(struct AddressBook *AddressBook,char *search_email){
    if(!isalpha(search_email[0])){
        printf(DANGER_TEXT"\nPlease enter a valid email address.\n"RESET);
        return 1;
    }
    return 0;
}

int display(struct AddressBook *addressBook,int i){
    if(addressBook->ir_size == 0){
    printf("+-------+--------------------+----------------+--------------------------------+\n");     
    printf("| %-5s | %-18s | %-14s | %-30s |\n","Index", "Name", "Phone Number", "Email");
    printf("+-------+--------------------+----------------+--------------------------------+\n");
    }
    printf("| %-5d | %-18s | %-14s | %-30s |\n",addressBook->ir_size+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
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
        email_result = validation_email(addressBook,email);
    }while(email_result != 0);


    // Inserting Contact to Contacts Book
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);

    printf(SUCCESS_TEXT"\nContact has been added successfully.\n"RESET);

    // Incrementing Contact Count after adding
    addressBook->contactCount += 1;
}

void search_contact(struct AddressBook *addressBook)
{
    addressBook->ir_size = 0;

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
            int i;
            for(i=0;i<addressBook->contactCount;i++){
                if(strcasestr(addressBook->contacts[i].name,search_name) != NULL){
                    flag = 1;
                    display(addressBook,i);
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;
                }
            }
            if(flag == 0){
                printf(SUCCESS_TEXT"\nContact Not Found.\n"RESET);
            }
        }
        break;
    case 2:
        char search_phone[15];
        int search_phone_res;
        do{
            printf("Enter Contact phone : ");
            scanf(" %[^\n]",search_phone);
            search_phone_res = search_validation_phone(addressBook,search_phone);
        }while(search_phone_res != 0);

        if(search_phone_res == 0){
            int flag =0;
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcasestr(addressBook->contacts[i].phone,search_phone) != NULL){
                    flag = 1;
                    display(addressBook,i);
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;
                }
            }
            if(flag == 0){
                printf(SUCCESS_TEXT"\nContact Not Found.\n"RESET);
            }
        }
        break;
    case 3:
        char search_email[50];
        int search_email_res;
        do{
            printf("Enter Contact email : ");
            scanf(" %[^\n]",search_email);
            search_email_res = search_validation_email(addressBook,search_email);
        }while(search_email_res != 0);
        
        if(search_email_res == 0){
            int flag =0;
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcasestr(addressBook->contacts[i].email,search_email) != NULL){
                    flag = 1;
                    display(addressBook,i);
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;
                }
            }
            if(flag == 0){
                printf(SUCCESS_TEXT"\nContact Not Found.\n"RESET);
            }
        }
        break;
    default:
        break;
    }
}
void edit_contact(struct AddressBook *addressBook)
{

    search_contact(addressBook);

    int editcontact = addressBook->index_record[addressBook->ir_size - 1];

    if(addressBook->ir_size > 1){
        int select_contact;
        printf("Select the Contact : ");
        scanf("%d",&select_contact);
        if(select_contact < 1 || select_contact > addressBook->ir_size){
            printf(SUCCESS_TEXT"Invalid contact selection.\n"RESET);
            return;
        }
        editcontact = addressBook->index_record[select_contact - 1];
    }

    printf("\nContact Modification Menu\n");
    printf("1. Edit Name\n");
    printf("2. Edit phone number\n");
    printf("3. Edit email address\n");
    printf("4. Exit\n");
    printf("Enter your choice : ");

    int choice;
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
            char new_name[50];
            int newname_res;
            do{
                printf("Enter new name : ");
                scanf(" %[^\n]",new_name);
                newname_res = validation_name(new_name);
            }while(newname_res != 0);

            strcpy(addressBook->contacts[editcontact].name,new_name);
            printf(SUCCESS_TEXT"\nContact Updated Successfully.\n"RESET);
            break;
        case 2:
            char new_phone[15];
            int newphone_res;
            do{
                printf("Enter new phone number : ");
                scanf(" %[^\n]",new_phone);
                newphone_res = validation_phone(addressBook,new_phone);
            }while(newphone_res != 0);

            strcpy(addressBook->contacts[editcontact].phone,new_phone);
            printf(SUCCESS_TEXT"\nContact Updated Successfully.\n"RESET);
            break;
        case 3:
            char new_email[15];
            int newemail_res;
            do{
                printf("Enter new email address : ");
                scanf(" %[^\n]",new_email);
                newphone_res = validation_email(addressBook,new_email);
            }while(newemail_res != 0);

            strcpy(addressBook->contacts[editcontact].email,new_email);
            printf(SUCCESS_TEXT"\nContact Updated Successfully.\n"RESET);
            break;
        case 4:
            break;
        default:
            printf(DANGER_TEXT"\nInvalid choice. Please try again\n"RESET);
    }
}

void delete_contact(struct AddressBook *addressBook)
{
    search_contact(addressBook);

    if(addressBook->ir_size == 0){
        return;
    }

    int select_contact=1;

    if(addressBook->ir_size > 1){
        printf("Select the contact to delete : ");
        scanf("%d", &select_contact);

        if(select_contact < 1 || select_contact > addressBook->ir_size){
            printf(DANGER_TEXT"Invalid contact selection.\n"RESET);
            return;
        }
    }

    int delete_index = addressBook->index_record[select_contact - 1];

    if(addressBook->ir_size > 0){
        char confirmation[20];
        printf("\nAre you sure you want to delete this contact? [Yes/No] : ");
        scanf(" %s",confirmation);
        if(strcmp(confirmation,"Yes") == 0){
            for(int i=delete_index;i<addressBook->contactCount-1;i++){
                strcpy(addressBook->contacts[i].name,addressBook->contacts[i+1].name);
                strcpy(addressBook->contacts[i].phone,addressBook->contacts[i+1].phone);
                strcpy(addressBook->contacts[i].email,addressBook->contacts[i+1].email);
            }
            printf(SUCCESS_TEXT"\nContact deleted successfully.\n"RESET);
            addressBook->contactCount -=1;
        }
    }
}

void list_contacts(struct AddressBook *addressBook)
{

    if(addressBook->contactCount == 0){
        printf(SUCCESS_TEXT"\nNo Contacts Found.\n"RESET);
        return;
    }

    int option;
    printf("Choose the field to sort contacts by:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d",&option);

    switch(option){
        case 1:
            for(int i=0;i<addressBook->contactCount -1;i++){
                for(int j=0;j<addressBook->contactCount-1;j++){
                    if(strcmp(addressBook->contacts[j].name, addressBook->contacts[j+1].name) > 0){    
                        struct Contact temp;
                        temp=addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                }
            }
        }
            break;
        case 2:
            for(int i=0;i<addressBook->contactCount -1;i++){
                for(int j=0;j<addressBook->contactCount-1;j++){
                    if(strcmp(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone) > 0){    
                        struct Contact temp;
                        temp=addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                }
            }
        }
            break;
        case 3:
            for(int i=0;i<addressBook->contactCount -1;i++){
                for(int j=0;j<addressBook->contactCount-1;j++){
                    if(strcmp(addressBook->contacts[j].email, addressBook->contacts[j+1].email) > 0){    
                        struct Contact temp;
                        temp=addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                }
            }
        }
            break;
        default:
            printf(DANGER_TEXT"Choose valid option!!\n"RESET);
    }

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


void save_contacts(struct AddressBook *addressBook){
    FILE *fptr = fopen("database.csv","w");
    // Operations 

    if(fptr == NULL){
        printf(DANGER_TEXT"\nFile Opening Failed.\n"RESET);
        return;
    }

    fprintf(fptr,"%d\n",addressBook->contactCount);
    
    for(int i = 0; i < addressBook->contactCount; i++){
        fprintf(fptr, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    
    fclose(fptr);
}


void fetch_contacts(struct AddressBook *addressBook){
    FILE *fptr = fopen("database.csv","r");
    // Operations 
    
    if(fptr == NULL){
        printf(DANGER_TEXT"\nFile Opening Failed.\n"RESET);
        return;
    }

    fscanf(fptr,"%d\n",&addressBook->contactCount);

    for(int i = 0; i < addressBook->contactCount; i++){
        fscanf(fptr, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fptr);
}