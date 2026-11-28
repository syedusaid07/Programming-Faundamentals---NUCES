#include <stdio.h>


void printEven(int arr[], int index, int size, int printed) {
    if (index == size) {        
        printf("\n");
        return;
    }

    if (arr[index] % 2 == 0) {    
        if (printed > 0) {
            printf(", ");
        }
        printf("%d", arr[index]);
        printed++;
    }

    printEven(arr, index + 1, size, printed);
}

int main() 
{
    int arr[10];
    int i;

    printf("Enter 10 integers: ");
    for (i=0; i<10; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Even numbers: ");
    printEven(arr, 0, 10, 0);  

    return 0;
}