/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 15:42:08 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/04 14:36:59 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *content, ...)
{
	va_list	ap;
	size_t	i;
	int		sum;
	int		ret;

	va_start(ap, content);
	i = 0;
	sum = 0;
	while (content[i] && sum != -1)
	{
		ret = 0;
		if (content[i] != '%')
			ret = write(1, &content[i], 1);
		else if (content[i + 1])
			ret = special_manager(content[++i], &ap);
		if (ret == -1)
			sum = -1;
		else
			sum += ret;
		i++;
	}
	va_end(ap);
	return (sum);
}

int	special_manager(const char key, va_list *ap)
{
	char	c;

	if (key == '%')
		return (write(1, &key, 1));
	else if (key == 'c')
	{
		c = va_arg(*ap, int);
		return (write(1, &c, 1));
	}
	else if (key == 's')
		return (ft_putstr(va_arg(*ap, char *)));
	else if (key == 'p')
		return (ft_putptr(va_arg(*ap, void *)));
	else if (key == 'd' || key == 'i')
		return (ft_putnbr_base(va_arg(*ap, int), "0123456789"));
	else if (key == 'u')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), "0123456789"));
	else if (key == 'x')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), "0123456789abcdef"));
	else if (key == 'X')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), "0123456789ABCDEF"));
	return (0);
}

int	ft_putstr(char *s)
{
	if (!s)
		return (write(1, "(null)", 6));
	return (write(1, s, ft_strlen(s)));
}

int	ft_putnbr_base(long n, char *base)
{
	int		count;
	long	size;

	count = 0;
	size = ft_strlen(base);
	if (n < 0)
	{
		if (write(1, "-", 1) == -1)
			return (-1);
		count = ft_putnbr_base(-n, base);
		if (count == -1)
			return (-1);
		return (count + 1);
	}
	if (n >= size)
		count = ft_putnbr_base(n / size, base);
	if (count == -1 || write(1, &base[n % size], 1) == -1)
		return (-1);
	return (count + 1);
}

int	ft_putptr(void *ptr)
{
	unsigned long	n;
	int				count;

	if (!ptr)
		return (write(1, "(nil)", 5));
	if (write(1, "0x", 2) == -1)
		return (-1);
	n = (unsigned long)ptr;
	count = 0;
	if (n >= 16)
		count = ft_putnbr_base(n / 16, "0123456789abcdef");
	if (count == -1 || write(1, &"0123456789abcdef"[n % 16], 1) == -1)
		return (-1);
	return (count + 3);
}
