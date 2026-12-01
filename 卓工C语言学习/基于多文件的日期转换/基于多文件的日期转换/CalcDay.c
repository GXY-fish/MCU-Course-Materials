/* Module: CalcDay.c
 * Summary:
 * Version: 1.0.0
 */

#include <stdio.h>
#include "CalcDay.h"

/* Function: InitCalcDay
 * Purpose: Initialize day calculation module
 */
void InitCalcDay(void)
{
}

/* Function: CalcDay
 * Purpose: Calculate day of month from day-of-year tick
 */
short CalcDay(int tick)
{
    short day = 0;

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
                                                    printf("Date not found\n");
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