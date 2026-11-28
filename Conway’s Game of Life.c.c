#include <stdio.h>
#include <stdlib.h>

int **createGrid(int n)
{
    int **grid = malloc(n * sizeof(int *));
    if (grid == NULL)
        return NULL;

    for (int i = 0; i < n; i++)
    {
        grid[i] = malloc(n * sizeof(int));

        if (grid[i] == NULL)
        {
            for (int j = 0; j < i; j++)
                free(grid[j]);

            free(grid);
            return NULL;
        }
    }

    return grid;
}

void freeGrid(int **grid, int n)
{
    if (grid == NULL)
        return;

    for (int i = 0; i < n; i++)
        free(grid[i]);

    free(grid);
}

void displayGrid(int **grid, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%d ", grid[i][j]);

        printf("\n");
    }
}

int main(int argc, char *argv[])
{
    FILE *fp;
    int n, generations;
    int **curr_grid, **next_grid;

    if (argc != 2)
    {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL)
    {
        printf("Error: Could not open the input file.\n");
        return 1;
    }

    if (fscanf(fp, "%d", &n) != 1 ||
        fscanf(fp, "%d", &generations) != 1 ||
        n <= 0 || generations < 0)
    {
        printf("Error: Invalid grid size or generation count.\n");
        fclose(fp);
        return 1;
    }

    curr_grid = createGrid(n);
    next_grid = createGrid(n);

    if (curr_grid == NULL || next_grid == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        fclose(fp);
        return 1;
    }

    /*
       5. Read the starting grid.
       
    */
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            char ch;

            if (fscanf(fp, " %c", &ch) != 1 || (ch != '0' && ch != '1'))
            {
                printf("Error: Invalid or incomplete grid data.\n");
                freeGrid(curr_grid, n);
                freeGrid(next_grid, n);
                fclose(fp);
                return 1;
            }

            curr_grid[i][j] = ch - '0';
        }
    }

    fclose(fp);

    for (int g = 0; g < generations; g++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                int neighbors = 0;

                for (int x = -1; x <= 1; x++)
                {
                    for (int y = -1; y <= 1; y++)
                    {
                        int r = i + x;
                        int c = j + y;

                        if (x == 0 && y == 0)
                            continue;

                        if (r >= 0 && r < n && c >= 0 && c < n)
                        {
                            if (curr_grid[r][c] == 1)
                                neighbors++;
                        }
                    }
                }

                if (curr_grid[i][j] == 1)
                {
                    if (neighbors == 2 || neighbors == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
                else
                {
                    if (neighbors == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
            }
        }

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
                curr_grid[i][j] = next_grid[i][j];
        }
    }

    printf("Final grid after %d generation(s):\n", generations);
    displayGrid(curr_grid, n);

    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);

    return 0;
}
