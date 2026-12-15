/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_base.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 11:02:24 by wngamkri          #+#    #+#             */
/*   Updated: 2026/07/29 15:55:06 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

int	ft_check_base(char *str)
{
	int	i;
	int	j;
	int	len;

	len = ft_strlen(str);
	i = 0;
	if (str[0] == '\0' || str[1] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] <= 32 || str[i] == 127 || str[i] == '-' || str[i] == '+')
			return (0);
		j = i + 1;
		while (j < len)
		{
			if (str[i] == str[j])
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

void	ft_putnbr_base(int nbr, char *base)
{
	int		len;
	long	n;
	int		check;

	len = ft_strlen(base);
	n = nbr;
	check = ft_check_base(base);
	if (check == 1)
	{
		if (n < 0)
		{
			ft_putchar('-');
			n *= -1;
		}
		if (n < len)
			ft_putchar(base[n]);
		if (n >= len)
		{
			ft_putnbr_base(n / len, base);
			ft_putnbr_base(n % len, base);
		}
	}
}

 int		main(void)
 {
 	int	n = 42;
 	char	*hex = "0123456789abcdef";
 	char	*oct = "012345678";
 	char	*dec = "0123456789";
 	char	*bin = "01";

 	write(1, "decimal to decimal: ", 20);
 	ft_putnbr_base(n, dec);
 	write(1, "\ndecimal to binary: ", 20);
 	ft_putnbr_base(n, bin);
 	write(1, "\ndecimal to octal: ", 20);
 	ft_putnbr_base(n, oct);
 	write(1, "\ndecimal to hexadecimal: ", 26);
 	ft_putnbr_base(n, hex);
 	write(1, "\n", 1);
 }
