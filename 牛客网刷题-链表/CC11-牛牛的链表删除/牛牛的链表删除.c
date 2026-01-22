/*
描述
牛牛从键盘输入了一个长度为 n 的数组，把这个数组转换成链表然后把链表中所有值是 x 的节点都删除。
输入描述：
第一行输入两个正整数 n 和 x 表示数组的长度和要删除的链表节点值 x 。
第二行输入 n 个正整数表示数组中每个元素的值。
输出描述：
把数组转换成链表然后删除所有值是 x 的节点，删除后输出这个链表。
示例1
输入：
5 3
1 5 3 2 3
输出：
1 5 2
示例2
输入：
5 3
1 5 2 7 8
输出：
1 5 2 7 8
示例3
输入：
5 3
1 5 3 2 4
输出：
1 5 2 4
*/
# define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <stdlib.h>

typedef struct ListNode {
	int val;
	struct ListNode* next;
}ListNode;

//模块 2：createNode 函数（创建单个节点）
ListNode* createNode(int val)
{
	ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
	if (newNode == NULL)
	{
		perror("Memory allocation failed!\n");
		exit(EXIT_FAILURE);
	}
	newNode->val = val;
	newNode->next = NULL;

	return newNode;
}

//模块 3：arrayToLinkedList 函数（数组转链表）

// 数组转链表：将输入的数组转换为链表结构

ListNode* arrayToLinkedList(int* arr, int n)
{
	if (n == 0)
	{
		return NULL;//空数组直接返回空链表
	}

	// 创建头节点（链表的起点）
	ListNode* head = createNode(arr[0]);
	ListNode* current = head;// 游标节点，用于遍历构建链表

	//遍历剩余数组元素，逐个创建节点并增加
	for (int i = 1; i < n; i++)
	{
		current->next = createNode(arr[i]);
		current = current->next;
	}

	return head;
}

//模块 4：removeElements 函数（删除指定值节点）

//核心业务函数：删除链表中所有值等于x的节点，同时释放被删除节点的内存。

// 核心功能：删除链表中所有值为x的节点

ListNode* removeElements(ListNode* head, int x)
{
	//处理头结点：头结点可能就是要删除的点
	while (head != NULL && head->val == x)
	{
		ListNode* temp = head;//保存要删除的头结点
		head = head->next;//头结点后移
		free(temp);//释放要删除的节点内存
	}

	//如果节点都被删除了，链表为空
	if (head == NULL)
	{
		return NULL;
	}

	// 第二步：处理中间/尾节点
	ListNode* current = head;
	while (current->next != NULL)
	{
		if (current->next->val == x)
		{
			//找到要删除的节点（current的下一个节点）
			ListNode* temp = current->next;
			current->next = current->next->next;
			free(temp);
		}
		else
		{
			//不是要删除的节点，游标后移
			current = current->next;
		}
	}
	return head;
}

//模块 5：printLinkedList 函数（打印链表）

void printLinkedList(ListNode* head)
{
	ListNode* current = head;
	while (current != NULL)
	{
		printf("%d ", current->val);
		current = current->next;
	}
	printf("\n");
}

//模块 6：freeLinkedList 函数（释放链表内存）
void freeLinkedList(ListNode* head)
{
	ListNode* temp;
	while (head != NULL)
	{
		temp = head;
		head = head->next;
		free(temp);
	}
}

//模块 7：main 函数（程序入口）

int main()
{
	int n, x;//读取节点数量和要删除的值
	scanf("%d %d", &n, &x);

	//读取n个节点的值到数组
	int* arr = (int*)malloc(n * sizeof(int));

	if (arr == NULL)
	{
		perror("error!");
		exit(EXIT_FAILURE);
	}
	//请输入%d个节点的值（用空格分隔）
	for (int i = 0; i < n; i++)
	{
		scanf("%d", &arr[i]);
	}

	//构造链表
	ListNode* head = arrayToLinkedList(arr, n);

	//删除指定节点的值
	ListNode* newhead = removeElements(head, x);

	//输出处理后的节点链表
	printLinkedList(newhead);

	//释放内存
	free(arr);
	freeLinkedList(newhead);

	return 0;
}