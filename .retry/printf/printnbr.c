void putnbr(int n)
{
	if (n == -2147483648)
	{
		write(1, "-2147483648", 11);
	}
	else if (n < 0)
	{
		write(1, "-", 1);
		n = -n;
	}
	else
	{
		if (n >= 10)
		{
			putnbr(n/10);
		}
		char c = (n % 10) + '0';
		write(1, &c, 1);
	}
}

int printnbr(const char *s)
{
	int char_counter = 0;
	while (*s){
		putnbr(*s);
	}
	return (char_counter);
}
