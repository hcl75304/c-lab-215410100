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

static int check_early_case(const char *name, const int initial[],
                            const int expected[], int n, int expected_swaps,
                            int expected_early_rounds)
{
    int b5[n];
    int b7[n];
    int b5_swaps = -1;
    int b7_swaps = -1;
    int b7_rounds = -1;
    int b5_rounds = n > 1 ? n - 1 : 0;
    int sorted_b5 = 1;
    int sorted_b7 = 1;
    int i;

    for (i = 0; i < n; i++) {
        b5[i] = initial[i];
        b7[i] = initial[i];
    }

    bubble_sort_count(b5, n, &b5_swaps);
    bubble_sort_early(b7, n, &b7_swaps, &b7_rounds);

    for (i = 0; i < n; i++) {
        if (b5[i] != expected[i]) {
            sorted_b5 = 0;
        }
        if (b7[i] != expected[i]) {
            sorted_b7 = 0;
        }
    }

    if (sorted_b5 && sorted_b7 && b5_swaps == expected_swaps &&
        b7_swaps == expected_swaps && b5_swaps == b7_swaps &&
        b7_rounds == expected_early_rounds) {
        printf("PASS B5/B7 %s: swaps=%d; B5 rounds=%d (n-1, no early exit); "
               "B7 rounds=%d\n",
               name, b5_swaps, b5_rounds, b7_rounds);
        return 1;
    }

    printf("FAIL B5/B7 %s: B5 sorted=%s swaps=%d rounds=%d; "
           "B7 sorted=%s swaps=%d rounds=%d (expected swaps=%d B7 rounds=%d)\n",
           name, sorted_b5 ? "yes" : "no", b5_swaps, b5_rounds,
           sorted_b7 ? "yes" : "no", b7_swaps, b7_rounds,
           expected_swaps, expected_early_rounds);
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
    int early_sorted[] = {1, 2, 3, 4};
    int early_sorted_expected[] = {1, 2, 3, 4};
    int early_reversed[] = {4, 3, 2, 1};
    int early_reversed_expected[] = {1, 2, 3, 4};
    int early_general[] = {2, 1, 3, 4};
    int early_general_expected[] = {1, 2, 3, 4};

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

    total++;
    passed += check_early_case("already sorted", early_sorted,
                               early_sorted_expected, 4, 0, 1);
    total++;
    passed += check_early_case("reverse order", early_reversed,
                               early_reversed_expected, 4, 6, 3);
    total++;
    passed += check_early_case("general", early_general,
                               early_general_expected, 4, 1, 2);

    printf("Passed %d / %d bonus tests\n", passed, total);
    return passed == total ? 0 : 1;
}
