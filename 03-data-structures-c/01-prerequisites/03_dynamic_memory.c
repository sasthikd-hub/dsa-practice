#include <stdio.h>
#include <stdlib.h>

int main(void)
{

    int n, m;
    int *arr;
    int sum = 0;

    printf("Enter size: ");

    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Invalid size\n");
        return 1;
    }

    arr = (int *)malloc(n * sizeof(int));

    if (arr == NULL)
    {
        printf("Allocation unsuccessful\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        scanf("%d", arr + i);
        sum += *(arr + i);
    }

    printf("Sum: %d\n", sum);
    printf("average: %.2f\n", (float)sum / n);

    printf("new size");
    if (scanf("%d", &m) != 1 || m < 1)
    {
        printf("Invalid size!\n");
        free(arr);
        return 1;
    }
    else
    {
        int *temp = (int *)realloc(arr, (m) * sizeof(int));

        if (temp == NULL)
        {
            printf("Allocation unsuccessful\n");
            free(arr);
            return 1;
        }
        arr = temp;
    }

    if (m > n)
    {
        for (int i = 0; i < m - n; i++)
        {
            scanf("%d", arr + n + i);
            sum += *(arr + n + i);
        }
    }
    else
    {
        sum = 0;
        for (int i = 0; i < m; i++)
        {

            sum += *(arr + i);
        }
    }

    printf("Sum: %d\n", sum);
    printf("average: %.2f\n", (float)sum / (m));

    free(arr);

    return 0;
}