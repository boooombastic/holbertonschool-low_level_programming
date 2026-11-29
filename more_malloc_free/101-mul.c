#include "main.h"
#include <stdlib.h>

/**
 * _isdigit - checks if a string contains only digits
 * @s: string to validate
 *
 * Return: 1 if all characters are digits, 0 otherwise
 */
static int _isdigit(char *s)
{
	int i = 0;

	if (s == NULL || s[0] == '\0')
		return (0);

	while (s[i] != '\0')
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

/**
 * _strlen - returns length of a string
 * @s: input string
 *
 * Return: string length
 */
static int _strlen(char *s)
{
	int len = 0;

	while (s[len] != '\0')
		len++;
	return (len);
}

/**
 * print_error - prints Error followed by a newline and exits with status 98
 */
static void print_error(void)
{
	char *err = "Error\n";
	int i = 0;

	while (err[i] != '\0')
	{
		_putchar(err[i]);
		i++;
	}
	exit(98);
}

/**
 * print_product - prints non-leading digits of result array and frees memory
 * @res: array holding product digits
 * @total_len: total length of result array
 */
static void print_product(int *res, int total_len)
{
	int i, started = 0;

	for (i = 0; i < total_len; i++)
	{
		if (res[i] != 0)
			started = 1;
		if (started)
			_putchar(res[i] + '0');
	}
	if (!started)
		_putchar('0');
	_putchar('\n');
	free(res);
}

/**
 * multiply_strings - multiplies two numeric strings and prints the result
 * @s1: first numeric string
 * @s2: second numeric string
 */
static void multiply_strings(char *s1, char *s2)
{
	int len1 = _strlen(s1);
	int len2 = _strlen(s2);
	int total_len = len1 + len2;
	int *res;
	int i, j, prod, sum;

	res = malloc(sizeof(int) * total_len);
	if (res == NULL)
		exit(98);

	for (i = 0; i < total_len; i++)
		res[i] = 0;

	for (i = len1 - 1; i >= 0; i--)
	{
		for (j = len2 - 1; j >= 0; j--)
		{
			prod = (s1[i] - '0') * (s2[j] - '0');
			sum = prod + res[i + j + 1];
			res[i + j + 1] = sum % 10;
			res[i + j] += sum / 10;
		}
	}

	print_product(res, total_len);
}

/**
 * main - multiplies two positive numbers passed as arguments
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, 98 on invalid input
 */
int main(int argc, char **argv)
{
	if (argc != 3)
		print_error();

	if (!_isdigit(argv[1]) || !_isdigit(argv[2]))
		print_error();

	multiply_strings(argv[1], argv[2]);

	return (0);
}
