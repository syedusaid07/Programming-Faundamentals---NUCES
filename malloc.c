#include <stdio.h>
#include <stdlib.h>

int main ()
{
    int n1,n2;

    printf("\t\t\tEnter Total Customers num: ");
    scanf("%d", &n1);
    int *ptr = (int*)malloc(n1 * sizeof(int));
    if(ptr == NULL)
    {
        printf("\t\t\tMemory Not Allocated\n");
        return 1;
    }
    for (int i=0; i<n1; i++)
    {
        printf("\n\t\t\tEnter %d Customer Id: ", i+1);
        scanf("%d", &ptr[i]);
    }

    printf("\n\t\t\tOutput\n");
    for (int i=0; i<n1; i++)
    {
        printf("\n\t\t\t%d Customer Id : [%d]", i+1, ptr[i]);
    }

    printf("\n\n\t\t\tHow many New customers : ");
    scanf("%d", &n2);

    int *temp = (int*)realloc(ptr, n2 * sizeof(int));
    if(temp == NULL)
    {   
        free(ptr);
        printf("\t\t\tNew member memory not allocated\n");
        return 1;
    }else
    {
        ptr = temp;
     for (int i=n1; i<n2; i++)
     {
        printf("\n\t\t\tEnter %d Customer Id: ", i+1);
        scanf("%d", &ptr[i]);
     }

     for (int i=0; i<n2; i++)
     {
        printf("\n\t\t\t%d Customer Id : [%d]", i+1, ptr[i]);
     }
    
    }
 free(ptr);
 return 0;
}
