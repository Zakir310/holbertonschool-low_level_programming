#include "hash_tables.h"

/**
 * hash_table_set - ajoute ou met a jour un element dans la table
 * @ht: la table de hachage
 * @key: la cle (ne peut pas etre vide)
 * @value: la valeur (copiee avec strdup)
 *
 * Return: 1 si succes, 0 sinon
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	char *copy;
	unsigned long int i;

	if (!ht || !key || !*key || !value)
		return (0);
	copy = strdup(value);
	if (!copy)
		return (0);
	i = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[i]; node; node = node->next)
		if (!strcmp(node->key, key))
		{
			free(node->value);
			node->value = copy;
			return (1);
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
	node->next = ht->array[i];
	ht->array[i] = node;
	return (1);
}
