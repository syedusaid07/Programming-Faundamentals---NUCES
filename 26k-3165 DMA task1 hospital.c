#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num, more, i, total = 0;
    int *reg, *days;

    printf("Enter number of patients: ");
    scanf("%d", &num);

    reg = (int *)malloc(num * sizeof(int));
    days = (int *)malloc(num * sizeof(int));
    if (reg == NULL || days == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = 0; i < num; i++)
    {
        printf("Enter registration number and days: ");
        scanf("%d %d", &reg[i], &days[i]);
    }

    printf("Enter number of additional patients: ");
    scanf("%d", &more);

    reg = (int *)realloc(reg, (num + more) * sizeof(int));
    days = (int *)realloc(days, (num + more) * sizeof(int));
    if (reg == NULL || days == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = num; i < num +more; i++)
    {
        printf("Enter registration number and days: ");
        scanf("%d %d", &reg[i], &days[i]);
    }
    num = num + more;

    printf("\nPatient Records\n");
    for (i = 0; i<num; i++)
    {
        printf("Reg No: %d  Days: %d\n", reg[i], days[i]);
        total = total + days[i];
    }
    printf("Total admitted days: %d\n", total);

    free(reg);
    free(days);
    return 0;
}
