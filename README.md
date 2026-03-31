# Hash Table (C)

This project implements a generic hash table using separate chaining with singly linked lists.

## Data Structures

### `info`
Stores one hash table entry:
- `key`: pointer to a heap-allocated key copy
- `value`: pointer to a heap-allocated value copy

### `hashtable_t`
Main hash table structure:
- `buckets`: array of linked lists, one list per hash bucket
- `size`: total number of key-value pairs currently stored
- `hmax`: number of buckets
- `hash_function`: function used to hash keys
- `compare_function`: function used to compare keys
- `key_val_free_function`: function used to free the key/value content in a node

### `ll_node_t`
Singly linked list node:
- `data`: pointer to node payload
- `next`: pointer to next node

### `linked_list_t`
Singly linked list structure:
- `head`: pointer to first node
- `data_size`: size in bytes of one node payload
- `size`: number of nodes

## Hash Table Functions (`hash_table.c` / `hash_table.h`)

### `int compare_function_ints(void *a, void *b)`
Compares two integer keys.
- Returns `0` if equal
- Returns `< 0` if `a < b`
- Returns `> 0` if `a > b`

### `int compare_function_strings(void *a, void *b)`
Compares two C-string keys using `strcmp`.
- Returns `0` if equal
- Otherwise follows `strcmp` semantics

### `unsigned int hash_function_int(void *a)`
Hashes an integer key and returns an unsigned hash value.
Uses a bit-mixing strategy for better distribution.

### `unsigned int hash_function_string(void *a)`
Hashes a null-terminated string key.
Uses the DJB2 hashing approach.

### `void key_val_free_function(void *data)`
Frees `key` and `value` fields from an `info` entry.
Used when removing entries or freeing the entire table.

### `hashtable_t *ht_create(unsigned int hmax, unsigned int (*hash_function)(void*), int (*compare_function)(void*, void*), void (*key_val_free_function)(void*))`
Creates and initializes a hash table.
- Allocates the table structure
- Allocates `hmax` buckets
- Initializes each bucket as an empty linked list of `info`
- Stores function pointers for hashing/comparing/freeing

### `int ht_has_key(hashtable_t *ht, void *key)`
Checks whether a key exists in the table.
- Returns `1` if key is found
- Returns `0` if key is not found

### `void *ht_get(hashtable_t *ht, void *key)`
Looks up a key and returns its value pointer.
- Returns pointer to stored value if found
- Returns `NULL` if key is missing

### `void ht_put(hashtable_t *ht, void *key, unsigned int key_size, void *value, unsigned int value_size)`
Inserts or updates a key-value pair.
- If key does not exist: allocates and copies key/value, then appends a new node
- If key exists: replaces the old value with a newly allocated copy
- Ignores operation if `ht`, `key`, or `value` is `NULL`

### `void ht_remove_entry(hashtable_t *ht, void *key)`
Removes an entry by key.
- Finds the correct bucket and node
- Removes the node from the list
- Frees key/value content and node memory
- Decrements table size

### `void ht_free(hashtable_t *ht)`
Frees all memory owned by the hash table.
- Frees each entry's key/value content
- Frees each bucket list
- Frees bucket array and table object

### `unsigned int ht_get_size(hashtable_t *ht)`
Returns the number of stored key-value pairs.
- Returns `0` if table pointer is `NULL`

### `unsigned int ht_get_hmax(hashtable_t *ht)`
Returns the number of buckets.
- Returns `0` if table pointer is `NULL`

## Linked List Functions (`linked_list.c` / `linked_list.h`)

### `linked_list_t *ll_create(unsigned int data_size)`
Creates an empty linked list configured to store elements of `data_size` bytes.

### `void ll_add_nth_node(linked_list_t* list, unsigned int n, const void* new_data)`
Inserts a new node at position `n`.
- If `n` is greater than list size, insertion happens at the end
- Copies `new_data` into newly allocated node storage

### `ll_node_t *ll_remove_nth_node(linked_list_t* list, unsigned int n)`
Removes and returns node at position `n`.
- If `n` is out of range, removes the last node
- Returns `NULL` for invalid/empty list
- Caller is responsible for freeing the returned node and its data

### `unsigned int ll_get_size(linked_list_t* list)`
Returns current number of nodes in list.

### `void ll_free(linked_list_t** pp_list)`
Frees all nodes and the list structure itself.
Sets the caller's list pointer to `NULL`.

### `void ll_print_int(linked_list_t* list)`
Prints list elements as integers.

### `void ll_print_string(linked_list_t* list)`
Prints list elements as strings.
