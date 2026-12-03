#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, more, i, total = 0;
    int *vehicle, *hours;

    printf("Enter number of vehicles: ");
    scanf("%d", &n);

    vehicle = (int *)calloc(n, sizeof(int));
    hours = (int *)calloc(n, sizeof(int));
    if (vehicle == NULL || hours == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter vehicle number and parking hours: ");
        scanf("%d %d", &vehicle[i], &hours[i]);
    }

    printf("Enter number of additional vehicles: ");
    scanf("%d", &more);

    vehicle = (int *)realloc(vehicle, (n + more) * sizeof(int));
    hours = (int *)realloc(hours, (n + more) * sizeof(int));
    if (vehicle == NULL || hours == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = n; i < n + more; i++)
    {
        hours[i] = 0;
        printf("Enter vehicle number and parking hours: ");
        scanf("%d %d", &vehicle[i], &hours[i]);
    }
    n = n + more;

    printf("\nParking Records\n");
    for (i = 0; i < n; i++)
    {
        printf("Vehicle No: %d  Hours: %d\n", vehicle[i], hours[i]);
        total = total + hours[i];
    }
    printf("Total parking hours: %d\n", total);

    free(vehicle);
    free(hours);
    return 0;
}
