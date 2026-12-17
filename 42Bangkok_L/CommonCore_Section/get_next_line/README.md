*This project has been created as part of the 42 curriculum by kmahanin.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor.

```c
char	*get_next_line(int fd);
```

- Each call returns the next line of the file, **including** the terminating `\n`.
  The last line of a file that does not end with `\n` is returned without it.
- It returns `NULL` when there is nothing left to read or when an error occurs
  (invalid `fd`, `read()` failure, `malloc()` failure).
- It works with regular files and with the standard input (`fd = 0`).
- The caller must `free()` every line it gets back.

The project's goal is to learn how **static variables** work. A static variable
keeps its value between calls to a function. This lets the function remember
the data it has already read but not yet returned.

Only `read`, `malloc` and `free` are used. The project does not use `libft`,
`lseek` or any global variable.

## Instructions

### Files

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line()`, its static helpers `fill_bowl()` and `cut_plate()`, `gnl_free_zero()` and `gnl_copy()` |
| `get_next_line_utils.c` | `gnl_strchr`, `gnl_append`, `gnl_strlen`, `gnl_substr`, `gnl_free_null` |
| `get_next_line.h` | Prototypes, includes and the default `BUFFER_SIZE` |

### Compilation

`BUFFER_SIZE` sets how many bytes each `read()` call asks for. You can set it at
compile time. If you don't, it defaults to `42`.

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	fd = 0;
	if (argc > 1)
		fd = open(argv[1], O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	if (argc > 1)
		close(fd);
	return (0);
}
```

```bash
$ printf "Hello\n42 Bangkok\nlast line" > text.txt
$ ./a.out text.txt
Hello
42 Bangkok
last line
$ echo "from stdin" | ./a.out
from stdin
```

## Algorithm

### The idea

`read()` returns raw bytes, not lines. A single `read()` can stop in the middle
of a line, or it can return more than one line at once. The function therefore
keeps the extra bytes it has read and uses them on the next call.

The variable names follow a kitchen picture: we serve soup from a pot, one
plate at a time.

| Variable | Picture | Role |
|---|---|---|
| `spoon` | the ladle | buffer of `BUFFER_SIZE + 1` bytes that receives each `read()` |
| `bowl` (`static`) | the holding bowl | collects what was read and keeps the leftover between calls |
| `plate` | the plate served | the line returned to the caller |

### Steps of one call

1. If `fd < 0` or `BUFFER_SIZE <= 0`, return `NULL`.
2. Allocate `spoon`.
3. **Read loop** (`fill_bowl`). If the leftover in `bowl` already has a `\n`, skip
   reading. Otherwise, until `spoon` contains a `\n` or the file is finished:
   - `n = read(fd, spoon, BUFFER_SIZE)`
   - if `n == -1`: free `spoon` and `bowl`, set `bowl = NULL`, return `NULL`
   - add the terminating `'\0'`: `spoon[n] = '\0'`
   - append it with `gnl_append`, which tracks the length and capacity of `bowl`
     and allocates a bigger buffer only when there is not enough room.
4. Free `spoon`.
5. If `bowl` is `NULL` or empty, there is nothing left. Free it, set it to
   `NULL` and return `NULL`.
6. **Cut** (`cut_plate(&bowl)`):
   - find the `\n` with `gnl_strchr`
   - `len = (nl - bowl) + 1` if a `\n` was found, otherwise `len = gnl_strlen(bowl)`
   - `plate = gnl_substr(bowl, 0, len)`: the line to return
   - `remaining = gnl_substr(bowl, len, ...)`: the leftover
   - free the old `bowl` and set `bowl = remaining`
7. Return `plate`.

`cut_plate` takes a `char **` because it has to replace the caller's static
`bowl` itself, not a copy of the pointer.

### Example trace (`BUFFER_SIZE = 4`)

File content: `"Hello\n42 Bangkok\nlast line"`

| Call | `read()` results | `bowl` after the loop | Returned | `bowl` kept |
|---|---|---|---|---|
| 1 | `"Hell"`, `"o\n42"` | `"Hello\n42"` | `"Hello\n"` | `"42"` |
| 2 | `" Ban"`, `"gkok"`, `"\nlas"` | `"42 Bangkok\nlas"` | `"42 Bangkok\n"` | `"las"` |
| 3 | `"t li"`, `"ne"`, EOF (`0`) | `"last line"` | `"last line"` | `""` |
| 4 | EOF (`0`) | `""` | `NULL` | `NULL` (freed) |

### Why this approach

- **It reads as little as possible.** The loop stops as soon as `bowl` holds a
  `\n`, so the function never reads the whole file at once, as the subject asks.
- **One static variable.** Only the leftover has to survive between calls, and a
  single `static char *` is enough to hold it.
- **`spoon` is heap-allocated.** `BUFFER_SIZE` can be very large (for example
  `10000000`). A stack array of that size could overflow the stack, but
  `malloc` can handle it.
- **`bowl` grows geometrically.** When it is full, `gnl_append` allocates twice
  the required size, so a long line needs only a few reallocations, even with
  `BUFFER_SIZE=1`.
- **Every path frees its memory.** On every error path and at end of file, all
  memory is freed and `bowl` is reset to `NULL`, so nothing leaks. Two small
  helpers do the cleanup so that each `return` stays a single instruction, as
  the Norm asks: `gnl_free_zero` (returns `0`, for the `int` functions) and
  `gnl_free_null` (returns `NULL`, for the functions that return a pointer).

**Trade-off.** `cut_plate` copies the leftover into a new string on every call.
With a very large `BUFFER_SIZE` and a file made of many short lines, the leftover
is large and is copied once per line, so the run time grows quadratically. The
results are still correct. Keeping a read index would avoid this, at the cost
of more state to manage.

## Resources

- `man 2 read`, `man 2 open`, `man 3 malloc`
- [Static variables in C – GeeksforGeeks](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File descriptors – Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html), used to check for memory leaks
- 42 Norm (`norminette`)

### Use of AI

I used an AI assistant (Claude) as a tutor, reviewer and coding assistant:

- **Understanding the subject:** `BUFFER_SIZE`, `read()`, static variables and
  the overall algorithm.
- **Review and debugging:** it compiled my code, ran `norminette`, pointed out
  errors and in several places gave me the exact fix.
- **Code written with or by the AI:** `cut_plate` was completed from a skeleton
  and corrections it provided. `gnl_append` and the current version of
  `fill_bowl` were written by the AI to fix a performance problem.
- **Testing:** it ran test suites, `valgrind` and edge-case tests.
- **Documentation:** this README was drafted by the AI.
