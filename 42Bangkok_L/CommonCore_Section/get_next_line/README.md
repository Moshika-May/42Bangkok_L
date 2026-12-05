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
| `get_next_line.c` | `get_next_line()` and its static helper `cut_plate()` |
| `get_next_line_utils.c` | `ft_strchr`, `gnl_strjoin`, `ft_strlen`, `ft_substr` |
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
3. **Read loop.** While `bowl` has no `\n` and the file is not finished:
   - `n = read(fd, spoon, BUFFER_SIZE)`
   - if `n == -1`: free `spoon` and `bowl`, set `bowl = NULL`, return `NULL`
   - add the terminating `'\0'`: `spoon[n] = '\0'`
   - append it: `bowl = gnl_strjoin(bowl, spoon)`. This frees the old `bowl` and
     accepts `bowl == NULL` on the first call.
4. Free `spoon`.
5. If `bowl` is `NULL` or empty, there is nothing left. Free it, set it to
   `NULL` and return `NULL`.
6. **Cut** (`cut_plate(&bowl)`):
   - find the `\n` with `ft_strchr`
   - `len = (nl - bowl) + 1` if a `\n` was found, otherwise `len = ft_strlen(bowl)`
   - `plate = ft_substr(bowl, 0, len)`: the line to return
   - `remaining = ft_substr(bowl, len, ...)`: the leftover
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
- **The string length grows as needed.** `bowl` grows with `gnl_strjoin`, so a
  line can be any length, whatever the value of `BUFFER_SIZE`.
- **Every path frees its memory.** On every error path and at end of file, all
  memory is freed and `bowl` is reset to `NULL`, so nothing leaks.

**Trade-off.** Each `gnl_strjoin` copies the whole `bowl` again. With a very
small `BUFFER_SIZE` (such as `1`) and a very long line, the run time grows
quadratically with the line length. The results are still correct. A
growable buffer with spare capacity would avoid this cost, but the code would
be more complex. For normal line lengths, the simpler version is good enough.

## Resources

- `man 2 read`, `man 2 open`, `man 3 malloc`
- [Static variables in C – GeeksforGeeks](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File descriptors – Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html), used to check for memory leaks
- 42 Norm (`norminette`)

### Use of AI

I used an AI assistant (Claude) as a tutor and reviewer, not to write the
solution:

- **Understanding the subject:** explanations of what `get_next_line` must do, of
  how `BUFFER_SIZE` is set with `-D`, and of how `read()` behaves (its return values,
  and the missing `'\0'`).
- **Review:** after I wrote each part (the header, the utils, the read loop,
  `cut_plate`), it compiled my code and ran `norminette`, then pointed out
  errors. Examples: a comma used instead of `&&` in the loop condition, a
  `NULL` `bowl` on the first call, an empty `bowl` at EOF that caused endless
  calls, memory leaks, and lines over the 25-line limit.
- **Testing:** it ran my code with several `BUFFER_SIZE` values and edge-case
  files under `valgrind`.

The algorithm, the variable names and the code in this repository are my own.
