# C - Doubly linked lists

This project introduces doubly linked lists in C.

## Description

A doubly linked list is a data structure where each node points to both
the next node and the previous node, so the list can be traversed
forward and backward.

## Data structure

```c
typedef struct dlistint_s
{
	int n;
	struct dlistint_s *prev;
	struct dlistint_s *next;
} dlistint_t;
```

## Files

| File | Description |
|------|-------------|
| `lists.h` | Header file with the struct and function prototypes |
| `0-print_dlistint.c` | Prints all the elements of a dlistint_t list |

## Compilation

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 *.c -o a
```

## Author

Hind
