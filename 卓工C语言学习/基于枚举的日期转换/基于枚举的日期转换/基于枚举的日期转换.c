#include <stdio.h>
#include <stdlib.h>

#pragma warning(disable:4819) // Disable warning/error C4819 about characters not representable in current code page

int main(void)
{
    int tick = 0;
    short month, day;
    int week1 = 0;
    enum week
    {
        Sunday, Monday, Tuesday, Wednesday, Thursday, Friday, Saturday
    };
    // enum defines weekdays; values default to 0,1,2... which works with the modulo + switch below.

    printf("Today is 2020-01-01 - Wednesday\n");
    printf("Please enter a number (1-366):\n");
    scanf_s("%d", &tick);

    if (tick <= 31)
    {
        month = 1;
        day = tick;
    }
    else if ((tick > 31) &&  (tick <= 60))
    {
        month = 2;
        day = tick - 31;
    }
    else if ((tick > 60) &&  (tick <= 91))
    {
        month = 3;
        day = tick - 60;
    }
    else if ((tick > 91) && (tick <= 121))
    {
        month = 4;
        day = tick - 91;
    }
    else if ((tick > 121) &&  (tick <= 152))
    {
        month = 5;
        day = tick - 121;
    }
    else if ((tick > 152) &&  (tick <= 182))
    {
        month = 6;
        day = tick - 152;
    }
    else if ((tick > 182) &&  (tick <= 213))
    {
        month = 7;
        day = tick - 182;
    }
    else if ((tick > 213) &&  (tick <= 244))
    {
        month = 8;
        day = tick - 213;
    }
    else if ((tick > 244) &&  (tick <= 274))
    {
        month = 9;
        day = tick - 244;
    }
    else if ((tick > 274) &&  (tick <= 305))
    {
        month = 10;
        day = tick - 274;
    }
    else if ((tick > 305) &&  (tick <= 335))
    {
        month = 11;
        day = tick - 305;
    }
    else if ((tick > 335) && (tick <= 366))
    {
        month = 12;
        day = tick - 335;
    }

    week1 = (tick % 7) + 2;
    if (week1 > 7)
    {
        week1 = week1 - 7;
    }
    else
    {
        week1 = (tick % 7) + 2;
    }

    switch (week1)
    {
    case Sunday:
        printf("2020-%02d-%02d - Sunday", month, day);
        break;
    case Monday:
        printf("2020-%02d-%02d - Monday", month, day);
        break;
    case Tuesday:
        printf("2020-%02d-%02d - Tuesday", month, day);
        break;
    case Wednesday:
        printf("2020-%02d-%02d - Wednesday", month, day);
        break;
    case Thursday:
        printf("2020-%02d-%02d - Thursday", month, day);
        break;
    case Friday:
        printf("2020-%02d-%02d - Friday", month, day);
        break;
    case Saturday:
        printf("2020-%02d-%02d - Saturday", month, day);
        break;
    }
    system("pause");

    return 0;
}