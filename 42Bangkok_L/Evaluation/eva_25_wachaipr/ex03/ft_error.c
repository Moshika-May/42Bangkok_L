/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_hexdump.h"
#include <libgen.h>

void	ft_putstr_fd(int fd, char *str)
{
	int	len;

	len = 0;
	while (str[len])
		len++;
	write(fd, str, len);
}

void	ft_print_error(char *prog, char *file, char *err_str)
{
	char	*prog_base;

	prog_base = basename(prog);
	ft_putstr_fd(2, prog_base);
	ft_putstr_fd(2, ": ");
	if (file)
	{
		ft_putstr_fd(2, file);
		ft_putstr_fd(2, ": ");
	}
	ft_putstr_fd(2, err_str);
	ft_putstr_fd(2, "\n");
}

void	ft_print_all_failed(char *prog)
{
	ft_putstr_fd(2, basename(prog));
	ft_putstr_fd(2, ": all input file arguments failed\n");
}
