#include <stddef.h>
#include "main.h"

/**
 * _strlen_rec - returns the length of a string recursively
 * @s: string to measure
 *
 * Return: length of the string
 */
int _strlen_rec(char *s)
{
	if (*s == '\0')
		return (0);
	return (1 + _strlen_rec(s + 1));
}

/**
 * check_pal - checks recursively if characters match from both ends
 * @s: string to check
 * @left: starting index
 * @right: ending index
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int check_pal(char *s, int left, int right)
{
	if (left >= right)
		return (1);
	if (s[left] != s[right])
		return (0);
	return (check_pal(s, left + 1, right - 1));
}

/**
 * is_palindrome - returns 1 if a string is a palindrome and 0 if not
 * @s: string to check
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int is_palindrome(char *s)
{
	int len;

	if (s == NULL)
		return (0);
	len = _strlen_rec(s);
	if (len == 0)
		return (1);
	return (check_pal(s, 0, len - 1));
}
