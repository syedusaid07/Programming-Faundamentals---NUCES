#include <stdio.h>

struct Customer {
    int id;
    char name[50];
    float units;
    float rate;
};

void calculateBill(struct Customer c) 
{
    float bill = c.units * c.rate;   

    printf("\nElectricity Bill\n");
    printf("Customer ID   : %d\n", c.id);
    printf("Customer name : %s\n", c.name);
    printf("Units used    : %.2f\n", c.units);
    printf("Rate per unit : %.2f\n", c.rate);
    printf("Total bill    : %.2f\n", bill);
}

int main() 
{
    struct Customer c;

    printf("Enter customer ID: ");
    scanf("%d", &c.id);

    printf("Enter customer name: ");
    scanf(" %[^\n]", c.name);

    printf("Enter units consumed: ");
    scanf("%f", &c.units);

    printf("Enter per unit rate: ");
    scanf("%f", &c.rate);

    calculateBill(c);   

    return 0;
}