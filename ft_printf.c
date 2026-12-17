/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ammomen <ammomen@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 09:16:00 by ammomen           #+#    #+#             */
/*   Updated: 2026/12/16 23:21:12 by ammomen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_internal.h"
#include <stdarg.h>

/* Widen the int before negating it so even INT_MIN has a positive magnitude. */
static void	print_signed(int value, int *count)
{
	long long	number;

	number = value;
	if (number < 0)
	{
		fp_char('-', count);
		number = -number;
	}
	fp_number(number, 'u', count);
}

/* Print an address in lowercase hex, using glibc's spelling for null. */
static void	print_pointer(void *address, int *count)
{
	if (!address)
		fp_string("(nil)", count);
	else
	{
		fp_string("0x", count);
		fp_number((uintptr_t)address, 'x', count);
	}
}

/* Read one promoted argument of the right type, or none for %%. */
static void	print_argument(char type, va_list *args, int *count)
{
	if (type == 'c')
		fp_char(va_arg(*args, int), count);
	else if (type == 's')
		fp_string(va_arg(*args, char *), count);
	else if (type == 'd' || type == 'i')
		print_signed(va_arg(*args, int), count);
	else if (type == 'u' || type == 'x' || type == 'X')
		fp_number(va_arg(*args, unsigned int), type, count);
	else if (type == 'p')
		print_pointer(va_arg(*args, void *), count);
	else if (type == '%')
		fp_char('%', count);
	else
		*count = -1;
}

/* Walk the format and return the number of bytes printed, or -1 on error. */
int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;

	if (!format)
		return (-1);
	va_start(args, format);
	count = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			print_argument(*format, &args, &count);
		}
		else
			fp_char(*format, &count);
		if (count < 0)
			break ;
		format++;
	}
	va_end(args);
	return (count);
}
