/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert_base2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akononen <akononen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/20 06:16:42 by akononen          #+#    #+#             */
/*   Updated: 2026/07/30 17:28:25 by akononen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_nbrlen(long n, int size)
{
	int	len;

	len = 1;
	if (n < 0)
	{
		len++;
		n = -n;
	}
	while (n >= size)
	{
		n = n / size;
		len++;
	}
	return (len);
}

void	ft_fill(char *res, long n, char *base, int size)
{
	int	ind;
	int	start;

	ind = ft_nbrlen(n, size);
	res[ind] = '\0';
	start = 0;
	if (n < 0)
	{
		res[0] = '-';
		n = -n;
		start = 1;
	}
	ind--;
	while (ind >= start)
	{
		res[ind] = base[n % size];
		n = n / size;
		ind--;
	}
}
