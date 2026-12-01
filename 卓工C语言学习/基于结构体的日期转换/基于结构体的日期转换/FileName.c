#include <stdio.h>
#include <stdlib.h>

typedef struct StructDateValTag
{
    short month, day, week; //结构体的元素
} StructDateVal;

static StructDateVal Date(int tick);

int main(void)
{
    int tick = 0;
    StructDateVal a;

    printf("请输入 1~366之间的任一数字\n");
    scanf_s("%d", &tick);

    a = Date(tick);

    printf("2020-%02d-%02d-星期%d\n", a.month, a.day, a.week);

    system("pause");

    return 0;
}

static StructDateVal Date(int tick)
{
    StructDateVal a = {0,0,0};

    if (tick > 0 && tick <= 31)
    {
        a.month = 1;
    }
    else if (tick <= 60)
    {
        a.month = 2;
    }
    else if (tick <= 91)
    {
        a.month = 3;
    }
    else if (tick <= 121)
    {
        a.month = 4;
    }
    else if (tick <= 152)
    {
        a.month = 5;
    }
    else if (tick <= 182)
    {
        a.month = 6;
    }
    else if (tick <= 213)
    {
        a.month = 7;
    }
    else if (tick <= 244)
    {
        a.month = 8;
    }
    else if (tick <= 274)
    {
        a.month = 9;
    }
    else if (tick <= 305)
    {
        a.month = 10;
    }
    else if (tick <= 335)
    {
        a.month = 11;
    }
    else if (tick <= 366)
    {
        a.month = 12;
    }
    else
    {
        printf("找不到对应月份\n");
    }

    if (tick > 0 && tick <= 31)
    {
        a.day = tick;
    }
    else if (tick <= 60)
    {
        a.day = tick - 31;
    }
    else if (tick <= 91)
    {
        a.day = tick - 60;
    }
    else if (tick <= 121)
    {
        a.day = tick - 91;
    }
    else if (tick <= 152)
    {
        a.day = tick - 121;
    }
    else if (tick <= 182)
    {
        a.day = tick - 152;
    }
    else if (tick <= 213)
    {
        a.day = tick - 182;
    }
    else if (tick <= 244)
    {
        a.day = tick - 213;
    }
    else if (tick <= 274)
    {
        a.day = tick - 244;
    }
    else if (tick <= 305)
    {
        a.day = tick - 274;
    }
    else if (tick <= 335)
    {
        a.day = tick - 305;
    }
    else if (tick <= 366)
    {
        a.day = tick - 335;
    }
    else
    {
        printf("找不到相应日期\n");
    }

    a.week = (tick % 7) + 2;
    if (a.week > 7)
        a.week -= 7;

    return a;
}