#include <stdio.h>

// 1.数组反转（原地反转）
void reverse_array(int arr[], int len)
{
    int left = 0;
    int right = len - 1;
    while (left < right)
    {
        // 交换左右两端的元素
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++;
        right--;
    }
}
// 2.冒泡排序升序
void bubble_sort(int arr[], int len)
{
    for (int i = 0; i < len - 1; i++)
    {
        int swapped = 0; // 优化：如果一躺下来没发生交换，说明已经有序
        for (int j = 0; j < len - 1 - i; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                // 交换
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (swapped == 0)
            break;
    }
}
// 3. 二分查找（前提：数组必须是有序的）
// 返回目标值的下标，未找到返回-1
int binary_search(int arr[], int len, int target)
{
    int left = 0;
    int right = len - 1;
    while (left <= right)
    {
        int mid = left + (right - left) / 2; // 防止 (left+right) 溢出
        if (arr[mid] == target)
        {
            return mid;
        }
        else if (arr[mid] < target)
        {
            left = mid + 1; // 目标在右边
        }
        else
        {
            right = mid - 1;
        }
    }
    return -1; // 没找到
}

// 辅助函数
void print_array(int arr[], int len)
{
    for (int i = 0; i < len; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
int main(void)
{
    int arr[] = {42, 15, 89, 3, 27, 56, 11};
    int len = sizeof(arr) / sizeof(arr[0]);
    // 在 main 里，sizeof(arr) 是有效的，因为 arr 还没退化成指针
    printf("原始数组: ");
    print_array(arr, len);

    reverse_array(arr, len);
    printf("反转之后: ");
    print_array(arr, len);

    bubble_sort(arr, len);
    printf("排序之后: ");
    print_array(arr, len);

    int targets[] = {27, 100, 3, 89};
    int t_len = sizeof(targets) / sizeof(targets[0]);

    printf("\n--- 开始二分查找 ---\n");
    for (int i = 0; i < t_len; i++)
    {
        int idx = binary_search(arr, len, targets[i]);
        if (idx != -1)
        {
            printf("找到 %d，下标为 %d\n", targets[i], idx);
        }
        else
        {
            printf("未找到 %d\n", targets[i]);
        }
    }
    return 0;
}
