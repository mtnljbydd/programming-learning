/*
描述
牛牛输入了一个长度为 n 的数组，他把这个数组转换成链表并在第 i 个节点的后面添加一个值为 i 的新节点
输入描述：
第一行输入两个正整数分别是 n 和 i ，表示数组的长度、需要添加节点的位置和节点的值
第二行输入 n 个正整数表示数组中每个元素的值。

输出描述：
把数组转换成链表并在第 i 个节点后的添加一个新节点值，新节点的值是 i。
示例1
输入：
5 3
5 4 8 6 3
输出：
5 4 8 3 6 3
*/

# define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <stdlib.h>

typedef struct ListNode {
	int val;
	struct ListNode * next;
}ListNode;

//创建一个新的链表节点

ListNode* createListNode(int value)
{
	//为新节点分配内存
	ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));

	if (newNode == NULL)
	{
		perror("newNode error！\n");
		exit(EXIT_FAILURE);
	}

	newNode->val = value;
	newNode->next = NULL;
	return newNode;
}

//将数组类型转为链表

ListNode* arrayToList(int arr[], int n)
{
	if (n<=0)
	{
		return NULL;
	}

	//创建链表头节点：用数组第一个元素初始化头节点

	ListNode* head = createListNode(arr[0]);
	ListNode* current = head;// 定义游标节点，用于遍历并链接后续节点（初始指向头节点）

	// 遍历数组剩余元素（从第二个元素开始），逐个创建节点并链接到链表尾部
	for (int i = 1; i < n; i++)
	{
		current->next = createListNode(arr[i]);// 为当前游标节点的next赋值，链接新节点
		current = current->next;// 游标节点后移，指向刚创建的新节点
	}
	return head;// 返回链表头节点指针（通过头节点可访问整个链表）
}

/**
 * @brief 在链表的第i个节点（从1开始计数）后方插入新节点
 * @param head 链表的头节点指针（通过头节点定位整个链表）
 * @param i 目标位置：在第i个节点后插入（i从1开始）
 * @param insert_val 要插入的新节点的数值
 * @return 无返回值，插入位置无效时打印提示信息
 */

void insertAfterI(ListNode* head, int i, int inster_val)
{
	ListNode* current = head;// 游标节点，初始指向头节点，用于定位第i个节点

	// 循环定位第i个节点：j从1开始，遍历到j=i时停止，或链表遍历完（current=NULL）
	for (int j = 1; j < i && current != NULL;j++)
	{
		current = current->next;// 游标节点后移，逐个查找目标节点
	}

	// 边界判断：i超出链表长度（current=NULL），插入位置无效
	if (current == NULL)
	{
		printf("insert value error!\n");
		return;
	}

	// 1. 创建要插入的新节点，赋值为insert_val
	ListNode* newNode = createListNode(inster_val);

	// 2. 核心插入步骤1：新节点的next指向当前节点的原后继节点（先连后继，避免链表断裂）
	newNode->next = current->next;

	// 3. 核心插入步骤2：当前节点的next指向新节点（再连前驱，完成插入）
	current->next = newNode;

}

/**
 * @brief 遍历并打印整个链表的所有节点数值
 * @param head 链表的头节点指针
 * @return 无返回值，直接打印到控制台
 */
void printList(ListNode* head)
{
	ListNode* current = head;// 游标节点，初始指向头节点，用于遍历链表
	
	// 遍历链表：只要当前节点不为NULL，就继续遍历
	while (current != NULL)
	{
		printf("%d ", current->val);// 打印当前节点的数值，空格分隔
		current = current->next;// 游标节点后移，访问下一个节点
	}
	printf("\n");

}

/**
 * @brief 释放整个链表占用的内存（避免内存泄漏）
 * @param head 链表的头节点指针
 * @return 无返回值
 */

void freeList(ListNode* head)
{
	ListNode* temp;

	// 遍历链表，逐个释放节点内存
	while (head != NULL)
	{
		temp = head;// 保存当前头节点的地址（防止释放后丢失后续节点）
		head = head->next;// 头节点后移，指向下一个节点
		free(temp);// 释放临时指针保存的节点内存
	}
}

/**
 * @brief 主函数：程序入口，处理输入、调用核心函数、输出结果
 * @return 程序正常结束返回0
 */

int main()
{
	int n,i;// n：数组长度；i：插入位置（新节点值也为i）
	// 读取用户输入的第一个行数据：数组长度n 和 插入位置i
	scanf("%d %d", &n, &i);

	int* arr = (int*)malloc(n * sizeof(int));

	if (arr == NULL)
	{
		printf("error!\n");
		exit(EXIT_FAILURE);
	}
	for (int j = 0; j < n; j++)
	{
		scanf("%d", &arr[j]);
	}

	// 步骤1：将输入的数组转换为单向链表，获取头节点
	ListNode* head = arrayToList(arr, n);

	//步骤2：在第i个节点后插入值为i的新节点
	insertAfterI(head, i, i);

	// 步骤3：遍历并打印插入后的完整链表
	printList(head);

	// 步骤4：释放链表占用的内存（C语言手动管理内存，避免内存泄漏）
	freeList(head);

	return 0;

}