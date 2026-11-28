#include <stdio.h>
#include <stdlib.h>

struct Book {
    int id;
    char title[100];
    float price;
    int quantity;
};

struct Book *allocateBooks(int n) {
    struct Book *ptr = (struct Book *)malloc(n * sizeof(struct Book));
    return ptr;
}

void inputBooks(struct Book *books, int n) {
    int i;
    for (i=0; i<n; i++) {
        printf("\nEnter Book %d:\n", i+1);
        printf("Enter ID: ");
        scanf("%d", &books[i].id);
        printf("Enter Title: ");
        scanf(" %[^\n]", books[i].title);
        printf("Enter Price: ");
        scanf("%f", &books[i].price);
        printf("EnterQuantity: ");
        scanf("%d", &books[i].quantity);
    }
}

void displayBooks(struct Book *books, int n) {
    int i;
    printf("\nID | Title | Price | Qty\n");
    for (i=0; i<n; i++) {
        printf("%d | %s | %.2f | %d\n",
               books[i].id, books[i].title, books[i].price, books[i].quantity);
    }
}

float calculateTotalValue(struct Book *books, int n) {
    int i;
    float sum = 0;
    for (i = 0; i < n; i++) 
    {
        sum += books[i].price * books[i].quantity;
    }
    return sum;
}

int findMostExpensive(struct Book *books, int n) {
    int i;
    int maxIdx = 0;
    for (i = 1; i < n; i++) {
        if (books[i].price > books[maxIdx].price) {
            maxIdx = i;
        }
    }
    return maxIdx;
}

float calculateMedianPrice(struct Book *books, int n) 
{
    int i, j;
    float *prices = (float *)malloc(n * sizeof(float));
    if (prices == NULL) {
        printf("Memory allocation failed.\n");
        return 0;
    }

    for (i = 0; i < n; i++) {
        prices[i] = books[i].price;
    }

    for (i=0; i<n-1; i++) 
    {
        for (j=0; j<n-i-1; j++) 
        {
            if (prices[j] > prices[j+1]) 
            {
                float temp = prices[j];
                prices[j] = prices[j+1];
                prices[j+1] = temp;
            }
        }
    }

    float median;
    if (n%2 != 0) {
        median = prices[n/2];
    } else 
    {
        median = (prices[(n/2)-1] + prices[n/2]) / 2;
    }

    free(prices);
    return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    int i;
    float totalCost = 0;
    *reorderCount = 0;

    for (i=0; i<n; i++) 
    {
        if (books[i].quantity < 5) 
        {
            int needed = 10 - books[i].quantity;
            float itemCost = needed * books[i].price * 0.8;
            printf("%s order %d copies - Rs. %.2f\n",
                   books[i].title, needed, itemCost);
            totalCost += itemCost;
            (*reorderCount)++;
        }
    }

    return totalCost;
}

int main() 
{
    int n=0;

    while (1) {
        printf("Number of books: ");
        if (scanf("%d", &n) != 1) 
        {
            while (getchar() != '\n') {
            }
            printf("Enter a valid number.\n");
            continue;
        }
        if (n <= 0) {
            printf("Enter a valid number.\n");
        } else 
        {
            break;
        }
    }

    struct Book *books = allocateBooks(n);
    if (books == NULL) 
    {
        printf("Could not allocate memory.\n");
        return 1;
    }

    inputBooks(books, n);
    displayBooks(books, n);

    float totalVal = calculateTotalValue(books, n);
    printf("\nTotal inventory value: Rs. %.2f\n", totalVal);

    int expIdx = findMostExpensive(books, n);
    printf("Most expensive book: %s (Rs. %.2f)\n",
           books[expIdx].title, books[expIdx].price);

    float median = calculateMedianPrice(books, n);
    printf("Median price: Rs. %.2f\n", median);

    printf("Reorder report (stock below 5, restock to 10 copies):\n");
    int reorderCount = 0;
    float reorderCost = calculateReorderCost(books, n, &reorderCount);

    if (reorderCount == 0) 
    {
        printf("No books need to be reordered.\n");
    } else 
    {
        printf("Books to reorder: %d\n", reorderCount);
        printf("Total reorder cost: Rs. %.2f\n", reorderCost);
    }

    free(books);
    books = NULL;

    return 0;
}