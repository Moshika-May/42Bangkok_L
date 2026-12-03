/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 15:42:08 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/03 15:53:12 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdarg.h>

int	ft_printf(const char *content, ...)
{
	va_list	ap;
	size_t	i;

	va_start(ap, content);
	i = 0;
	while (content)
	{
		if (content[i] != "%")
			write(1, sentense[i], 1);
		else if (content[i] == "%")
		{
			i++;
			special_manager(content[i], ap);
		}
		i++;
	}
}

void	special_manager(const char key, va_list ap)
{
	if (key == "%")
		write(1, key, 1);
	else if (key == "c")
		ft_putchar_fd(va_arg(ap, int), 1);
	else if (key == "s")
		ft_putstr_fd(va_arg(ap, char *), 1);
	else if (key == "p")
		ft_putstr_fd((unsigned long *)va_arg(ap, void *), 1);
	else if (key == "d" || key == "i")
		ft_putnbr_fd(va_arg(ap, int), 1);
	else if (key == "u")
		ft_putnbr_fd(va_arg(ap, unsigned int), 1);
	else if (key == "x")
		ft_putstr_fd(ft_tolower(va_arg(ap, unsigned int)), 1);
	else if (key == "X")
		ft_putstr_fd(ft_toupper(va_arg(ap, unsigned int)), 1);
	return ;
}

/*
void	*char_manager(const char *sentense)
{
	while (sentense)
	{
		if (sentense[i] != "%")
			write(1, sentense[i], 1);
		else if (sentense[i] == "%")
		{
			i++;
			special_manager(sentense[i]);
		}
		i++;
	}
}
*/
