/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_write.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ammomen <ammomen@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 09:16:00 by ammomen           #+#    #+#             */
/*   Updated: 2026/12/03 09:16:00 by ammomen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_internal.h"
#include <limits.h>
#include <unistd.h>

/* Count each successful byte and preserve -1 after the first error. */
void	fp_char(unsigned char byte, int *count)
{
	if (*count < 0)
		return ;
	if (*count == INT_MAX || write(1, &byte, 1) != 1)
		*count = -1;
	else
		(*count)++;
}

/* Print the characters of a string until its terminating zero byte. */
void	fp_string(const char *text, int *count)
{
	if (!text)
		text = "(null)";
	while (*count >= 0 && *text)
	{
		fp_char(*text, count);
		text++;
	}
}

/* Find the largest power that fits, then print a digit for each place. */
void	fp_number(uintmax_t value, char type, int *count)
{
	const char	*digits;
	uintmax_t	base;
	uintmax_t	place;

	digits = "0123456789abcdef";
	if (type == 'X')
		digits = "0123456789ABCDEF";
	base = 10;
	if (type == 'x' || type == 'X')
		base = 16;
	place = 1;
	while (value / place >= base)
		place *= base;
	while (place > 0 && *count >= 0)
	{
		fp_char(digits[value / place], count);
		value %= place;
		place /= base;
	}
}
