#include <stdio.h>

//顺序表定义
#define MAXSIZE 100/*静态顺序表*/
typedef int ElemType;

typedef struct
{
    ElemType data[MAXSIZE];/*一次性开辟好固定大小的数组，空间不能动态扩容*/
    int length;/*tracks how many elements are currently in the list.*/
}SeqList;/*给这个结构体新起的名字，后面直接用它定义变量*/

//顺序表初始化
void initList(SeqList *L)/*L：指向顺序表结构体的指针；只是去修改已经存在的对象用void:初始化不需要把数据返回给调用它的地方*/
{
    L->length = 0;/*访问顺序表里面记录长度的成员；=0代表一开始表里还没有有效数据，数组里剩下的空间还在，只是不算有效数据*/
}

//尾部添加元素
int appendElem(SeqList *L, ElemType e) /*传进指针，传进元素e*/
{
    if (L->length >= MAXSIZE)
    {
        printf("顺序表已满\n");
        return 0;
    }

    L->data[L->length] = e; /*L->length 是当前元素个数，也是下一个空位置的下标，所以先把 t 存到该位置，再将长度加一。*/
    L->length++;/*元素长度再加 1*/
    return 1;
}

//遍历
void listELem(SeqList *L)
{
    int i;
    for (i = 0; i < L->length; i++)
    {
        printf("%d ", L->data[i]);
    }
    printf("\n");
}

//插入数据元素
int inserElem(SeqList *L, int pos, ElemType e)
{
    if (L->length >= MAXSIZE)
    {
        printf("顺序表已满\n");
        return 0;
    }
    if (pos < 1 || pos > L->length)
    {
        printf("插入位置错误\n");
        return 0;
    }
    if (pos <= L->length)
    {
        int i;
        for ( i = L->length - 1; i >= pos - 1; i--)/*从后往前循环,把每个元素往后挪一格，空出pos-1这个下标位置，用来放新元素*/
        {
            L->data[i + 1] = L->data[i];/*为新元素腾位置，把i位置的值赋给i+1位置*/
        }
        L->data[pos - 1] = e;/*把逻辑位置转成数组下标，把新元素放进去*/
        L->length++;
    }
    return 1;
}

//删除元素
int deleteElem(SeqList *L, int pos, ElemType *e)
{
    if (L->length == 0 || e == NULL)
    {
        printf("空表或输出参数无效\n");
        return 0;
    }

    if (pos < 1 || pos > L->length)
    {
        printf("删除位置错误\n");
        return 0;
    }
    
    *e = L->data[pos - 1];/*把要删除的元素保存到 e 指向的变量中。pos 从 1 开始计数，而数组下标从 0 开始，所以要用 pos - 1。*/
    if (pos < L->length)
    {/*如果删除的不是最后一个元素，就需要把它后面的元素依次向前移动一格：*/
        int i;
        for (i = pos; i < L->length; i++)
        {
            L->data[i - 1] = L->data[i];
        }
    }
    L->length--;/*元素删除后，顺序表长度减 1。*/
    return 1;
}

//查找
int findElem(SeqList *L, ElemType e)
{
    if (L->length == 0)
    {
        printf("空列表\n");
        return 0;
    }
    int i;
    for (i = 0; i < L->length; i++)
    {
        if (L->data[i] == e)
        {
            return i + 1;
        }
    }
    return 0;
}

int main (int argc, char const *argv[])
{
    //声明一个顺序表并初始化
    SeqList list;//定义一个顺序表变量，直接在栈上开辟整块内存（静态顺序表）
    initList (&list);/*传list地址进去初始化*/
    printf("初始化成功，目前长度占用%d\n",list.length);/*list.length逻辑长度，代表当前有效元素的数量*/
    printf("目前占用内存%zu字节\n",sizeof(list.data));/*list.data数组实际占用的物理内存。静态数组无论有没有放数据，这块内存一开始就全分配好了，大小永远是MAXSIZE*sizeof(int)*/
    appendElem(&list, 88);/*需要遍历检查*/
    appendElem(&list, 45);
    appendElem(&list, 43);
    appendElem(&list, 27);
    listELem(&list);
    inserElem(&list, 2, 99);
    listELem(&list);

    ElemType delData;
    deleteElem(&list, 2, &delData); /*传入参数时，传入e的地址，存上要删除的数据*/
    printf("删除的元素是%d\n", delData);
    listELem(&list);

    printf("%d\n", findElem(&list,43));
    return 0;
}

/*
顺序表插入数据的最坏时间复杂度为O(n)，因为在最坏的情况下，需要将所有元素向后移动一位以腾出插入位置。
顺序表插入数据都最好时间复杂度为O(1)，因为如果插入位置在表尾，则不需要移动任何元素，只需将新元素直接添加到表尾即可。
*/

