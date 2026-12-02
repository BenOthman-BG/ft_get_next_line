*This project has been created as part of the 42 curriculum by obenyahy.*

# get_next_line

## Description

**get_next_line** is a C function that returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

Repeated calls read a file (or standard input) line by line until there is nothing left to read.

- The returned line includes the terminating `\n`, except when the end of the file is reached and the file does not end with `\n`.
- It returns `NULL` when there is nothing left to read or when an error occurs.
- The size of each `read()` call is set at compile time with `-D BUFFER_SIZE=n`.

The goal of the project is to learn about **static variables**, **dynamic memory management**, and reading from file descriptors in small chunks.

Only `read`, `malloc` and `free` are used. `libft`, `lseek()` and global variables are not used.

### Files

**Mandatory**
 
- `get_next_line.c`
- `get_next_line_utils.c`
- `get_next_line.h`

**Bonus**
 
- `get_next_line_bonus.c`
- `get_next_line_utils_bonus.c`
- `get_next_line_bonus.h`

### Bonus

- Uses **only one static variable**.
- Manages **multiple file descriptors at the same time**. You can read from fd 3, then 4, then 5, then 3 again, without losing the reading state of any of them.

## Instructions

### Compilation

The function is compiled together with your own `main`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Bonus:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

`-D BUFFER_SIZE=n` is optional. If it is not given, the default value is **64**. Any value greater than 0 works (1, 42, 9999, 10000000, ...). A value of 0 or less makes the function return `NULL`.

The bonus header also defines `FD_MAX` (default **1024**), the maximum number of file descriptors handled at once. It can be changed with `-D FD_MAX=n`.

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	printf("%s", line);
	free(line);
	close(fd);
	return (0);
}
```

The returned line is allocated with `malloc`. The caller must `free` it.

### Norm and testing

```bash
norminette get_next_line*.c get_next_line*.h
valgrind --leak-check=full ./a.out
```

## Algorithm

### Overview

The algorithm uses one **static pointer** (`left_over`) that keeps what was read from the file descriptor but not yet returned. Each call does four steps:

1. **Initialise the accumulator (`init_acc`).**
   If `left_over` holds data from a previous call, it becomes the accumulator (`acc`) and the static pointer is set to `NULL`. Otherwise a new empty accumulator of 64 bytes is allocated.

2. **Check for a line already available.**
   If `acc` already contains a `\n`, no `read()` is needed. This happens when a previous call read more than one line.

3. **Read loop (`ft_read_loop`).**
   Otherwise, `read()` is called with `BUFFER_SIZE` bytes. Each chunk is appended to `acc`. The loop stops as soon as the chunk contains a `\n`, or at end of file (`read` returns 0). If the accumulator is too small, `ft_realloc` allocates a new one whose size **doubles** until it fits, then copies the data.

4. **Extract and save (`ft_extract_and_save`).**
   The line is copied from the start of `acc` up to and including the first `\n`. Whatever comes after it is copied into a new buffer stored in the static pointer for the next call. `acc` is then freed.

At end of file without a final `\n`, the whole accumulator is returned as the last line. The next call finds nothing and returns `NULL`.

### Bonus

The only change is that the static variable becomes an array of pointers indexed by the file descriptor:

```c
static char	*left_over[FD_MAX];
```

Each fd has its own leftover, so reads on different file descriptors never mix. It is still **one** static variable.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Stack Overflow, to clarify some concepts
- Google, to search for answers to specific questions
- [Valgrind documentation](https://valgrind.org/docs/manual/manual.html)

### Use of AI

- **Understanding new concepts:** to help me understand new concepts, and to practice implementing them before moving on to solve the actual functions of the project.
- **Peer discussions:** to help me discuss and compare different perspectives on a new concept with my peers.
- **README:** to help build this README file.