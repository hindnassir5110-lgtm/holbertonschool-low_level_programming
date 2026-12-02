# AI Memory Visualizer - Memory Maps

## 1. stack_example.c

### 1.1 Program Overview

This program demonstrates stack memory behavior through recursive function calls.

It contains two functions:
- walk_stack(): recursively calls itself until max_depth is reached.
- dump_frame(): displays the addresses and values of local variables.

The program calls walk_stack(0, 3), creating four recursive stack frames.

### 1.2 Stack Memory Analysis

The following variables are stored in stack frames:

In walk_stack():
- depth: current recursion level.
- max_depth: maximum recursion depth.
- marker: local integer calculated as depth * 10.

In dump_frame():
- label: pointer parameter.
- depth: integer parameter.
- local_int: local integer calculated as 100 + depth.
- local_buf: local character array of 16 bytes.
- p_local: pointer to local_int.

No dynamic memory allocation occurs in this program. There are no malloc() or free() calls.

### 1.3 Recursive Call Sequence

The execution follows this sequence:

1. walk_stack(0, 3)
2. walk_stack(1, 3)
3. walk_stack(2, 3)
4. walk_stack(3, 3)

When depth reaches 3, the recursive condition becomes false.

The functions then return in reverse order:

1. walk_stack(3, 3)
2. walk_stack(2, 3)
3. walk_stack(1, 3)
4. walk_stack(0, 3)

This demonstrates the LIFO (Last In, First Out) behavior of function call stack frames.

### 1.4 Actual Memory Address Observations

The program produced the following addresses during execution:

| Depth | marker | marker Address | local_int Address |
|---|---:|---|---|
| 0 | 0 | 0x7ffeebad0764 | 0x7ffeebad0714 |
| 1 | 10 | 0x7ffeebad0734 | 0x7ffeebad06e4 |
| 2 | 20 | 0x7ffeebad0704 | 0x7ffeebad06b4 |
| 3 | 30 | 0x7ffeebad06d4 | 0x7ffeebad0684 |

The observed addresses decrease as recursion depth increases.

This is an observation from this particular execution, not a guarantee of the C language.

### 1.5 Pointer Aliasing

The statement:

    int *p_local = &local_int;

assigns the address of local_int to p_local.

The output confirms that both addresses are identical at each call:

    &local_int = p_local

Therefore, p_local and local_int refer to the same memory object.

The pointer is valid only during the lifetime of the corresponding dump_frame() invocation.

### 1.6 Variable Lifetime

Each invocation of walk_stack() has its own local variables, including marker.

These variables remain alive while that invocation is active, including while deeper recursive calls execute.

Each invocation of dump_frame() creates its own local variables. They cease to exist when that invocation returns.

The dump_frame() function is called twice for each recursion depth: once with the label "enter" and once with "exit".

Although the same addresses appear in the enter and exit output, this does not mean the same local objects remained alive between calls. The first invocation ended before the second began, and the compiler may reuse stack storage.

### 1.7 Stack Memory Map

During the deepest recursive call, the active walk_stack() frames are:

    Stack (conceptual view)

    walk_stack(depth = 3)
        marker = 30

    walk_stack(depth = 2)
        marker = 20

    walk_stack(depth = 1)
        marker = 10

    walk_stack(depth = 0)
        marker = 0

Each frame has an independent marker variable.

The dump_frame() invocation temporarily creates another stack frame while it executes.

### 1.8 AI Explanation Review and Correction

A potentially misleading explanation is that identical local_int addresses in the enter and exit output prove that the same variable remained alive throughout the recursive execution.

This is incorrect.

The dump_frame() function returns after printing the enter information. Its local variables, including local_int, local_buf, and p_local, reach the end of their lifetimes.

Later, dump_frame() is called again with the label "exit", creating new local objects.

The same stack addresses may be reused by the implementation. Address equality alone does not establish object identity or continuous lifetime.

### 1.9 Conclusion

This program demonstrates recursive stack frames, local variable lifetimes, pointer aliasing, and stack storage reuse.

It does not allocate heap memory and does not demonstrate a heap memory leak.

## 2. aliasing_example.c

### 2.1 Program Overview

This program demonstrates heap memory allocation, pointer aliasing, dangling pointers, and use-after-free.

The make_numbers() function allocates an array of 5 integers using malloc().

The array values are:

| Index | Value |
|---|---:|
| 0 | 0 |
| 1 | 11 |
| 2 | 22 |
| 3 | 33 |
| 4 | 44 |

### 2.2 Heap Allocation

The statement:

    arr = (int *)malloc((size_t)n * sizeof(int));

allocates memory for 5 integers on the heap.

The function returns the allocated address to the pointer a in main().

### 2.3 Pointer Aliasing

The statement:

    b = a;

copies the address stored in a into b.

Both pointers refer to the same heap array.

The program output confirms this:

    a=0x55c502c6a6b0 b=0x55c502c6a6b0

Both pointers have the same address, and both read the value 22 at index 2.

### 2.4 Dangling Pointer

The statement:

    free(a);

releases the allocated heap memory.

However, free(a) does not automatically set b to NULL.

The pointer b still contains the old address, but the memory is no longer valid to access through it. It is now a dangling pointer.

### 2.5 Use-After-Free

The following statements access the memory after it has been freed:

    printf("  reading b[2]=%d\n", b[2]);
    b[3] = 1234;

This is a use-after-free error.

The observed output was:

    reading b[2]=-1697379323
    wrote b[3]=1234

The unexpected value is not predictable. Accessing freed memory causes undefined behavior, so the result may differ between executions.

### 2.6 AI Explanation Review and Correction

A misleading explanation would be that b remains safe because it still contains the original memory address.

This is incorrect.

A pointer containing an address does not guarantee that the memory at that address is still allocated or valid to access.

After free(a), b becomes a dangling pointer because it aliases the same released allocation.

Reading or writing through b after free(a) is a use-after-free error.

### 2.7 Conclusion

This program demonstrates heap allocation, pointer aliasing, dangling pointers, and use-after-free.

The correct approach in safe code is to stop using all aliases after freeing the allocation. Setting a to NULL alone does not update b.

### 2.8 Valgrind Analysis

The program was tested using:

    valgrind --leak-check=full --track-origins=yes ./aliasing_example

Valgrind detected 3 memory errors in 3 contexts.

| Source line | Operation | Valgrind error |
|---|---|---|
| 42 | Reading b[2] | Invalid read of size 4 |
| 44 | Writing b[3] = 1234 | Invalid write of size 4 |
| 45 | Reading b[3] | Invalid read of size 4 |

The errors occur because b is used after the memory allocation has been released by free(a).

Valgrind also reported:

    in use at exit: 0 bytes in 0 blocks
    total heap usage: 2 allocs, 2 frees
    All heap blocks were freed -- no leaks are possible
    ERROR SUMMARY: 3 errors from 3 contexts

This demonstrates that a program can have use-after-free errors without having memory leaks.

The allocation was released, but the program continued to access it through the dangling pointer b.

### 2.9 Conclusion

Valgrind successfully detected the invalid memory accesses that were not necessarily obvious from normal program output.

The experiment confirms the importance of checking memory validity, not only checking whether allocated memory was eventually freed.

## 3. heap_example.c

### 3.1 Program Overview

This program demonstrates heap allocation using a structure and a deliberate memory leak.

The Person structure contains:
- name: a pointer to a dynamically allocated string.
- age: an integer.

The person_new() function allocates memory for the Person structure and its name separately.

### 3.2 Heap Allocations

The program creates two Person objects: Alice and Bob.

Each person requires two separate heap allocations:

1. Memory for the Person structure.
2. Memory for the name string.

Alice:
- Person structure: allocated.
- Name "Alice": 6 bytes allocated (5 characters + null terminator).

Bob:
- Person structure: allocated.
- Name "Bob": 4 bytes allocated (3 characters + null terminator).

### 3.3 Memory Deallocation

Bob is correctly released using:

    free(bob->name);
    free(bob);

However, Alice is released using:

    person_free_partial(alice);

The person_free_partial() function only calls:

    free(p);

It does not release p->name.

Therefore, Alice's name allocation remains in memory after the Person structure is freed.

### 3.4 Valgrind Analysis

The program was tested using:

    valgrind --leak-check=full --show-leak-kinds=all ./heap_example

Valgrind reported:

    in use at exit: 6 bytes in 1 blocks
    total heap usage: 5 allocs, 4 frees

    definitely lost: 6 bytes in 1 blocks
    indirectly lost: 0 bytes in 0 blocks
    possibly lost: 0 bytes in 0 blocks
    still reachable: 0 bytes in 0 blocks

    ERROR SUMMARY: 1 errors from 1 contexts

The 6 leaked bytes belong to Alice's name string.

The string contains 5 characters and one null terminator:

    5 + 1 = 6 bytes

Valgrind traced the allocation to person_new() at heap_example.c:21, called from main() at heap_example.c:51.

### 3.5 AI Explanation Review and Correction

A misleading explanation would be that freeing the Person structure automatically frees all memory referenced by its pointer members.

This is incorrect.

Calling free(p) releases only the memory allocated for the structure itself. It does not automatically release the separate allocation referenced by p->name.

Both allocations must be released explicitly.

### 3.6 Correct Memory Deallocation

A correct deallocation function should be:

    static void person_free(Person *p)
    {
        if (!p)
            return;

        free(p->name);
        free(p);
    }

The name must be freed before the structure because the structure contains the pointer needed to access the name allocation.

### 3.7 Conclusion

This program demonstrates dynamic memory allocation, structures containing pointers, and definite memory leaks.

Valgrind detected one definitely lost allocation of 6 bytes, corresponding to Alice's name.

The experiment shows that every dynamically allocated memory block must be released explicitly.

## 4. crash_example.c

### 4.1 Program Overview

This program demonstrates a NULL Pointer Dereference that causes a segmentation fault.

The main function initializes n to 0 and calls allocate_numbers(n). Since n is less than or equal to 0, the function returns NULL without allocating memory.

### 4.2 NULL Pointer Dereference

The pointer nums receives the NULL value:

    nums = allocate_numbers(n);

The next statement attempts to write through this pointer:

    nums[0] = 42;

Since nums is NULL, the program attempts to access an invalid memory address. This causes a segmentation fault.

### 4.3 Valgrind Analysis

Command used:

    valgrind --leak-check=full --track-origins=yes ./crash_example

Valgrind reported:

- Invalid write of size 4.
- The invalid write occurred at crash_example.c:32.
- Address 0x0 is not stack'd, malloc'd or recently free'd.
- The process terminated with signal 11 (SIGSEGV).
- Definitely lost memory: 0 bytes.

The write of size 4 corresponds to writing an int in this environment. Address 0x0 identifies the NULL address involved in the invalid access.

The 1,024 bytes reported as still reachable are not classified as definitely lost memory. They do not indicate that allocate_numbers successfully allocated the requested array.

### 4.4 Corrected Code

The program should check the pointer before accessing the array:

    nums = allocate_numbers(n);

    if (nums == NULL)
    {
        printf("Invalid size or allocation failed\n");
        return 1;
    }

    nums[0] = 42;

This prevents the invalid write when the pointer is NULL.

### 4.5 AI Explanation Review and Correction

An important distinction is that a segmentation fault is the visible runtime failure, while NULL Pointer Dereference is the programming error that caused it in this example.

Also, the absence of a definite memory leak does not mean the program is free of memory errors. Valgrind detected an invalid write even though definitely lost memory was 0 bytes.

### 4.6 Conclusion

This example demonstrates why pointers must be checked before dereferencing them. A function may return NULL when its input is invalid or when memory allocation fails. Accessing an array through a NULL pointer can cause a segmentation fault.
