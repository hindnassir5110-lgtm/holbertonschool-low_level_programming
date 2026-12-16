# C - File I/O

## Description

This project introduces file input and output operations in C using
Linux system calls. It focuses on creating, opening, reading, writing,
appending, copying, and closing files while handling errors and
managing system resources properly.

## Learning Objectives

- Understand file descriptors and their purpose.
- Understand the three standard file descriptors.
- Create, open, read, write, and close files.
- Use file opening flags.
- Understand file permissions.
- Understand the difference between functions and system calls.
- Handle file operation errors.
- Manage memory and file descriptors efficiently.

## Requirements

- Ubuntu 20.04 LTS
- GCC compiler
- Betty coding style
- No global variables
- Maximum of 5 functions per file
- All header files must be include guarded
- All files must end with a new line

## Compilation

All files are compiled using the following GCC options:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89
```

## Files

| File | Description |
|------|-------------|
| 0-read_textfile.c | Reads a text file and prints it to standard output |
| 1-create_file.c | Creates a file and writes text into it |
| 2-append_text_to_file.c | Appends text to the end of an existing file |
| 3-cp.c | Copies the contents of one file to another |
| main.h | Contains header files and function prototypes |
| README.md | Project documentation |

## Tasks

### 0. Tread lightly, she is near

Reads a text file and prints its contents to standard output.

Prototype:

```c
ssize_t read_textfile(const char *filename, size_t letters);
```

- Returns the actual number of bytes read and printed.
- Returns 0 on failure.

### 1. Under the snow

Creates a file and writes the given text into it.

Prototype:

```c
int create_file(const char *filename, char *text_content);
```

- Creates a file with permissions 0600.
- Truncates the file if it already exists.
- Creates an empty file if text_content is NULL.
- Returns 1 on success and -1 on failure.

### 2. Speak gently, she can hear

Appends text to the end of an existing file.

Prototype:

```c
int append_text_to_file(const char *filename, char *text_content);
```

- Preserves existing file contents.
- Does not create a missing file.
- Returns 1 on success and -1 on failure.

### 3. cp

Copies the contents of one file to another using a 1024-byte buffer.

Compilation:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 3-cp.c -o cp
```

Usage:

```bash
./cp file_from file_to
```

- Creates the destination file with permissions 0664.
- Truncates the destination file if it already exists.
- Preserves existing file permissions.
- Handles reading, writing, and closing errors.

### Exit Codes

| Exit Code | Description |
|-----------|-------------|
| 0 | Successful execution |
| 97 | Incorrect number of arguments |
| 98 | Cannot open or read the source file |
| 99 | Cannot create or write to the destination file |
| 100 | Cannot close a file descriptor |

## System Calls

| System Call | Description |
|-------------|-------------|
| open() | Opens or creates a file |
| read() | Reads data from a file descriptor |
| write() | Writes data to a file descriptor |
| close() | Closes a file descriptor |

## File Opening Flags

| Flag | Description |
|------|-------------|
| O_RDONLY | Opens a file for reading only |
| O_WRONLY | Opens a file for writing only |
| O_RDWR | Opens a file for reading and writing |
| O_CREAT | Creates a file if it does not exist |
| O_TRUNC | Truncates an existing file |
| O_APPEND | Appends data to the end of a file |

## Standard File Descriptors

| Descriptor | POSIX Name | Description |
|------------|------------|-------------|
| 0 | STDIN_FILENO | Standard input |
| 1 | STDOUT_FILENO | Standard output |
| 2 | STDERR_FILENO | Standard error |

## File Permissions

| Octal | Permissions | Description |
|-------|-------------|-------------|
| 0600 | rw------- | Owner can read and write |
| 0664 | rw-rw-r-- | Owner and group can read and write, others can read |

## Author

**Hind Alotaibi**

- GitHub: [hindnassir5110-lgtm](https://github.com/hindnassir5110-lgtm)
