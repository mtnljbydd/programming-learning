/*
描述
牛牛尝试把一个长度为 n 的数组转换成链表并把链表前两个节点交换位置和把链表最后两个节点交换位置。
输入描述：
第一行输入一个正整数 n 表示数组的长度
第二行输入 n 个正整数，表示数组中各个元素的值
输出描述：
把数组转换成链表后输出交换位置后的链表
示例1
输入：
4
2 3 4 5
输出：
3 2 5 4

示例2
输入：
3
3 2 1

输出：
2 1 3

*/

//输入链表长度→输入数组数据→数组转链表→交换前两个节点→交换最后两个节点→输出结果→释放内存

//1. 引入头文件
#define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <stdlib.h>

//2. 构建链表节点结构体

typedef struct ListNode {
	int val;				//节点存储有效数据
	struct ListNode* next;	//指向下一个节点的指针（用于串联节点）
}ListNode;

//3. 实现「数组转链表」函数（创建链表，生成初始节点链）

//数组转链表--把输入的数组转换为离散的链表结构，返回头结点
ListNode* array_to_linked_list(int* arr, int n)
{
	//边界判断，无效输入（数组为空或者长度≤0），直接返回空指针
	if (n <= 0 || arr == NULL)
	{
		return NULL;
	}

	//1. 创建头结点指针 （第一个节点，作为链表的入口）
	ListNode* head = (ListNode*)malloc(sizeof(ListNode));
	
	//检查内存是否分配成功
	if (head == NULL)
	{
		printf("头指针处内存分配失败！\n");
		exit(EXIT_FAILURE);
	}

	//给头结点赋值（数组的第一个元素）

	head->val = arr[0];//初始化为数组的第一个元素
	head->next = NULL;//初始时头节点后无其他节点，next置为NULL（链表末尾标志）

	//2. 遍历数组，创建后续节点并串联起来
	ListNode* current = head;// 游标指针，始终指向当前链表的最后一个节点，方便挂接新节点
	for (int i = 1; i < n; i++)//从第二个元素开始，第一个元素 已为头结点
	{
		//新节点分配内存
		ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
		if (new_node == NULL)
		{
			printf("遍历数组处内存分配失败！\n");
			exit(EXIT_FAILURE);
		}

		//新节点赋值
		new_node->val = arr[i];
		new_node->next = NULL;//新节点是当前最后一个，next值置为0

		//挂载新节点 把当前最后一个节点的next值指向新节点
		current->next = new_node;

		//更新游标 移动到新节点 为下一次循环做准备
		current = new_node;
	}
	//返回头结点 （后续所有操作从头结点开始）
	return head;
}

//步骤 4：实现「交换前两个节点」函数（调整链表头部指针）

//4.交换前两个节点的函数--若链表有≥两个节点，交换第一个和第二个节点，返回新节点

ListNode* swap_first_two(ListNode* head)
{
	//判断边界 空链表或者只有1个节点，无需交换，直接返回头结点
	if (head == NULL || head->next == NULL)
	{
		return head;
	}

	//核心 调整指针，完成前两个节点的交换
	ListNode* new_node = head->next; //第二个节点成为新节点
	//head->next 就是「节点 (1) 的 next 指针指向的内容」，也就是 节点 (2)

	head->next = new_node->next;	 //原头结点成为第三个节点

	new_node->next = head;			 //新头结点指向原头结点 完成交换

	//返回新的头结点（原第二个节点，后续操作要以新的节点为入口）

	return new_node;
}

//步骤 5：实现「交换最后两个节点」函数（调整链表尾部指针，含核心的prev->next = last）

// 交换最后两个节点函数——若链表有≥2个节点，交换最后两个节点，返回头节点
ListNode* swap_last_two(ListNode*head) 
{
	//边界判断 空链表只有一个节点 无需交换 直接返回原头节点
if (head == NULL || head->next == NULL)
{
	return head;
}

// 找到倒数第二个节点（current最终指向倒数第二个节点）

ListNode* current = head;
while (current->next != NULL && current->next->next != NULL)
{
	current = current->next;
}
/*
	例子 1：链表只有 2 个节点（1->2->NULL）
	初始：current = head，指向节点 (1)；
	判断循环条件：current->next（节点 1 的 next 是节点 2，非NULL），current->next->next（节点 2 的 next 是NULL）→ 条件不满足，循环一次都不执行；
	循环终止后：current仍然指向节点 (1)，而节点 (1) 正是「倒数第二个节点」（链表只有 2 个节点，倒数第二个就是第一个节点）；
	此时current->next就是节点 (2)，也就是「最后一个节点」。

	例子 2：链表有 4 个节点（1->2->3->4->NULL）
	初始：current = head，指向节点 (1)；
	第一次循环：判断条件current->next（2，非NULL）、current->next->next（3，非NULL）→ 满足，current移动到节点 (2)；
	第二次循环：判断条件current->next（3，非NULL）、current->next->next（4，非NULL）→ 满足，current移动到节点 (3)；
	第三次循环：判断条件current->next（4，非NULL）、current->next->next（NULL）→ 不满足，循环终止；
	循环终止后：current指向节点 (3)，也就是「倒数第二个节点」；
	此时current->next就是节点 (4)，也就是「最后一个节点」。
*/

// 定义last指针，指向最后一个节点
ListNode* last = current->next;

//特殊情况 只有两个节点（current==head）

if (current == head)
{
	last->next = current;
	current->next = NULL;
	return last;//此时last作为新头节点
}

// 普通情况：链表长度>2，找到倒数第三个节点（prev）
ListNode* prev = head;
while (prev->next != current)
{
	prev = prev->next;
}

//调整指针 完成尾部的节点交换 
current->next = NULL;//原倒数第二个节点->现在最后一个节点，next置为NULL
last->next = current;//原最后一个节点->现在倒数第二个节点，指向原倒数第二个节点
prev->next = last;	 //原倒数第三个节点指向原最后一个节点，完成串联（核心步骤）

//链表长度 >2 头节点不变 返回原头节点
return head;

}

//步骤 6：实现「遍历输出链表」函数（打印结果，验证链表是否正确）

//  遍历输出链表函数——从头节点开始，逐个打印节点值，直到链表末尾

void print_linked_list(ListNode* head)//函数类型是void（无需返回值，只负责打印）
{
	ListNode* current = head;//游标指针 从头节点开始遍历 不修改原头节点
	while (current != NULL)//结束条件 游标指向NULL（到达链表末尾）
	{
		printf("%d ", current->val);//打印当前节点数值
		current = current->next;//移动游标到下一个节点
	}
	printf("\n");
}

//实现「释放链表内存」函数（避免内存泄漏，养成良好习惯）

//释放链表内存函数——遍历链表，释放所有动态分配的节点内存

void free_linked_list(ListNode* head)
{
	ListNode* temp = NULL;//临时指针，保存要释放的节点地址
	while (head != NULL)//遍历所有节点，直到链表末尾
	{
		temp = head;//保存当前节点地址
		head = head->next;//移动head到下一个节点（先保存下一个，再释放当前）
		free(temp);//释放当前节点内存

		//必须用temp临时指针保存当前节点，否则free(head)后会丢失下一个节点的地址，导致内存泄漏；
	}
}

//步骤 8：实现主函数（程序入口，串联所有功能，最后敲这部分）

//主函数——程序入口，处理输入、调用各功能函数、完成整个流程

int main()
{
	int n = 0;
	//1. 输入链表长度n，并验证有效性

	if(scanf("%d", &n) != 1 || n < 1)
	{
		printf("输入必须为正整数！\n");
		return 1;
	}

	//2. 动态分配内存
	int* arr = (int*)malloc(n * sizeof(int));
	if (arr == NULL)
	{
		perror("主函数处分配内存error！\n");
		return 1;
	}

	//printf("请输入要交换的数字：\n",n);
	for (int i = 0; i < n; i++)
	{
		if (scanf("%d", &arr[i]) != 1)
		{
			printf("输入无效！\n");
			free(arr);//提前释放
			return 1;
		}
	}

	//3 调用各功能函数 完成核心逻辑
	ListNode* head = array_to_linked_list(arr, n);//数据转链表
	head = swap_first_two(head);
	head = swap_last_two(head);

	//4 输出处理后的结果
	print_linked_list(head);


	//5 释放所有内存
	free(arr);
	free_linked_list(head);

	return 0;


}