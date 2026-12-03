#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i;
    int *id;
    float *salary, total = 0;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Invalid number of employees");
        return 1;
    }

    id = (int *)calloc(n, sizeof(int));
    salary = (float *)calloc(n, sizeof(float));
    if (id == NULL || salary == NULL)
    {
        printf("Memory not allocated");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter employee ID and salary: ");
        scanf("%d %f", &id[i], &salary[i]);
        total = total + salary[i];
    }

    printf("\nEmployee Records\n");
    for (i = 0; i < n; i++)
    {
        printf("ID: %d  Salary: %.2f\n", id[i], salary[i]);
    }
    printf("Total salary: %.2f\n", total);
    printf("Average salary: %.2f\n", total / n);

    free(id);
    free(salary);
    return 0;
}
