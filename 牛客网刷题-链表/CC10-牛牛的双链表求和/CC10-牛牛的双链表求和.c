/*
描述
牛牛输入了两个长度相同的数组分别是 a 和 b ，然后把数组 a 和 b 转换成链表 a 和链表 b 。把链表 a 中的全部值按顺序加到链表 b 中。    
输入描述：
第一行输入一个正整数 n ，表示数组的长度。
第二行和第三行分别输入 n 个正整数，表示数组 a 和 数组 b 的值。
输出描述：
把数组 a 和数组 b 转换成链表，然后把链表 a 中的值加到链表 b 中，然后输出加和后的链表。
示例1
输入：
5
5 4 2 1 3
2 4 5 8 9
输出：
7 8 7 9 12
*/
# define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <stdlib.h>

typedef struct ListNode {
	int val;
	struct ListNode* next;// 指针域：自引用指针，指向下一个链表节点
}ListNode;


// 步骤3：创建链表：将数组转换为单向链表，返回头节点（无修改，VS完全兼容）
ListNode* createList(int arr[], int n)
{
	//边界判断，空数组直接返回空链表

	if (n <= 0)
	{
		return NULL;
	}

	// 1. 创建链表头节点，动态分配内存（VS兼容malloc）

	ListNode* head = (ListNode*)malloc(sizeof(ListNode));

	if (head == NULL)
	{
		perror("Memory allocation failed!\n");
		exit(1);
	}

	head->val = arr[0];
	head->next = NULL;

	// 2. 尾指针：快速挂载新节点，提高效率
	ListNode* tail = head;

	// 3. 循环创建剩余节点（尾插法）
	
	for (int i = 1; i < n; i++)
	{
		ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
		if (newNode == NULL)
		{
			perror("Memory allocation failed : newNode\n");
			exit(1);
		}
		newNode->val = arr[i];
		newNode->next = NULL;

		// 尾插法核心逻辑
		tail->next = newNode;
		tail = newNode;
	}

	// 4. 返回头节点，通过头节点访问整个链表
	return head;
}

//步骤 4：实现链表求和函数（链表 a → 链表 b，addListToB）
void addListToB(ListNode* listA, ListNode* listB)
{
	//同时遍历两个链表，指针同步后移
	while (listA != NULL && listB != NULL)
	{
		//修改链表B的节点值，（指针传递地址，可直接修改内容）
		listB->val += listA->val;

		//指针后移，处理下一个节点
		listA = listA->next;
		listB = listB->next;
	}
}

//步骤 5：实现链表打印函数（输出求和后的链表 b，printList）
void printList(ListNode* head)
{
	ListNode* cur = head;//遍历指针，避免修改头结点
	while (cur != NULL)
	{
		if (cur->next == NULL)
		{
			printf("%d", cur->val);
		}
		else
		{
			printf("%d ", cur->val);
		}

		//遍历指针后移
		cur = cur->next;
	}
	printf("\n");
}

// 步骤6-1：释放链表内存（无修改，VS完全兼容）
void freeList(ListNode* head)
{
	ListNode* cur = head;
	while (cur != NULL)
	{
		ListNode* temp = cur;
		cur = cur->next;
		free(temp);
	}
}


int main()
{
	int n;
	scanf("%d", &n);

	// 2. 动态分配数组内存（核心修改点：替代原int arrA[n]、int arrB[n]）
	// 分配n个int类型的内存空间，返回void*，强制转换为int*，VS支持该写法
	int* arrA = (int*)malloc(n * sizeof(int));
	int* arrB = (int*)malloc(n * sizeof(int));

	// 3. 关键：判断数组内存分配是否失败（VS中malloc失败返回NULL，必须容错）
	if (arrA == NULL || arrB == NULL)
	{
		perror("Memory allocation failed!\n");

		// 若其中一个分配成功，需释放已分配内存，避免内存泄漏
		if (arrA != NULL)free(arrA);
		if (arrB != NULL)free(arrB);
		return 1;// 非0返回值表示程序异常退出
	}
	// 4. 读取数组a的n个值（动态数组的使用方式与普通数组一致，VS完全兼容）
	for (int i = 0; i < n; i++)
	{
		scanf("%d", &arrA[i]);
	}

	for (int i = 0; i < n; i++)
	{
		scanf("%d", &arrB[i]);
	}

	//调用函数，数组转链表
	ListNode* listA = createList(arrA, n);
	ListNode* listB = createList(arrB, n);

	//调用函数，链表求和
	addListToB(listA, listB);

	//调用函数，打印结果
	printList(listB);

	// 步骤6：释放所有动态内存（核心补充：链表内存 + 动态数组内存）
	freeList(listA);
	freeList(listB);

	free(arrA);
	free(arrB);

	arrA = NULL;
	arrB = NULL;

	return 0;

}


