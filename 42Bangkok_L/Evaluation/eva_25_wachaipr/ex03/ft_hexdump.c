/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hexdump.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_hexdump.h"

void	save_line(t_hexdump *h)
{
	int	i;

	print_line(h->total_bytes - 16, h->line, 16);
	h->in_star_run = 0;
	h->has_prev = 1;
	i = -1;
	while (++i < 16)
		h->prev[i] = h->line[i];
}

void	hexdump_byte(unsigned char b, t_hexdump *h)
{
	h->line[h->line_len] = b;
	(h->line_len)++;
	(h->total_bytes)++;
	if (h->line_len == 16)
	{
		if (h->has_prev && lines_equal(h->line, h->prev, 16))
		{
			if (!h->in_star_run)
			{
				write(1, "*\n", 2);
				h->in_star_run = 1;
			}
		}
		else
			save_line(h);
		h->line_len = 0;
	}
}

void	hexdump_flush(t_hexdump *h)
{
	if (h->line_len > 0)
		print_line(h->total_bytes - h->line_len, h->line, h->line_len);
	if (h->total_bytes > 0)
	{
		ft_puthex(h->total_bytes, 8);
		write(1, "\n", 1);
	}
}

int	hexdump_file(char *file, t_hexdump *h, char *prog)
{
	int				fd;
	unsigned char	buf[4096];
	int				n;
	int				i;

	fd = open(file, O_RDONLY);
	if (fd == -1)
	{
		hexdump_err(prog, file, -1);
		return (2);
	}
	n = read(fd, buf, 4096);
	while (n > 0)
	{
		i = -1;
		while (++i < n)
			hexdump_byte(buf[i], h);
		n = read(fd, buf, 4096);
	}
	if (n == -1)
		return (hexdump_err(prog, file, fd));
	close(fd);
	return (0);
}

int	run_files(char **argv, t_hexdump *h)
{
	int	i;
	int	r;

	i = 0;
	while (argv[++i])
	{
		if (argv[i][0] == '-' && argv[i][1] == 'C' && argv[i][2] == '\0')
			continue ;
		(h->files)++;
		r = hexdump_file(argv[i], h, argv[0]);
		if (r)
			h->status = 1;
		if (r == 2)
			(h->failed)++;
	}
	return (h->status);
}
