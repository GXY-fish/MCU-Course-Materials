#include <stdio.h>
#include <stdlib.h>

void paixu(int a[], int n); // declare sorting function

int main()
{
	int a[10], i;

	printf("Please enter 10 numbers:\n");
	for (i = 0; i < 10; i++)
		scanf_s("%d", &a[i]);

	paixu(a, 10);  // call sorting function

	printf("Sorted result:\n");
	for (i = 0; i < 10; i++)
		printf("%d\t", a[i]);
	return 0;
}

void paixu(int a[], int n)
{
	int i, j, t;
	for (j = 0; j <= 8; j++)
		for (i = 0; i <= 8 - j; i++)
			if (a[i] > a[i + 1])
			{
				t = a[i];
				a[i] = a[i + 1];
				a[i + 1] = t;
			}
}