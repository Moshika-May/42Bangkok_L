/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: susikong <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 18:02:09 by susikong          #+#    #+#             */
/*   Updated: 2026/07/29 20:32:35 by susikong         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		i++;
	}
	return (i);
}

int	ft_total_len(int size, char **strs, char *sep)
{
	int	total;
	int	i;

	if (size == 0)
	{
		return (1);
	}
	total = 0;
	i = 0;
	while (i < size)
	{
		total = total + ft_strlen(strs[i]);
		i++;
	}
	total = total + ft_strlen(sep) * (size - 1) + 1;
	return (total);
}

char	*ft_strcpy(char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest + i);
}

char	*ft_strjoin(int size, char **strs, char *sep)
{
	char	*result;
	char	*dest;
	int		i;

	result = malloc(ft_total_len(size, strs, sep));
	if (result == NULL)
		return (NULL);
	if (size == 0)
	{
		result[0] = '\0';
		return (result);
	}
	dest = result;
	i = 0;
	while (i < size)
	{
		dest = ft_strcpy(dest, strs[i]);
		if (i < size - 1)
		{
			dest = ft_strcpy(dest, sep);
		}
		i++;
	}
	return (result);
}
/*
#include <stdio.h>
int	main(void)
{
	char	*strs[] = {"Hi", "42", "BKK"};
	char	*result;

	result = ft_strjoin(3, strs, "-");
	printf("%s\n", result);

	free(result);
	return (0);
}*/
