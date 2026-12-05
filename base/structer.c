/*结构体的初始化与调用：
struct 结构体名 变量名；
struct point p;
变量名.结构体内部变量名=值;
p.x = 10;
*/
#include <stdio.h>
struct point
{
    int x;
    int y;   /*创建结构体*/
};

// int main(int argc, char const *argv[])
// {
//     struct point p;
//     p.x = 5;
//     p.y = 10;
//     printf("%d\n",p.x);
//     printf("%d\n",p.y);
//     return 0;
// }
/*创建一个point：编写一个函数,传入两个int参数,在函数创建一个结构体point类型的变量,
将传入的两个参数分别赋值给该结构体变量的x和y,最后将该结构体变量返回。*/
struct point creatpoint(int x,int y) 
{
    struct point temp;
    temp.x = x;
    temp.y = y;              /*创建结构体*/
    return temp;
}

int main (int argc, char const *argv[])
{
    struct point p; /*声明结构体的变量*//*用指针比较合理，传递效率更高*/
    p = creatpoint(5,10);/*创建结构体并赋值给p*/
    printf("%d\n", p.x);
    printf("%d\n", p.y);
    return 0;
}


/*
struct point *pp;   pp指向一个point结构体
(*pp).x = 10;       为pp所指向的结构体中的属性赋值
(*pp).y =5;

pp->x = 10;         c语言简写
pp->y = 5;
*/