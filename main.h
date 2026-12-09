#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

int _printf(const char *format, ...);
int print_char(char c);
int print_string(const char *str);
int print_number(int n);
int print_format(char spec, va_list *args);

#endif
