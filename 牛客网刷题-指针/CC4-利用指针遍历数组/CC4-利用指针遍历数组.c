/*描述
键盘随机输入 6 个整数，将这些数据保存到数组中，利用指针遍历数组中的元素并打印。
输入描述：
键盘随机输入 6 个整数
输出描述：
输出数组中的所有元素，每个元素中间使用空格隔开
例如：10 20 30 40 50 60
示例1
输入：
10
20
30 
40
50
60

输出：10 20 30 40 50 60

*/
#define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>

//方法1
/*
int main()

{
	int arr[6] = { 0 };//初始化数组
	int* p = arr;//int类型的指针指向arr
	int len = sizeof(arr) / sizeof(int);//计算数组大小，方便用户输入
	int input = 0;

	for (input = 0; input < len; input++)
	{
		scanf("%d", &arr[input]);
	}

	while (p < arr + len)//判断是否溢出，超过arr数组最大值
	{
		printf("%d ", *p);//打印指针对应的数值
		p++;//打印完后向前加一
	}

	//for(int i = 0;i<len;i++)
	//{
	//	printf("%d",*p);
	//	p++;
	//}
	//  ↑  输出当前指针指向的元素值
	//  指针自增，指向数组下一个元素（核心：实现遍历偏移）

	return 0;
}
*/

//method 2

int main()
{
	int arr[6];
	int* p = arr;
	for (int i = 0; i < 6; i++)
	{
		scanf("%d", p + i);//be equivalent-等价 to arr[i]

	}

	for (int i = 0; i < 6; i++)
	{
		printf("%d ", *(p + i));//be equivalent-等价 to arr[i]
	}

	return 0;
}