/*   
    2026年1月14日09:37:14
    描述
    牛牛从键盘输入一个长度为 n 的数组，问你能否用这个数组组成一个链表，并顺序输出链表每个节点的值。
    输入描述：
    第一行输入一个正整数 n ，表示数组的长度
    输出描述：
    制作一个链表然后输出这个链表的值
    示例1
    输入：
    4
    5 4 2 1
    输出：
    5 4 2 1
    说明：请实现链表后再遍历输出结果！
*/

//=========================结构体复习===========================

/*
// 基本格式
struct 结构体标签（结构体名称）{
    数据类型  成员变量1;  // 结构体的第一个属性
    数据类型  成员变量2;  // 结构体的第二个属性
    // ... 可以定义多个成员变量
};
*/

//=============================================================


//定义一个名为Student的结构体，描述学生对象

/*
struct Student {
    char name[20];//姓名
    int id;       //学号
    float score;  //分数
};
*/

//补充：简化结构体类型名（typedef）

//格式：typedef + struct + 标签 + {成员} + 简化后的类型名

/*
typedef struct Student {
    char name[20];
    int id;
    float score;
}Student;//后续用 Student 直接代替 struct Student
*/

//后续定义结构体变量时，就可以直接写Student stu1;
// 无需写struct Student stu1;，简化了代码。

//====================================================================

//成员访问（两种方式）

        /*
            方式 1：直接访问（. 操作符，点运算符）
            适用场景：访问结构体变量（非指针）的成员。
            格式：结构体变量名.成员变量名
        */

#define _CRT_SECURE_NO_WARNINGS
# include <stdio.h>
# include <stdlib.h>

/*
typedef struct Student {
    char name[20];
    int id;
    float score;
}Student;

int main()
{
    //定义一个结构体变量stu（普通变量，非指针）
    Student stu;

    //用.操作符给结构体成员赋值

    stu.id = 1001;
    stu.score = 99.8;

    //字符串赋值需要用strcpy，不能直接用=

    sprintf(stu.name, "zhangsan");

    //用.操作符输出成员名

    printf("姓名：%s\n", stu.name);//%s 字符串
    printf("学号：%d\n", stu.id);
    printf("得分：%.1f\n", stu.score);

    return 0;
}


*/

//===========================================================================

/*
            方式 2：间接访问（-> 操作符，箭头运算符）
            适用场景：访问结构体指针变量指向的结构体成员。
            格式：结构体指针变量名->成员变量名
            （等价于 (*结构体指针变量名).成员变量名，但->更简洁）
*/

/*
typedef struct Student {
    char name[20];
    int id;
    float socre;
}Student;

int main()
{
    //1、定义结构体指针，并分配内存（malloc返回指针类型）
    Student* stu_ptr = (Student*)malloc(sizeof(Student));
    //   * stu_ptr 指针变量
    //    (Student*)malloc 强制类型转换
    //    (sizeof(Student))计算结构体 Student 大小
    //printf("结构体大小为：%d\n", sizeof(Student));

    if (stu_ptr == NULL)
    {
        printf("内存分配失败\n");
        exit (1);
    }

    //2、用 -> 操作符 去给指针指向的结构体成员赋值

    stu_ptr->id = 199;
    stu_ptr->socre = 199.9;
    sprintf(stu_ptr->name, "Zhang_San");

    //3、用 -> 操作符访问并输出成员

    printf("姓名: %s\n", stu_ptr->name);
    printf("学号: %d\n", stu_ptr->id);
    printf("得分: %.1f\n", stu_ptr->socre);

    //4、等价写法

    printf("等价访问 -->  学号： %d\n", (*stu_ptr).id);

    //5、释放内存

    free(stu_ptr);
    stu_ptr = NULL;


    return 0;
}

*/

//===========================================================================


//======================     回归题目    =====================================

//步骤 1：66-68行


//步骤 2：定义链表节点结构体（构建链表的核心模板）
typedef struct ListNode {
    int val;//节点1，存储节点的整数值（对应输入数组的元素）
    struct ListNode* next;//节点2，自引用指针，指向同类型的下一个指针，用于串联链表
    //通过这个指针，才能将一个个独立的节点串联起来，形成链式结构。
    //struct ListNode是关键的「指向类型」，告诉编译器这个指针指向链表节点结构体
    //结构体内部自引用时，typedef的别名ListNode还未生效，所以必须写struct ListNode*，而不能直接写ListNode*。
    //新节点的next会初始化为NULL，标记链表的末尾，避免野指针。
}ListNode;


//步骤 3：编写辅助函数 —— 创建单个链表节点（避免重复代码）
//2. 辅助函数，创建单个链表节点，返回创建好的节点指针
ListNode* createSingleNode(int val) 
//int val 匹配链表节点数据域int val的类型，确保赋值时类型一致，无编译错误；
{
    //步骤3.1 为新节点分配内存，大小为链表节点结构体的大小
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    //(ListNode*)是强制类型转换，将malloc返回的void*类型转换为ListNode*类型

    //步骤3.2 健壮性检查，如果没分配成功则返回NULL

    if (newNode == NULL)
    {
        printf("新节点分配失败！\n");
        exit(1);//终止程序，避免后续操作野指针导致崩溃
    }

    //步骤3.3 初始化新节点的数据域和指针域
    newNode->val = val;//给节点赋值（传入参数val）
    newNode->next = NULL;//指针域初始化为NULL，避免野指针，标记末尾节点

    //3.4 返回创建好的新指针
    return newNode;
}

//步骤 4：编写核心函数 —— 根据输入数组构建完整链表

//输入数组为数据源，利用上面的createSingleNode函数，创建并串联所有节点
// 形成一个完整的单向链表，返回链表的头节点（链表的唯一入口）


//3. 核心函数，根据输入数组（长度n，数组nums[]），构建单向链表，返回表头节点

ListNode* buildLinkedListFromArray(int n, int nums[])
{
    //4.1 处理特殊情况，输入小于n<=0,直接返回NULL
    if (n <= 0)
    {
       return NULL;
    }

    //4.2 创建链表的头结点head，(nums[0]);（存储数组的第一个元素，作为链表入口）
    ListNode* head = createSingleNode(nums[0]);

    //4.3 定义current指针，用于遍历构建后续节点，（避免修改头结点，丢失链表入口）
    ListNode* current = head;//current都是局部变量


/*
     循环起始索引i=1的原因：
     1.  循环前已用nums[0]创建链表头节点，该元素已处理完毕；
     2.  从i=1开始遍历，仅处理剩余的nums[1]~nums[n-1]，避免重复创建节点；
     3.  最终保证链表节点个数与输入数组长度n一致，无冗余、无遗漏。
*/
    //4.4 遍历剩余数组元素，从（索引1开始），构建后续节点并串联
    for (int i = 1; i < n; i++)
    {
        //4.4.1 创建新节点，（存储当前数组元素），并连接到current节点的next
        current->next = createSingleNode(nums[i]);

        //4.4.2 current指针后移，指向新创建的节点，准备构建下一节点
        current = current->next;
    }

    //步骤4.5 返回链表头结点，后续可以通过头结点访问整个链表
    return head;
}

//步骤 5：编写核心函数 —— 顺序遍历链表并输出节点值（满足题目输出要求）
//从链表头节点开始，逐个访问每个节点，输出节点的值（空格分隔）
//严格满足题目 “构建链表后再遍历输出” 的要求，不能直接输出数组。


//4. 创建一个函数，顺序遍历链表并输出所有节点
//void = 「无返回值」，表示这个函数只负责 “做事”（比如这里的打印链表）
//在 C 语言中，只要函数满足以下条件，就应该用void作为返回值类型
//1. 函数的核心职责是「执行某个操作」（比如打印、释放内存、修改数据等），而不是「计算并返回某个结果」；
//2. 不需要给调用者返回任何有效数据，调用者只需触发该函数的操作，无需后续处理返回结果。

void traverAndPrintfLinkedList(ListNode* head)
{
    //5.1 定义遍历指针current，从链表头结点开始（不修改头结点）
    ListNode* current = head;//current都是局部变量

    //5.2 循环遍历链表 终止条件，当current为NULL，（达到链表末尾）
    while (current != NULL)
    {
        //5.2.1 输出当前节点的值，空格分割
        printf("%d ", current->val);

        //5.2.2 遍历指针后移 访问下一个节点 ---链表遍历的核心操作---
        current = current->next;
        //遍历指针后移，将current更新为下一个节点的地址
        // 实现 “逐个访问”，这是链表遍历的核心操作，和构建链表时的指针后移逻辑一致。
    }

}

//步骤 6：编写辅助函数 —— 释放链表内存（避免内存泄漏）

//手动释放之前用malloc分配的所有链表节点内存，避免内存泄漏，养成良好的 C 语言编程习惯。



//5. 辅助函数，释放链表所有节点的内存，防止内存泄漏

void freeLinkedListMenory(ListNode* head)
{
    ListNode* tempNode;//临时指针，用于保存下一个节点的地址

    //6.1 循环释放每一个节点的地址

    while (head != NULL)
    {
        //6.1.1 先保存上一个节点的地址（避免释放当前节点后，丢失下一个节点）
        tempNode = head->next;

        //6.1.2 释放当前节点的内存 释放malloc分配的堆区内存
        free(head);

        //6.1.3 头结点指针后移，指向保存的下一个节点的地址，准备释放下一个节点
        head = tempNode;
    }
}

//步骤 7：编写主函数（程序入口，整合所有步骤，完成任务）

//程序的入口，处理用户输入（读取n和数组），调用前面编写的所有函数，完成 “构建链表→遍历输出” 

//主函数，整合所有步骤

int main()
{
    //步骤 7.1 读取用户输入数组长度 n 

    int n = 0;
    scanf("%d", &n);

    //步骤7.2 读取用户输入n个整数，用数组来接收

    //int nums[n];不支持
    
    // 方法1：#define MAX_N 1000  // 宏定义，编译时替换为常量1000，MSVC支持
    // 方法2：int* nums = (int*)malloc(n * sizeof(int));  // 动态分配n个int大小的内存
    // 建议方法1，这里使用方法二
    
    int* nums = (int*)malloc(n * sizeof(int));
    if (nums == NULL)
    {
        printf("主函数nums内存分配失败！！！\n");
        exit(1);
    }

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &nums[i]);
    }

    //步骤7.3 调用函数x 用数组构建链表 获取链表头结点
    ListNode* linkedListHead = buildLinkedListFromArray(n, nums);

    //步骤7.4 调用函数 循环遍历链表 并输出结果
    traverAndPrintfLinkedList(linkedListHead);

    //步骤7.5 调用函数 释放链表所有内存（避免内存泄漏）
    freeLinkedListMenory(linkedListHead);

    return 0;
}


/*
    提炼单向链表的 “通用操作模板”
    几乎所有单向链表的操作，都遵循以下模板：

     1. 定义辅助指针，保护头节点
    ListNode* current = head;
     2. 处理特殊情况（空链表）
    if (head == NULL) {
         对应逻辑
        return;
    }
     3. 循环遍历，终止条件：current != NULL 或 current->next != NULL
    while (current != NULL) {
         4. 核心操作（查找、修改、删除等）
         ...
         5. 辅助指针后移，避免死循环
        current = current->next;
    }

    1.  夯实基础：熟记3个核心概念，吃透4个基本操作；
    2.  动手实践：仿写→小改动→独立闭卷实现，拒绝眼会手不会；
    3.  突破难点：画图分析指针操作，完成3个高频基础题型；
    4.  总结规律：提炼通用模板，明确局限性，为后续学习铺垫。

*/
