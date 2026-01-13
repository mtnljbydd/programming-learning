/*描述
键盘输入一个长度为len（1 <= len < 30）的字符串，再输入一个正整数 m（1 <= m <= len），
将此字符串中从第 m 个字符开始的剩余全部字符复制成为另一个字符串，并将这个新字符串输出。要求用指针处理字符串。
输入描述：
键盘输入一个长度为len（1 <= len < 30）的字符串，再输入一个正整数 m（1 <= m <= len）
输出描述：
输出复制的新字符串

示例1
输入：
helloworld
6
输出：
world*/

#define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <string.h>

//warning 不符合题意

//int main()
//{
//
//	char arr[30] = { 0 };
//	int m = 0;
//	scanf("%s", arr);
//	getchar();
//	
//	scanf("%d", &m);
//	for (int i = m; i <= strlen(arr); i++)
//	{
//		printf("%c", arr[i - 1]);
//	}
//		return 0;
//}


//int main()
//{
//	char arr[30] = { 0 };
//	int m = 0;
//	//初始化
//	scanf("%s", arr);
//	scanf("%d", &m);
//	char* p = arr + m - 1;
	//*p为arr数组第一个字符到需要截断的字符再除去一个/0后的结果
//	printf("%s", p);
//
//	return 0;
//}

/*
arr是指向字符串第一个字符的指针；
arr + m - 1通过指针偏移，找到第m个字符的地址；
printf("%s", p)从p指向的地址开始，自动输出到字符串结束符'\0'
指针p已经通过偏移，精准定位到了截断的起始地址；
%s严格以p的地址为输出起点，只向后输出，不往前回溯。
*/

int main()
{
	char arr[30] = { 0 };
	int m = 0;
	//初始化
	scanf("%s", arr);
	scanf("%d", &m);
	//用户输入
	char* p = arr;
	for (int i = 0; i < m - 1; i++)
	{
		p++;
	}
	//让指针p递增到需要截断的位置
	while (*p != '\0')
	{
		
		printf("%c", *p);
		p++;
	}
	//当*p不为\0时，一直打印
	printf("\n");
	return 0;
}