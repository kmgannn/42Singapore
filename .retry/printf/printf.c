#include "printf.h"
// these statements need to be wthin a function
static char specifier;
if (specifier == 'c')
	return ;
else if (specifier == 's')

else if (specifier == 'p')

else if (specifier == 'd' || specifier =='i')

else if (specifier == 'u')

else if (specifier == 'x')

else if (specifier == 'X')

else if (specifier == '%')
	return (printchar('%'))

int printf(const char *format, ...)
{
	// va_list tracker; <-- declare va_list tracker here

	if	(!format)
		return (-1);

	int count = 0;

	va_start(tracker, format);	// va_list tracker needs to be declared beforehand

	va_list specifier;	// not needed as second va_list variable
	while (*format == '%')	// skips the whole string unless it starts or hits % --> while(*format)
	
	//while(*format)
	{
		format++;	// should come later
		if (*format != 'specifier')	// this should be where (*format == '%')
	
		// if (*format == '%')
		{
			// format++;	
			// if (*format)
			// {
			//	count += handle_specifier(*format, tracker);
			// }
			// <-- check the next character, match with the character, then pull the argument with va_arg(tracker, ...), print, and add to count and format 
			count += printchar(*format);
			format++;	// this should come first, check if the next is a specifier 
		}
		// format++;
	}

	va_end(specifier, tracker);	// only takes one argument va_end(tracker);
	return (count);
}
