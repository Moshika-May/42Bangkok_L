/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_hexdump.h"

void	ft_puthex(unsigned long val, int width)
{
	char	buf[16];
	char	*hex;
	int		i;

	hex = "0123456789abcdef";
	i = width;
	while (i > 0)
	{
		i--;
		buf[i] = hex[val % 16];
		val /= 16;
	}
	write(1, buf, width);
}

void	print_ascii_column(unsigned char *line, int len)
{
	int	i;

	write(1, "|", 1);
	i = 0;
	while (i < len)
	{
		if (line[i] >= 32 && line[i] <= 126)
			write(1, &line[i], 1);
		else
			write(1, ".", 1);
		i++;
	}
	write(1, "|\n", 2);
}

void	print_line(unsigned long offset, unsigned char *line, int len)
{
	int	i;

	ft_puthex(offset, 8);
	write(1, "  ", 2);
	i = 0;
	while (i < 16)
	{
		if (i < len)
			ft_puthex(line[i], 2);
		else
			write(1, "  ", 2);
		if (i == 7)
			write(1, "  ", 2);
		else if (i == 15)
			write(1, "  ", 2);
		else
			write(1, " ", 1);
		i++;
	}
	print_ascii_column(line, len);
}
