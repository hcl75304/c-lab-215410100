#include <stdio.h>
#include "bonus.h"

int main(void)
{
    int scores[] = {0, 25, 64, 81, 100};
    int expected[] = {0, 50, 80, 90, 100};
    int count = sizeof(scores) / sizeof(scores[0]);
    int i;

    for (i = 0; i < count; i++) {
        int actual = curve(scores[i]);
        if (actual != expected[i]) {
            printf("FAIL curve(%d): expected %d, got %d\n",
                   scores[i], expected[i], actual);
            return 1;
        }
        printf("PASS curve(%d) = %d\n", scores[i], actual);
    }

    printf("Passed %d / %d bonus tests\n", count, count);
    return 0;
}
