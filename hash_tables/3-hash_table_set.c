#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>

/**
 * hash_table_set - Adds a key or updates its value
 * @ht: Hash table
 * @key: Nonempty key
 * @value: Value to copy
 *
 * Return: 1 on success, 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *node;
	char *copy;

	if (!ht || !ht->array || !ht->size || !key || !*key || !value)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	copy = strdup(value);
	if (!copy)
		return (0);

	for (node = ht->array[index]; node; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = copy;
			return (1);
		}
	}

	node = malloc(sizeof(*node));
	if (!node)
	{
		free(copy);
		return (0);
	}
	node->key = strdup(key);
	if (!node->key)
	{
		free(copy);
		free(node);
		return (0);
	}
	node->value = copy;
	node->next = ht->array[index];
	ht->array[index] = node;
	return (1);
}
