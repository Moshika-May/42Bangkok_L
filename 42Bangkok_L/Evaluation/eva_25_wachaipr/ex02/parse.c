/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tail.h"

int	parse_count(char *str, int *out)
{
	int	i;
	int	n;

	i = 0;
	if (str[i] == '\0')
		return (0);
	n = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		n = n * 10 + (str[i] - '0');
		i++;
	}
	*out = n;
	return (1);
}

int	parse_c_opt(char **argv, int *i, int *count)
{
	char	*str;

	if (argv[*i][2] != '\0')
		str = argv[*i] + 2;
	else if (argv[*i + 1] != NULL)
	{
		str = argv[*i + 1];
		(*i)++;
	}
	else
	{
		ft_print_invalid_bytes(argv[0], "");
		return (0);
	}
	if (!parse_count(str, count))
	{
		ft_print_invalid_bytes(argv[0], str);
		return (0);
	}
	return (1);
}

int	parse_args(char **argv, int *count, char **files, int *file_cnt)
{
	int	i;

	i = 1;
	*count = -1;
	*file_cnt = 0;
	while (argv[i])
	{
		if (argv[i][0] == '-' && argv[i][1] == 'c')
		{
			if (!parse_c_opt(argv, &i, count))
				return (0);
		}
		else
		{
			files[*file_cnt] = argv[i];
			(*file_cnt)++;
		}
		i++;
	}
	return (1);
}
