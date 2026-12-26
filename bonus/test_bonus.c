#include <stdio.h>
#include "bonus.h"

static int check_sort_case(const char *name, int actual[], const int expected[],
                           int n, int expected_swaps)
{
    int swaps = -1;
    int sorted = 1;
    int i;

    bubble_sort_count(actual, n, &swaps);
    for (i = 0; i < n; i++) {
        if (actual[i] != expected[i]) {
            sorted = 0;
        }
    }

    if (sorted && swaps == expected_swaps) {
        printf("PASS bubble_sort_count %s (swaps=%d)\n", name, swaps);
        return 1;
    }

    printf("FAIL bubble_sort_count %s (expected swaps=%d, got %d; sorted=%s)\n",
           name, expected_swaps, swaps, sorted ? "yes" : "no");
    return 0;
}

int main(void)
{
    int scores[] = {0, 25, 64, 81, 100};
    int expected[] = {0, 50, 80, 90, 100};
    int count = sizeof(scores) / sizeof(scores[0]);
    int i;
    int passed = 0;
    int total = 0;
    int sorted[] = {1, 2, 3, 4};
    int sorted_expected[] = {1, 2, 3, 4};
    int reversed[] = {4, 3, 2, 1};
    int reversed_expected[] = {1, 2, 3, 4};
    int general[] = {3, 1, 4, 2};
    int general_expected[] = {1, 2, 3, 4};
    int duplicates[] = {3, 1, 2, 1};
    int duplicates_expected[] = {1, 1, 2, 3};

    for (i = 0; i < count; i++) {
        int actual = curve(scores[i]);
        if (actual != expected[i]) {
            printf("FAIL curve(%d): expected %d, got %d\n",
                   scores[i], expected[i], actual);
            return 1;
        }
        printf("PASS curve(%d) = %d\n", scores[i], actual);
        passed++;
        total++;
    }

    total++;
    passed += check_sort_case("already sorted", sorted, sorted_expected, 4, 0);
    total++;
    passed += check_sort_case("reverse order", reversed, reversed_expected, 4, 6);
    total++;
    passed += check_sort_case("general", general, general_expected, 4, 3);
    total++;
    passed += check_sort_case("duplicates", duplicates, duplicates_expected, 4, 4);

    printf("Passed %d / %d bonus tests\n", passed, total);
    return passed == total ? 0 : 1;
}
