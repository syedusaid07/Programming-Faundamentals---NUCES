#include <stdio.h>

struct Owner {
    int ownerId;
    char ownerName[50];
    char contact[20];
};

struct Vehicle {
    char regNumber[20];
    char model[30];
    int year;
    struct Owner owner;   
};

int main() 
{
    struct Vehicle v;      
    struct Vehicle *ptr;    
    printf("Enter registration number: ");
    scanf(" %[^\n]", v.regNumber);

    printf("Enter vehicle model: ");
    scanf(" %[^\n]", v.model);

    printf("Enter manufacturing year: ");
    scanf("%d", &v.year);

    printf("Enter owner ID: ");
    scanf("%d", &v.owner.ownerId);

    printf("Enter owner name: ");
    scanf(" %[^\n]", v.owner.ownerName);

    printf("Enter owner contact number: ");
    scanf(" %[^\n]", v.owner.contact);

    ptr = &v;  

    printf("\nVehicle Information\n");
    printf("Registration number : %s\n", ptr->regNumber);
    printf("Model               : %s\n", ptr->model);
    printf("Manufacturing year  : %d\n", ptr->year);

    printf("\nOwner Information\n");
    printf("Owner ID            : %d\n", ptr->owner.ownerId);      
    printf("Owner name          : %s\n", ptr->owner.ownerName);
    printf("Contact number      : %s\n", ptr->owner.contact);

    return 0;
}