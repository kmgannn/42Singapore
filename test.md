# 1. Preprocessor Directives 🛠️

Before compilation begins, the preprocessor modifies the source code text.

* **Header Inclusion (`#include`)**: Imports declarations from standard or user-defined libraries.
* `<file.h>` checks standard system directories.
* `"file.h"` checks the current working directory first.


* **Macro Definition (`#define`)**: Creates text replacements or constants (e.g., `#define BUFFER_SIZE 42`).
* **Conditional Compilation (`#ifndef`, `#define`, `#endif`)**: Prevents duplicate header inclusions (header guards).

---

# 2. Basic Data Types & Qualifiers 🔢

C requires explicit typing so the compiler knows how much memory to allocate:

| Type | Keywords | Description |
| --- | --- | --- |
| **Integers** | `char`, `short`, `int`, `long`, `long long` | Whole numbers of varying byte sizes (e.g., `char` is 1 byte, `int` is typically 4 bytes). |
| **Floating Point** | `float`, `double` | Real numbers with decimal precision. |
| **Void** | `void` | Represents the absence of a value or type. |
| **Signedness** | `signed`, `unsigned` | Determines if integers can store negative values (e.g., `unsigned int` only holds $\ge 0$). |
| **Type Qualifiers** | `const`, `static`, `volatile` | `const` makes variables read-only; `static` preserves value state across function calls or limits scope to a single file. |

---

# 3. Derived & Custom Data Types 🧱

To group data together, C uses compound types:

* **Arrays (`type name[size]`)**: Sequential memory blocks holding multiple items of the *same* type.
* **Structures (`struct`)**: Grouped variables of *different* types stored together in memory under one name.
* **Unions (`union`)**: Variables where members share the exact same memory space (only one member active at a time).
* **Type Aliases (`typedef`)**: Creates custom names for existing types (e.g., `typedef unsigned long u64;`).

---

# 4. Operators ⚙️

Operators dictate how values interact:

* **Arithmetic**: `+`, `-`, `*`, `/`, `%` (modulo/remainder).
* **Relational & Logical**: `==`, `!=`, `<`, `>`, `<=`, `>=`, `&&` (AND), `||` (OR), `!` (NOT).
* **Bitwise**: `&`, `|`, `^` (XOR), `~` (NOT), `<<` (left shift), `>>` (right shift).
* **Assignment**: `=`, `+=`, `-=`, `*=`, etc.

---

# 5. Control Flow Statements 🔄

These control the execution order:

* **Conditionals**:
* `if (condition) { ... } else { ... }`
* `switch (var) { case 1: ... break; default: ... }`


* **Loops**:
* `while (condition) { ... }` (evaluates condition before executing).
* `do { ... } while (condition);` (executes at least once before evaluating).
* `for (init; condition; increment) { ... }` (compact loop syntax).


* **Jump Statements**: `break` (exit loop/switch), `continue` (skip to next iteration), `return` (exit function).

---

# 6. Pointers & Memory Operators 📍

Pointers hold the memory addresses of other variables:

* **Address-of Operator (`&`)**: Retrieves the address of a variable (e.g., `&x`).
* **Dereference Operator (`*`)**: Accesses the value located at a specific address (e.g., `*ptr`).
* **Member Access Operators**:
* `.` accesses fields of a standard struct instance.
* `->` accesses fields of a struct through a pointer.


* **Size Operator (`sizeof`)**: Evaluates the size (in bytes) of a data type or variable.

---

# 7. Function Syntax 🧩

Every function has a **return type**, a **name**, a **parameter list**, and a **body**:

```c
return_type function_name(param_type param_name)
{
    // Execution statements
    return value;
}

```

The `main` function is the mandatory entry point of any C executable:

```c
int main(int argc, char **argv)

```

---

# Where to start?

Since we have the full map of C syntax, we can tackle this step by step.

Which of these building blocks would you like us to examine first to see how it works in practice?

1. **Variables, Memory Sizes, and Standard Types**
2. **Pointers (`*` and `&`) and Memory Access**
3. **Control Flow (`if`, `while`, `for`) and Functions**