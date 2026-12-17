/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:09:55 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:09:56 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Read one number and move *str after it. Return 0 if it is not a valid int
static int	parse_int(const char **str, int *result)
{
	long	number;
	int		sign;

	sign = 1;
	if (**str == '-')
		sign = -1;
	if (**str == '-' || **str == '+')
		(*str)++;
	if (!ft_isdigit(**str))
		return (0);
	number = 0;
	while (ft_isdigit(**str))
	{
		number = number * 10 + (**str - '0');
		if (number > 2147483648L || (sign == 1 && number > 2147483647L))
			return (0);
		(*str)++;
	}
	*result = (int)(number * sign);
	return (**str == '\0' || **str == ' ');
}

// An argument can hold several numbers separated by spaces
int	count_numbers(int count, char **args)
{
	int	total;
	int	i;
	int	j;

	total = 0;
	i = 0;
	while (i < count)
	{
		j = 0;
		while (args[i][j])
		{
			if (args[i][j] != ' ' && (j == 0 || args[i][j - 1] == ' '))
				total++;
			j++;
		}
		i++;
	}
	return (total);
}

// Return 0 if an argument is empty or has something that is not an int
int	parse_numbers(int count, char **args, int *numbers)
{
	const char	*str;
	int			i;

	i = 0;
	while (i < count)
	{
		str = args[i];
		while (*str == ' ')
			str++;
		if (*str == '\0')
			return (0);
		while (*str)
		{
			if (!parse_int(&str, numbers))
				return (0);
			numbers++;
			while (*str == ' ')
				str++;
		}
		i++;
	}
	return (1);
}
