#include <stdio.h>
#include <stdarg.h>

int print_char(int c) {
	return write(1, &c, 1);
}

int print_string(char* str) {
	int count = 0;
	if (str == NULL) {
		str = "(null)";
	}
	while (*str != '\0') {
		count += print_char(*str++);
	}
	return count;
}
int print_integer(long num, int base) {
	int count = 0;
	char* symbols;
	
	symbols = "0123456789abcdef";

	if (num < 0) {
		write(1, "-", 1);
		return print_integer(-num, base) + 1;
	}
	else if (num < base) {
		return print_char(symbols[num]);
	}
	else {
		count = print_integer(num / base, base);
		return count + print_integer(num % base, base);
	}
	
}

int print_format(char specifier, va_list ap) {
	int count = 0;
	
	if (specifier == 'c') {
		count += print_char(va_arg(ap, int));
	} else if (specifier == 's') {
		count += print_string(va_arg(ap, char*));
	} else if (specifier == 'd' || specifier == 'i') {
		count += print_integer((long)(va_arg(ap, int)), 10);
	}
	else if (specifier == 'x') {
		count += print_integer((long)(va_arg(ap, unsigned int)), 16);
	}
	else if (specifier == '%') {
		count += write(1, "%", 1);
	} else {
		count += write(1, &specifier, 1);
	}

	return count;
}

int screen_pe_likh(const char* str, ...) {
	va_list ap;
	int count = 0;
	va_start(ap, str);

	while (*str != '\0') {
		if (*str == '%') {
			count += print_format(*(++str), ap);
		}
		else {
			count += write(1, str, 1);
		}

		++str;
	}

	va_end(ap);

	return count;
}

int main(void) {
	

	screen_pe_likh("CHAR: %c\n", 'A');
	screen_pe_likh("STRING: %s\n", "Hello, World!");
	screen_pe_likh("INTEGER: %d\n", 12345);

	return 0;
}