/*
 * CalcDay.h
 * API declarations for day calculation
 */

#ifndef _CALC_DAY_H_
#define _CALC_DAY_H_

/* Included headers */

/* API function declarations */
void InitCalcDay(void);       /* initialize day module */
short CalcDay(int tick);      /* calculate day from day-of-year */

#endif /* _CALC_DAY_H_ */
