#define _CRT_SECURE_NO_WARNINGS

/* 2026年1月12日11:22:07

描述
编写一个函数，实现两个整数的交换，要求采用指针的方式实现。
输入描述：
键盘输入2个整数 m 和 n
输出描述：
输出交换后m 和 n 的值，中间使用空格隔开
示例1
输入：
2
3
输出：
3 2

*/

//# include <stdio.h>
////交换函数
//void swap(int* a, int* b)
//{
//	int i = *a;//save a value
//	*a = *b;//save b value to a
//	*b = i;//save i value to i
//}
//
//int main()
//{
//	//gets a and b value
//	int a = 0;
//	int b = 0;
//	scanf("%d", &a);
//	scanf("%d", &b);
//
//	//swab a and b with function
//	swap(&a, &b);
//
//	printf("%d %d", a, b);
//
//	return 0;
//}

#include <stdio.h>

// Swap two integers by using pointer parameters-参数
void swap(int* a, int* b)
{
    int temp = *a;  // Store-存放 the value pointed to by pointer a temporarily-暂时的
    *a = *b;        // Assign-分配，指派 the value pointed to by pointer b to the address pointed to by a
    *b = temp;      // Assign the temporarily stored value to the address pointed to by b
}

int main()
{
    // Initialize-初始化 two integer variables-变量 to store input values
    int a = 0;
    int b = 0;

    // Read two integer-整数 values from user input
    scanf("%d", &a);
    scanf("%d", &b);

    // Call the swap function to exchange the values of the two integers
    swap(&a, &b);

    // Print the swapped integer values
    printf("%d %d", a, b);

    return 0;
}