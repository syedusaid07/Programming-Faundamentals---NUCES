#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, more, i, total = 0;
    int *id, *tickets;

    printf("Enter number of bookings: ");
    scanf("%d", &n);

    id = (int *)malloc(n * sizeof(int));
    tickets = (int *)malloc(n * sizeof(int));
    if (id == NULL || tickets == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter booking ID and tickets: ");
        scanf("%d %d", &id[i], &tickets[i]);
    }

    printf("Enter number of additional bookings: ");
    scanf("%d", &more);

    id = (int *)realloc(id, (n + more) * sizeof(int));
    tickets = (int *)realloc(tickets, (n + more) * sizeof(int));
    if (id == NULL || tickets == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = n; i < n + more; i++)
    {
        printf("Enter booking ID and tickets: ");
        scanf("%d %d", &id[i], &tickets[i]);
    }
    n = n + more;

    printf("\nBooking Records\n");
    for (i = 0; i < n; i++)
    {
        printf("Booking ID: %d  Tickets: %d\n", id[i], tickets[i]);
        total = total + tickets[i];
    }
    printf("Total tickets booked: %d\n", total);

    free(id);
    free(tickets);
    return 0;
}
