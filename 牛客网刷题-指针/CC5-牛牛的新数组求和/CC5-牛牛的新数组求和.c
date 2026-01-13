/* 2026年1月12日14:43:36
描述
牛牛学习了指针相关的知识，想实现一个 int cal(int *array,int n) 的函数求出长度为 n 的数组的和。
输入描述：
第一行输入一个正整数 n ，表示数组的长度
第二行输入 n 个正整数，表示数组中每个数字的值
输出描述：
实现 int cal(int *array,int n) 求出数组array的和

示例1
输入：
5
2 8 1 9 5
输出：25

读取输入的数组长度 n；
读取输入的 n 个整数并存储到数组中；
实现 cal 函数：通过指针遍历数组，累加每个元素的值；
调用 cal 函数并输出结果

*/


#define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <stdlib.h>

int cal(int* array, int n);//函数声明

int main()

{
	int input = 0;
	scanf("%d", &input);

	//动态内存分配
	int* arr = (int*)malloc(input * sizeof(int));

/*
n*sizeof(int)：计算需要申请的总内存字节数
n：数组的元素个数（动态指定，可由用户输入、程序运行时计算得到）；
sizeof(int)：获取单个 int 类型变量在当前系统中的字节数（通常为 4 字节）；
两者相乘得到存储 n 个 int 类型元素所需的总内存大小，避免了因不同系统 int 字节数不同导致的内存不足或浪费。

malloc(n*sizeof(int))：申请内存
函数返回值类型是 void*（无类型指针），它只指向申请到的内存空间的起始地址，不携带任何类型信息，无法直接用于数组元素的访问和操作。

(int*)：强制类型转换
将 malloc 返回的 void* 指针强制转换为 int* 类型（整型指针），
这样指针就能够按照 int 类型的步长来访问内存空间（即每次偏移 4 字节），
符合我们存储整型数组的需求。

int* arr：接收指针地址
定义一个 int* 类型的指针变量 arr，用于存储转换后的内存起始地址，
后续我们可以像操作普通数组一样操作 arr（如 arr[i] 访问第 i 个元素）。*/

	//判断是否分配成功
	if (arr == NULL)
	{
		perror("malloc failed!");
		exit(1);
	}

	//读取数组元素
	for (int i = 0; i < input; i++)
	{
		scanf("%d", &arr[i]);
	}

	//调用函数并输出
	int result = cal(arr, input);

	//打印输出结果
	printf("%d\n", result);

	//释放分配内存
	free(arr);
	arr = NULL;//置空

	return 0;
	
}

//计算数组的和
//设计函数 -- v1

/*
int cal(int* array, int n)
{
	//用来存放总和
	int sum = 0;
	for (int i = 0; i < n; i++)
	{
		sum += *(array + i);// 指针偏移：array 向后偏移 i 个 int 单位，解引用取值
		//sum += array[i];

	}
	return sum;

}
*/

//设计函数 -- v2

int cal(int* array, int n)
{
	int sum = 0;
	int* p = array;//定义指针p指向数组首元素

	while (p < array + n)//遍历数组元素至末尾
	{
		sum += *p;//解引用获取当前指针指向的值
		p++;//向后++
	}
	return sum;
}
