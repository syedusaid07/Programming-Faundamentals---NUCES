#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, more, i, j, cancelID, found = 0;
    int *id;

    printf("Enter number of students: ");
    scanf("%d", &n);

    id = (int *)malloc(n * sizeof(int));
    if (id == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter student ID: ");
        scanf("%d", &id[i]);
    }

    printf("Enter number of additional students: ");
    scanf("%d", &more);

    id = (int *)realloc(id, (n + more) * sizeof(int));
    if (id == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = n; i < n + more; i++)
    {
        printf("Enter student ID: ");
        scanf("%d", &id[i]);
    }
    n = n + more;

    printf("Enter student ID to cancel: ");
    scanf("%d", &cancelID);

    for (i = 0; i < n; i++)
    {
        if (id[i] == cancelID)
        {
            for (j = i; j < n - 1; j++)
            {
                id[j] = id[j + 1];  
            }
            n--;                     
            found = 1;
            break;
        }
    }

    if (found == 1)
        printf("Registration cancelled\n");
    else
        printf("Student ID not found\n");

    printf("\nRemaining Registrations\n");
    for (i = 0; i < n; i++)
    {
        printf("Student ID: %d\n", id[i]);
    }
    printf("Active students: %d\n", n);

    free(id);
    return 0;
}
