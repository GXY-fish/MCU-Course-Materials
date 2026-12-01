#include <stdio.h>
#include <stdlib.h>

int main()
{
 double a[10] = {0};
	int i = 0, j = 0;
	double t;
	printf("Please enter 10 numbers:\n");
	for (i = 0; i <= 9; i++)
	{
		/* read a double; if input fails keep the default 0.0 */
       if (scanf_s("%lf", &a[i]) != 1)
		{
			a[i] = 0.0;
		}
	}
	for (j = 0; j <= 8; j++)
	{
		for (i = 0; i <= 8 - j; i++)
		{
			if (a[i] > a[i + 1])
			{
				t = a[i];
				a[i] = a[i + 1];
				a[i + 1] = t;
			}
		}
	}
	printf("Sorted result:\n");
	for (i = 0; i <= 9; i++)
		printf("%lf\t", a[i]);
	printf("\n");
	return 0;
}