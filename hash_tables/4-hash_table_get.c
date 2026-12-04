#include "hash_tables.h"

/**
 * hash_table_get - recupere la valeur associee a une cle
 * @ht: la table de hachage
 * @key: la cle recherchee
 *
 * Return: la valeur, ou NULL si la cle n'existe pas
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	hash_node_t *node;
	unsigned long int i;

	if (!ht || !key || !*key)
		return (NULL);
	i = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[i]; node; node = node->next)
		if (!strcmp(node->key, key))
			return (node->value);
	return (NULL);
}
