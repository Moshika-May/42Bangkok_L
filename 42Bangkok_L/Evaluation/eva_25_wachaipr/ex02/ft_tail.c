/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tail.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tail.h"
#include <stdlib.h>

int	ft_consume(int fd)
{
	char	c;

	errno = 0;
	while (read(fd, &c, 1) > 0)
		;
	if (errno != 0)
		return (-1);
	return (0);
}

void	ft_print_buf(char *buf, int count, int pos, int buf_size)
{
	if (count < buf_size)
		write(1, buf, count);
	else
	{
		write(1, buf + pos, buf_size - pos);
		write(1, buf, pos);
	}
}

int	ft_tail_cleanup(char *buf, int ret)
{
	free(buf);
	return (ret);
}

int	ft_tail_fd(int fd, int buf_size)
{
	char	*buf;
	char	c;
	int		count;
	int		pos;

	if (buf_size <= 0)
		return (ft_consume(fd));
	buf = malloc(buf_size);
	if (!buf)
		return (-1);
	count = 0;
	pos = 0;
	errno = 0;
	while (read(fd, &c, 1) > 0)
	{
		buf[pos] = c;
		pos = (pos + 1) % buf_size;
		if (count < buf_size)
			count++;
	}
	if (errno != 0)
		return (ft_tail_cleanup(buf, -1));
	ft_print_buf(buf, count, pos, buf_size);
	return (ft_tail_cleanup(buf, 0));
}
