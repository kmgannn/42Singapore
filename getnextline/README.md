*This project has been created as part of the 42 curriculum by kgan*

# Description

`get_next_line` is a C function that reads and returns one line at a time from a given file descriptor (`fd`), including the terminating `\n` character (except when the end of the file is reached without a trailing newline). It preserves unread data between calls using a `static` stash variable, and the bonus version extends this with an array of stashes (`static char *stash[1024]`) so multiple file descriptors can be read concurrently without losing each descriptor's position.

### How it works (example with `BUFFER_SIZE=3`)
Input file:
```
hey
world
goodbye
```
- Initial stash = 0 bytes
- `read` loops until `\n` is found in the stash or EOF is reached:
  - 1st loop reads `"hey"`
  - 2nd loop reads `"\nwo"`
- A new string is extracted for `"hey\n"`, and the function returns:
```
hey
```
- Stash is now `"wo"`
  - 3rd loop reads `"rld"`
  - 4th loop reads `"\ngo"`
- A new string is extracted for `"world\n"`, and the function returns:
```
world
```

# Instructions

## **Compilation**

Compile the mandatory files with your `main.c` (adjust `BUFFER_SIZE` as needed; default is `42`):
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

Compile the bonus files (supports multiple file descriptors):
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

## **Usage Examples**

**Mandatory (`main.c`):**
```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int     fd = open("hello.txt", O_RDONLY);
    char    *line;

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

**Bonus — multiple file descriptors (`main.c`):**
```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line_bonus.h"

int main(void)
{
    int     fd1 = open("hello.txt", O_RDONLY);
    int     fd2 = open("README.md", O_RDONLY);
    char    *l1;
    char    *l2;

    while (1)
    {
        l1 = get_next_line(fd1);
        l2 = get_next_line(fd2);
        if (!l1 && !l2)
            break ;
        if (l1) { printf("fd1: %s", l1); free(l1); }
        if (l2) { printf("fd2: %s", l2); free(l2); }
    }
    close(fd1);
    close(fd2);
    return (0);
}
```

# Resources

* **Documentation & Manuals:**
  * Linux manual pages: `read(2)`, `open(2)`, `close(2)`, `malloc(3)`, `free(3)`
  * Static variables in C (`static` storage duration)
* **AI Usage Disclosure:**
  * AI tools were used during this project as an interactive planning and debugging partner
