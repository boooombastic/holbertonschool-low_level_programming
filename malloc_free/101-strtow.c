#include "main.h"
#include <stdlib.h>

/**
 * count_words - counts the number of words separated by spaces
 * @str: input string
 *
 * Return: number of words
 */
static int count_words(char *str)
{
	int i = 0, words = 0, in_word = 0;

	while (str[i] != '\0')
	{
		if (str[i] != ' ' && in_word == 0)
		{
			in_word = 1;
			words++;
		}
		else if (str[i] == ' ')
		{
			in_word = 0;
		}
		i++;
	}
	return (words);
}

/**
 * free_words - frees previously allocated words and the array on failure
 * @words: array of word strings
 * @count: number of allocated words to free
 */
static void free_words(char **words, int count)
{
	int i;

	for (i = 0; i < count; i++)
		free(words[i]);
	free(words);
}

/**
 * strtow - splits a string into words
 * @str: string to split
 *
 * Return: pointer to NULL-terminated array of words, or NULL on failure
 */
char **strtow(char *str)
{
	char **result;
	int total_words, w = 0, i = 0, start, len, k;

	if (str == NULL || *str == '\0')
		return (NULL);

	total_words = count_words(str);
	if (total_words == 0)
		return (NULL);

	result = malloc(sizeof(char *) * (total_words + 1));
	if (result == NULL)
		return (NULL);

	while (str[i] != '\0' && w < total_words)
	{
		while (str[i] == ' ')
			i++;
		start = i;
		len = 0;
		while (str[i] != ' ' && str[i] != '\0')
		{
			len++;
			i++;
		}
		result[w] = malloc(sizeof(char) * (len + 1));
		if (result[w] == NULL)
		{
			free_words(result, w);
			return (NULL);
		}
		for (k = 0; k < len; k++)
			result[w][k] = str[start + k];
		result[w][len] = '\0';
		w++;
	}
	result[w] = NULL;

	return (result);
}
