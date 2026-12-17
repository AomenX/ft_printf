/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_internal.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ammomen <ammomen@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 09:16:00 by ammomen           #+#    #+#             */
/*   Updated: 2026/12/03 09:16:00 by ammomen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_INTERNAL_H
# define FT_INTERNAL_H

# include "ft_printf.h"
# include <stdint.h>

void	fp_char(unsigned char byte, int *count);
void	fp_string(const char *text, int *count);
void	fp_number(uintmax_t value, char type, int *count);

#endif
