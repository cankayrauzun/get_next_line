*This project has been created as part of the 42 curriculum by cuzun.*

# get_next_line

## Description

**get_next_line** is a 42 School project that challenges students to write a C function capable of reading and returning a single line from a file descriptor each time it is called.

The primary objective of this project is to gain a deep understanding of **static variables** in C, dynamic memory allocation (`malloc` and `free`), buffer management, and file descriptor operations (`read`) without causing memory leaks or segmentation faults across varying buffer sizes.

### Function Prototype

```c
char *get_next_line(int fd);
```

### Behavior

* Returns the line read from `fd`, including the terminating newline character (`\n`), except when the end of file (EOF) is reached and the file does not end with a newline.
* Returns `NULL` when there is nothing left to read or if an error occurs.
* Works seamlessly with both regular files and standard input (`stdin`).

---

## Algorithm & Data Structure

To preserve unread characters between consecutive function calls without losing data, this implementation relies on a **`static char *stash`** pointer combined with an in-place buffer shifting strategy:

1. **Chunked Reading (`read_file` & `read_step`):** A temporary heap buffer of size `BUFFER_SIZE + 1` is allocated to read chunks from the file descriptor until a newline character (`\n`) is found in `stash` or EOF is reached (`read` returns `0`). Each newly read chunk is concatenated onto `stash` using `ft_strjoin`, and the previous `stash` allocation is freed immediately to prevent memory leaks.
2. **Line Extraction (`get_line`):** Once `stash` contains a complete line (or reaches EOF), `get_line` calculates the exact length up to and including `\n` (if present), allocates a new string, and copies the line to be returned to the caller.
3. **In-Place Stash Update (`ft_next`):** After extracting the line, `ft_next` locates the end of the returned line inside `stash`. If no characters remain after `\n`, `stash` is freed and reset to `NULL`. Otherwise, the remaining characters are shifted directly to the beginning of the existing `stash` buffer and null-terminated, avoiding unnecessary extra heap allocations.

### Edge Cases Handled

* Invalid file descriptors (`fd < 0`) and invalid buffer sizes (`BUFFER_SIZE <= 0`).
* Extreme buffer sizes (e.g., `BUFFER_SIZE = 1` and `BUFFER_SIZE = 10000000`), handled safely on the heap rather than the stack.
* Empty files, files without a trailing newline, and consecutive empty lines (`\n\n\n`).
* Read errors (`read` returning `-1`) and `malloc` failures, ensuring all allocated memory is properly freed before returning `NULL`.

---

## Instructions

### Compilation

The project does not require a `Makefile`. Compile the source files alongside your `main.c` test file using `cc` with the standard 42 flags and the `-D BUFFER_SIZE=n` macro:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

You can test different buffer sizes by changing the macro value:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c main.c -o gnl
cc -Wall -Wextra -Werror -D BUFFER_SIZE=10000000 get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

### Memory Leak Verification

* **Linux:**

  ```bash
  valgrind --leak-check=full --show-leak-kinds=all ./gnl
  ```
* **macOS:**

  ```bash
  leaks --atExit -- ./gnl
  ```

---

## Resources

* **Linux Manual Pages:** `man 2 read`, `man 3 malloc`, `man 3 free`, `man 2 open`
* **42 Docs & Subject PDF:** Official `get_next_line` project specification and Norminette v3/v4 guidelines.
* **C Storage Classes:** Documentation on `static` duration variables and memory layout (`.bss` / Data segment vs. Heap and Stack).
* **AI Usage:** AI assistance was used during the learning process to clarify memory management concepts, analyze edge cases (`read` failure handling and `static` pointer lifecycle), and structure this documentation.