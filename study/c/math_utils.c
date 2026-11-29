#include <stdio.h>
// 函数声明区
int my_max(int a, int b);
int my_min(int a, int b);
int my_abs(int x);
int my_pow(int base, int exp);
int is_even(int n);

// 主函数测试区域
int main(void)
{
    printf("工具函数测试\n");
    // 测试最大/最小值
    printf("最大值测试: %d\n", my_max(10, 20));
    printf("最小值测试: %d\n", my_min(10, 20));
    // 测试绝对值
    printf("abs(-5)=%d\n", my_abs(-5));
    printf("abs(3)=%d\n", my_abs(3));
    // 测试幂运算
    printf("pow(2,5) = %d\n", my_pow(2, 5));
    // 测试奇/偶判断
    printf("is_even(4) = %d\n", is_even(4));
    printf("is_even(5) = %d\n", is_even(5));
    return 0;
}

// 函数定义区
int my_max(int a,int b){
    return (a > b) ? a : b;
}

int my_min(int a,int b){
    return (a < b) ? a : b;
}

int my_abs(int x){
    return (x < 0) ? -x : x;
}

int my_pow(int base, int exp){
    int result = 1;
    for(int i = 0; i < exp; i++){
        result *= base;
    }
    return result;
}

int is_even(int n){
    return (n % 2 == 0);
}
