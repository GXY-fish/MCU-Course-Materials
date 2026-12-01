#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int tick = 0; // start value 0, valid input 1~366

    short year = 2020;     // initial year
    short month = 1;       // initial month
    short day = 1;         // initial day
    short week = 3;        // initial weekday (3 = Wednesday)

    short n;               // accumulated days

    short month1;          // month value
    // keep a single day variable; day1 removed to avoid duplicate name issues
    short week1;           // weekday value

    printf("Today is 2020-01-01 (Wednesday)\n");
    printf("Please enter a value between 1 and 366:\n");
    scanf_s("%d", &tick);

    if (tick > 0 && tick <= 31)
    {
        month1 = 1;
        n = 0;
    }
    else
    {
        if (tick > 31 && tick <= 60)
        {
            month1 = 2;
            n = 31;
        }
        else
        {
            if (tick > 60 && tick <= 91)
            {
                month1 = 3;
                n = 60;  // 31+29
            }
            else
            {
                if (tick > 91 && tick <= 121)
                {
                    month1 = 4;
                    n = 91;  // 31 + 29 + 31
                }
                else
                {
                    if (tick > 121 && tick <= 152)
                    {
                        month1 = 5;
                        n = 121;  // 31 + 29 + 31 + 30
                    }
                    else
                    {
                        if (tick > 152 && tick <= 182)
                        {
                            month1 = 6;
                            n = 152;  // 31 + 29 + 31 + 30 + 31
                        }
                        else
                        {
                            if (tick > 182 && tick <= 213)
                            {
                                month1 = 7;
                                n = 182;  // 31 + 29 + 31 + 30 + 31 + 30
                            }
                            else
                            {
                                if (tick > 213 && tick <= 244)
                                {
                                    month1 = 8;
                                    n = 213;  // 31 + 29 + 31 + 30 + 31 + 30 + 31
                                }
                                else
                                {
                                    if (tick > 244 && tick <= 274)
                                    {
                                        month1 = 9;
                                        n = 244;  // +31
                                    }
                                    else
                                    {
                                        if (tick > 274 && tick <= 305)
                                        {
                                            month1 = 10;
                                            n = 274;  // +30
                                        }
                                        else
                                        {
                                            if (tick > 305 && tick <= 335)
                                            {
                                                month1 = 11;
                                                n = 305;  // +31
                                            }
                                            else
                                            {
                                                if (tick > 335 && tick <= 366)
                                                {
                                                    month1 = 12;
                                                    n = 335;  // +30
                                                }
                                                else
                                                {
                                                    printf("No corresponding month found\n");
                                                    return 0;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    day = tick - n;
    week1 = (tick % 7) + week - 1;
    if (week1 > 7)
    {
        week1 = week1 - 7;
    }
    else
    {
        week1 = (tick % 7) + week - 1;
    }

    printf("%4d-%02d-%02d, weekday %d\n", year, month1, day, week1);
    system("pause");

    return 0;
}


