#include <stdio.h>
#include <stdlib.h>

static short Month(int tick);        // month function declaration
static short Day(int tick);          // day function declaration
static short Week(int tick);         // week function declaration

int main(void)
{
    short (*pM)(int);   // function pointer variables
    short (*pD)(int);
    short (*pW)(int);
    pM = Month;
    pD = Day;
    pW = Week;

    int tick = 0;
    short year, month, day, week;

    printf("Enter a number between 1 and 366:\n");
    scanf_s("%d", &tick);

    month = Month(tick);
    day = Day(tick);
    week = Week(tick);

    printf("2020-%02d-%02d-Week%d\n", (*pM)(tick), (*pD)(tick), (*pW)(tick));

    system("pause");
    return 0;
}

static short Month(int tick)
{
    short month;

    if (tick > 0 && tick <= 31)
    {
        month = 1;
    }
    else
    {
        if (tick > 31 && tick <= 60)
        {
            month = 2;
        }
        else
        {
            if (tick > 60 && tick <= 91)
            {
                month = 3;
            }
            else
            {
                if (tick > 91 && tick <= 121)
                {
                    month = 4;
                }
                else
                {
                    if (tick > 121 && tick <= 152)
                    {
                        month = 5;
                    }
                    else
                    {
                        if (tick > 152 && tick <= 182)
                        {
                            month = 6;
                        }
                        else
                        {
                            if (tick > 182 && tick <= 213)
                            {
                                month = 7;
                            }
                            else
                            {
                                if (tick > 213 && tick <= 244)
                                {
                                    month = 8;
                                }
                                else
                                {
                                    if (tick > 244 && tick <= 274)
                                    {
                                        month = 9;
                                    }
                                    else
                                    {
                                        if (tick > 274 && tick <= 305)
                                        {
                                            month = 10;
                                        }
                                        else
                                        {
                                            if (tick > 305 && tick <= 335)
                                            {
                                                month = 11;
                                            }
                                            else
                                            {
                                                if (tick > 335 && tick <= 366)
                                                {
                                                    month = 12;
                                                }
                                                else
                                                {
                                                    printf("Month not found\n");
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
    return (month);
}

static short Day(int tick)
{
    short day;

    if (tick > 0 && tick <= 31)
    {
        day = tick;
    }
    else
    {
        if (tick > 31 && tick <= 60)
        {
            day = tick - 31;
        }
        else
        {
            if (tick > 60 && tick <= 91)
            {
                day = tick - 60;
            }
            else
            {
                if (tick > 91 && tick <= 121)
                {
                    day = tick - 91;
                }
                else
                {
                    if (tick > 121 && tick <= 152)
                    {
                        day = tick - 121;
                    }
                    else
                    {
                        if (tick > 152 && tick <= 182)
                        {
                            day = tick - 152;
                        }
                        else
                        {
                            if (tick > 182 && tick <= 213)
                            {
                                day = tick - 182;
                            }
                            else
                            {
                                if (tick > 213 && tick <= 244)
                                {
                                    day = tick - 213;
                                }
                                else
                                {
                                    if (tick > 244 && tick <= 274)
                                    {
                                        day = tick - 244;
                                    }
                                    else
                                    {
                                        if (tick > 274 && tick <= 305)
                                        {
                                            day = tick - 274;
                                        }
                                        else
                                        {
                                            if (tick > 305 && tick <= 335)
                                            {
                                                day = tick - 305;
                                            }
                                            else
                                            {
                                                if (tick > 335 && tick <= 366)
                                                {
                                                    day = tick - 335;
                                                }
                                                else
                                                {
                                                    printf("Day not found\n");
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
    return (day);
}

static short Week(int tick)
{
    short week;
    short week1 = 3;

    week = (tick % 7) + week1 - 1;
    if (week > 7)
    {
        week = week - 7;
    }
    else
    {
        week = (tick % 7) + week1 - 1;
    }

    return (week);
}
