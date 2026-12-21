#ifndef GRADE_H
#define GRADE_H

/* ★ 請改成你的學號與姓名(會顯示在網頁上) */
#define AUTHOR "學號 000000000 王小明"

#define MAX_N 100

/* Level 1 運算 + 迴圈:回傳陣列總和 */
int sum_scores(int a[], int n);

/* Level 1 運算:回傳平均(注意整數除法!) */
double average(int sum, int n);

/* Level 2 分支:90↑ A, 80↑ B, 70↑ C, 60↑ D, 其餘 F */
char grade_letter(int score);

/* Level 3 迴圈 + 陣列:回傳及格(>=60)人數 */
int count_pass(int a[], int n);

/* Level 3 傳址呼叫:一次找出最低與最高分,透過指標「帶回」兩個結果 */
void min_max(int a[], int n, int *min, int *max);

/* Level 4 傳值 vs 傳址 */
void swap_by_value(int x, int y);  /* 傳值:函式內交換,外面看不到 */
void swap(int *x, int *y);         /* 傳址:真的交換呼叫端的變數 */

/* Level 5 泡沫排序(由小到大),必須使用 swap() */
void bubble_sort(int a[], int n);

#endif
