#include "hash_tables.h"
#include <string.h>

/**
 * hash_table_get - Retrieves the value associated with a key
 * @ht: Hash table to search
 * @key: Key to look up
 *
 * Return: Stored value, or NULL if the key is missing or invalid
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int index;
	const hash_node_t *node;

	if (!ht || !ht->array || !ht->size || !key || !*key)
		return (NULL);

	index = key_index((const unsigned char *)key, ht->size);
	node = ht->array[index];

	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
			return (node->value);
		node = node->next;
	}

	return (NULL);
}
