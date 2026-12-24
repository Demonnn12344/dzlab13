#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void)
{
    double a[100];
    int n, first = -1, second = -1;

    printf("Enter array size (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
    {
        puts("Invalid array size.");
        return 1;
    }

    printf("Enter array elements: ");
    for (int i = 0; i < n; i++)
    {
        if (scanf("%lf", &a[i]) != 1)
        {
            puts("Invalid element.");
            return 1;
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (a[i] < 0)
        {
            if (first == -1)
                first = i;
            else
            {
                second = i;
                break;
            }
        }
    }

    if (second == -1)
    {
        puts("Fewer than two negative elements.");
        return 0;
    }

    int count = second - first - 1;
    if (count == 0)
    {
        puts("No elements between the first two negative elements.");
        return 0;
    }

    double sum = 0;
    for (int i = first + 1; i < second; i++)
        sum += a[i];

    printf("Average: %.2f\n", sum / count);
    return 0;
}
