#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct node
{
    ElemType data;
    struct node *next;
}Node;

Node* initList()
{
    Node *head = (Node *)malloc(sizeof(Node));
    if (head == NULL)
    {
        return NULL;

    }
    head->data = 0;
    head->next = NULL;
    return head;
}

Node* getTail(Node *L)
{
    Node *p = L;
    while(p->next != 0)
    {
        p = p->next;
    }
    return p;
}
Node* insertTail(Node *tail,ElemType e)
{
    Node *p = (Node*)malloc(sizeof(Node));
    p->data = e;
    tail->next = p;
    p->next = NULL;
    return p;
}

void listNode(Node *L)
{
    Node *p = L->next;
    while (p != NULL)
    {
        printf("%d ",p->data);
        p = p->next;
    }
    printf("\n");
}

int findNodeFS(Node *L,int k)
{
    Node *fast = L->next;
    Node *slow = L->next;
    int i;
    for (i = 0; i < k; i++)
    {
        fast = fast->next;
    }

    while(fast != NULL)
    {
        fast = fast->next;
        slow = slow->next;
    }

    printf("倒数第%d个节点值为：%d\n", k, slow->data);
    return 1;
}

int main (int argc,char const *argv[])
{
    Node *List = initList();
    if (List == NULL)
    {
        printf("fault\n");
        return 1;
    }

    Node *tail = getTail(List);
    tail = insertTail(tail,10);
    tail = insertTail(tail,20);
    tail = insertTail(tail,30);
    tail = insertTail(tail,40);
    tail = insertTail(tail,50);
    tail = insertTail(tail,60);
    listNode(List);

    findNodeFS(List, 3);
    return 0;
}

