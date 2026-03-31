#include "hash_table.h"
#include <string.h>
#include <stdlib.h>
#include <stddef.h>

int compare_function_ints(void *a, void *b)
{
	int int_a = *((int *)a);
	int int_b = *((int *)b);

	if (int_a == int_b) {
		return 0;
	} else if (int_a < int_b) {
		return -1;
	} else {
		return 1;
	}
}

int compare_function_strings(void *a, void *b)
{
	char *str_a = (char *)a;
	char *str_b = (char *)b;

	return strcmp(str_a, str_b);
}

/*
 * Functii de hashing:
 */
unsigned int hash_function_int(void *a)
{
	/*
	 * Credits: https://stackoverflow.com/a/12996028/7883884
	 */
	unsigned int uint_a = *((unsigned int *)a);

	uint_a = ((uint_a >> 16u) ^ uint_a) * 0x45d9f3b;
	uint_a = ((uint_a >> 16u) ^ uint_a) * 0x45d9f3b;
	uint_a = (uint_a >> 16u) ^ uint_a;
	return uint_a;
}

unsigned int hash_function_string(void *a)
{
	/*
	 * Credits: http://www.cse.yorku.ca/~oz/hash.html
	 */
	unsigned char *puchar_a = (unsigned char*) a;
	unsigned long hash = 5381;
	int c;

	while ((c = *puchar_a++))
		hash = ((hash << 5u) + hash) + c; /* hash * 33 + c */

	return hash;
}

void key_val_free_function(void *data) {
	info *node_info = (info *)data;
    if(node_info) {
        if(node_info->key) {
            free(node_info->key);
        }
        if(node_info->value) {
            free(node_info->value);
        }
    }
}

hashtable_t *ht_create(unsigned int hmax, unsigned int (*hash_function)(void*),
		int (*compare_function)(void*, void*),
		void (*key_val_free_function)(void*))
{
	hashtable_t *ht = malloc(sizeof(hashtable_t));
    ht->hmax = hmax;
    ht->size = 0;
    ht->buckets = malloc(ht->hmax * sizeof(linked_list_t *));
    for(int i = 0; i < ht->hmax; ++i) {
        ht->buckets[i] = ll_create(sizeof(info));
    }
    ht->hash_function = hash_function;
    ht->compare_function = compare_function;
    ht->key_val_free_function = key_val_free_function;
    return ht;
}

int ht_has_key(hashtable_t *ht, void *key)
{
    size_t i = ht->hash_function(key) % ht->hmax;
	ll_node_t *curr = ht->buckets[i]->head;
    while(curr != NULL) {
        info *data = (info *)curr->data;
        if(ht->compare_function(key, data->key) == 0) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

void *ht_get(hashtable_t *ht, void *key)
{
    size_t i = ht->hash_function(key) % ht->hmax;
    ll_node_t *curr = ht->buckets[i]->head;
    while(curr != NULL) {
        info *data = (info *)curr->data;
        if(ht->compare_function(data->key, key) == 0) {
            return data->value;
        }
        curr = curr->next;
    }
    return NULL;
}

void ht_put(hashtable_t *ht, void *key, unsigned int key_size,
	void *value, unsigned int value_size)
{
    if(!ht || !key || !value) {
        return;
    }

    size_t i = ht->hash_function(key) % ht->hmax;
    ll_node_t *curr = ht->buckets[i]->head;
    while(curr != NULL) {
        info *data = (info *)curr->data;
        if(ht->compare_function(key, data->key) == 0) {
            free(data->value);
            data->value = malloc(value_size);
            memcpy(data->value, value, value_size);
            return;
        }
        curr = curr->next;
    }
    info data;
    
    data.key = malloc(key_size);
    memcpy(data.key, key, key_size);
    
    data.value = malloc(value_size);
    memcpy(data.value, value, value_size);

    ll_add_nth_node(ht->buckets[i], ht->buckets[i]->size, &data);
    ht->size++;
}

void ht_remove_entry(hashtable_t *ht, void *key)
{
    if (!ht || !key) {
        return;
    }
    size_t i = ht->hash_function(key) % ht->hmax;
    ll_node_t *curr = ht->buckets[i]->head;
    size_t n = 0;
    while(curr != NULL) {
        info *data = (info *)curr->data;
        if(ht->compare_function(key, data->key) == 0) {
            ll_node_t *node = ll_remove_nth_node(ht->buckets[i], n);
            ht->key_val_free_function(node->data);
            free(node->data);
            free(node);
            ht->size--;
            return;
        }
        curr = curr->next;
        n++;
    }
}

void ht_free(hashtable_t *ht)
{
    if(!ht) {
        return;
    }
    for(int i = 0; i < ht->hmax; ++i) {
        ll_node_t *curr = ht->buckets[i]->head;
        while(curr != NULL) {
            ht->key_val_free_function(curr->data);
            curr = curr->next;
        }
        ll_free(&ht->buckets[i]);
    }
    free(ht->buckets);
    free(ht);    
}

unsigned int ht_get_size(hashtable_t *ht)
{
	if (ht == NULL)
		return 0;

	return ht->size;
}

unsigned int ht_get_hmax(hashtable_t *ht)
{
	if (ht == NULL)
		return 0;

	return ht->hmax;
}