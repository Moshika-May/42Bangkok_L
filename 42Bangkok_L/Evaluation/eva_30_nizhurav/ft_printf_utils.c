/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nizhurav <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 05:32:59 by nizhurav          #+#    #+#             */
/*   Updated: 2026/12/13 05:59:40 by nizhurav         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned long n, char type)
{
	char			*hex;
	int				count;

	if (type == 'X')
		hex = "0123456789ABCDEF";
	else
		hex = "0123456789abcdef";
	count = 0;
	if (n >= 16)
		count = count + ft_puthex(n / 16, type);
	count = count + write(1, &hex[n % 16], 1);
	return (count);
}

int	ft_putptr(void *ptr)
{
	int	count;

	if (ptr == NULL)
		return (ft_putstr("(nil)"));
	count = 0;
	ft_putchar('0');
	ft_putchar('x');
	count += 2;
	count += ft_puthex((unsigned long)ptr, 'x');
	return (count);
}

int	ft_putnbr(long nb)
{
	int	count;

	count = 0;
	if (nb < 0)
	{
		ft_putchar('-');
		count++;
		nb = -nb;
	}
	if (nb >= 10)
		count = count + ft_putnbr(nb / 10);
	ft_putchar((nb % 10) + '0');
	count++;
	return (count);
}

int	ft_putunsign(unsigned int n)
{
	int	count;

	count = 0;
	if (n >= 10)
		count += ft_putunsign(n / 10);
	ft_putchar((n % 10) + '0');
	count++;
	return (count);
}
