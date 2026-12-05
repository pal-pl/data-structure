#include <stdio.h>
#include <stdlib.h>


typedef int ElemType;
typedef struct stack/*定义链表节点结构体（每个节点就是栈里一个元素）*/
{
    ElemType data;/*存这个节点的值*/
    struct stack *next;/*指针，指向下一个节点*/
}Stack;

//链式结构实现--初始化
Stack* initStack()
{
    Stack *s = (Stack*)malloc(sizeof(Stack));/*malloc 申请一块节点内存，作为头结点 s*/
    s->data = 0;/*头结点的数据域我们不用，随便赋值*/
    s->next = NULL;/*头结点后面暂时没有任何元素 → 空栈*/
    return s;
}
//判断栈是否为空
int isEmpty(Stack *s)
{
    if (s->next == NULL)
    {
        printf("empty\n");
        return 1;
    }
    else
    {
        return 0;
    }
}
//进栈
int push(Stack *s, ElemType e)/*头插法*/
{
    Stack *p = (Stack*)malloc(sizeof(Stack));/*新建节点p*/
    p->data = e;/*p里存数据e*/
    p->next = s->next;/*p 的 next 指向原来头结点后面的第一个节点*/
    s->next = p;/*头结点 s 的 next 改成指向 p*/
    return 1;/*返回 1 代表入栈成功*/
}

//出栈
int pop(Stack *s,ElemType *e)
{
    if(s->next == NULL)
    {
        printf("empty\n");
        return 0;
    }
    *e = s->next->data;/*把栈顶节点（s->next）的数据拿出来，放到 * e，外面 main 函数能拿到这个值*/
    Stack *q = s->next;/*用 q 保存栈顶节点地址（防止找不到、没法释放）*/
    s->next = q->next;/*头结点的 next 跳过 q，指向下一个节点*/
    free(q);/*free (q)：释放这个弹出节点的内存（链式栈一定要 free，不然内存泄漏）*/
    return 1;/*返回 1 成功*/
}

//获取栈顶元素
int getTop(Stack *s, ElemType *e)/*只读取栈顶，不删除节点、不 free
把 s->next 的数据复制给 e，链表结构不变*/
{
    if (s->next == NULL)
    {
        printf("empty\n");
        return 0;
    }
    *e = s->next->data;
    return 1;
}

int main(int argc,char const *argv[])
{
    Stack *s = initStack();
    push(s, 10);
    push(s, 20);
    push(s, 30);

    ElemType e;
    pop(s, &e);
    printf("%d\n", e);

    getTop(s, &e);
    printf("%d\n", e);

    return 0;
}