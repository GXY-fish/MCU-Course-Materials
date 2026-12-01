#include <stdio.h>
#include<stdlib.h>

int main(void)
{
	int a;
	int b;

	printf("请输入一个数字\n");
	scanf_s("%d", &a);
	printf("请再输入一个数字\n");
	scanf_s("%d", &b);
	if (a > b)
	{
		printf("%d > %d\n", a, b);
	}
	else
	{
		printf("%d < %d\n", a, b);
	}
	system("pause");

	return 0;
}