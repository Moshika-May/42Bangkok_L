*This project has been created as part of the 42 curriculum by nizhurav.*

# ft_printf

## Description
A recreation of `printf()` from libc, built as the static library `libftprintf.a`.
The goal is to learn variadic functions in C.
Supported conversions: `%c %s %p %d %i %u %x %X %%`.

## Instructions
```sh
make        # builds libftprintf.a
make clean  # removes object files
make fclean # removes object files and the library
make re     # rebuilds from scratch
```
Use it in a program:
```sh
cc main.c -I. libftprintf.a
```

## Algorithm and data structure
`ft_printf` walks the format string one character at a time. Plain characters are
written directly. On `%`, the next character is passed to a dispatcher that reads
the matching argument with `va_arg` and calls one print function per conversion.
Each function returns the number of bytes written; the totals are summed and
returned, or `-1` on a write error.

Numbers are printed recursively (`n / base` first, then `n % base`), which writes
digits in the right order without a buffer or `malloc`. `%d` uses `long` so that
`INT_MIN` can be negated safely. Hex uses `unsigned long` so one function covers
both `%x` (32-bit) and `%p` (64-bit addresses).

No data structure is needed: there is no buffering, so the only state is the
running byte count and the `va_list`.

## Resources
- `man 3 printf`, `man 3 stdarg`
- AI usage: used to write this README file.
