#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100
typedef int ElemType;
typedef struct
{
    // 增加啊一个注释
    ElemType data[MAXSIZE];
    int front;
    int rear;
}Queue;

//初始化
void initQueue(Queue *Q)
{
    Q->front = 0;
    Q->rear = 0;
}
//判断队列是否为空
int isEmpty(Queue *Q)
{
    if (Q->front == Q->rear)
    {
        printf("Empty\n");
        return 1;
    }else
    {
        return 0;
    }
}



//出队
ElemType dequeue(Queue *Q)
{
    if (Q->front == Q->rear)
    {
        printf("empty\n");
        return 0;
    }
    ElemType e = Q->data[Q->front];
    Q->front++;
    return e;
}

//队尾满了，调整队列
int queueFull(Queue *Q)
{
    if (Q->front > 0)
    {
        int step = Q->front;
        int i;
        for (i = Q->front;i <= Q->rear; ++i)
        {
            Q->data[i - step] = Q->data[i];
        }
        Q->front = 0;
        Q->rear = Q->rear - step;
        return 1;
    }
    else
    {
        printf("Full\n");
        return 0;
    }
}

//入队
int equeue(Queue *Q, ElemType e)
{
    if(Q->rear >= MAXSIZE)
    {
        if(!queueFell(Q))
        {
            return 0;
        }
    }
    Q->data[Q->rear] = e;
    Q->rear++;
    return 1;
}


//获取队头元素
int getHead(Queue *Q,ElemType *e)
{
    if (Q->front == Q->rear)
    {
        printf("empty\n");
        return 0;
    }
    *e = Q->data[Q->front];
    return 1;
}