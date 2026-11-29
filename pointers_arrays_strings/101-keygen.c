#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 * main - generates random valid passwords for the program 101-crackme
 *
 * Return: Always 0 (Success)
 */
int main(void)
{
	int sum = 0;
	int n;

	srand(time(NULL));
	while (sum < 2772 - 126)
	{
		n = (rand() % 94) + 33;
		sum += n;
		putchar(n);
	}
	putchar(2772 - sum);

	return (0);
}
