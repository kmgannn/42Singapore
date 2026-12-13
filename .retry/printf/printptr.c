#include "printf.h"

int ft_print_ptr(void *ptr)
{
    unsigned long addr;
    int char_counter = 0;

    if (!ptr)
        return printstr("NULL")
    char_counter = printstr("0x") + printunsigned(addr , 16 ,0);
    return (char_counter);
}
