#include "main.h"

/**
 * print_cell - prints a formatted number cell in the times table
 * @prod: product value to print
 */
void print_cell(int prod)
{
	_putchar(',');
	_putchar(' ');
	if (prod < 10)
	{
		_putchar(' ');
		_putchar(' ');
		_putchar(prod + '0');
	}
	else if (prod < 100)
	{
		_putchar(' ');
		_putchar((prod / 10) + '0');
		_putchar((prod % 10) + '0');
	}
	else
	{
		_putchar((prod / 100) + '0');
		_putchar(((prod / 10) % 10) + '0');
		_putchar((prod % 10) + '0');
	}
}

/**
 * print_times_table - prints the n times table, starting with 0
 * @n: number of the times table (0 to 15)
 */
void print_times_table(int n)
{
	int row, col;

	if (n < 0 || n > 15)
		return;

	for (row = 0; row <= n; row++)
	{
		_putchar('0');
		for (col = 1; col <= n; col++)
			print_cell(row * col);
		_putchar('\n');
	}
}
