/* Module: CalcMonth.c
 * Summary:
 * Version: 1.0.0
 *
 * Notes:
 */

#include "CalcMonth.h"
#include <stdio.h>

// API implementations

/* Function: InitCalcMonth
 * Purpose: Initialize month calculation module
 * Input: void
 * Output: void
 * Return: void
 */
void InitCalcMonth(void)
{
}

/* Function: CalcMonth
 * Purpose: Calculate month from day-of-year tick
 * Input: tick
 * Output: none
 * Return: month
 */
short CalcMonth(int tick)
{
    short month = 0;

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
                                                    printf("找不到对应月份\n");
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


