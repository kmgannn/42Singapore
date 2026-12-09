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