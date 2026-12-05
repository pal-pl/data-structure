#include <stdio.h>
#include <stdlib.h>


#define MAXSIZE 100
typedef int ElemType;
typedef struct
{
    ElemType *data;/*指向一块数组空间，用来存栈里所有元素*/
    int top;
}Stack;

//初始化
Stack* initStack()
{
    Stack *s = (Stack*)malloc(sizeof(Stack));/*malloc 向内存申请一块空间，空间大小刚好放下一个 Stack 结构体；
把这块空间的地址，放到指针变量 s 里面。*/
    s->data = (ElemType* )malloc(sizeof(ElemType) * MAXSIZE);
    /*再申请一块内存，大小是 100 个 ElemType（也就是 int），把这块数组的地址交给 s->data，用来存栈里的数据。*/
    s->top = -1;/*设置栈顶标记为 -1，表示现在栈是空的*/
    return s;/*把刚刚建好的这个栈的地址返回给调用这个函数的地方。*/
}
//判断栈是否为空
int isEmpty(Stack *s)/*函数：判断栈是不是空。参数 s 是栈的地址。返回整数，1 代表空，0 代表不空*/
{
    if(s->top == -1)
    {
        printf("empty\n");
        return 1;
    }else
    {
        return 0;
    }
}

//进栈/压栈
int push(Stack *s,ElemType e)/*s：栈地址；e：要放进去的数据。返回 1 成功，0 失败*/
{
    if (s->top >= MAXSIZE - 1)/*判断栈满。MAXSIZE 是 100，下标最大是 99。top 到 99 就装满了*/
    {
        printf("manle\n");
        return 0;
    }
    s->top++;
    s->data[s->top] = e;/*把数据 e 放到 data 数组的 top 这个位置*/
    return 1;
}

//出栈
int pop(Stack *s, ElemType *e)/*s 是栈；*e 是指针，用来把取出来的数据送出去。返回 1 成功，0 失败*/
{
    if (s->top == -1)
    {
        printf("empty\n");
        return 0;
    }
    *e = s->data[s->top];/*把栈顶的数据拿出来，存到 e 指向的变量里，外面就能拿到这个值*/
    s->top--;/*top 减 1，相当于删掉栈顶元素（原来的数据还在数组里，只是我们不再访问它）*/
    return 1;
}

//获取栈顶元素
int getTop(Stack *s, ElemType *e)/*只看栈顶元素，不取走它。s 是栈；*e 用来带出栈顶的值。返回 1 成功，0 失败*/
{
    if(s->top == -1)
    {
        printf("empty\n");
        return 0;
    }
    *e = s->data[s->top];/*把栈顶的值复制给 e 指向的变量*/
    return 1;
}


int main(int argc, char const *argv[])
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