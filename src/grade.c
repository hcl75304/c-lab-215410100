/*
 * grade.c —— 你要完成的檔案
 * 每個函式目前都是「假的」回傳值,所以程式能編譯,但測試會失敗。
 * 一次完成一個 Level,執行 make test 看看過了幾關,再 commit + push。
 */
#include "grade.h"

/* ===== Level 1:運算 + 迴圈 ===== */
int sum_scores(int a[], int n)
{
    int i;
    int sum = 0;

    for (i = 0; i < n; i++) {
        sum += a[i];
    }

    return sum;
}

double average(int sum, int n)
{
    if (n == 0) {
        return 0.0;
    }

    return (double)sum / n;
}

/* ===== Level 2:分支 ===== */
char grade_letter(int score)
{
    if (score >= 90) {
        return 'A';
    } else if (score >= 80) {
        return 'B';
    } else if (score >= 70) {
        return 'C';
    } else if (score >= 60) {
        return 'D';
    } else {
        return 'F';
    }
}

/* ===== Level 3:陣列 + 傳址 ===== */
int count_pass(int a[], int n)
{
    int i;
    int count = 0;

    for (i = 0; i < n; i++) {
        if (a[i] >= 60) {
            count++;
        }
    }

    return count;
}

void min_max(int a[], int n, int *min, int *max)
{
    int i;

    *min = a[0];
    *max = a[0];

    for (i = 1; i < n; i++) {
        if (a[i] < *min) {
            *min = a[i];
        }
        if (a[i] > *max) {
            *max = a[i];
        }
    }
}

/* ===== Level 4:傳值 vs 傳址 ===== */
void swap_by_value(int x, int y)
{
    /* 這個函式「故意」用傳值,已經寫好,不要改。
     * 執行程式後觀察:呼叫它之後,main 裡的變數有沒有被交換? */
    int t = x;
    x = y;
    y = t;
}

void swap(int *x, int *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* ===== Level 5:泡沫排序 ===== */
void bubble_sort(int a[], int n)
{
    int i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                swap(&a[j], &a[j + 1]);
            }
        }
    }
}
