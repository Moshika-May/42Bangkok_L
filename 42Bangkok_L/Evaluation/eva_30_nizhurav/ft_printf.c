/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nizhurav <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 05:32:49 by nizhurav          #+#    #+#             */
/*   Updated: 2026/12/13 05:35:05 by nizhurav         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_dispatch(const char type, va_list *ap)
{
	if (type == 'c')
		return (ft_putchar((char)va_arg(*ap, int)));
	if (type == 'x' || type == 'X')
		return (ft_puthex(va_arg(*ap, unsigned int), type));
	if (type == 'u')
		return (ft_putunsign(va_arg(*ap, unsigned int)));
	if (type == 'i' || type == 'd')
		return (ft_putnbr(va_arg(*ap, int)));
	if (type == 'p')
		return (ft_putptr(va_arg(*ap, void *)));
	if (type == 's')
		return (ft_putstr(va_arg(*ap, char *)));
	if (type == '%')
		return (ft_putchar('%'));
	return (0);
}

int	ft_printf(const char *fmt, ...)
{
	va_list	ap;
	int		count;
	int		ret;

	if (!fmt)
		return (-1);
	va_start(ap, fmt);
	count = 0;
	while (*fmt)
	{
		if (*fmt == '%' && *(fmt + 1))
			ret = ft_dispatch(*(++fmt), &ap);
		else
			ret = ft_putchar(*fmt);
		if (ret < 0)
		{
			va_end(ap);
			return (-1);
		}
		count += ret;
		fmt++;
	}
	va_end(ap);
	return (count);
}
