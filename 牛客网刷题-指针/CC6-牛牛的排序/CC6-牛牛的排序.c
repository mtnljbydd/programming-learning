/*
2026年1月12日16:02:03
描述
牛牛试图给一个长度为 n 整数数组排序，即实现一个 void sort(int *array,int n)
输入描述：
第一行输入一个正整数 n ，表示数组长度。
第二行输入 n 个正整数，表示数组中每个元素的值
输出描述：
输出排序后的数组
示例1
输入：
5
2 9 8 1 3

输出：1 2 3 8 9
*/
# define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <stdlib.h>

void sort(int* array, int n);//函数声明

int main()
{
	int input = 0;
	scanf("%d", &input);

	//动态内存分配
	int* arr = (int*)malloc(input * sizeof(int));
	// 数组指针 强制类型转换   用户输入的个数乘每个字符的字节数

	if (*arr == NULL)
	{
		perror("failed!");
		return 1;
	}

	//用户输入
	for (int i = 0; i < input; i++)
	{
		scanf("%d", &arr[i]);
	}

	//调用函数
	//void sort(arr, input);//error
	sort(arr, input);

	//输出排序后的
	for (int output = 0; output < input; output++)
	{
		printf("%d ", arr[output]);
	}

	//释放malloc
	free(arr);
	arr = NULL;

	return 0;
}

void sort(int* array, int n)//函数实现
{
	//int i = 0;
	//int* p = array;
	//for (i = 0; i < n; i++)
	//{
	//	int temp = 0;
	//	if (*p > *p + 1)
	//	{
	//		temp = *p;
	//		*p = *p+1;// 2 3 9 3 6 1
	//		p++;
	//	}
	//}
	//printf("%d\n", array[i]);

	// ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ error

	// 外层循环，控制论述
	for (int i = 0; i < n-1; i++)
	{
		//内层循环，每相邻像个元素进行比较
		for (int j = 0; j < n - 1-i; j++)
		{
			//按照升序排序，冒泡排序
			if (array[j] > array[j + 1])
			{
				int temp = array[j];
				array[j] = array[j + 1];
				array[j + 1] = temp;
			}
		}
	}
}
