/* Module: CalcWeek.c
 * Summary:
 * Version: 1.0.0
 */

#include "CalcWeek.h"
#include <stdio.h>

/* Function: InitCalcWeek
 * Purpose: Initialize week calculation module
 */
void InitCalcWeek(void)
{
}

/* Function: CalcWeek
 * Purpose: Calculate weekday from day-of-year tick
 */
short CalcWeek(int tick)
{
    short week;
    short week1 = 3;            // base weekday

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
