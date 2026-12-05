#include <stdio.h>/*输入输出用*/
#include <stdlib.h>/*malloc、free.动态内存分配要用*/

#define MAXSIZE 100
typedef int ElemType;

//动态顺序表定义
typedef struct{
    ElemType *data;/*用malloc在堆上开辟一块连续内存存放数据*/
    int length;
}SeqList;

//顺序表初始化--动态分配内存
SeqList* initList()/*初始化函数，返回一个指向顺序表的指针；动态开辟；初始化顺序表不需要调用者提供任何数据*/
{
    SeqList *L = (SeqList *)malloc(sizeof(SeqList));/*分配一块内存，用来存放顺序表这个结构体本身；把地址赋值给指针L；L保存顺序表结构体的地址*/
    if (L == NULL)
    {
        return NULL;
    }/*动态分配内存检查失败*/

    L->data = (ElemType *)malloc(sizeof(ElemType) * MAXSIZE);/*再分配一块大内存，作为存放数据的数组，把地址交给L->data；L->data保存顺序表元素数组的地址*/
    
    if (L->data == NULL)
    {
        free(L);/*动态分配内存检查失败，第二次分配失败时释放第一次分配的内存，防止内存泄漏*/
        return NULL;
    }

    L->length = 0;/*初始化，有效元素数量设为0*/
    return L;/*返回新建好的顺序表的指针给主函数;initList 成功分配内存后却写了 return 0;，这会返回空指针；*/
}

//尾部添加元素
int appendElem(SeqList *L, ElemType e) /*传进指针，传进元素e*/
{
    if (L->length>=MAXSIZE)
    {
        printf("顺序表已满\n");
        return 0;
    }

    L->data[L->length] = e; /*只要不是满的就把传进来的元素插入下标的位置*/
    L->length++;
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
        for ( i = L->length - 1; i >= pos - 1; i--)
        {
            L->data[i + 1] = L->data[i];
        }
        L->data[pos - 1] = e;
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
    
    *e = L->data[pos - 1];
    if (pos < L->length)
    {
        int i;
        for (i = pos; i < L->length; i++)
        {
            L->data[i - 1] = L->data[i];
        }
    }
    L->length--;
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
    SeqList *list = initList();/*不写括号:这里的 initList 是函数本身，不是它返回的链表指针。应该调用函数*/
    if (list == NULL)
    {
        fprintf(stderr, "顺序表初始化失败\n");
        return 1;
    }
    
    printf("初始化成功，目前长度占用%d\n",list->length);
    printf("目前占用内存%zu字节\n",sizeof(ElemType) * MAXSIZE); /*sizeof(list->data) 得到的是指针大小，不是动态数组占用大小。数组数据区大小是 MAXSIZE * sizeof(ElemType)*/
    appendElem(list, 88);/*需要遍历检查*/
    appendElem(list, 45);
    appendElem(list, 43);
    appendElem(list, 27);
    listELem(list);/*注意这里不是&:list 已经是 SeqList *，而 listElem 也需要 SeqList *。加上 & 后变成了 SeqList **，类型不匹配。*/
    inserElem(list, 2, 99);
    listELem(list);

    ElemType delData;
    deleteElem(list, 2, &delData); /*传入参数时，传入e的地址，存上要删除的数据*/
    printf("删除的元素是%d\n", delData);
    listELem(list);

    printf("%d\n", findElem(list,43));

    free(list->data);
    free(list);/*退出前释放内存，避免程序结束前存在内存泄漏，单独分配的内存data和list都需要释放*/
    return 0;
}
