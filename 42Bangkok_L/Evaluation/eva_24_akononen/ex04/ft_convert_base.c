/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert_base.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akononen <akononen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/20 06:16:42 by akononen          #+#    #+#             */
/*   Updated: 2026/07/30 17:28:29 by akononen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int		ft_nbrlen(long n, int size);
void	ft_fill(char *res, long n, char *base, int size);

int	ft_check_base(char *base)
{
	int	ind_a;
	int	ind_b;

	ind_a = 0;
	while (base[ind_a] != '\0')
	{
		if (base[ind_a] <= ' ' || base[ind_a] == 127
			|| base[ind_a] == '+' || base[ind_a] == '-')
			return (0);
		ind_b = ind_a - 1;
		while (ind_b >= 0)
		{
			if (base[ind_a] == base[ind_b])
				return (0);
			ind_b--;
		}
		ind_a++;
	}
	if (ind_a <= 1)
		return (0);
	return (ind_a);
}

int	ft_index(char c, char *base)
{
	int	ind;

	ind = 0;
	while (base[ind] != '\0')
	{
		if (base[ind] == c)
			return (ind);
		ind++;
	}
	return (-1);
}

int	ft_atoi_base(char *str, char *base)
{
	int	ind;
	int	neg;
	int	accum;
	int	size;

	size = ft_check_base(base);
	if (size == 0)
		return (0);
	ind = 0;
	neg = 1;
	accum = 0;
	while (str[ind] == ' ' || (str[ind] >= 9 && str[ind] <= 13))
		ind++;
	while (str[ind] == '-' || str[ind] == '+')
	{
		if (str[ind] == '-')
			neg = -neg;
		ind++;
	}
	while (str[ind] != '\0' && ft_index(str[ind], base) != -1)
	{
		accum = accum * size + neg * ft_index(str[ind], base);
		ind++;
	}
	return (accum);
}

char	*ft_convert_base(char *nbr, char *base_from, char *base_to)
{
	char	*res;
	int		size;
	long	decimal;

	if (ft_check_base(base_from) == 0)
		return (0);
	size = ft_check_base(base_to);
	if (size == 0)
		return (0);
	decimal = ft_atoi_base(nbr, base_from);
	res = malloc(sizeof(char) * (ft_nbrlen(decimal, size) + 1));
	if (res == 0)
		return (0);
	ft_fill(res, decimal, base_to, size);
	return (res);
}
