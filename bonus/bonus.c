#include "bonus.h"
#include <math.h>

int curve(int score)
{
    return (int)(sqrt((double)score) * 10.0);
}

void bubble_sort_count(int a[], int n, int *swaps)
{
    int i, j;

    *swaps = 0;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                (*swaps)++;
            }
        }
    }
}
