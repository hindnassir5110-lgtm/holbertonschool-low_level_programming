# C - Hash Tables

## Description

This project focuses on implementing hash tables in C.
It covers hash functions, key indexing, collision handling,
data insertion, retrieval, printing, and memory management.

Collisions are handled using separate chaining with singly
linked lists.

## Learning Objectives

- Understand what a hash function is.
- Understand what makes a good hash function.
- Understand how hash tables work.
- Implement the djb2 hashing algorithm.
- Handle collisions using separate chaining.
- Insert, update, and retrieve key/value pairs.
- Manage dynamically allocated memory.
- Prevent memory leaks using proper memory deallocation.
- Understand the advantages and disadvantages of hash tables.

## Requirements

- Language: C
- Operating System: Ubuntu 20.04 LTS
- Compiler: GCC
- Coding Style: Betty
- Standard: GNU89
- All files must end with a new line.
- Header files must be include guarded.

## Compilation Flags

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89
```

## Data Structures

### Hash Node

```c
typedef struct hash_node_s
{
	char *key;
	char *value;
	struct hash_node_s *next;
} hash_node_t;
```

Each node contains:

- `key`: A unique, non-empty string.
- `value`: The value associated with the key.
- `next`: A pointer to the next node in the chain.

### Hash Table

```c
typedef struct hash_table_s
{
	unsigned long int size;
	hash_node_t **array;
} hash_table_t;
```

The hash table contains:

- `size`: The number of slots in the array.
- `array`: An array of pointers to hash nodes.

## Files and Functions

| File | Description |
|------|-------------|
| `0-hash_table_create.c` | Creates and initializes a hash table. |
| `1-djb2.c` | Implements the djb2 hashing algorithm. |
| `2-key_index.c` | Calculates the index of a key. |
| `3-hash_table_set.c` | Adds or updates a key/value pair. |
| `4-hash_table_get.c` | Retrieves the value associated with a key. |
| `5-hash_table_print.c` | Prints all key/value pairs. |
| `6-hash_table_delete.c` | Deletes the hash table and frees allocated memory. |
| `hash_tables.h` | Contains data structures and function prototypes. |
| `README.md` | Project documentation. |

## Function Prototypes

```c
hash_table_t *hash_table_create(unsigned long int size);

unsigned long int hash_djb2(const unsigned char *str);

unsigned long int key_index(const unsigned char *key, unsigned long int size);

int hash_table_set(hash_table_t *ht, const char *key, const char *value);

char *hash_table_get(const hash_table_t *ht, const char *key);

void hash_table_print(const hash_table_t *ht);

void hash_table_delete(hash_table_t *ht);
```

## Tasks

### 0. Create a Hash Table

Creates a hash table of a specified size and initializes
all array elements to NULL.

Returns a pointer to the new hash table or NULL on failure.

### 1. djb2 Hash Function

Implements the djb2 hashing algorithm to convert a string
into an unsigned long integer.

The algorithm starts with an initial hash value of 5381.

```c
hash = hash * 33 + c;
```

### 2. Key Index

Calculates the array index where a key should be stored.

```c
index = hash_djb2(key) % size;
```

For a positive table size, the resulting index is between
0 and size - 1.

### 3. Hash Table Set

Adds a new key/value pair to the hash table.

- Duplicates the key and value.
- Updates the value if the key already exists.
- Rejects empty keys.
- Accepts empty values.
- Handles collisions using separate chaining.

Returns 1 on success and 0 on failure.

### 4. Hash Table Get

Searches for a key and retrieves its associated value.

Returns NULL if the key does not exist.

### 5. Hash Table Print

Prints all key/value pairs in array and linked list order.

Example output:

```text
{'Betty': 'Cool', 'python': 'awesome', 'c': 'fun'}
```

An empty hash table prints:

```text
{}
```

### 6. Hash Table Delete

Deletes the entire hash table and releases all dynamically
allocated memory.

Memory is released in the following order:

1. Node keys.
2. Node values.
3. Individual nodes.
4. Hash table array.
5. Hash table structure.

## Collision Handling

A collision occurs when two different keys produce the
same array index.

This project uses separate chaining to handle collisions.
Each array slot can contain a singly linked list of nodes.

New nodes are inserted at the beginning of the list.

Examples of colliding keys:

- `hetairas` and `mentioner`
- `heliotropes` and `neurospora`
- `depravement` and `serafins`
- `stylist` and `subgenera`

## Example Usage

```c
#include "hash_tables.h"
#include <stdio.h>

int main(void)
{
	hash_table_t *ht;
	char *value;

	ht = hash_table_create(1024);

	if (ht == NULL)
		return (1);

	hash_table_set(ht, "name", "Hind");
	hash_table_set(ht, "language", "C");

	value = hash_table_get(ht, "name");

	if (value != NULL)
		printf("%s\n", value);

	hash_table_print(ht);
	hash_table_delete(ht);

	return (0);
}
```

## Compilation and Testing

Compile the project using a local test file named `6-main.c`:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 \
6-main.c 0-hash_table_create.c 1-djb2.c \
2-key_index.c 3-hash_table_set.c \
4-hash_table_get.c 5-hash_table_print.c \
6-hash_table_delete.c -o g
```

Run the executable:

```bash
./g
```

## Memory Management

The project uses dynamic memory allocation through:

- `malloc()`
- `calloc()`
- `strdup()`
- `free()`

Memory can be checked using Valgrind:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./g
```

Expected memory check results:

```text
in use at exit: 0 bytes in 0 blocks
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```

## Betty Style Check

```bash
betty [0-6]-*.c hash_tables.h
```

## Time Complexity

Assuming constant-length keys and values, and a bounded
average load factor:

| Operation | Average Case | Worst Case |
|-----------|--------------|------------|
| Insert | O(1) | O(n) |
| Search | O(1) | O(n) |
| Update | O(1) | O(n) |
| Print | O(m + n) | O(m + n) |
| Delete Entire Table | O(m + n) | O(m + n) |

- `n`: Number of stored elements.
- `m`: Number of array slots.

## Concepts Covered

- Hash Tables
- Hash Functions
- Arrays
- Pointers and Double Pointers
- Structures
- Singly Linked Lists
- Separate Chaining
- Dynamic Memory Allocation
- String Manipulation
- Memory Leak Detection
- Algorithm Complexity

## Author

Hind Alotaibi

Holberton School
