/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_strjoin.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/07/29 15:10:10 by username         #+#    #+#              */
/*   Updated: 2026/07/29 15:31:44 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_total_len(int size, char **strs, char *sep)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	while (i < size)
	{
		len += ft_strlen(strs[i]);
		i++;
	}
	len += (size - 1) * ft_strlen(sep);
	return (len);
}

int	ft_copy(char *dest, char *src, int k)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dest[k] = src[i];
		k++;
		i++;
	}
	return (k);
}

char	*ft_empty(void)
{
	char	*str;

	str = (char *) malloc(1);
	if (!str)
		return (NULL);
	str[0] = '\0';
	return (str);
}

char	*ft_strjoin(int size, char **strs, char *sep)
{
	char	*result;
	int		i;
	int		k;

	if (size == 0)
		return (ft_empty());
	result = (char *) malloc(ft_total_len(size, strs, sep) + 1);
	if (!result)
		return (NULL);
	i = 0;
	k = 0;
	while (i < size)
	{
		k = ft_copy(result, strs[i], k);
		if (i < size - 1)
			k = ft_copy(result, sep, k);
		i++;
	}
	result[k] = '\0';
	return (result);
}
// #include <stdio.h>

// int	main(void)
// {
// 	char	*strs[] =
// 	{
// 		"Hello", "World", "42"
// 	};
// 	char	*result;

// 	result = ft_strjoin(3, strs, " ");
// 	if (result == NULL)
// 		return (1);
// 	printf("%s\n", result);
// 	free(result);
// 	return (0);
// }
