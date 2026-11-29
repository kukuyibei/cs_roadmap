/*
 * D014 · 数组与基础算法（当日提交件）
 * ======================================
 * 内容：
 *   实验一  数组的内存连续性
 *   实验二  数组作为参数的退化
 *   实验三  二维数组的行主序
 *   算法    reverse / bubble_sort / bsearch_int
 *   测试    边界用例 + 正常用例
 *
 * 编译：cc -Wall -Wextra -std=c17 -fsanitize=address,undefined d014.c -o d014
 * 运行：./d014
 *
 * 对应章节：第 2 周 · C 语言：函数、数组与字符串
 */

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <sys/types.h>
#include <assert.h>

/* ============================================================
 * 实验一：数组在内存中是连续的一排
 * ============================================================ */

static void exp_contiguous(void)
{
    int a[3] = {10, 20, 30};

    printf("\n[实验一] 数组的内存连续性\n");
    for (int i = 0; i < 3; i++)
        printf("  &a[%d] = %p\n", i, (void *)&a[i]);

    printf("  相邻元素相差 %td 个字节\n", (char *)&a[1] - (char *)&a[0]);
    printf("  相邻元素相差 %td 个元素\n", &a[1] - &a[0]);
    printf("  结论：一个 int 占 %zu 字节，下标相差 1 地址就相差 %zu\n",
           sizeof(int), sizeof(int));
}

/* ============================================================
 * 实验二：数组传参退化成指针，长度信息丢失
 * ============================================================ */

static void take_array(int a[10])
{
    /* 形参里的 [10] 只是给读者看的注释，编译器根本不管。
     * 如果这里直接写 sizeof a，clang 会警告：
     *   warning: sizeof on array function parameter will return size of 'int *'
     * 这条警告本身就是"退化发生了"的证据。为了让编译零警告，用指针变量取一次。 */
    int *p = a;
    printf("  函数内 sizeof a = %zu（指针大小，不是数组大小）\n", sizeof p);
}

static void exp_decay(void)
{
    int a[10];

    printf("\n[实验二] 数组传参的退化\n");
    printf("  函数外 sizeof a = %zu（整个数组）\n", sizeof a);
    take_array(a);
    printf("  结论：函数拿不到长度，必须自己传 size_t n\n");
}

/* ============================================================
 * 实验三：二维数组按行连续存放
 * ============================================================ */

static void exp_matrix_layout(void)
{
    int m[2][3] = {{1, 2, 3}, {4, 5, 6}};

    printf("\n[实验三] 二维数组的行主序\n");
    printf("  sizeof m    = %zu\n", sizeof m);
    printf("  sizeof m[0] = %zu\n", sizeof m[0]);
    printf("  &m[0][0] = %p\n", (void *)&m[0][0]);
    printf("  &m[1][0] = %p\n", (void *)&m[1][0]);
    printf("  第二行比第一行晚 %td 个字节（正好一行）\n",
           (char *)&m[1][0] - (char *)&m[0][0]);
    printf("  结论：二维数组是一条直线，所以传参必须带列数 int m[][3]\n");
}

/* ============================================================
 * 算法实现
 * ============================================================ */

/* 原地反转：i 从头、j 从尾，向中间靠拢。 */
void reverse(int *a, size_t n)
{
    if (n < 2) return;

    for (size_t i = 0, j = n - 1; i < j; i++, j--) {
        int t = a[i];
        a[i]  = a[j];
        a[j]  = t;
    }
}

/* 冒泡排序：每轮把剩余部分的最大值冒到末尾；已有序则提前退出。 */
void bubble_sort(int *a, size_t n)
{
    if (n < 2) return;

    for (size_t i = 0; i + 1 < n; i++) {
        bool swapped = false;

        for (size_t j = 0; j + 1 < n - i; j++) {
            if (a[j] > a[j + 1]) {
                int t    = a[j];
                a[j]     = a[j + 1];
                a[j + 1] = t;
                swapped  = true;
            }
        }

        if (!swapped) break;
    }
}

/* 二分查找：数组须升序；区间左闭右开 [lo, hi)。返回下标，找不到返回 -1。 */
ssize_t bsearch_int(const int *a, size_t n, int key)
{
    size_t lo = 0, hi = n;

    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;

        if (a[mid] < key)      lo = mid + 1;
        else if (a[mid] > key) hi = mid;
        else                   return (ssize_t)mid;
    }
    return -1;
}

/* ============================================================
 * 测试
 * ============================================================ */

static void assert_array(const int *a, size_t n, const int *want)
{
    for (size_t i = 0; i < n; i++) assert(a[i] == want[i]);
}

static void test_reverse(void)
{
    int one[1] = {7};
    reverse(one, 0);                  /* 空数组 */
    reverse(one, 1);                  /* 单元素 */
    assert(one[0] == 7);

    int even[4] = {1, 2, 3, 4};
    reverse(even, 4);
    int w1[4] = {4, 3, 2, 1};
    assert_array(even, 4, w1);

    int odd[5] = {1, 2, 3, 4, 5};
    reverse(odd, 5);
    int w2[5] = {5, 4, 3, 2, 1};
    assert_array(odd, 5, w2);

    printf("[ok] reverse\n");
}

static void test_bubble_sort(void)
{
    int empty[1] = {0};
    bubble_sort(empty, 0);
    bubble_sort(empty, 1);

    int a1[5] = {5, 2, 9, 1, 3};
    bubble_sort(a1, 5);
    int w1[5] = {1, 2, 3, 5, 9};
    assert_array(a1, 5, w1);

    int a2[5] = {1, 2, 3, 5, 9};      /* 已有序，验证提前退出 */
    bubble_sort(a2, 5);
    assert_array(a2, 5, w1);

    int a3[6] = {3, 1, 3, 2, 1, 2};   /* 有重复 */
    bubble_sort(a3, 6);
    int w3[6] = {1, 1, 2, 2, 3, 3};
    assert_array(a3, 6, w3);

    printf("[ok] bubble_sort\n");
}

static void test_bsearch_int(void)
{
    int a[6] = {1, 3, 5, 7, 9, 11};

    assert(bsearch_int(a, 6, 1)  == 0);
    assert(bsearch_int(a, 6, 9)  == 4);
    assert(bsearch_int(a, 6, 11) == 5);
    assert(bsearch_int(a, 6, 0)  == -1);
    assert(bsearch_int(a, 6, 12) == -1);
    assert(bsearch_int(a, 6, 6)  == -1);
    assert(bsearch_int(a, 0, 1)  == -1);

    printf("[ok] bsearch_int\n");
}

/* ============================================================
 * main
 * ============================================================ */

int main(void)
{
    printf("========== D014 · 数组与基础算法 ==========\n");

    exp_contiguous();
    exp_decay();
    exp_matrix_layout();

    printf("\n---------- 测试 ----------\n");
    test_reverse();
    test_bubble_sort();
    test_bsearch_int();

    printf("\n---------- 演示 ----------\n");
    int demo[5] = {5, 2, 9, 1, 3};
    size_t n = sizeof demo / sizeof demo[0];

    printf("原始:   ");
    for (size_t i = 0; i < n; i++) printf("%d ", demo[i]);
    printf("\n");

    reverse(demo, n);
    printf("反转后: ");
    for (size_t i = 0; i < n; i++) printf("%d ", demo[i]);
    printf("\n");

    bubble_sort(demo, n);
    printf("排序后: ");
    for (size_t i = 0; i < n; i++) printf("%d ", demo[i]);
    printf("\n");

    printf("9 的下标是 %zd\n", bsearch_int(demo, n, 9));
    printf("\n=== 全部通过 ===\n");
    return 0;
}
