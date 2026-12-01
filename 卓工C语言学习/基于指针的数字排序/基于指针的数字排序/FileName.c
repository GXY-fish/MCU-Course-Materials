#include <stdio.h>
#include <stdlib.h>

int main()
{
	int a[10], i, * p;//定义普通变量和数组指针变量
	p = &a[0];//每次定义指针变量后都要紧跟着赋予指针对应的变量位置

	printf("请输入10个数:\n");
	for (i = 0; i < 10; i++)
		scanf_s("%d", p + i);//给输入的十个数定义上数组中变量

	int j, t;
	for (j = 0; j <= 8; j++)
		for (i = 0; i <= 8 - j; i++)
			if (*(p + i) > *(p + i + 1))//记得*后是一个整体要加括号！
			{
				t = *(p + i);
				*(p + i) = *(p + i + 1);
				*(p + i + 1) = t;
			}

	printf("排序结果为:\n");
	for (i = 0; i < 10; i++)
		printf("%d\t", *(p + i));
	return 0;
}

