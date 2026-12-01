#include <stdio.h>
#include <stdlib.h>

/* Use enum member names that won't collide with existing macros */
typedef enum Enumplan {
    EP_Compare = 0,
    EP_Input,
    EP_Output
} Enumplan;

static void paixu(int a[], Enumplan type);

int main(void)
{
    int a[10] = { 0 };

    printf("请输入10个数:\n");
    paixu(a, EP_Input);

    paixu(a, EP_Compare);

    printf("排序结果为:\n");
    paixu(a, EP_Output);

    return 0;
}

static void paixu(int a[], Enumplan type)
{
    int i, j, t;

    switch (type)
    {
    case EP_Compare:
        for (j = 0; j <= 8; j++)
            for (i = 0; i <= 8 - j; i++)
                if (a[i] > a[i + 1])
                {
                    t = a[i];
                    a[i] = a[i + 1];
                    a[i + 1] = t;
                }
        break;

    case EP_Input:
        for (i = 0; i < 10; i++)
        {
            scanf_s("%d", &a[i]);
        }
        break;

    case EP_Output:
        for (i = 0; i < 10; i++)
        {
            printf("%d\t", a[i]);
        }
        break;
    }
}