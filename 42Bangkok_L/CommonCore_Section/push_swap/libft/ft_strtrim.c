/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/06 15:15:56 by cninyawe          #+#    #+#             */
/*   Updated: 2026/09/06 16:12:16 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

static size_t	get_start(char const *s1, char const *set)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (s1[i])
	{
		j = 0;
		while (set[j] && s1[i] != set[j])
			j++;
		if (!set[j])
			break ;
		i++;
	}
	return (i);
}

static size_t	get_end(char const *s1, char const *set, size_t start)
{
	size_t	i;
	size_t	j;

	i = ft_strlen(s1);
	while (i > start)
	{
		j = 0;
		while (set[j] && s1[i - 1] != set[j])
			j++;
		if (!set[j])
			break ;
		i--;
	}
	return (i);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;
	size_t	i;
	char	*new_s;

	start = get_start(s1, set);
	end = get_end(s1, set, start);
	new_s = malloc(end - start + 1);
	if (!new_s)
		return ((char *)0);
	i = 0;
	while (start + i < end)
	{
		new_s[i] = s1[start + i];
		i++;
	}
	new_s[i] = '\0';
	return (new_s);
}
