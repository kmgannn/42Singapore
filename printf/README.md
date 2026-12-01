*This project has been created as part of the 42 curriculum by kgan*

# Description

`ft_printf` is a custom reimplementation of the C standard library `printf` function, built as a modular static library (`libftprintf.a`). Its goal is to format and output data to standard output while returning the total number of characters printed.

The implementation separates format-string traversal, variadic argument tracking, and output formatting:

* **Format loop (`ft_printf.c`):** Walks through the `format` string using an index (`i`), printing normal characters directly and advancing past `%<specifier>` pairs when a conversion is encountered.
* **Variadic argument tracking (`<stdarg.h>`):** Declares a `va_list` variable (`cursor`) initialized with `va_start(cursor, format)` to skip `format`, advances through extra arguments via `va_arg(cursor, <type>)`, and cleans up with `va_end(cursor)`.
* **Specifier dispatch & helpers (`ft_print_*.c`):** Matches each specifier character, pulls the argument with the matching C type in `va_arg`, and delegates printing to dedicated helper functions that return the number of characters written.

```
• %c Prints a single character.
• %s Prints a string (as defined by the common C convention).
• %p The void * pointer argument has to be printed in hexadecimal format.
• %d Prints a decimal (base 10) number.
• %i Prints an integer in base 10.
• %u Prints an unsigned decimal (base 10) number.
• %x Prints a number in hexadecimal (base 16) lowercase format.
• %X Prints a number in hexadecimal (base 16) uppercase format.
• %% Prints a percent sign.
```

# Instructions

## Compilation
Yes—that fits right under **Compilation** (specifically explaining how the `Makefile` builds `libftprintf.a`).

A couple of quick polish tips for putting it into your `README`:

* **Fix the small typo** in `soucefile` → `sourcefile` and remove the duplicate `s:` in ``s` s: Write...`.
* **Keep the `Makefile` snippet concise** (or show a multi-file example like `ft_printf.o ft_print_char.o` so it reflects your modular helper files).

Here is how it looks dropped straight into **Compilation**:


## Compilation

Compile the library from the project root using the `Makefile`:

```
make
```

Under the hood, `make` compares timestamps between each source file and its target, compiling `.c` files into `.o` object files (`cc -c`) and archiving them into `libftprintf.a` with `ar rcs`:

* `ar` groups multiple compiled object files into a single static library ending in `.a`.
* `r` replaces or adds files to the archive.
* `c` creates the archive if it does not exist.
* `s` writes an index (symbol table) into the archive to speed up linking.

```makefile
ft_printf.o: ft_printf.c
	cc -Wall -Wextra -Werror -c ft_printf.c -o ft_printf.o

libftprintf.a: ft_printf.o
	ar rcs libftprintf.a ft_printf.o
```

```
Common `Makefile` targets:
* `make` / `make all`: Build `libftprintf.a`.
* `make clean`: Remove compiled `.o` object files.
* `make fclean`: Remove `.o` object files and `libftprintf.a`.
* `make re`: Run `fclean` followed by `all`.
```

## Usage and Execution

Include `ft_printf.h` in your source file and link against `libftprintf.a` when compiling:

```c
#include "ft_printf.h"

int main(void)
{
	int count;

	count = ft_printf("Val: %x %c\n", 15, 'A');
	ft_printf("Printed: %d\n", count);
	return (0);
}
```

Compile and run your test program:

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test_printf
./test_printf
```

# Resources

## Classic References & Documentation

* **C Standard Library `<stdarg.h>` documentation:** Reference for `va_list`, `va_start`, `va_arg`, `va_copy`, and `va_end` (e.g., `man 3 stdarg` or `cppreference.com` C `<stdarg.h>` reference).
* **Standard `printf` manual page:** Reference for format specifiers and return value behavior (`man 3 printf`).
* **Kernighan & Ritchie, *The C Programming Language*:** Covers variadic functions, pointers, string traversal, and modular C program structure.

## AI Usage

AI was used as a learning and explanation aid for understanding project concepts rather than to generate a finished submission:

* **Variadic mechanics (`<stdarg.h>`):** Clarified how `va_list` acts as a position tracker alongside `va_start`, `va_arg`, and `va_end`, why `va_arg` requires an explicit `va_list` variable and C type, and how `...` in the function prototype enables variadic calls.
* **Control flow and modularity:** Walked through how the format-string index (`i`), `va_list` cursor, printed character counter, specifier dispatcher, and separate `ft_print_*.c` helper files interact.
