/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/04 11:39:13 by cninyawe          #+#    #+#             */
/*   Updated: 2026/09/04 11:54:48 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static const char	*remove_leading_space(const char *nptr)
{
	while (*nptr != '\0')
	{
		if (!((*nptr >= 9 && *nptr <= 13) || *nptr == 32))
			break ;
		nptr++;
	}
	return (nptr);
}

static const char	*remove_and_cal_sign(const char *nptr, char *out_sign)
{
	*out_sign = 1;
	if (*nptr == '-')
		*out_sign = -1;
	if (*nptr == '+' || *nptr == '-')
		nptr++;
	return (nptr);
}

int	ft_atoi(const char *nptr)
{
	unsigned int	index;
	int				result;
	char			sign;

	nptr = remove_leading_space(nptr);
	nptr = remove_and_cal_sign(nptr, &sign);
	result = 0;
	index = 0;
	while (nptr[index] != '\0')
	{
		if (nptr[index] >= '0' && nptr[index] <= '9')
			result = result * 10 + (nptr[index] - '0');
		else
			break ;
		index++;
	}
	return (result * sign);
}
