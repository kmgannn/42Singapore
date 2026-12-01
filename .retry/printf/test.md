Writing it out line by line is a great way to see where the pieces fit—and a few small C rules and logic spots tripped up the draft. Here is what went wrong and why.

## 1. Where the Code Gets Tangled

* **Statements outside a function:** Top-level `if` / `else if` blocks sitting outside any function won't compile in C. Executable logic has to live inside a function (like `printf` or a static helper function).
* **Declaring `tracker` before `va_start`:** `va_list` is a **type**, not a macro. You need `va_list tracker;` declared *before* `va_start(tracker, format);`, and `va_list specifier;` isn't needed as a second `va_list` variable.
* **Character literals vs. `'specifier'`:** Single characters in C use single quotes like `'c'`, `'s'`, `'p'`, `'d'`, `'i'`, `'u'`, `'x'`, `'X'`, and `'%'`. `'specifier'` is not a character or specifier check.
* **Loop condition (`while (*format == '%')` vs. `while (*format)`):** If your string is `"Val: %x"`, the first character is `'V'`, not `'%'`. Using `while (*format == '%')` skips the whole string unless it starts with `%`. Instead, loop `while (*format)` so you visit every character until `'\0'`.
* **Normal characters vs. `%` specifiers:**
* If `*format == '%'`, step to the specifier (`format++`), match the character (`'c'`, `'s'`, `'d'`, etc.), pull the argument with `va_arg(tracker, ...)`, print it, add to `count`, and `format++`.
* If `*format != '%'`, print `*format` as a normal character, add to `count`, and `format++`.


* **`va_end` takes one argument and needs semicolons:** Write `va_end(tracker);` (just your `va_list` variable), and end `return (count);` with a semicolon.

## 2. Clean Version Using Your Pointer & `tracker` Style

```c
#include "printf.h"

static int	handle_specifier(char spec, va_list tracker)
{
	if (spec == 'c')
		return (printchar(va_arg(tracker, int)));
	else if (spec == 's')
		return (printstr(va_arg(tracker, char *)));
	else if (spec == 'p')
		return (printptr(va_arg(tracker, void *)));
	else if (spec == 'd' || spec == 'i')
		return (printnbr(va_arg(tracker, int)));
	else if (spec == 'u')
		return (printunsigned(va_arg(tracker, unsigned int), "0123456789"));
	else if (spec == 'x')
		return (printunsigned(va_arg(tracker, unsigned int), "0123456789abcdef"));
	else if (spec == 'X')
		return (printunsigned(va_arg(tracker, unsigned int), "0123456789ABCDEF"));
	else if (spec == '%')
		return (printchar('%'));
	return (0);
}

int	printf(const char *format, ...)
{
	va_list	tracker;
	int		count;

	if (!format)
		return (-1);
	count = 0;
	va_start(tracker, format);
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (*format)
			{
				count += handle_specifier(*format, tracker);
				format++;
			}
		}
		else
		{
			count += printchar(*format);
			format++;
		}
	}
	va_end(tracker);
	return (count);
}

```

Notice how advancing `format++` replaces needing a separate index `i`—`*format` always points to the current character in the string, while `tracker` points to the next extra argument.

Let's trace `printf("hi %d!", 42)` step by step using the pointer `format`, the `va_list` variable `tracker`, and the counter `count`.

### Setup Before the Loop

* `if (!format)` is false (`format` points to `"hi %d!"`).
* `count = 0;`
* `va_start(tracker, format);` skips `format` and points `tracker` at the first extra argument: `42`.
* `format` starts pointing at index `0` (`'h'`).

### Step-by-Step Loop (`while (*format)`)

1. **`*format` is `'h'`:**
* Not `'%'` → `else` branch runs.
* `printchar('h')` prints `h` and returns `1`; `count` becomes `1`.
* `format++` moves `format` to `'i'`.


2. **`*format` is `'i'`:**
* Not `'%'` → `else` branch runs.
* `printchar('i')` prints `i` and returns `1`; `count` becomes `2`.
* `format++` moves `format` to `' '` (space).


3. **`*format` is `' '`:**
* Not `'%'` → `else` branch runs.
* `printchar(' ')` prints a space and returns `1`; `count` becomes `3`.
* `format++` moves `format` to `'%'`.


4. **`*format` is `'%'`:**
* Enters `if (*format == '%')`.
* `format++` moves `format` from `'%'` to `'d'`.
* `if (*format)` is true (`*format` is `'d'`).
* Calls `handle_specifier('d', tracker)`:
* Matches `spec == 'd'`.
* `va_arg(tracker, int)` reads `42` and advances `tracker` past the extra arguments.
* `printnbr(42)` prints `42` (2 characters) and returns `2`.


* `count += 2` → `count` becomes `5`.
* `format++` moves `format` past `'d'` to `'!'`.


5. **`*format` is `'!'`:**
* Not `'%'` → `else` branch runs.
* `printchar('!')` prints `!` and returns `1`; `count` becomes `6`.
* `format++` moves `format` to the null terminator `'\0'`.



### Finishing Up

* `*format` is `'\0'`, so `while (*format)` stops.
* `va_end(tracker);` cleans up `tracker`.
* `return (count);` returns `6` (for `h`, `i`, ` `, `4`, `2`, `!`).

Notice how `format++` handles moving through the string either once for normal characters or twice across a conversion (`%` → `d` → `!`), while `tracker` only moves when `va_arg` actually consumes an argument.