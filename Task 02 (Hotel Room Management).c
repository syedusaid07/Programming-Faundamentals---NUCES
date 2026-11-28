#include <stdio.h>

struct Room 
{
    int roomNumber;
    char type[30];
    int occupants;
    float rent;
};

int main() {
    struct Room rooms[5];  
    float totalRent = 0;
    int i;

    for (i=0; i<5; i++) {
        printf("\nEnter details of room %d\n", i + 1);

        printf("Room number: ");
        scanf("%d", &rooms[i].roomNumber);

        printf("Room type: ");
        scanf(" %[^\n]", rooms[i].type);

        printf("Number of occupants: ");
        scanf("%d", &rooms[i].occupants);

        printf("Daily rent: ");
        scanf("%f", &rooms[i].rent);

        totalRent = totalRent + rooms[i].rent;   
    }

    printf("\nRoom Records\n");
    for (i=0; i<5; i++) {
        printf("\nRoom %d\n", i + 1);
        printf("Room number : %d\n", rooms[i].roomNumber);
        printf("Room type   : %s\n", rooms[i].type);
        printf("Occupants   : %d\n", rooms[i].occupants);
        printf("Daily rent  : %.2f\n", rooms[i].rent);
    }

    printf("\nTotal daily rent of all rooms: %.2f\n", totalRent);

    return 0;
}