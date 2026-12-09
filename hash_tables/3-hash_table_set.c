#include "hash_tables.h"

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: pointer to the hash table
 * @key: the key string (cannot be empty)
 * @value: the value associated with the key (must be duplicated)
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *new_node, *current;
	char *val_copy, *key_copy;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	current = ht->array[index];
	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
		{
			val_copy = strdup(value);
			if (val_copy == NULL)
				return (0);
			free(current->value);
			current->value = val_copy;
			return (1);
		}
		current = current->next;
	}

	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
		return (0);
	key_copy = strdup(key);
	val_copy = strdup(value);
	if (key_copy == NULL || val_copy == NULL)
	{
		free(key_copy);
		free(val_copy);
		free(new_node);
		return (0);
	}
	new_node->key = key_copy;
	new_node->value = val_copy;
	new_node->next = ht->array[index];
	ht->array[index] = new_node;
	return (1);
}
