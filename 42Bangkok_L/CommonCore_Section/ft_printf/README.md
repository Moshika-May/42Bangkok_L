*This project has been created as part of the 42 curriculum by kmahanin.*

# ft_printf

## Description

`ft_printf` is a reimplementation of the C standard library function `printf()`,
packaged as a static library, `libftprintf.a`.

The goal of the project is to learn how **variadic functions** work in C
(`va_start`, `va_arg`, `va_end`) and to build a small, well-structured
formatter that behaves like the original `printf()`.

```c
int	ft_printf(const char *format, ...);
```

Supported conversions:

| Conversion | Prints |
|---|---|
| `%c` | a single character |
| `%s` | a string (`(null)` for a `NULL` pointer) |
| `%p` | a `void *` pointer in hexadecimal, prefixed with `0x` (`(nil)` for `NULL`) |
| `%d` / `%i` | a signed decimal integer |
| `%u` | an unsigned decimal integer |
| `%x` / `%X` | an unsigned hexadecimal integer, in lowercase or uppercase |
| `%%` | a literal percent sign |

The return value is the number of characters printed. If a call to
`write()` fails, `ft_printf` stops and returns `-1`, as the real `printf()` does.

## Instructions

### Build

```sh
make        # builds libft, then libftprintf.a
make clean  # removes object files (including libft's)
make fclean # removes object files and libraries
make re     # fclean + all
```

The Makefile builds `libft` with its own Makefile, copies `libft.a` to
`libftprintf.a`, then adds the `ft_printf` objects with `ar rcs`.
Running `make` a second time does not relink.

### Usage

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("Hello %s, you are %d%%\n", "world", 42);
	ft_printf("printed %d characters\n", n);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```

## Algorithm and design choices

All the code is in one file (`ft_printf.c`), with five functions, which
respects the Norm limit of five functions per file.

### 1. Main loop: `ft_printf`

The format string is read one character at a time:

- A normal character is written with `write()`.
- A `%` that is followed by another character is sent, with that character,
  to `special_manager`.
- A `%` at the very end of the string is ignored, so the loop never reads
  past the terminating `'\0'`.

Each step returns the number of characters it printed, and these are added
to a running total. If any step returns `-1`, the total becomes `-1` and the
loop stops.

`va_list` is passed to `special_manager` **by pointer** (`&ap`). As a result,
the position of the next argument is updated in `ft_printf` itself, on every
platform.

### 2. Dispatch: `special_manager`

A chain of `if` statements chooses how to fetch the next argument with
`va_arg` and which printer to call. Some types are promoted when they are
passed through `...`, so:

- `%c` is read as an `int` (a `char` is promoted to `int`).
- `%u`, `%x` and `%X` are read as `unsigned int`, so `-1` prints as
  `4294967295` or `ffffffff`.

An unknown conversion such as `%k` is undefined behaviour in the C standard,
so `ft_printf` prints nothing for it. Because every printer takes a base
string, a new numeric conversion needs only one more line. For example,
binary would be `ft_putnbr_base(va_arg(*ap, unsigned int), "01")`.

### 3. One number printer for every base: `ft_putnbr_base`

Instead of separate functions for decimal and hexadecimal output, one
recursive function takes the number and a **base string**:

| Conversion | Base string |
|---|---|
| `%d` `%i` `%u` | `"0123456789"` |
| `%x` | `"0123456789abcdef"` |
| `%X` | `"0123456789ABCDEF"` |

The radix is the length of the base string. The function calls itself on
`n / radix` before it writes `base[n % radix]`, so the most significant digit
is printed first and no buffer or `malloc` is needed. The recursion depth is
at most 16 calls for a 64-bit value.

The parameter is a `long`, which can hold every `int` and every
`unsigned int`:

- Negative numbers write a `-` and then print `-n`.
- `INT_MIN` works because `-(long)INT_MIN` fits in a `long`, whereas it
  would overflow an `int`.

### 4. Pointers: `ft_putptr`

A pointer is converted to `unsigned long`, because addresses above
`LONG_MAX` would become negative in a `long`. The last hexadecimal digit is
written directly, and `n / 16` is passed to `ft_putnbr_base`. Dividing by
16 removes 4 bits, so that value always fits in a positive `long`. This
handles every 64-bit address without needing a sixth function.

### 5. Strings: `ft_putstr`

`ft_putstr` writes the whole string with a single `write()` and returns
the result directly. A `NULL` string prints `(null)`.

## Resources

- `man 3 printf`: the behaviour and return value of the original function
- `man 3 stdarg`: `va_start`, `va_arg`, `va_copy`, `va_end`
- `man 2 write`: the return value and error cases
- [cppreference: Variadic functions](https://en.cppreference.com/w/c/variadic)
- [cppreference: Default argument promotions](https://en.cppreference.com/w/c/language/conversion)

### Use of AI

An AI assistant (Claude) was used during this project:

- **Explanations:** how `stdarg` / `va_list` works, what each conversion
  must do, how base conversion by recursion works, how to write the
  Makefile, and include paths.
- **Code review:** pointing out compile errors and bugs in my code, and
  checking its output against the real `printf`. I fixed these myself.
- **Code:** the AI wrote the `-1` error handling for a failed `write()` and
  the `unsigned long` handling in `ft_putptr`. I reviewed both and can
  explain them.
- **This README** was drafted with AI assistance.
