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

#include "ft_cat.h"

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
	ft_putstr_fd(2, prog);
	ft_putstr_fd(2, ": ");
	if (file)
	{
		ft_putstr_fd(2, file);
		ft_putstr_fd(2, ": ");
	}
	ft_putstr_fd(2, err_str);
	ft_putstr_fd(2, "\n");
}
