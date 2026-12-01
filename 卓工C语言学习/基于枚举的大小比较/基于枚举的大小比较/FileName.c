#include <stdio.h>
#include <stdlib.h>

typedef enum    //定义枚举（较大较小变量）
{
	ENUM_MAX = 0,
	ENUM_MIN
} EnumCompare;

static int compare(int a, int b, EnumCompare type);  //声明比较函数（数据类型+变量，枚举定义变量：EnumCompare type)

int main(void)
{
	int a, b;      //定义变量内存
	int maxFlag = 0;     // avoid name conflict with enum constants
	int minFlag = 1;

	printf("请输入一个数字\n");
	scanf_s("%d", &a);
	printf("请再输入一个数字\n");
	scanf_s("%d", &b);

	maxFlag = compare(a, b, ENUM_MAX);      //调用函数
	minFlag = compare(a, b, ENUM_MIN);

	system("pause");
	return 0;
}
static int compare(int a, int b, EnumCompare type)//阐述比较函数
{
	if (type == ENUM_MAX)
	{
		if (a > b)
			printf("%d>%d\n", a, b);
		else
			printf("两个数字相等\n");
	}
	else if (type == ENUM_MIN)
	{
		if (a < b)
			printf("%d<%d\n", a, b);
		else
			printf("两个数字相等\n");
	}
	return 0;
}
