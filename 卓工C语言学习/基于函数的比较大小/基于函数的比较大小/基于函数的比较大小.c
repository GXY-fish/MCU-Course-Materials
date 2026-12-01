#include <stdio.h>
#include <stdlib.h>

static int compare(int a, int b); //声明比较函数

int main(void)         //主函数
{
    int a, b;

    printf("请输入一个数字\n");
    scanf_s("%d", &a);
    printf("请再输入一个数字\n");
    scanf_s("%d", &b);

    compare(a, b);//此步骤是在调用函数，因为函数里已经规定输出了所以不要写为printf("%d\n",compare(a, b));否则输出的b数值就会变成原来值的十倍

    system("pause");
    return 0;
}

static int compare(int a, int b)    //赋予比较函数
{
    if (a > b)
    {
        printf("%d>%d\n", a, b);
    }
    else
    {
        if (a < b)
        {
            printf("%d<%d\n", a, b);
        }

        else
        {
            printf("两个数字相等\n");
        }
    }
    return 0; //没有什么可以返回的就返回0
}
