/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cat.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_cat.h"

#define BUF_SIZE 28672

int	ft_cat_fd(int fd, char *prog, char *name)
{
	char	buf[BUF_SIZE];
	int		n;
	int		err;

	n = read(fd, buf, BUF_SIZE);
	while (n > 0)
	{
		write(1, buf, n);
		n = read(fd, buf, BUF_SIZE);
	}
	if (n == -1)
	{
		err = errno;
		ft_print_error(prog, name, strerror(err));
		return (-1);
	}
	return (0);
}
