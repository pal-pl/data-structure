#include <stdio.h>
struct point
{
    int x;
    int y;   /*创建结构体a*/
};

int main(int srgc,char const *argv[])
{
    struct point p;
    p.x = 5;
    p.y = 10;        /*创建结构体*/

    struct point *pp;  /*创建一个结构体类型的指针*/
    pp = &p;           /*p的地址赋值给pp*/

    (*pp).x = 10;       /*尝试通过地址赋值*/
    (*pp).y = 5;

    printf("x=%d,y=%d\n", p.x, p.y);
    printf("x=%d,y=%d\n",pp->x, pp->y);
    return 0;
    
    
}

/*类型定义：
typedef  数据类型 别名
typedef int zx
*/

/*应用于声明结构体：
typedef struct
{
    数据类型 变量名；
    .....
}别名;
*/