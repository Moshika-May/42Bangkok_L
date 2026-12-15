/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hexdump_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_hexdump.h"

int	lines_equal(unsigned char *a, unsigned char *b, int len)
{
	int	i;

	i = 0;
	while (i < len)
	{
		if (a[i] != b[i])
			return (0);
		i++;
	}
	return (1);
}

void	init_hexdump(t_hexdump *h)
{
	h->line_len = 0;
	h->total_bytes = 0;
	h->in_star_run = 0;
	h->has_prev = 0;
	h->files = 0;
	h->failed = 0;
	h->status = 0;
}

int	hexdump_err(char *prog, char *file, int fd)
{
	ft_print_error(prog, file, strerror(errno));
	if (fd != -1)
		close(fd);
	return (1);
}
