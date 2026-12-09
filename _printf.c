#include "main.h"
#include <unistd.h>

/**
 * print_char - writes a character to standard output
 * @c: character to print
 *
 * Return: 1 on success, -1 on failure
 */
int print_char(char c)
{
	if (write(STDOUT_FILENO, &c, 1) != 1)
		return (-1);

	return (1);
}

/**
 * print_string - prints a string
 * @str: string to print
 *
 * Return: number of characters printed, or -1 on failure
 */
int print_string(const char *str)
{
	int count;

	if (str == NULL)
		str = "(null)";

	count = 0;
	while (*str != '\0')
	{
		if (print_char(*str) == -1)
			return (-1);
		count++;
		str++;
	}

	return (count);
}

/**
 * print_number - prints a signed decimal integer
 * @n: integer to print
 *
 * Return: number of characters printed, or -1 on failure
 */
int print_number(int n)
{
	unsigned int value, divisor;
	int count;

	count = 0;
	if (n < 0)
	{
		if (print_char('-') == -1)
			return (-1);
		count++;
		value = 0U - (unsigned int)n;
	}
	else
		value = (unsigned int)n;

	divisor = 1;
	while (value / divisor >= 10)
		divisor *= 10;

	while (divisor > 0)
	{
		if (print_char('0' + value / divisor) == -1)
			return (-1);
		count++;
		value %= divisor;
		divisor /= 10;
	}

	return (count);
}

/**
 * print_format - handles a format specifier
 * @spec: format character
 * @args: variable argument list
 *
 * Return: number of characters printed, or -1 on failure
 */
int print_format(char spec, va_list *args)
{
	if (spec == 'c')
		return (print_char((char)va_arg(*args, int)));
	if (spec == 's')
		return (print_string(va_arg(*args, char *)));
	if (spec == '%')
		return (print_char('%'));
	if (spec == 'd' || spec == 'i')
		return (print_number(va_arg(*args, int)));
	if (print_char('%') == -1)
		return (-1);
	if (print_char(spec) == -1)
		return (-1);

	return (2);
}

/**
 * _printf - prints formatted output
 * @format: format string
 *
 * Return: number of characters printed, or -1 on failure
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count, result;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	count = 0;
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}
			result = print_format(format[i], &args);
		}
		else
			result = print_char(format[i]);

		if (result == -1)
		{
			va_end(args);
			return (-1);
		}
		count += result;
	}

	va_end(args);
	return (count);
}
