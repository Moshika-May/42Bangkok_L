/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 08:26:25 by cninyawe          #+#    #+#             */
/*   Updated: 2026/09/08 08:43:14 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

static size_t	count_digits(int n)
{
	size_t	count;

	count = 1;
	if (n < 0)
		count++;
	while (n <= -10 || n >= 10)
	{
		n /= 10;
		count++;
	}
	return (count);
}

char	*ft_itoa(int n)
{
	char	*new_s;
	size_t	len;
	char	sign;

	len = count_digits(n);
	new_s = malloc(len + 1);
	if (!new_s)
		return ((char *)0);
	new_s[len] = '\0';
	sign = 1;
	if (n < 0)
	{
		sign = -1;
		new_s[0] = '-';
	}
	len--;
	while (n <= -10 || n >= 10)
	{
		new_s[len--] = '0' + (n % 10) * sign;
		n /= 10;
	}
	new_s[len] = '0' + n * sign;
	return (new_s);
}
