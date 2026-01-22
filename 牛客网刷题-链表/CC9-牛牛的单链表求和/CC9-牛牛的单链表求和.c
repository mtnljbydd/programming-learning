/*
描述
牛牛输入了一个长度为 n 的数组，他想把这个数组转换成链表，链表上每个节点的值对应数组中一个元素的值，然后遍历链表并求和各节点的值。
输入描述：
第一行输入一个正整数 n ，表示数组的长度。
第二行输入 n 个正整数，表示数组中各个元素的值。
输出描述：
把数组转换成链表然后对其求和并输出这个值。
示例1
输入：
5
5 2 3 1 1
复制
输出：
12
*/

// 步骤1：引入必要头文件
# define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <stdlib.h>

//步骤2：定义链表节点结构体
typedef struct ListNode {
	int val;// 节点存储的整数值（数据域）
	struct ListNode* next;// 指向后续同类型节点的指针（指针域，实现链式连接）
}ListNode;// 给结构体起别名ListNode，后续可直接用ListNode代替struct ListNode

// 步骤3：实现创建单个节点的辅助函数

ListNode* createNode(int val)
{
	// 3.1 为新节点分配动态内存，大小等于ListNode结构体的大小
	ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
	
	//3.2 判断内存分配是否成功（健壮性判断，避免内存不足导致程序崩溃）
	if (newNode == NULL)
	{
		printf("error 内存分配失败！无法创建新节点\n");
		exit(1);//终止程序，退出码1表示异常退出
	}

	//给新节点赋值
	newNode->val = val;//给数据域赋值传入的参数为val
	newNode->next = NULL;//新节点初始无后续节点，指针域置为NULL

	//返回创建好的新节点指针
	return newNode;
}

//步骤 4：处理用户输入（获取数组长度和元素）
// 函数功能：读取用户输入的数组长度和整数元素，存储到动态数组中
// 函数参数：len_ptr - 整数指针，用于将用户输入的数组长度返回给调用者（输出型参数）
// 函数返回值：int* - 返回存储用户输入元素的动态数组指针，供后续链表构建使用

int* readInput(int* len_ptr)
{
	//定义局部变量n，用于临时存储用户输入的数组长度
	int n;

	//输出提示信息，引导用户输入数组长度
	//printf("请输入数组长度（正整数）：");

	//读取用户输入的整数，存入变量n中
	scanf("%d", &n);

	//有效性验证：检查用户输入的数组长度是否为正整数
	if (n <= 0)
	{
		printf("错误，数组长度必须大于0！\n");
		*len_ptr = 0;
		return NULL;
	}

	// 2. 有效长度处理：将合法的数组长度n通过指针len_ptr返回给调用者
	*len_ptr = n;

	// 动态内存分配 申请一块能存储n个int类型的内存空间
	// 内存大小n*sizeof(int),确保能容纳所有的输入元素，并强制转换为int*
	int* nums = (int*)malloc(n * sizeof(int));

	if (nums == NULL)
	{
		printf("内存分配失败！\n");
		*len_ptr = 0;
		return NULL;
	}

	// 5. 输出提示信息，引导用户输入n个整数（以空格分隔）
	//printf("请输入%d个整数（空格分隔）：", n);


	// 6. 循环读取用户输入：通过for循环逐个读取n个整数，存入动态数组nums中
	for (int i = 0; i < n; i++)
	{
		// 读取第i个整数，存入nums数组的第i个元素（&nums[i]取数组元素地址）
		scanf("%d", &nums[i]);
	}


	// 7. 返回动态数组指针：将存储了用户输入元素的数组地址返回给调用者
	return nums;
}

// 函数功能：根据传入的整数数组，构建完整的单向链表
// 函数参数：nums - 整数数组指针，存储要构建链表的元素；len - 数组长度
// 函数返回值：ListNode* - 返回构建完成的链表头节点指针，供后续遍历求和使用

ListNode* buildLinkedList(int* nums, int len)
{
	if (nums == NULL|| len <= 0)
	{
		printf("输入无效！\n");
		return NULL;

	}


// 2. 创建链表头节点：调用createNode函数，以数组第一个元素为数据，创建头节点
// head指针保存头节点地址，作为链表的入口，不可丢失

ListNode* head = createNode(nums[0]);

// 3. 定义当前节点指针current，初始指向头节点，用于跟踪链表尾部，方便连接新节点
ListNode* current = head;

// 4. 循环构建后续节点：从数组第二个元素开始，逐个创建节点并连接到链表尾部
	for (int i = 1; i < len; i++)
	{
		// 4.1 连接新节点：将当前节点的next指针指向新创建的节点（以nums[i]为数据）
		current->next = createNode(nums[i]);

		// 4.2 移动当前节点指针：将current更新为新创建的节点（链表新的尾部），为下一次连接做准备
		current = current->next;
	}

	return head;
}

//函数功能，遍历链表，累计所有节点的整数值，实现相加
//函数参数 head - 链表头指针，提供链表访问入口
//函数返回值 int - 返回链表所有节点的和

int calclateSum(ListNode* head)
{
	//定义total，初始化为0，用于累加总值
	int total = 0;

	//定义遍历指针，初始指向头结点，用于遍历整个链表
	ListNode* current = head;

	//循环遍历链表，只要current不为NULL，说明还有节点未遍历
	while (current != NULL)
	{
		//累加节点值，将当前节点的val值累加到变量total中
		total += current->val;
		current = current ->next;
	}
	return total;
}

// 函数功能：释放链表中所有节点的动态内存，避免内存泄漏
// 函数参数：head - 链表头节点指针，提供链表的访问入口
// 函数返回值：void - 无返回值，仅执行内存释放操作

void freeLinkdList(ListNode* head)
{
	//定义遍历指针current，初始指向头结点，用于遍历整个链表
	ListNode* current = head;

	//释放节点内存，只要current不等于NULL，就说明还有节点未释放
	while (current != NULL)
	{
		//定义临时指针temp，保存当前节点，避免移动current后丢失当前节点
		ListNode* temp = current;

		//移动遍历指针，将current更新为下一个节点，确保后续节点不丢失
		current = current->next;

		//释放当前节点，调用free函数，释放temp指针指向节点内存
		free(temp);

	}
}

// 主函数：程序入口，负责调度所有功能函数，完成整体流程
// 函数返回值：int - 返回0表示程序正常终止，返回非0表示程序异常终止

int main()
{
	//定义局部变量len，用于存放用户输入数组长度
	int len;

	//调用函数
	//传入&len(len)的地址，用于接受input的长度
	int* nums = readInput(&len);

	//健壮性判断
	if (nums == NULL)
	{
		printf("输入无效！\n");
		return 1;
	}

	//调用函数，根据输入数组请遍历链表，获取头结点指针
	ListNode* head = buildLinkedList(nums, len);

	//调用计算函数
	int sum = calclateSum(head);

	printf("%d\n", sum);

	// 7. 释放动态内存：避免内存泄漏，释放所有动态分配的内存
	// 7.1 释放输入数组的内存：调用free函数，释放nums指向的动态数组内存
	free(nums);

	// 7.2 释放链表的内存：调用freeLinkedList函数，释放链表所有节点的内存
	freeLinkdList(head);

	return 0;
}